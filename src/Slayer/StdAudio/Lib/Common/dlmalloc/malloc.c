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
// Header of a memory block. fd and bk link free blocks into a list; in a used block they hold caller data.
struct malloc_chunk
{
	size_t prev_foot;
	size_t head;
	malloc_chunk* fd;
	malloc_chunk* bk;
};
// Header of a large free block; these are kept in trees that are sorted by size.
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
// A continuous piece of memory that belongs to a pool; a pool can consist of several.
struct malloc_segment
{
	char* base;
	size_t size;
	malloc_segment* next;
	unsigned int sflags;
};
// The bookkeeping of one memory pool, which is stored at the start of the pool's own memory.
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
// The settings that all pools share.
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

int s_bAudioMemoryAllocated = 0; // GLOBAL: SHH 0x11b7d230
int s_bAudioSoftHeapReset = 0; // GLOBAL: SHH 0x11b7d234
int s_nAudioOriginalMemorySizeRequest = 0; // GLOBAL: SHH 0x11b7d238
void* s_pAudioMemoryPool = 0; // GLOBAL: SHH 0x11b7d23c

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

#define TREEBIN_SHIFT 8

#define SIZE_T_ONE ((size_t)1)
#define SIZE_T_BITSIZE (sizeof(size_t) * 8)
#define MAX_SMALL_REQUEST ((NSMALLBINS << SMALLBIN_SHIFT) - MALLOC_ALIGNMENT - CHUNK_OVERHEAD)
#define small_index2size(i) ((i) << SMALLBIN_SHIFT)
#define least_bit(bits) ((bits) & -(bits))
#define left_bits(bits) (((bits) << 1) | -((bits) << 1))
#define leftmost_child(t) ((t)->child[0] != 0 ? (t)->child[0] : (t)->child[1])
#define ok_next(p, next) ((char*)(p) < (char*)(next))
#define MORECORE_CONTIGUOUS 0
#define use_noncontiguous(m) ((m)->mflags & USE_NONCONTIGUOUS_BIT)
#define disable_contiguous(m) ((m)->mflags |= USE_NONCONTIGUOUS_BIT)
#define use_mmap(m) ((m)->mflags & USE_MMAP_BIT)
#define is_global(m) ((m) == &_gm_)
#define page_align(s) (((s) + mparams.page_size) & ~(mparams.page_size - 1))
#define is_page_aligned(s) (((size_t)(s) & (mparams.page_size - 1)) == 0)

#define compute_bit2idx(bits, index) \
	{ \
		unsigned int Y = (bits) - 1; \
		unsigned int K = (Y >> 12) & 16; \
		unsigned int N = K; \
		Y >>= K; \
		N += K = (Y >> 5) & 8; \
		Y >>= K; \
		N += K = (Y >> 2) & 4; \
		Y >>= K; \
		N += K = (Y >> 1) & 2; \
		Y >>= K; \
		N += K = (Y >> 1) & 1; \
		Y >>= K; \
		(index) = N + Y; \
	}

#define set_inuse_and_pinuse(m, p, size) \
	{ \
		(p)->head = (size) | PINUSE_BIT | CINUSE_BIT; \
		chunk_plus_offset(p, size)->head |= PINUSE_BIT; \
		chunk_plus_offset(p, size)->prev_foot = (size_t)(m) ^ mparams.magic; \
	}

#define unlink_first_small_chunk(m, b, p, i) \
	{ \
		malloc_chunk* F = (p)->fd; \
		if ((b) == F) \
			(m)->smallmap &= ~idx2bit(i); \
		else if (ok_address(m, F)) \
		{ \
			(b)->fd = F; \
			F->bk = (b); \
		} \
		else \
			CORRUPTION_ERROR_ACTION(m); \
	}

#define replace_dv(m, p, size) \
	{ \
		size_t DVS = (m)->dvsize; \
		if (DVS != 0) \
		{ \
			malloc_chunk* DV = (m)->dv; \
			insert_small_chunk(m, DV, DVS); \
		} \
		(m)->dvsize = (size); \
		(m)->dv = (p); \
	}

#define insert_chunk(m, p, size) \
	if (is_small(size)) \
		insert_small_chunk(m, p, size) \
	else \
	{ \
		malloc_tree_chunk* TP = (malloc_tree_chunk*)(p); \
		insert_large_chunk(m, TP, size); \
	}

#define small_index(size) ((unsigned int)((size) >> SMALLBIN_SHIFT))
#define set_foot(p, size) (chunk_plus_offset(p, size)->prev_foot = (size))
#define set_size_and_pinuse_of_free_chunk(p, size) \
	{ (p)->head = (size) | PINUSE_BIT; set_foot(p, size); }
#define set_free_with_pinuse(p, size, next) \
	{ (next)->head &= ~PINUSE_BIT; set_size_and_pinuse_of_free_chunk(p, size); }

#define insert_small_chunk(m, p, size) \
	{ \
		unsigned int I = small_index(size); \
		malloc_chunk* B = smallbin_at(m, I); \
		malloc_chunk* F = B; \
		if (!((m)->smallmap & idx2bit(I))) \
			(m)->smallmap |= idx2bit(I); \
		else if (ok_address(m, B->fd)) \
			F = B->fd; \
		else \
			CORRUPTION_ERROR_ACTION(m); \
		B->fd = (p); \
		F->bk = (p); \
		(p)->fd = F; \
		(p)->bk = B; \
	}

