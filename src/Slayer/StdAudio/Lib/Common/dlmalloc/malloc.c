#include "../StdAudioMalloc.h"
#include "../../../../Standard/StdMalloc.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define NSMALLBINS 32
#define SMALLBIN_SHIFT 3
#define MMAP_CHUNK_OVERHEAD (2 * SIZE_T_SIZE)
#define MMAP_FOOT_PAD (4 * SIZE_T_SIZE)
#define MFAIL ((char*)-1)
#define CALL_MREMAP(base, oldsize, newsize, canmove) MFAIL
#define is_small(size) (((size) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define overhead_for(p) (is_mmapped(p) ? MMAP_CHUNK_OVERHEAD : CHUNK_OVERHEAD)
#define get_mstate_for(p) ((malloc_state*)(chunk_plus_offset(p, chunksize(p))->prev_foot ^ mparams.magic))
#define NTREEBINS 32
#define MALLOC_ALIGNMENT (2 * sizeof(void*))
#define CHUNK_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define SIZE_T_SIZE (sizeof(size_t))
#define CHUNK_OVERHEAD (2 * SIZE_T_SIZE)
#define CHUNK_OFFSET (2 * SIZE_T_SIZE)
#define MIN_CHUNK_SIZE sizeof(malloc_chunk)
#define PINUSE_BIT ((size_t)1)
#define CINUSE_BIT ((size_t)2)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FENCEPOST_HEAD (INUSE_BITS | SIZE_T_SIZE)
#define USE_MMAP_BIT 1u
#define USE_NONCONTIGUOUS_BIT 4u
#define EXTERN_BIT 8u
#define IS_MMAPPED_BIT 1u
#define IALLOC_SAME_SIZE 1
#define IALLOC_CLEAR 2
#define M_TRIM_THRESHOLD (-1)
#define M_GRANULARITY (-2)
#define M_MMAP_THRESHOLD (-3)
#define MAX_REQUEST ((size_t)(-MIN_CHUNK_SIZE) << 2)
#define MALLOC_FAILURE_ACTION ((void)0)
#define MAX_SIZE_T ((size_t)-1)
#define DEFAULT_MMAP_THRESHOLD (256u * 1024u)
#define DEFAULT_TRIM_THRESHOLD (2u * 1024u * 1024u)

typedef struct malloc_chunk malloc_chunk;
typedef malloc_chunk* mchunkptr;
typedef struct malloc_tree_chunk malloc_tree_chunk;
typedef struct malloc_segment malloc_segment;
typedef struct malloc_state malloc_state;

struct malloc_chunk
{
	size_t prev_foot;
	size_t head;
	malloc_chunk* fd;
	malloc_chunk* bk;
};

struct malloc_tree_chunk
{
	size_t prev_foot;
	size_t head;
	malloc_tree_chunk* fd;
	malloc_tree_chunk* bk;
	malloc_tree_chunk* child[2];
	malloc_tree_chunk* parent;
	unsigned int index;
};

struct malloc_segment
{
	char* base;
	size_t size;
	malloc_segment* next;
	unsigned int sflags;
};

struct malloc_state
{
	unsigned int smallmap;
	unsigned int treemap;
	size_t dvsize;
	size_t topsize;
	char* least_addr;
	malloc_chunk* dv;
	malloc_chunk* top;
	size_t trim_check;
	size_t magic;
	malloc_chunk* smallbins[(NSMALLBINS + 1) * 2];
	malloc_tree_chunk* treebins[NTREEBINS];
	size_t footprint;
	size_t max_footprint;
	unsigned int mflags;
	malloc_segment seg;
};

struct malloc_params
{
	size_t magic;
	size_t page_size;
	size_t granularity;
	size_t mmap_threshold;
	size_t trim_threshold;
	unsigned int default_mflags;
};

static struct malloc_params mparams; // GLOBAL: SHH 0x11b7d050
static malloc_state _gm_; // GLOBAL: SHH 0x11b7d068

int s_bAudioMemoryAllocated; // GLOBAL: SHH 0x11b7d230
int s_bAudioSoftHeapReset; // GLOBAL: SHH 0x11b7d234
int s_nAudioOriginalMemorySizeRequest; // GLOBAL: SHH 0x11b7d238
void* s_pAudioMemoryPool; // GLOBAL: SHH 0x11b7d23c