#define unlink_small_chunk(m, p, size) \
	{ \
		malloc_chunk* F = (p)->fd; \
		malloc_chunk* B = (p)->bk; \
		unsigned int I = small_index(size); \
		if (F == B) \
			(m)->smallmap &= ~idx2bit(I); \
		else if ((F == smallbin_at(m, I) || ok_address(m, F)) && \
				 (B == smallbin_at(m, I) || ok_address(m, B))) \
		{ \
			F->bk = B; \
			B->fd = F; \
		} \
		else \
			CORRUPTION_ERROR_ACTION(m); \
	}

#define unlink_chunk(m, p, size) \
	if (is_small(size)) \
		unlink_small_chunk(m, p, size) \
	else \
	{ \
		malloc_tree_chunk* TP = (malloc_tree_chunk*)(p); \
		unlink_large_chunk(m, TP); \
	}
#define treebin_at(m, i) (&(m)->treebins[i])
#define idx2bit(i) ((unsigned int)1 << (i))
#define ok_address(m, p) ((char*)(p) >= (m)->least_addr)
#define CORRUPTION_ERROR_ACTION(m) abort()
#define HAVE_MMAP 1
#define HAVE_MORECORE 0
#define CALL_MORECORE(size) MFAIL
#define HALF_MAX_SIZE_T (MAX_SIZE_T / 2U)
#define is_extern_segment(sp) ((sp)->sflags & EXTERN_BIT)
#define is_mmapped_segment(sp) ((sp)->sflags & IS_MMAPPED_BIT)

#define compute_tree_index(size, index) \
	{ \
		unsigned int X = (unsigned int)((size) >> TREEBIN_SHIFT); \
		if (!X) \
			(index) = 0; \
		else if (X > 0xffff) \
			(index) = NTREEBINS - 1; \
		else \
		{ \
			unsigned int Y = X; \
			unsigned int N = ((Y - 0x100) >> 16) & 8; \
			unsigned int K = ((Y <<= N) - 0x1000) >> 16 & 4; \
			N += K; \
			K = ((Y <<= K) - 0x4000) >> 16 & 2; \
			N += K; \
			K = 14 - N + ((Y <<= K) >> 15); \
			(index) = (K << 1) + (((size) >> (K + TREEBIN_SHIFT - 1)) & 1); \
		} \
	}

#define leftshift_for_tree_index(i) \
	((i) == NTREEBINS - 1 ? 0 : (sizeof(size_t) * 8 - 1) - (((i) >> 1) + TREEBIN_SHIFT - 2))

#define insert_large_chunk(m, chunk, size) \
	{ \
		unsigned int I; \
		malloc_tree_chunk** H; \
		compute_tree_index(size, I); \
		H = treebin_at(m, I); \
		(chunk)->index = I; \
		(chunk)->child[0] = (chunk)->child[1] = 0; \
		if (!((m)->treemap & idx2bit(I))) \
		{ \
			(m)->treemap |= idx2bit(I); \
			*H = (chunk); \
			(chunk)->parent = (malloc_tree_chunk*)H; \
			(chunk)->fd = (chunk)->bk = (chunk); \
		} \
		else \
		{ \
			malloc_tree_chunk* T = *H; \
			size_t K = (size) << leftshift_for_tree_index(I); \
			for (;;) \
			{ \
				if (chunksize(T) != (size)) \
				{ \
					malloc_tree_chunk** C = &T->child[(K >> (sizeof(size_t) * 8 - 1)) & 1]; \
					K <<= 1; \
					if (*C != 0) \
						T = *C; \
					else if (ok_address(m, C)) \
					{ \
						*C = (chunk); \
						(chunk)->parent = T; \
						(chunk)->fd = (chunk)->bk = (chunk); \
						break; \
					} \
					else \
					{ \
						CORRUPTION_ERROR_ACTION(m); \
						break; \
					} \
				} \
				else \
				{ \
					malloc_tree_chunk* F = T->fd; \
					if (ok_address(m, T) && ok_address(m, F)) \
					{ \
						F->bk = (chunk); \
						T->fd = (chunk); \
						(chunk)->fd = F; \
						(chunk)->bk = T; \
						(chunk)->parent = 0; \
						break; \
					} \
					else \
					{ \
						CORRUPTION_ERROR_ACTION(m); \
						break; \
					} \
				} \
			} \
		} \
	}

#define unlink_large_chunk(m, chunk) \
	{ \
		malloc_tree_chunk* XP = (chunk)->parent; \
		malloc_tree_chunk* R; \
		if ((chunk)->bk != (chunk)) \
		{ \
			malloc_tree_chunk* F = (chunk)->fd; \
			R = (chunk)->bk; \
			if (ok_address(m, F)) \
			{ \
				F->bk = R; \
				R->fd = F; \
			} \
			else \
				CORRUPTION_ERROR_ACTION(m); \
		} \
		else \
		{ \
			malloc_tree_chunk** RP; \
			if ((R = *(RP = &(chunk)->child[1])) != 0 || (R = *(RP = &(chunk)->child[0])) != 0) \
			{ \
				malloc_tree_chunk** CP; \
				while (*(CP = &R->child[1]) != 0 || *(CP = &R->child[0]) != 0) \
					R = *(RP = CP); \
				if (ok_address(m, RP)) \
					*RP = 0; \
				else \
					CORRUPTION_ERROR_ACTION(m); \
			} \
		} \
		if (XP != 0) \
		{ \
			malloc_tree_chunk** H = treebin_at(m, (chunk)->index); \
			if ((chunk) == *H) \
			{ \
				if ((*H = R) == 0) \
					(m)->treemap &= ~idx2bit((chunk)->index); \
			} \
			else if (ok_address(m, XP)) \
			{ \
				if (XP->child[0] == (chunk)) \
					XP->child[0] = R; \
				else \
					XP->child[1] = R; \
			} \
			else \
				CORRUPTION_ERROR_ACTION(m); \
			if (R != 0) \
			{ \
				if (ok_address(m, R)) \
				{ \
					malloc_tree_chunk* C0; \
					malloc_tree_chunk* C1; \
					R->parent = XP; \
					if ((C0 = (chunk)->child[0]) != 0) \
					{ \
						if (ok_address(m, C0)) \
						{ \
							R->child[0] = C0; \
							C0->parent = R; \
						} \
						else \
							CORRUPTION_ERROR_ACTION(m); \
					} \
					if ((C1 = (chunk)->child[1]) != 0) \
					{ \
						if (ok_address(m, C1)) \
						{ \
							R->child[1] = C1; \
							C1->parent = R; \
						} \
						else \
							CORRUPTION_ERROR_ACTION(m); \
					} \
				} \
				else \
					CORRUPTION_ERROR_ACTION(m); \
			} \
		} \
	}
// Returns the start of the audio heap, or 0 before the first pool was created.
void* StdAudioGetMemoryBase(void) // FUNCTION: SHH 0x10c76fb0
{
	return s_pAudioMemoryPool;
}


// Returns the size of the audio heap in bytes, or 0 before the first pool was created.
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


























































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// Returns the segment of the pool that contains the address, or 0 if there is none.
static malloc_segment* segment_holding(malloc_state* m, char* addr) // FUNCTION: SHH 0x10c783f0 static segment_holding
{
	malloc_segment* sp = &m->seg;
	for (;;)
	{
		if (addr >= sp->base && addr < sp->base + sp->size)
			return sp;
		if ((sp = sp->next) == 0)
			return 0;
	}
}

// Returns 1 if the record of any segment is stored inside the given segment, which then cannot simply be cut
// off.
static int has_segment_link(malloc_state* m, malloc_segment* ss) // FUNCTION: SHH 0x10c7adf0 static has_segment_link
{
	malloc_segment* sp = &m->seg;
	for (;;)
	{
		if ((char*)sp >= ss->base && (char*)sp < ss->base + ss->size)
			return 1;
		if ((sp = sp->next) == 0)
			return 0;
	}
}







































































































































































































































































































































// Sets up the settings that all pools share, on the first call only: page size and granularity from Windows,
// the default thresholds, and the check value that marks a valid pool. Always returns 0.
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

// Changes the trim threshold, the granularity or the mmap threshold for all pools. Returns 0 for an unknown
// parameter, or a granularity that is smaller than a page or not a power of two.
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















































































































































































































































































































































































// Prints the highest size of the pool, its current size and the number of bytes in use to stderr.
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





































































































































































































































































































// The audio build routes direct mappings through the same backing pool.
static void* audio_direct_mmap(size_t size) // FUNCTION: SHH 0x10c78570 static audio_direct_mmap
{
	return audio_mmap(size);
}
// Meant to give a very large request its own memory. The audio heap is one block, so it hits a breakpoint.
static void* mmap_alloc(malloc_state* m, size_t nb) // FUNCTION: SHH 0x10c78440 static mmap_alloc
{
	size_t mmsize = granularity_align(nb + (6 * SIZE_T_SIZE) + CHUNK_ALIGN_MASK);
	if (mmsize > nb)
	{
		char* mm = (char*)(audio_direct_mmap(mmsize));
		if (mm != MFAIL)
		{
			size_t offset = align_offset(chunk2mem(mm));
			size_t psize = mmsize - offset - MMAP_FOOT_PAD;
			mchunkptr p = (mchunkptr)(mm + offset);
			p->prev_foot = offset | IS_MMAPPED_BIT;
			(p)->head = (psize|CINUSE_BIT);
			chunk_plus_offset(p, psize)->prev_foot = (size_t)m ^ mparams.magic;
			chunk_plus_offset(p, psize)->head = FENCEPOST_HEAD;
			chunk_plus_offset(p, psize+SIZE_T_SIZE)->head = 0;

			if (mm < m->least_addr)
				m->least_addr = mm;
			if ((m->footprint += mmsize) > m->max_footprint)
				m->max_footprint = m->footprint;

			return chunk2mem(p);
		}
	}
	return 0;
}
// Keeps a separately allocated block if the new size fits it well. It cannot grow, so else returns 0.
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





