#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - 1)
#define request2size(req) ((req) < MIN_REQUEST ? MIN_CHUNK_SIZE : pad_request(req))
#define chunk2mem(p) ((char*)(p) + CHUNK_OFFSET)
#define mem2chunk(mem) ((malloc_chunk*)((char*)(mem) - CHUNK_OFFSET))
#define is_aligned(a) (((size_t)(a) & CHUNK_ALIGN_MASK) == 0)
#define align_offset(a) (is_aligned(a) ? 0 : (MALLOC_ALIGNMENT - ((size_t)(a) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK)
#define align_as_chunk(a) ((malloc_chunk*)((a) + align_offset(chunk2mem(a))))
#define TOP_FOOT_SIZE (align_offset(chunk2mem(0)) + pad_request(sizeof(malloc_segment)) + MIN_CHUNK_SIZE)
#define granularity_align(s) (((s) + mparams.granularity) & ~(mparams.granularity - 1))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define chunk_plus_offset(p, s) ((mchunkptr)((char*)(p) + (s)))
#define set_inuse(m, p, s) \
	{ \
		(p)->head = (s) | PINUSE_BIT | CINUSE_BIT; \
		chunk_plus_offset(p, s)->prev_foot = (size_t)(m) ^ mparams.magic; \
	}
#define next_chunk(p) chunk_plus_offset(p, chunksize(p))
#define smallbin_at(m, i) ((malloc_chunk*)&((m)->smallbins[(i) << 1]))
#define segment_holds(s, a) ((char*)(a) >= (s)->base && (char*)(a) < (s)->base + (s)->size)
#define is_initialized(m) ((m)->top != 0)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define is_mmapped(p) (!pinuse(p) && ((p)->prev_foot & IS_MMAPPED_BIT))
#define mark_inuse(m, p, s) \
	{ \
		(p)->head = pinuse(p) | (s) | CINUSE_BIT; \
		chunk_plus_offset(p, s)->head |= PINUSE_BIT; \
		chunk_plus_offset(p, s)->prev_foot = (size_t)(m) ^ mparams.magic; \
	}
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define ok_magic(m) ((m)->magic == mparams.magic)
#define PREACTION(m) (0)
#define POSTACTION(m) ((void)0)
#define USE_LOCK_BIT 0u
#define set_lock(m, locked) ((m)->mflags = (locked) ? (m)->mflags | USE_LOCK_BIT : (m)->mflags & ~USE_LOCK_BIT)
#define USAGE_ERROR_ACTION(m, p) abort()
#define calloc_must_clear(p) 1

void* StdAudioGetMemoryBase(void) // FUNCTION: SHH 0x10c76fb0
{
	return s_pAudioMemoryPool;
}



size_t StdAudioGetMemoryLength(void) // FUNCTION: SHH 0x10c76fc0
{
	return s_nAudioOriginalMemorySizeRequest;
}



// Inferred name for the studio's single-pool backing allocator.
static void* audio_mmap(size_t size) // FUNCTION: SHH 0x10c77100 static audio_mmap
{
	if (s_bAudioMemoryAllocated)
	{
		if (!s_bAudioSoftHeapReset)
		{
			fprintf(stderr, "Cannot allocate more memory in audio heap during level -- increase base size in StdAudioMemory.cpp. Original allocation size was %d bytes", s_nAudioOriginalMemorySizeRequest);
			__debugbreak();
			return 0;
		}
		else
		{
			if (s_nAudioOriginalMemorySizeRequest != size)
			{
				fprintf(stderr, "Allocation of base heap memory size changed from one level to another");
				__debugbreak();
			}
			s_bAudioSoftHeapReset = 0;
			return s_pAudioMemoryPool;
		}
	}
	if (s_nAudioOriginalMemorySizeRequest && s_nAudioOriginalMemorySizeRequest != size)
	{
		fprintf(stderr, "Allocation of base heap memory size changed from one level to another");
		__debugbreak();
	}
	s_bAudioSoftHeapReset = 0;
	s_nAudioOriginalMemorySizeRequest = size;
	s_pAudioMemoryPool = StdMalloc(size);
	s_bAudioMemoryAllocated = (int)s_pAudioMemoryPool;
	return s_pAudioMemoryPool;
}

// Inferred name for the studio's backing-store release operation.
static int audio_munmap(void* base, size_t size) // FUNCTION: SHH 0x10c77690 static audio_munmap
{
	StdFree(base);
	return 0;
}



























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































static malloc_segment* segment_holding(malloc_state* m, char* addr) // STUB: SHH 0x10c783f0 static segment_holding
{ // The allocator does not emit this helper until its segment lookup caller is compiled.
	malloc_segment* sp = &m->seg;
	while (sp != 0)
	{
		if (segment_holds(sp, addr))
			return sp;
		sp = sp->next;
	}
	return 0;
}



static int has_segment_link(malloc_state* m, malloc_segment* ss) // STUB: SHH 0x10c7adf0 static has_segment_link
{ // The allocator does not emit this helper until its segment trim caller is compiled.
	malloc_segment* sp = &m->seg;
	while (sp != 0)
	{
		if (segment_holds(ss, sp))
			return 1;
		sp = sp->next;
	}
	return 0;
}









































































































































































































































































































































static int init_mparams() // FUNCTION: SHH 0x10c771e0 static init_mparams
{
	if (mparams.page_size == 0)
	{
		size_t magic;
		SYSTEM_INFO system_info;
		mparams.mmap_threshold = DEFAULT_MMAP_THRESHOLD;
		mparams.trim_threshold = DEFAULT_TRIM_THRESHOLD;
		mparams.default_mflags = USE_MMAP_BIT | USE_NONCONTIGUOUS_BIT;
		magic = (size_t)(time(0) ^ 0x55555555U);
		magic |= 8;
		magic &= ~(size_t)7;
		if (mparams.magic == 0)
		{
			mparams.magic = magic;
			_gm_.mflags = mparams.default_mflags;
		}
		GetSystemInfo(&system_info);
		mparams.page_size = system_info.dwPageSize;
		mparams.granularity = system_info.dwAllocationGranularity;
		if (sizeof(size_t) != sizeof(char*) ||
			(mparams.granularity & (mparams.granularity - 1)) != 0 ||
			(mparams.page_size & (mparams.page_size - 1)) != 0)
			abort();
	}
	return 0;





















































}



static int change_mparam(int param_number, int value) // FUNCTION: SHH 0x10c7c2a0 static change_mparam
{
	size_t val = (size_t)value;
	init_mparams();
	switch (param_number)
	{
	case M_TRIM_THRESHOLD:
		mparams.trim_threshold = val;
		return 1;
	case M_GRANULARITY:
		if (val >= mparams.page_size && (val & (val - 1)) == 0)
		{
			mparams.granularity = val;
			return 1;
		}
		else
			return 0;
	case M_MMAP_THRESHOLD:
		mparams.mmap_threshold = val;
		return 1;
	default:
		return 0;
	}
}
















































































































































































































































































































































































static void internal_malloc_stats(malloc_state* m) // FUNCTION: SHH 0x10c7c060 static internal_malloc_stats
{
	if (!PREACTION(m))
	{
		size_t maxfp = 0;
		size_t fp = 0;
		size_t used = 0;
		if (is_initialized(m))
		{
			malloc_segment* s = &m->seg;
			maxfp = m->max_footprint;
			fp = m->footprint;
			used = fp - (m->topsize + TOP_FOOT_SIZE);
			while (s != 0)
			{
				malloc_chunk* q = align_as_chunk(s->base);
				while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD)
				{
					if (!cinuse(q))
						used -= chunksize(q);
					q = next_chunk(q);
				}
				s = s->next;
			}
		}
		POSTACTION(m);
		fprintf(stderr, "max system bytes = %10lu\n", (unsigned long)maxfp);
		fprintf(stderr, "system bytes     = %10lu\n", (unsigned long)fp);
		fprintf(stderr, "in use bytes     = %10lu\n", (unsigned long)used);
	}





}





































































































































































































































































