// Makes the block the pool's top chunk: the free space at the end, which is used when no other free chunk fits.
// Also resets the size at which the top is trimmed.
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


// Empties the lists of small free chunks.
static void init_bins(malloc_state* m) // FUNCTION: SHH 0x10c774b0 static init_bins
{
	unsigned int i;
	for (i = 0; i < NSMALLBINS; ++i)
	{
		malloc_chunk* bin = smallbin_at(m, i);
		bin->fd = bin->bk = bin;
	}

}















































































































































































































































































































































































































































































































































































// Allocates nb bytes from new memory that lies directly before an existing segment, and merges the rest with
// the first chunk of that segment if that one is free.
static void* prepend_alloc(malloc_state* m, char* newbase, char* oldbase, // FUNCTION: SHH 0x10c78590 static prepend_alloc
	size_t nb)
{
	mchunkptr p = align_as_chunk(newbase);
	mchunkptr oldfirst = align_as_chunk(oldbase);
	size_t psize = (char*)oldfirst - (char*)p;
	mchunkptr q = chunk_plus_offset(p, nb);
	size_t qsize = psize - nb;
	set_inuse(m, p, nb);

	if (oldfirst == m->top)
	{
		size_t tsize = m->topsize += qsize;
		m->top = q;
		q->head = tsize | PINUSE_BIT;

	}
	else if (oldfirst == m->dv)
	{
		size_t dsize = m->dvsize += qsize;
		m->dv = q;
		set_size_and_pinuse_of_free_chunk(q, dsize);
	}
	else
	{
		if (!cinuse(oldfirst))
		{
			size_t nsize = chunksize(oldfirst);
			unlink_chunk(m, oldfirst, nsize);
			oldfirst = chunk_plus_offset(oldfirst, nsize);
			qsize += nsize;
		}
		set_free_with_pinuse(q, qsize, oldfirst);
		insert_chunk(m, q, qsize);

	}

	return chunk2mem(p);
}
// Adds a separate piece of memory as the pool's new top; what was left of the old top becomes free space.
static void add_segment(malloc_state* m, char* tbase, size_t tsize, unsigned int mmapped) // FUNCTION: SHH 0x10c78cc0 static add_segment
{

	char* old_top = (char*)m->top;
	malloc_segment* oldsp = segment_holding(m, old_top);
	char* old_end = oldsp->base + oldsp->size;
	size_t ssize = pad_request(sizeof(struct malloc_segment));
	char* rawsp = old_end - (ssize + (4 * SIZE_T_SIZE) + CHUNK_ALIGN_MASK);
	size_t offset = align_offset(chunk2mem(rawsp));
	char* asp = rawsp + offset;
	char* csp = (asp < (old_top + MIN_CHUNK_SIZE))? old_top : asp;
	mchunkptr sp = (mchunkptr)csp;
	malloc_segment* ss = (malloc_segment*)(chunk2mem(sp));
	mchunkptr tnext = chunk_plus_offset(sp, ssize);
	mchunkptr p = tnext;
	int nfences = 0;

	init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

	set_inuse(m, sp, ssize);
	*ss = m->seg;
	m->seg.base = tbase;
	m->seg.size = tsize;
	m->seg.sflags = mmapped;
	m->seg.next = ss;

	for (;;)
	{
		mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
		p->head = FENCEPOST_HEAD;
		++nfences;
		if ((char*)(&(nextp->head)) < old_end)
			p = nextp;
		else
			break;
	}

	if (csp != old_top)
	{
		mchunkptr q = (mchunkptr)old_top;
		size_t psize = csp - old_top;
		mchunkptr tn = chunk_plus_offset(q, psize);
		set_free_with_pinuse(q, psize, tn);
		insert_chunk(m, q, psize);
	}

}
// Grows the pool when no free chunk fits. The audio heap is one fixed block, so this hits a breakpoint.
static void* sys_alloc(malloc_state* m, size_t nb) // FUNCTION: SHH 0x10c77ca0 static sys_alloc
{
	char* tbase = MFAIL;
	size_t tsize = 0;
	unsigned int mmap_flag = 0;

	init_mparams();

	if (use_mmap(m) && nb >= mparams.mmap_threshold)
	{
		void* mem = mmap_alloc(m, nb);
		if (mem != 0)
			return mem;
	}

	if (MORECORE_CONTIGUOUS && !use_noncontiguous(m))
	{
		char* br = MFAIL;
		malloc_segment* ss = (m->top == 0)? 0 : segment_holding(m, (char*)m->top);
		size_t asize = 0;

		if (ss == 0)
		{
			char* base = (char*)CALL_MORECORE(0);
			if (base != MFAIL)
			{
				asize = granularity_align(nb + TOP_FOOT_SIZE + SIZE_T_ONE);

				if (!is_page_aligned(base))
				{
					asize += (page_align((size_t)base) - (size_t)base);
				}

				if (asize < HALF_MAX_SIZE_T &&
					(br = (char*)(CALL_MORECORE(asize))) == base)
				{
					tbase = base;
					tsize = asize;
				}
			}
		}
		else
		{

			asize = granularity_align(nb - m->topsize + TOP_FOOT_SIZE + SIZE_T_ONE);

			if (asize < HALF_MAX_SIZE_T &&
				(br = (char*)(CALL_MORECORE(asize))) == ss->base+ss->size)
			{
				tbase = br;
				tsize = asize;
			}
		}

		if (tbase == MFAIL)
		{
			if (br != MFAIL)
			{
				if (asize < HALF_MAX_SIZE_T &&
					asize < nb + TOP_FOOT_SIZE + SIZE_T_ONE)
				{
					size_t esize = granularity_align(nb + TOP_FOOT_SIZE + SIZE_T_ONE - asize);
					if (esize < HALF_MAX_SIZE_T)
					{
						char* end = (char*)CALL_MORECORE(esize);
						if (end != MFAIL)
							asize += esize;
						else
						{
							CALL_MORECORE(-asize);
							br = MFAIL;
						}
					}
				}
			}
			if (br != MFAIL)
			{
				tbase = br;
				tsize = asize;
			}
			else
				disable_contiguous(m);
		}

	}

	if (HAVE_MMAP && tbase == MFAIL)
	{
		size_t req = nb + TOP_FOOT_SIZE + SIZE_T_ONE;
		size_t rsize = granularity_align(req);
		if (rsize > nb)
		{
			char* mp = (char*)(audio_mmap(rsize));
			if (mp != MFAIL)
			{
				tbase = mp;
				tsize = rsize;
				mmap_flag = IS_MMAPPED_BIT;
			}
		}
	}

	if (HAVE_MORECORE && tbase == MFAIL)
	{
		size_t asize = granularity_align(nb + TOP_FOOT_SIZE + SIZE_T_ONE);
		if (asize < HALF_MAX_SIZE_T)
		{
			char* br = MFAIL;
			char* end = MFAIL;

			br = (char*)(CALL_MORECORE(asize));
			end = (char*)(CALL_MORECORE(0));

			if (br != MFAIL && end != MFAIL && br < end)
			{
				size_t ssize = end - br;
				if (ssize > nb + TOP_FOOT_SIZE)
				{
					tbase = br;
					tsize = ssize;
				}
			}
		}
	}

	if (tbase != MFAIL)
	{

		if ((m->footprint += tsize) > m->max_footprint)
			m->max_footprint = m->footprint;

		if (!is_initialized(m))
		{
			m->seg.base = m->least_addr = tbase;
			m->seg.size = tsize;
			m->seg.sflags = mmap_flag;
			m->magic = mparams.magic;
			init_bins(m);
			if (is_global(m))
				init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);
			else
			{

				mchunkptr mn = next_chunk(mem2chunk(m));
				init_top(m, mn, (size_t)((tbase + tsize) - (char*)mn) -TOP_FOOT_SIZE);
			}
		}

		else
		{

			malloc_segment* sp = &m->seg;
			while (sp != 0 && tbase != sp->base + sp->size)
				sp = sp->next;
			if (sp != 0 &&
				!is_extern_segment(sp) &&
				(sp->sflags & IS_MMAPPED_BIT) == mmap_flag &&
				segment_holds(sp, m->top))
			{
				sp->size += tsize;
				init_top(m, m->top, m->topsize + tsize);
			}
			else
			{
				if (tbase < m->least_addr)
					m->least_addr = tbase;
				sp = &m->seg;
				while (sp != 0 && sp->base != tbase + tsize)
					sp = sp->next;
				if (sp != 0 &&
					!is_extern_segment(sp) &&
					(sp->sflags & IS_MMAPPED_BIT) == mmap_flag)
				{
					char* oldbase = sp->base;
					sp->base = tbase;
					sp->size += tsize;
					return prepend_alloc(m, tbase, oldbase, nb);
				}
				else
					add_segment(m, tbase, tsize, mmap_flag);
			}
		}

		if (nb < m->topsize)
		{
			size_t rsize = m->topsize -= nb;
			mchunkptr p = m->top;
			mchunkptr r = m->top = chunk_plus_offset(p, nb);
			r->head = rsize | PINUSE_BIT;
			set_inuse(m, p, nb);

			return chunk2mem(p);
		}
	}

	MALLOC_FAILURE_ACTION;
	return 0;
}
// Frees the extra segments that hold no used memory and returns the number of bytes freed.
static size_t release_unused_segments(malloc_state* m) // FUNCTION: SHH 0x10c7ae40 static release_unused_segments
{
	size_t released = 0;
	malloc_segment* pred = &m->seg;
	malloc_segment* sp = pred->next;
	while (sp != 0)
	{
		char* base = sp->base;
		size_t size = sp->size;
		malloc_segment* next = sp->next;
		if (is_mmapped_segment(sp) && !is_extern_segment(sp))
		{
			malloc_chunk* p = align_as_chunk(base);
			size_t psize = chunksize(p);
			if (!cinuse(p) && (char*)p + psize >= base + size - TOP_FOOT_SIZE)
			{
				malloc_tree_chunk* tp = (malloc_tree_chunk*)p;
				if (p == m->dv)
				{
					m->dv = 0;
					m->dvsize = 0;
				}
				else
				{
					unlink_large_chunk(m, tp);
				}
				if (audio_munmap(base, size) == 0)
				{
					released += size;
					m->footprint -= size;
					sp = pred;
					sp->next = next;
				}
				else
				{
					insert_large_chunk(m, tp, psize);
				}
			}
		}
		pred = sp;
		sp = next;
	}
	return released;
}
// Gives spare memory at the pool's end back, except for pad bytes. Cannot shrink a one-block pool: returns 0.
static int sys_trim(malloc_state* m, size_t pad) // FUNCTION: SHH 0x10c7ac00 static sys_trim
{
	size_t released = 0;
	if (pad < MAX_REQUEST && is_initialized(m))
	{
		pad += TOP_FOOT_SIZE;
		if (m->topsize > pad)
		{
			size_t unit = mparams.granularity;
			size_t extra = ((m->topsize - pad + unit - 1) / unit - 1) * unit;
			malloc_segment* sp = segment_holding(m, (char*)m->top);
			if (!is_extern_segment(sp))
			{
				if (is_mmapped_segment(sp))
				{
					if (HAVE_MMAP && sp->size >= extra && !has_segment_link(m, sp))
					{
						size_t newsize = sp->size - extra;
						if (CALL_MREMAP(sp->base, sp->size, newsize, 0) != MFAIL ||
							audio_munmap(sp->base + newsize, extra) == 0)
							released = extra;
					}
				}
				else if (HAVE_MORECORE)
				{
					if (extra >= HALF_MAX_SIZE_T)
						extra = HALF_MAX_SIZE_T + 1 - unit;
					{
						char* old_br = CALL_MORECORE(0);
						if (old_br == sp->base + sp->size)
						{
							char* rel_br = CALL_MORECORE(-extra);
							char* new_br = CALL_MORECORE(0);
							if (rel_br != MFAIL && new_br < old_br)
								released = old_br - new_br;
						}
					}
				}
			}
			if (released != 0)
			{
				sp->size -= released;
				m->footprint -= released;
				init_top(m, m->top, m->topsize - released);
			}
		}
		if (HAVE_MMAP)
			released += release_unused_segments(m);
		if (released == 0)
			m->trim_check = MAX_SIZE_T;
	}
	return released != 0;
}
// Allocates nb bytes from the best fitting large free chunk; 0 if none fits better than dv, the preferred one.
static void* tmalloc_large(malloc_state* m, size_t nb) // FUNCTION: SHH 0x10c791c0 static tmalloc_large
{
	malloc_tree_chunk* v = 0;
	size_t rsize = -nb;
	malloc_tree_chunk* t;
	unsigned int idx;
	compute_tree_index(nb, idx);

	if ((t = *treebin_at(m, idx)) != 0)
	{

		size_t sizebits = nb << leftshift_for_tree_index(idx);
		malloc_tree_chunk* rst = 0;
		for (;;)
		{
			malloc_tree_chunk* rt;
			size_t trem = chunksize(t) - nb;
			if (trem < rsize)
			{
				v = t;
				if ((rsize = trem) == 0)
					break;
			}
			rt = t->child[1];
			t = t->child[(sizebits >> (SIZE_T_BITSIZE-SIZE_T_ONE)) & 1];
			if (rt != 0 && rt != t)
				rst = rt;
			if (t == 0)
			{
				t = rst;
				break;
			}
			sizebits <<= 1;
		}
	}

	if (t == 0 && v == 0)
	{
		unsigned int leftbits = left_bits(idx2bit(idx)) & m->treemap;
		if (leftbits != 0)
		{
			unsigned int i;
			unsigned int leastbit = least_bit(leftbits);
			compute_bit2idx(leastbit, i);
			t = *treebin_at(m, i);
		}
	}

	while (t != 0)
	{
		size_t trem = chunksize(t) - nb;
		if (trem < rsize)
		{
			rsize = trem;
			v = t;
		}
		t = leftmost_child(t);
	}

	if (v != 0 && rsize < (size_t)(m->dvsize - nb))
	{
		if (ok_address(m, v))
		{
			mchunkptr r = chunk_plus_offset(v, nb);

			if (ok_next(v, r))
			{
				unlink_large_chunk(m, v);
				if (rsize < MIN_CHUNK_SIZE)
				{
					set_inuse_and_pinuse(m, v, (rsize + nb));
				}
				else
				{
					set_inuse(m, v, nb);
					set_size_and_pinuse_of_free_chunk(r, rsize);
					insert_chunk(m, r, rsize);
				}
				return chunk2mem(v);
			}
		}
		CORRUPTION_ERROR_ACTION(m);
	}
	return 0;
}
// Serves a small request from a large free chunk and keeps the rest as dv, the preferred chunk.
static void* tmalloc_small(malloc_state* m, size_t nb) // FUNCTION: SHH 0x10c79b40 static tmalloc_small
{
	malloc_tree_chunk* t, *v;
	size_t rsize;
	unsigned int i;
	unsigned int leastbit = least_bit(m->treemap);
	compute_bit2idx(leastbit, i);

	v = t = *treebin_at(m, i);
	rsize = chunksize(t) - nb;

	while ((t = leftmost_child(t)) != 0)
	{
		size_t trem = chunksize(t) - nb;
		if (trem < rsize)
		{
			rsize = trem;
			v = t;
		}
	}

	if (ok_address(m, v))
	{
		mchunkptr r = chunk_plus_offset(v, nb);

		if (ok_next(v, r))
		{
			unlink_large_chunk(m, v);
			if (rsize < MIN_CHUNK_SIZE)
			{
				set_inuse_and_pinuse(m, v, (rsize + nb));
			}
			else
			{
				set_inuse(m, v, nb);
				set_size_and_pinuse_of_free_chunk(r, rsize);
				replace_dv(m, r, rsize);
			}
			return chunk2mem(v);
		}
	}

	CORRUPTION_ERROR_ACTION(m);
	return 0;
}
// Resizes a block in place if possible, or else copies it to a new one. Returns 0 if that fails.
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






