static malloc_chunk* mmap_resize(malloc_state* m, malloc_chunk* oldp, size_t nb) // FUNCTION: SHH 0x10c7b800 static mmap_resize
{
	size_t oldsize = chunksize(oldp);
	if (is_small(nb))
		return 0;

	if (oldsize >= nb + SIZE_T_SIZE && oldsize - nb <= (mparams.granularity << 1))
		return oldp;
	else
	{
		size_t offset = oldp->prev_foot & ~IS_MMAPPED_BIT;
		size_t oldmmsize = oldsize + offset + MMAP_FOOT_PAD;
		size_t newmmsize = granularity_align(nb + 6 * SIZE_T_SIZE + CHUNK_ALIGN_MASK);
		char* cp = CALL_MREMAP((char*)oldp - offset, oldmmsize, newmmsize, 1);

		if (cp != MFAIL)
		{
			malloc_chunk* newp = (malloc_chunk*)(cp + offset);
			size_t psize = newmmsize - offset - MMAP_FOOT_PAD;
			newp->head = psize | CINUSE_BIT;
			chunk_plus_offset(newp, psize)->prev_foot = (size_t)m ^ mparams.magic;
			chunk_plus_offset(newp, psize)->head = FENCEPOST_HEAD;
			((size_t*)chunk_plus_offset(newp, psize))[2] = 0;
			if (cp < m->least_addr)
				m->least_addr = cp;
			m->footprint += newmmsize - oldmmsize;
			if (m->footprint > m->max_footprint)
				m->max_footprint = m->footprint;
			return newp;
		}
	}
	return 0;
}







































static void init_top(malloc_state* m, malloc_chunk* p, unsigned int psize) // FUNCTION: SHH 0x10c77400 static init_top
{
	size_t offset = align_offset(chunk2mem(p));
	p = chunk_plus_offset(p, offset);
	psize -= offset;
	m->top = p;
	m->topsize = psize;
	p->head = psize | PINUSE_BIT;
	chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
	m->trim_check = mparams.trim_threshold;



}



static void init_bins(malloc_state* m) // FUNCTION: SHH 0x10c774b0 static init_bins
{
	unsigned int i;
	for (i = 0; i < NSMALLBINS; ++i)
	{
		malloc_chunk* bin = smallbin_at(m, i);
		bin->fd = bin->bk = bin;
	}

}

















































































































































































































































































































































































































































































































































































static void* internal_realloc(malloc_state* m, void* oldmem, size_t bytes) // FUNCTION: SHH 0x10c7b510 static internal_realloc
{
	if (bytes >= MAX_REQUEST)
		return 0;

	if (!PREACTION(m))
	{
		malloc_chunk* oldp = mem2chunk(oldmem);
		size_t oldsize = chunksize(oldp);
		malloc_chunk* next = chunk_plus_offset(oldp, oldsize);
		malloc_chunk* newp = 0;
		void* extra = 0;

		if ((char*)oldp >= m->least_addr && cinuse(oldp) && oldp < next && pinuse(next))
		{
			size_t nb = request2size(bytes);
			if (is_mmapped(oldp))
				newp = mmap_resize(m, oldp, nb);
			else if (oldsize >= nb)
			{
				size_t rsize = oldsize - nb;
				newp = oldp;
				if (rsize >= MIN_CHUNK_SIZE)
				{
					malloc_chunk* remainder = chunk_plus_offset(newp, nb);
					mark_inuse(m, newp, nb);
					mark_inuse(m, remainder, rsize);
					extra = chunk2mem(remainder);
				}
			}
			else if (next == m->top && oldsize + m->topsize > nb)
			{
				size_t newsize = oldsize + m->topsize;
				size_t newtopsize = newsize - nb;
				malloc_chunk* newtop = chunk_plus_offset(oldp, nb);
				mark_inuse(m, oldp, nb);
				newtop->head = newtopsize | PINUSE_BIT;
				m->top = newtop;
				m->topsize = newtopsize;
				newp = oldp;
			}
		}
		else
		{
			USAGE_ERROR_ACTION(m, oldmem);
			return 0;
		}

		POSTACTION(m);
		if (newp != 0)
		{
			if (extra != 0)
				dl_mspace_free(m, extra);
			return chunk2mem(newp);
		}
		else
		{
			void* newmem = dl_mspace_malloc(m, bytes);
			if (newmem != 0)
			{
				size_t oc = oldsize - overhead_for(oldp);
				memcpy(newmem, oldmem, oc < bytes ? oc : bytes);
				dl_mspace_free(m, oldmem);
			}
			return newmem;
		}
	}
	return 0;
}








































static void* internal_memalign(malloc_state* m, size_t alignment, size_t bytes) // FUNCTION: SHH 0x10c7b980 static internal_memalign
{
	if (alignment <= MALLOC_ALIGNMENT)
		return dl_mspace_malloc(m, bytes);
	if (alignment < MIN_CHUNK_SIZE)
		alignment = MIN_CHUNK_SIZE;
	if ((alignment & (alignment - 1)) != 0)
	{
		size_t a = MIN_CHUNK_SIZE;
		while (a < alignment)
			a <<= 1;
		alignment = a;
	}

	if (bytes >= MAX_REQUEST - alignment)
	{
		MALLOC_FAILURE_ACTION;
	}
	else
	{
		size_t nb = request2size(bytes);
		size_t req = nb + alignment + MIN_CHUNK_SIZE - CHUNK_OVERHEAD;
		char* mem = dl_mspace_malloc(m, req);
		if (mem != 0)
		{
			void* leader = 0;
			void* trailer = 0;
			malloc_chunk* p = mem2chunk(mem);
			if (PREACTION(m))
				return 0;

			if ((size_t)mem % alignment != 0)
			{
				char* br = (char*)mem2chunk((size_t)(mem + (alignment - 1)) & -alignment);
				char* pos = (size_t)(br - (char*)p) >= MIN_CHUNK_SIZE ? br : br + alignment;
				malloc_chunk* newp = (malloc_chunk*)pos;
				size_t leadsize = (size_t)(pos - (char*)p);
				size_t newsize = chunksize(p) - leadsize;
				if (is_mmapped(p))
				{
					newp->prev_foot = p->prev_foot + leadsize;
					newp->head = newsize | CINUSE_BIT;
				}
				else
				{
					mark_inuse(m, newp, newsize);
					mark_inuse(m, p, leadsize);
					leader = chunk2mem(p);
				}
				p = newp;
			}

			if (!is_mmapped(p))
			{
				size_t size = chunksize(p);
				if (size > nb + MIN_CHUNK_SIZE)
				{
					size_t remainder_size = size - nb;
					malloc_chunk* remainder = chunk_plus_offset(p, nb);
					mark_inuse(m, p, nb);
					mark_inuse(m, remainder, remainder_size);
					trailer = chunk2mem(remainder);
				}
			}

			POSTACTION(m);
			if (leader != 0)
				dl_mspace_free(m, leader);
			if (trailer != 0)
				dl_mspace_free(m, trailer);
			return chunk2mem(p);
		}
	}
	return 0;
}