// Allocates a block that starts at a multiple of the alignment, which is rounded up to a power of two. The
// unused parts before and after the block go back to the pool.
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




























// Allocates several elements in one step, so that they lie next to each other, and returns an array of pointers
// to them. The array is allocated along with the elements unless the caller supplies one in chunks. opts tells
// whether all elements have the same size and whether they are cleared.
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




































































































































































































































































































































































































































































































// Sets up a new pool in the given memory: its bookkeeping at the start, and the rest as free space.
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
// Creates a pool with room for capacity bytes, or of a default size for 0. The locked flag has no effect.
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
// Creates a pool in memory that the caller supplies and keeps owning; returns 0 if it is too small.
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
// Frees the memory of the pool, unless the caller supplied it, and returns the number of bytes freed.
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
// Allocates at least the given number of bytes from the pool, aligned to 8 bytes.
void* dl_mspace_malloc(void* msp, size_t bytes) // FUNCTION: SHH 0x10c776b0
{
	malloc_state* ms = (malloc_state*)msp;
	if (!ok_magic(ms))
	{
		USAGE_ERROR_ACTION(ms,ms);
		return 0;
	}
	if (!PREACTION(ms))
	{
		void* mem;
		size_t nb;
		if (bytes <= MAX_SMALL_REQUEST)
		{
			unsigned int idx;
			unsigned int smallbits;
			nb = (bytes < MIN_REQUEST)? MIN_CHUNK_SIZE : pad_request(bytes);
			idx = small_index(nb);
			smallbits = ms->smallmap >> idx;

			if ((smallbits & 0x3U) != 0)
			{
				mchunkptr b, p;
				idx += ~smallbits & 1;
				b = smallbin_at(ms, idx);
				p = b->fd;

				unlink_first_small_chunk(ms, b, p, idx);
				set_inuse_and_pinuse(ms, p, small_index2size(idx));
				mem = chunk2mem(p);

				goto postaction;
			}

			else if (nb > ms->dvsize)
			{
				if (smallbits != 0)
				{
					mchunkptr b, p, r;
					size_t rsize;
					unsigned int i;
					unsigned int leftbits = (smallbits << idx) & left_bits(idx2bit(idx));
					unsigned int leastbit = least_bit(leftbits);
					compute_bit2idx(leastbit, i);
					b = smallbin_at(ms, i);
					p = b->fd;

					unlink_first_small_chunk(ms, b, p, i);
					rsize = small_index2size(i) - nb;

					if (SIZE_T_SIZE != 4 && rsize < MIN_CHUNK_SIZE)
					{
						set_inuse_and_pinuse(ms, p, small_index2size(i));
					}
					else
					{
						set_inuse(ms, p, nb);
						r = chunk_plus_offset(p, nb);
						set_size_and_pinuse_of_free_chunk(r, rsize);
						replace_dv(ms, r, rsize);
					}
					mem = chunk2mem(p);

					goto postaction;
				}

				else if (ms->treemap != 0 && (mem = tmalloc_small(ms, nb)) != 0)
				{

					goto postaction;
				}
			}
		}
		else if (bytes >= MAX_REQUEST)
			nb = MAX_SIZE_T;
		else
		{
			nb = pad_request(bytes);
			if (ms->treemap != 0 && (mem = tmalloc_large(ms, nb)) != 0)
			{

				goto postaction;
			}
		}

		if (nb <= ms->dvsize)
		{
			size_t rsize = ms->dvsize - nb;
			mchunkptr p = ms->dv;
			if (rsize >= MIN_CHUNK_SIZE)
			{
				mchunkptr r = ms->dv = chunk_plus_offset(p, nb);
				ms->dvsize = rsize;
				set_size_and_pinuse_of_free_chunk(r, rsize);
				set_inuse(ms, p, nb);
			}
			else
			{
				size_t dvs = ms->dvsize;
				ms->dvsize = 0;
				ms->dv = 0;
				set_inuse_and_pinuse(ms, p, dvs);
			}
			mem = chunk2mem(p);

			goto postaction;
		}

		else if (nb < ms->topsize)
		{
			size_t rsize = ms->topsize -= nb;
			mchunkptr p = ms->top;
			mchunkptr r = ms->top = chunk_plus_offset(p, nb);
			r->head = rsize | PINUSE_BIT;
			set_inuse(ms, p, nb);
			mem = chunk2mem(p);

			goto postaction;
		}

		mem = sys_alloc(ms, nb);

	postaction:
		POSTACTION(ms);
		return mem;
	}

	return 0;
}














































































































