static void** ialloc(malloc_state* m, size_t n_elements, size_t* sizes, int opts, void** chunks) // FUNCTION: SHH 0x10c7bcd0 static ialloc
{
	size_t element_size;
	size_t contents_size;
	size_t array_size;
	void** marray;
	size_t size;
	size_t remainder_size;
	unsigned int was_enabled;
	void* mem;
	malloc_chunk* p;
	malloc_chunk* array_chunk;
	size_t i;

	if (chunks != 0)
	{
		if (n_elements == 0)
			return chunks;
		marray = chunks;
		array_size = 0;
	}
	else
	{
		if (n_elements == 0)
			return (void**)dl_mspace_malloc(m, 0);
		marray = 0;
		array_size = request2size(n_elements * sizeof(void*));
	}

	if (opts & IALLOC_SAME_SIZE)
	{
		element_size = request2size(*sizes);
		contents_size = n_elements * element_size;
	}
	else
	{
		element_size = 0;
		contents_size = 0;
		for (i = 0; i != n_elements; ++i)
			contents_size += request2size(sizes[i]);
	}

	size = contents_size + array_size;
	was_enabled = m->mflags & USE_MMAP_BIT;
	m->mflags &= ~USE_MMAP_BIT;
	mem = dl_mspace_malloc(m, size - CHUNK_OVERHEAD);
	if (was_enabled)
		m->mflags |= USE_MMAP_BIT;
	if (mem == 0)
		return 0;

	if (PREACTION(m))
		return 0;

	p = mem2chunk(mem);
	remainder_size = chunksize(p);
	if (opts & IALLOC_CLEAR)
		memset(mem, 0, remainder_size - SIZE_T_SIZE - array_size);

	if (marray == 0)
	{
		size_t array_chunk_size;
		array_chunk = chunk_plus_offset(p, contents_size);
		array_chunk_size = remainder_size - contents_size;
		marray = (void**)chunk2mem(array_chunk);
		set_inuse(m, array_chunk, array_chunk_size);
		remainder_size = contents_size;
	}

	for (i = 0; ; ++i)
	{
		marray[i] = chunk2mem(p);
		if (i != n_elements - 1)
		{
			if (element_size != 0)
				size = element_size;
			else
				size = request2size(sizes[i]);
			remainder_size -= size;
			set_inuse(m, p, size);
			p = chunk_plus_offset(p, size);
		}
		else
		{
			set_inuse(m, p, remainder_size);
			break;
		}
	}
	POSTACTION(m);
	return marray;
}





































































































































































































































































































































































































































































































static malloc_state* init_user_mstate(char* tbase, unsigned int tsize) // FUNCTION: SHH 0x10c772b0 static init_user_mstate
{
	malloc_chunk* mn;
	size_t msize = pad_request(sizeof(malloc_state));
	malloc_chunk* msp = align_as_chunk(tbase);
	malloc_state* m = (malloc_state*)chunk2mem(msp);
	memset(m, 0, msize);
	msp->head = msize | PINUSE_BIT | CINUSE_BIT;
	m->seg.base = m->least_addr = tbase;
	m->seg.size = m->footprint = m->max_footprint = tsize;
	m->magic = mparams.magic;
	m->mflags = mparams.default_mflags;
	m->mflags |= USE_NONCONTIGUOUS_BIT;
	init_bins(m);
	mn = next_chunk(mem2chunk(m));
	init_top(m, mn, (size_t)(tbase + tsize - (char*)mn) - TOP_FOOT_SIZE);
	return m;


}

void* create_mspace(size_t capacity, int locked) // FUNCTION: SHH 0x10c76fd0
{
	malloc_state* m = 0;
	size_t msize = pad_request(sizeof(malloc_state));
	init_mparams();
	if (capacity < (size_t)-(msize + TOP_FOOT_SIZE + mparams.page_size))
	{
		size_t rs = (capacity == 0) ? mparams.granularity : capacity + TOP_FOOT_SIZE + msize;
		size_t tsize = granularity_align(rs);
		char* tbase = audio_mmap(tsize);
		if (tbase != (void*)-1)
		{
			m = init_user_mstate(tbase, tsize);
			m->seg.sflags = IS_MMAPPED_BIT;
			set_lock(m, locked);
		}
	}
	return m;
}

void* create_dl_mspace_with_base(void* base, size_t capacity, int locked) // FUNCTION: SHH 0x10c77500
{
	malloc_state* m = 0;
	size_t msize = pad_request(sizeof(malloc_state));
	init_mparams();
	if (capacity > msize + TOP_FOOT_SIZE &&
		capacity < (size_t)-(msize + TOP_FOOT_SIZE + mparams.page_size))
	{
		m = init_user_mstate((char*)base, capacity);
		m->seg.sflags = EXTERN_BIT;
		set_lock(m, locked);
	}
	return m;
}

size_t destroy_mspace(void* msp) // FUNCTION: SHH 0x10c775f0
{
	size_t freed = 0;
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
	{
		malloc_segment* sp = &ms->seg;
		while (sp != 0)
		{
			char* base = sp->base;
			size_t size = sp->size;
			unsigned int flag = sp->sflags;
			sp = sp->next;
			if ((flag & IS_MMAPPED_BIT) && !(flag & EXTERN_BIT) &&
				audio_munmap(base, size) == 0)
				freed += size;
		}
	}
	else
		USAGE_ERROR_ACTION(ms, ms);
	return freed;
}