// Returns a block to the pool that it came from, even if msp names another one, and merges it with free
// neighbours. A null pointer is ignored; an invalid block aborts the program.
void dl_mspace_free(void* msp, void* mem) // FUNCTION: SHH 0x10c79fd0
{
	if (mem != 0)
	{
		malloc_chunk* p = mem2chunk(mem);
		malloc_state* fm = get_mstate_for(p);
		if (!ok_magic(fm))
		{
			USAGE_ERROR_ACTION(fm, p);
			return;
		}
		if (!PREACTION(fm))
		{
			if (ok_address(fm, p) && cinuse(p))
			{
				size_t psize = chunksize(p);
				malloc_chunk* next = chunk_plus_offset(p, psize);
				if (!pinuse(p))
				{
					size_t prevsize = p->prev_foot;
					if (prevsize & IS_MMAPPED_BIT)
					{
						prevsize &= ~IS_MMAPPED_BIT;
						psize += prevsize + MMAP_FOOT_PAD;
						if (audio_munmap((char*)p - prevsize, psize) == 0)
							fm->footprint -= psize;
						return;
					}
					else
					{
						malloc_chunk* prev = (malloc_chunk*)((char*)p - prevsize);
						psize += prevsize;
						p = prev;
						if (ok_address(fm, prev))
						{
							if (p != fm->dv)
							{
								unlink_chunk(fm, p, prevsize);
							}
							else if ((next->head & INUSE_BITS) == INUSE_BITS)
							{
								fm->dvsize = psize;
								set_free_with_pinuse(p, psize, next);
								return;
							}
						}
						else
							goto error;
					}
				}

				if (p < next && pinuse(next))
				{
					if (!cinuse(next))
					{
						if (next == fm->top)
						{
							size_t tsize = fm->topsize += psize;
							fm->top = p;
							p->head = tsize | PINUSE_BIT;
							if (p == fm->dv)
							{
								fm->dv = 0;
								fm->dvsize = 0;
							}
							if (tsize > fm->trim_check)
								sys_trim(fm, 0);
							return;
						}
						else if (next == fm->dv)
						{
							size_t dsize = fm->dvsize += psize;
							fm->dv = p;
							set_size_and_pinuse_of_free_chunk(p, dsize);
							return;
						}
						else
						{
							size_t nsize = chunksize(next);
							psize += nsize;
							unlink_chunk(fm, next, nsize);
							set_size_and_pinuse_of_free_chunk(p, psize);
							if (p == fm->dv)
							{
								fm->dvsize = psize;
								return;
							}
						}
					}
					else
					{
						set_free_with_pinuse(p, psize, next);
					}

					if (is_small(psize))
						insert_small_chunk(fm, p, psize)
					else
					{
						malloc_tree_chunk* tp = (malloc_tree_chunk*)p;
						insert_large_chunk(fm, tp, psize);
					}
					POSTACTION(fm);
					return;
				}
			}

error:
			USAGE_ERROR_ACTION(fm, p);
		}
	}
}












































































































// Allocates an array from the pool and clears it to zero. Returns 0 if the total size overflows.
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

// Resizes a block, which may move it. Without an old block, allocates a new one from the given pool.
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

























// Allocates a block from the pool that starts at a multiple of the given alignment. An invalid pool aborts the
// program.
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









// Allocates several cleared elements of the same size in one step and returns an array of pointers to them. The
// elements can be freed one by one; the array is allocated as well unless the caller supplies one in chunks.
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









// Allocates several elements of different sizes in one step, without clearing them, and returns an array of
// pointers to them. The elements can be freed one by one; the array is allocated as well unless the caller
// supplies one in chunks.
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









// Gives unused memory back, but keeps pad bytes. Frees nothing and returns 0 for the one-block audio heap.
int dl_mspace_trim(void* msp, size_t pad) // FUNCTION: SHH 0x10c7bfe0
{
	int result = 0;
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
	{
		if (!PREACTION(ms))
		{
			result = sys_trim(ms, pad);
			POSTACTION(ms);
		}
	}
	else
		USAGE_ERROR_ACTION(ms, ms);
	return result;
}

















// Prints the pool's highest size, current size and bytes in use to stderr. An invalid pool aborts the program.
void dl_mspace_malloc_stats(void* msp) // FUNCTION: SHH 0x10c7c030
{
	malloc_state* ms = (malloc_state*)msp;
	if (ok_magic(ms))
		internal_malloc_stats(ms);
	else
		USAGE_ERROR_ACTION(ms, ms);


}


// Always aborts the program: the error handler also runs for a valid pool. It was meant to return the size of
// the memory that the pool occupies.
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

// Always aborts, even for a valid pool, although it was meant to return the pool's highest size so far.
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












// Changes a setting that all pools share, such as M_TRIM_THRESHOLD. Returns 1 if the value was accepted, or
// else 0.
int dl_mspace_mallopt(int param_number, int value) // FUNCTION: SHH 0x10c7c280
{
	return change_mparam(param_number, value);
}