// void* dl_mspace_malloc(void* msp, size_t bytes) // STUB: SHH 0x10c776b0
// Small-bin, tree-bin and system-allocation paths still need reconstruction.
















































































































































// void dl_mspace_free(void* msp, void* mem) // STUB: SHH 0x10c79fd0
// Chunk coalescing and bin unlinking still need reconstruction.













































































































void* dl_mspace_calloc(void* msp, unsigned int n_elements, unsigned int elem_size) // FUNCTION: SHH 0x10c7b3f0
{
	void* mem;
	size_t req = 0;
	malloc_state* ms = (malloc_state*)msp;
	if (!ok_magic(ms))
	{
		USAGE_ERROR_ACTION(ms, ms);
		return 0;
	}
	if (n_elements != 0)
	{
		req = n_elements * elem_size;
		if (((n_elements | elem_size) & ~(size_t)0xffff) && req / n_elements != elem_size)
			req = MAX_SIZE_T;
	}
	mem = dl_mspace_malloc(ms, req);
	if (mem != 0 && calloc_must_clear(mem2chunk(mem)))
		memset(mem, 0, req);
	return mem;

}


void* dl_mspace_realloc(void* msp, void* oldmem, size_t bytes) // FUNCTION: SHH 0x10c7b490
{
	if (oldmem == 0)
		return dl_mspace_malloc(msp, bytes);
	else
	{
		malloc_chunk* p = mem2chunk(oldmem);
		malloc_state* ms = get_mstate_for(p);
		if (!ok_magic(ms))
		{
			USAGE_ERROR_ACTION(ms, ms);
			return 0;
		}
		return internal_realloc(ms, oldmem, bytes);
	}
}



























void* dl_mspace_memalign(void* msp, size_t alignment, size_t bytes) // FUNCTION: SHH 0x10c7b940
{
	malloc_state* ms = (malloc_state*)msp;
	if (!ok_magic(ms))
	{
		USAGE_ERROR_ACTION(ms, ms);
		return 0;
	}
	return internal_memalign(ms, alignment, bytes);
}











void** dl_mspace_independent_calloc(void* msp, size_t n_elements, size_t elem_size, void** chunks) // FUNCTION: SHH 0x10c7bc80
{
	size_t sz = elem_size;
	malloc_state* ms = (malloc_state*)msp;
	if (!ok_magic(ms))
	{
		USAGE_ERROR_ACTION(ms, ms);
		return 0;
	}
	return ialloc(ms, n_elements, &sz, IALLOC_SAME_SIZE | IALLOC_CLEAR, chunks);
}












void** dl_mspace_independent_comalloc(void* msp, size_t n_elements, size_t* sizes, void** chunks) // FUNCTION: SHH 0x10c7bfa0
{
	malloc_state* ms = (malloc_state*)msp;
	if (!ok_magic(ms))
	{
		USAGE_ERROR_ACTION(ms, ms);
		return 0;
	}
	return ialloc(ms, n_elements, sizes, 0, chunks);
}










// int dl_mspace_trim(void* msp, unsigned int pad) // STUB: SHH 0x10c7bfe0
// The segment release and top trimming paths in sys_trim are unresolved.


















void dl_mspace_malloc_stats(void* msp) // FUNCTION: SHH 0x10c7c030
{
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
		internal_malloc_stats(ms);
	else
		USAGE_ERROR_ACTION(ms, ms);


}




unsigned int dl_mspace_footprint(void* msp) // FUNCTION: SHH 0x10c7c200
{
	size_t result;
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
		result = ms->footprint;
	// The retail routine calls the usage error handler after either path.
	USAGE_ERROR_ACTION(ms, ms);
	return result;

}


unsigned int dl_mspace_max_footprint(void* msp) // FUNCTION: SHH 0x10c7c240
{
	size_t result;
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
		result = ms->max_footprint;
	// The retail routine calls the usage error handler after either path.
	USAGE_ERROR_ACTION(ms, ms);
	return result;

}














int dl_mspace_mallopt(int param_number, int value) // FUNCTION: SHH 0x10c7c280
{
	return change_mparam(param_number, value);
}
