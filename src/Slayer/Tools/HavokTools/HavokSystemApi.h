#ifndef HAVOKSYSTEMAPI_H
#define HAVOKSYSTEMAPI_H

#include "HavokReflection.h"
#include <xmmintrin.h>
#include <windows.h>
#include <math.h>
enum hkResult
{
	HK_SUCCESS = 0,
	HK_FAILURE = 1
};
typedef unsigned long __w64 hkUlong; // Havok 5.0 hkBaseTypes.h
enum HK_MEMORY_CLASS
{
	HK_MEMORY_CLASS_BASE = 1,
	HK_MEMORY_CLASS_DYNAMICS = 4,
	HK_MEMORY_CLASS_SERIALIZE = 6,
	HK_MEMORY_CLASS_OBJECT = 20,
	HK_MEMORY_CLASS_ARRAY = 22,
	HK_MEMORY_CLASS_STRING = 21, HK_MEMORY_CLASS_SINGLETON = 23, HK_MEMORY_CLASS_STREAM = 25, HK_MEMORY_CLASS_MONITOR = 26, HK_MEMORY_CLASS_CDINFO = 30,
	HK_MEMORY_CLASS_COLLIDE = 38,
	HK_MEMORY_CLASS_CONSTRAINT = 43,
	HK_MEMORY_CLASS_ENTITY = 44,
	HK_MEMORY_CLASS_WORLD = 46,
	HK_MEMORY_CLASS_PHANTOM = 48,
	HK_MEMORY_CLASS_UTILITIES = 14, HK_MEMORY_CLASS_VDB = 52, HK_MEMORY_CLASS_ANIM_RUNTIME = 56, HK_MEMORY_CLASS_ANIM_RIG = 60
};
class hkLimitedMemoryListener;
class hkOstream : public hkReferencedObject { public: hkOstream(const char* filename); hkOstream(class hkStreamWriter* sw); ~hkOstream(); hkOstream& operator<<(const char* s); hkOstream& operator<<(char c); hkOstream& operator<<(int i); class hkStreamWriter* getStreamWriter() { return m_writer; } class hkStreamWriter* m_writer; };

struct hkMemChunk { static const unsigned int PINUSE_BIT = 1; static const unsigned int CINUSE_BIT = 2; static const unsigned int INUSE_BITS = 3; static const unsigned int ALIGN = 16; static const unsigned int ALIGN_MASK = 15; static const unsigned int PAYLOAD_OFFSET = 16; }; class hkLargeBlockAllocator { protected: static const unsigned int NTREEBINS = 32; static const unsigned int TREEBIN_SHIFT = 8; static const unsigned int MIN_LARGE_SIZE = 256; static const unsigned int SIZE_T_BITSIZE = 32; }; // the constants alone; the SDK's other members are not declared
struct hkMemoryStatistics
{ static const unsigned int INFINITE_SIZE = 0xffffffff;
	unsigned int m_allocated;
	unsigned int m_used;
	unsigned int m_available;
	unsigned int m_totalAvailable;
	unsigned int m_largestBlock;
	static void* operator new(unsigned int);
	static void* operator new(unsigned int, void*);
	static void operator delete(void*);
	static void operator delete(void*, void*);
	class MustEndWithSemiColon;
};

class hkMemory
{
public:
	static void* operator new(unsigned int);
	static void* operator new(unsigned int, void*);
	static void operator delete(void* p);
	static void operator delete(void*, void*);
	hkMemory();
	virtual ~hkMemory();
	virtual void allocateChunkBatch(void**, int, int) = 0;
	virtual void deallocateChunkBatch(void**, int, int) = 0;
	virtual void* allocateChunk(int, HK_MEMORY_CLASS) = 0;
	virtual void deallocateChunk(void*, int, HK_MEMORY_CLASS) = 0;
	virtual void* allocateRuntimeBlock(int, HK_MEMORY_CLASS) = 0;
	virtual void deallocateRuntimeBlock(void*, int, HK_MEMORY_CLASS) = 0;
	virtual void preAllocateRuntimeBlock(int, HK_MEMORY_CLASS) = 0;
	virtual void provideRuntimeBlock(void*, int, HK_MEMORY_CLASS) = 0;
	virtual void freeRuntimeBlocks() = 0;
	virtual void reservePagesFromSystemMemory(int numBytes) {}
	virtual void garbageCollect() {}
	virtual void optimize() {}
	virtual void releaseUnusedPagesToSystemMemory() {}
	virtual void printStatistics(hkOstream*) = 0;
	virtual int getAllocatedSize(int size);
	virtual bool isDebugMemory() { return false; }
	virtual void calculateStatistics(hkMemoryStatistics&) = 0;
	virtual void setMemoryHardLimit(unsigned int maxMemory) {}
	virtual unsigned int getMemoryHardLimit() { return 0; }
	virtual void setMemorySoftLimit(unsigned int maxMemory) {}
	virtual unsigned int getMemorySoftLimit() { return 0; }
	virtual void setLimitedMemoryListener(hkLimitedMemoryListener* listener) {}
	virtual hkLimitedMemoryListener* getLimitedMemoryListener() { return 0; }
	virtual hkBool hasMemoryAvailable(unsigned int size) { return true; }
	virtual hkBool isOk() const;
	virtual void* findBaseAddress(void* p, int nbytes) { return 0; }
	virtual void lockBlock(void* p) {}
	virtual void unlockBlock(void* p) {}
	virtual hkResult walkMemory(void (*callback)(void*, unsigned int, hkBool, int, void*), void* param) { return HK_FAILURE; }
	enum MemoryState {
	    MEMORY_STATE_OK = 0,
	    MEMORY_STATE_OUT_OF_MEMORY = 1,
	};
	hkMemory::MemoryState m_memoryState;
	int m_criticalMemoryLimit;
	int m_memoryUsed;
	static hkMemory& getInstance() { return *s_instance; }
	static void replaceInstance(hkMemory* m);
	void addReference();
	void removeReference()
	{
		--m_referenceCount;
		if (m_referenceCount == 0)
			delete this;
	}
	enum MemoryFill {
	    MEMORY_FILL_GUARD_AREA = 253,
	    MEMORY_FILL_FREE_SPACE = 221,
	    MEMORY_FILL_RETURNED_TO_USER = 205,
	};
protected:
	static hkMemory* s_instance;
	int m_referenceCount;
	struct BigBlockData {
	    hkBool m_available;
	    int m_size;
	    void* m_memory;
	    HK_MEMORY_CLASS m_class;
	    hkBool m_providedByOutside;
	};
	enum {
	    BIG_BLOCKS_SLOTS = 128,
	};
	int m_numValidBigBlocks;
	hkMemory::BigBlockData m_bigBlockDataArray[128];
public:
	static int s_fillGuardArea;
	static int s_fillFreeSpace;
	static int s_fillReturnedToUser;
};

class hkThreadMemory
{
public:
	static void* operator new(unsigned int nbytes);
	static void* operator new(unsigned int, void*);
	static void operator delete(void* p);
	static void operator delete(void*, void*);
	hkThreadMemory(hkMemory* memoryInstance, int maxNumElemsOnFreeList);
	void* allocateChunk(int nbytes, HK_MEMORY_CLASS cl);
	void deallocateChunk(void* p, int nbytes, HK_MEMORY_CLASS cl);
	void* allocate(int nbytes, HK_MEMORY_CLASS cl);
	void deallocate(void* p);
	inline void* allocateChunkConstSize(int nbytes, HK_MEMORY_CLASS cl);
	inline void deallocateChunkConstSize(void* p, int nbytes, HK_MEMORY_CLASS cl);
	void* allocateStack(int);
	void shrinkAllocatedStack(void* ptr, int nbytesin);
	void deallocateStack(void*);
	virtual void* alignedAllocate(int alignment, int nbytes, HK_MEMORY_CLASS cl);
	virtual void alignedDeallocate(void* p);
	virtual void setStackArea(void* buf, int nbytes);
	static hkThreadMemory* getInstancePtr();
	static hkThreadMemory& getInstance();
	static void replaceInstance(hkThreadMemory* m);
	void addReference();
	void removeReference();
	virtual void releaseCachedMemory();
	virtual ~hkThreadMemory();
protected:
	virtual void* onStackOverflow(int nbytesin);
	virtual void onStackUnderflow(void* ptr);
	enum {
	    PAGE_ALIGN = 256,
	    MEMORY_MAX_SMALL_ROW = 13,
	    MEMORY_MAX_ALL_ROW = 17,
	    MEMORY_MAX_SIZE_SMALL_BLOCK = 512,
	    MEMORY_MAX_SIZE_LARGE_BLOCK = 8192,
	    MEMORY_LARGE_BLOCK_RSHIFT_BITS = 10,
	    MEMORY_SYSTEM_PAGE_SIZE = 8192,
	    MEMORY_MAGIC_NUMBER = 0x3425234,
	};
	struct Stack {
	    Stack();
	    char* m_current;
	    hkThreadMemory::Stack* m_prev;
	    char* m_base;
	    char* m_end;
	    int getFreeBytes();
	};
public:
	hkThreadMemory::Stack& getStack();
	int getRow(int nbytes) const;
	static int constSizeToRow(int);
	int rowToSize(int) const;
	enum {
	    BATCH_SIZE = 4,
	};
protected:
	void* onRowEmpty(int rowIndex);
	void onRowFull(int rowIndex, void* p);
	void clearRow(int rowIndex);
public:
	__declspec(align(16)) hkMemory* m_memory;
	int m_referenceCount;
	__declspec(align(16)) hkThreadMemory::Stack m_stack;
	int m_stackSize;
	int m_maxNumElemsOnFreeList;
	struct FreeList {
	    enum {
	        MAX_FREELIST = 0xFFFFFFF,
	    };
	    FreeList();
	    void put(void* p) { m_numElem++; FreeElem* fl = static_cast<FreeElem*>(p); fl->m_next = m_head; m_head = fl; }
	    void* get() { FreeElem* p = m_head; if (p) { m_numElem--; m_head = m_head->m_next; return p; } return 0; }
	    struct FreeElem {
	        hkThreadMemory::FreeList::FreeElem* m_next;
	    };
	    hkThreadMemory::FreeList::FreeElem* m_head;
	    int m_numElem;
	};
	hkThreadMemory::FreeList m_free_list[17];
	int m_row_to_size_lut[17];
	char m_small_size_to_row_lut[513];
	int m_large_size_to_row_lut[8];
};

inline int hkThreadMemory::constSizeToRow(int size)
{
	if (size <= 8) { return 1; }
	else if (size <= 16) { return 2; }
	else if (size <= 32) { return 3; }
	else if (size <= 48) { return 4; }
	else if (size <= 64) { return 5; }
	else if (size <= 96) { return 6; }
	else if (size <= 128) { return 7; }
	else if (size <= 160) { return 8; }
	else if (size <= 192) { return 9; }
	else if (size <= 256) { return 10; }
	else if (size <= 320) { return 11; }
	else if (size <= 512) { return 12; }
	else if (size <= 1024) { return 13; }
	else if (size <= 2048) { return 14; }
	else if (size <= 4096) { return 15; }
	else if (size <= 8192) { return 16; }
	else
	{
		// No row holds a block larger than MEMORY_MAX_SIZE_LARGE_BLOCK.
		__debugbreak();
		return -1;
	}
}

inline void* hkThreadMemory::allocateChunkConstSize(int nbytes, HK_MEMORY_CLASS cl)
{
	int rowIndex = constSizeToRow(nbytes);
	void* ptr = m_free_list[rowIndex].get();
	if (ptr)
		return ptr;
	return onRowEmpty(rowIndex);
}

inline void hkThreadMemory::deallocateChunkConstSize(void* p, int nbytes, HK_MEMORY_CLASS cl)
{
	int rowIndex = constSizeToRow(nbytes);
	if (m_free_list[rowIndex].m_numElem >= m_maxNumElemsOnFreeList)
		onRowFull(rowIndex, p);
	else
		m_free_list[rowIndex].put(p);
}

class hkLimitedMemoryListener
{
public:
	static void* operator new(unsigned int nbytes);
	static void* operator new(unsigned int, void*);
	static void operator delete(void* p);
	static void operator delete(void*, void*);
	virtual ~hkLimitedMemoryListener();
	virtual void cannotAllocate(hkMemory*, unsigned int) = 0;
	virtual void allocationFailure(hkMemory*, unsigned int) = 0;
};

class hkError : public hkSingleton<hkError>
{
public:
	enum Message
	{
		MESSAGE_REPORT = 0,
		MESSAGE_WARNING = 1,
		MESSAGE_ASSERT = 2,
		MESSAGE_ERROR = 3
	};

	virtual int message(Message, int, const char*, const char*, int) = 0;
	virtual void setEnabled(int, hkBool) = 0;
	virtual hkBool isEnabled(int) = 0;
	virtual void enableAll() = 0;
	virtual void sectionBegin(int id, const char* sectionName);
	virtual void sectionEnd();
};

template <class T>
class hkPointerMapBase
{ public: hkPointerMapBase(); ~hkPointerMapBase(); void clear(); hkResult remove(T key); void insert(T key, T value); T getWithDefault(T key, T defaultValue) const;
protected:
	T* m_elem;
	int m_numElems;
	int m_hashMod;
};

template <class Key, class Value>
class hkPointerMap
{ public: void clear() { m_map.clear(); } hkResult remove(Key key); void insert(Key key, Value value); Value getWithDefault(Key key, Value defaultValue) const;
private: hkPointerMapBase<unsigned long> m_map;
};

template <class T>
class hkArray
{
public: hkArray(); hkArray(int size) : m_data(static_cast<T*>(hkThreadMemory::getInstance().allocateChunk(size * sizeof(T), HK_MEMORY_CLASS_ARRAY))), m_size(size), m_capacityAndFlags(size) {} ~hkArray(); hkArray& operator=(const hkArray& other); void pushBack(const T& value); void reserve(int n); void setSize(int n); void setSizeUnchecked(int n) { m_size = n; } void swap(hkArray& a);
	T* m_data;
	int m_size; int getSize() const { return m_size; } hkBool isEmpty() const { return m_size == 0; } void popBack() { --m_size; } T& back() { return m_data[m_size - 1]; }
	int m_capacityAndFlags;
	T* begin() { return m_data; }
	const T* begin() const { return m_data; }
	T& operator[](int i) { return m_data[i]; }
	int indexOf(const T& t) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i] == t)
				return i;
		}
		return -1;
	}
	const T& operator[](int i) const { return m_data[i]; } int getCapacity() const; void clear() { m_size = 0; } hkArray(T* ptr, int size, int capacity) : m_data(ptr), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {} protected: void releaseMemory(); static inline void copy(T* dst, const T* src, int n) { for (int i = 0; i < n; ++i) { dst[i] = src[i]; } } enum { CAPACITY_MASK = 0x3fffffff, LOCKED_FLAG = 0x40000000, DONT_DEALLOCATE_FLAG = 0x80000000 }; private: hkArray(const hkArray& other);
};

class hkDefaultError : public hkError
{
public:
	hkDefaultError(void (*errorReportFunction)(const char*, void*), void* errorReportObject)
		: m_errorFunction(errorReportFunction), m_errorObject(errorReportObject) {}
	virtual void setEnabled(int id, hkBool enabled);
	virtual hkBool isEnabled(int id);
	virtual void enableAll();
	protected: void showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace); public:
	virtual int message(Message msg, int id, const char* description, const char* file, int line);
	virtual void sectionBegin(int id, const char* sectionName);

protected:
	public: virtual void sectionEnd(); protected:

public:
	hkPointerMap<int, int> m_disabledAssertIds;
	hkArray<int> m_sectionIds;
	void (*m_errorFunction)(const char*, void*);
	void* m_errorObject;
};

class hkMemoryBlockServer
{
public:
	static void* operator new(unsigned int);
	static void* operator new(unsigned int, void*);
	static void operator delete(void* p);
	static void operator delete(void*, void*);
	enum {
	    ALIGN = 16,
	};
	virtual ~hkMemoryBlockServer();
	virtual hkBool isSingleBlockServer() = 0;
	virtual unsigned int recommendSize(unsigned int) = 0;
	virtual void* allocate(unsigned int, unsigned int&) = 0;
	virtual void free(void*, unsigned int) = 0;
	virtual hkBool resize(void*, unsigned int, unsigned int, unsigned int&) = 0;
	unsigned int getMinAllocSize() const;
	virtual unsigned int getTotalAvailableMemory() = 0;
	virtual unsigned int getMemoryLimit() = 0;
	virtual hkBool setMemoryLimit(unsigned int) = 0;
	virtual void* criticalAlloc(unsigned int) = 0;
	virtual void criticalFree(void*, unsigned int) = 0;
protected:
	unsigned int m_minAllocSize;
};

class hkFixedMemoryBlockServer : public hkMemoryBlockServer /* +0x0 */
{
public:
	static void* operator new(unsigned int nbytes);
	static void* operator new(unsigned int, void*);
	static void operator delete(void* p);
	static void operator delete(void*, void*);
	hkFixedMemoryBlockServer();
	hkFixedMemoryBlockServer(void* startIn, unsigned int size);
	virtual hkBool isSingleBlockServer();
	virtual unsigned int recommendSize(unsigned int size);
	virtual void* allocate(unsigned int size, unsigned int& sizeOut);
	virtual void free(void* data, unsigned int size);
	virtual hkBool resize(void* data, unsigned int oldSize, unsigned int newSize, unsigned int& sizeOut);
	virtual unsigned int getTotalAvailableMemory();
	virtual unsigned int getMemoryLimit();
	virtual hkBool setMemoryLimit(unsigned int size);
	virtual void* criticalAlloc(unsigned int size);
	virtual void criticalFree(void* data, unsigned int size);
	char* m_start;
	char* m_end;
	char* m_limit;
	char* m_break;
};

// Havok 5.0 release build: asserts compile to nothing (hkError.h); the SDK inline bodies keep the statements.
#define HK_ASSERT(id, a)
#define HK_ASSERT2(id, a, TEXT)
struct hkQuadReal { float x; float y; float z; float w; }; extern const hkQuadReal hkQuadReal0000; extern const hkQuadReal hkQuadRealMinusHalf; __declspec(align(16)) class hkVector4
{
public: void mul4(float); void sub4(const hkVector4&); __forceinline void setZero4() { x = y = z = w = 0; } void setSub4(const hkVector4&, const hkVector4&);
	hkVector4() {} void setAdd4(const hkVector4&, const hkVector4&); void setMul4(const hkVector4&, const hkVector4&); void setCross(const hkVector4&, const hkVector4&); void setRotatedDir(const class hkQuaternion&, const hkVector4&); void setAddMul4(const hkVector4&, const hkVector4&, const hkVector4&);
	hkVector4(const hkVector4& v); hkVector4(float a, float b, float c, float d)
		: x(a), y(b), z(c), w(d)
	{
	}
	float& operator()(int i); const float& operator()(int i) const; float dot4(const hkVector4&) const; float dot3(const hkVector4&) const;
	void setMul4(float r, const hkVector4& a); void subMul4(float r, const hkVector4& a); void setInterpolate4(const hkVector4& a, const hkVector4& b, float t); void addMul4(float, const hkVector4&); void addMul4(const hkVector4&, const hkVector4&); void operator=(const hkVector4& v); float x; float y; float z; float w;
	inline void set(float a, float b, float c, float d = 0.0f) { x = a; y = b; z = c; w = d; } inline void setNeg4(const hkVector4& v) { x = -v.x; y = -v.y; z = -v.z; w = -v.w; } float lengthInverse3() const; float lengthInverse4() const; float length3() const; void setTransformedInversePos(const class hkTransform& a, const hkVector4& b); void setRotatedInverseDir(const class hkRotation& r, const hkVector4& b); void normalize3(); void normalize4(); static const hkVector4& getZero() { const hkVector4* z = reinterpret_cast<const hkVector4*>(&hkQuadReal0000); return *z; }
};
// hkVector4 inline bodies in the form of the Havok 5.0 SDK (FPU hkVector4.inl).
inline float& hkVector4::operator()(int i) { HK_ASSERT(0x3d62369d, i >= 0 && i < 4); return (&x)[i]; }
inline const float& hkVector4::operator()(int i) const { HK_ASSERT(0x269e424a, i >= 0 && i < 4); return (&x)[i]; }
class hkMatrix3
{
public: hkVector4& getColumn(int i) { return (&m_col0)[i]; }
	const hkVector4& getColumn(int i) const { return (&m_col0)[i]; } float& operator()(int row, int col) { return getColumn(col)(row); } void setCols(const hkVector4& c0, const hkVector4& c1, const hkVector4& c2);
	void getCols(hkVector4& r0, hkVector4& r1, hkVector4& r2) const; void setZero() { hkVector4 zero; zero.setZero4(); getColumn(0) = zero; getColumn(1) = zero; getColumn(2) = zero; } void setIdentity(); void operator=(const hkMatrix3& other);
protected:
	hkVector4 m_col0;
	hkVector4 m_col1;
	hkVector4 m_col2;
};
inline void hkMatrix3::operator=(const hkMatrix3& other) { m_col0 = other.getColumn(0); m_col1 = other.getColumn(1); m_col2 = other.getColumn(2); } // FUNCTION: SHH 0x106189b0 ??4hkMatrix3@@QAEXABV0@@Z
inline void hkMatrix3::setCols(const hkVector4& c0, const hkVector4& c1, const hkVector4& c2) { m_col0 = c0; m_col1 = c1; m_col2 = c2; } // FUNCTION: SHH 0x10618dc0 ?setCols@hkMatrix3@@QAEXABVhkVector4@@00@Z
class hkDebugDisplay : public hkSingleton<hkDebugDisplay>
{
public:
	void updateCamera(const hkVector4& from, const hkVector4& to, const hkVector4& up, float nearPlane, float farPlane, float fov, const char* name);
	void displayArrow(const hkVector4& start, const hkVector4& dir, int color, int tag);
	void setGeometryColor(int color, hkUlong id, int tag); // hkDebugDisplay.h
};

class hkString
{	hkArray<char> m_string; void setLength(int length);
public: hkString(const char* s); hkString(const hkString& other); ~hkString(); hkString& operator=(const hkString& other); int getLength() const;
	static int sprintf(char* buffer, const char* format, ...); static int strLen(const char* s); static void memCpy(void* dst, const void* src, int n); static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkString), HK_MEMORY_CLASS_STRING); } } static void* operator new(unsigned int, void* p) { return p; } static void operator delete(void*, void*) {}
};

namespace hkBaseSystem
{
	hkResult init(hkMemory* memory, hkThreadMemory* threadMemory, void (*errorReportFunction)(const char*, void*), void* errorReportObject);
	hkResult quit();
}

extern void* (*hkSystemMalloc)(int size, int align);
extern void (*hkSystemFree)(void* p);

inline void* hkMemory::operator new(unsigned int nbytes)
{
	return hkSystemMalloc(nbytes, 16);
}

inline void hkMemory::operator delete(void* p)
{
	hkSystemFree(p);
}

inline void* hkThreadMemory::operator new(unsigned int nbytes)
{
	return hkSystemMalloc(nbytes, 16);
}

inline void hkThreadMemory::operator delete(void* p)
{
	hkSystemFree(p);
}
namespace hkMath { inline float sqrt(float r) { return ::sqrtf(r); } inline float sqrtInverse(float r) { return 1.0f / hkMath::sqrt(r); } }
inline float hkVector4::lengthInverse3() const { float l2 = (x * x) + (y * y) + (z * z); return l2 ? hkMath::sqrtInverse(l2) : 0; }
inline float hkVector4::lengthInverse4() const { float l2 = (x * x) + (y * y) + (z * z) + (w * w); return l2 ? hkMath::sqrtInverse(l2) : 0; } // FUNCTION: SHH 0x10f9a300 ?lengthInverse4@hkVector4@@QBEMXZ
inline float hkVector4::length3() const { return hkMath::sqrt((x * x) + (y * y) + (z * z)); } // FUNCTION: SHH 0x10f86810 ?length3@hkVector4@@QBEMXZ
inline void hkVector4::normalize3() { this->mul4(this->lengthInverse3()); HK_ASSERT2(0x475d86b1, isNormalized3(), "hkVector4 too small for normalize3"); }
inline void hkVector4::normalize4() { this->mul4(this->lengthInverse4()); HK_ASSERT2(0x21c8ab2a, isNormalized4(), "hkVector4 too small for normalize4"); }

inline void hkVector4::setCross(const hkVector4& v1, const hkVector4& v2)
{
	const float nx = v1(1) * v2(2) - v1(2) * v2(1);
	const float ny = v1(2) * v2(0) - v1(0) * v2(2);
	const float nz = v1(0) * v2(1) - v1(1) * v2(0);
	this->set(nx, ny, nz, 0.0f);
}

inline void hkVector4::addMul4(float rs, const hkVector4& a)
{
	float r = float(rs);
	x += r * a.x;
	y += r * a.y;
	z += r * a.z;
	w += r * a.w;
}

inline void hkVector4::subMul4(float rs, const hkVector4& a)
{
	float r = float(rs);
	x -= r * a.x;
	y -= r * a.y;
	z -= r * a.z;
	w -= r * a.w;
}

inline void hkVector4::sub4(const hkVector4& v)
{
	x -= v.x;
	y -= v.y;
	z -= v.z;
	w -= v.w;
}

inline void hkVector4::setAdd4(const hkVector4& v0, const hkVector4& v1)
{
	x = v0.x + v1.x;
	y = v0.y + v1.y;
	z = v0.z + v1.z;
	w = v0.w + v1.w;
}

inline void hkVector4::setSub4(const hkVector4& v0, const hkVector4& v1)
{
	x = v0.x - v1.x;
	y = v0.y - v1.y;
	z = v0.z - v1.z;
	w = v0.w - v1.w;
}

inline void hkVector4::setMul4(const hkVector4& a, const hkVector4& b)
{
	x = a.x * b.x;
	y = a.y * b.y;
	z = a.z * b.z;
	w = a.w * b.w;
}

inline void hkVector4::setMul4(float rs, const hkVector4& a)
{
	float r = float(rs);
	x = r * a.x;
	y = r * a.y;
	z = r * a.z;
	w = r * a.w;
}

inline void hkVector4::addMul4(const hkVector4& a, const hkVector4& b)
{
	x += a.x * b.x;
	y += a.y * b.y;
	z += a.z * b.z;
	w += a.w * b.w;
}

inline void hkVector4::setAddMul4(const hkVector4& a, const hkVector4& m0, const hkVector4& m1)
{
	x = a.x + m0.x * m1.x;
	y = a.y + m0.y * m1.y;
	z = a.z + m0.z * m1.z;
	w = a.w + m0.w * m1.w;
}

inline void hkVector4::setInterpolate4(const hkVector4& v0, const hkVector4& v1, float rt)
{
	float t = float(rt);
	float s = 1.0f - t;
	hkVector4& d = *this;
	d(0) = s * v0(0) + t * v1(0);
	d(1) = s * v0(1) + t * v1(1);
	d(2) = s * v0(2) + t * v1(2);
	d(3) = s * v0(3) + t * v1(3);
}

inline float hkVector4::dot3(const hkVector4& a) const
{
	return (x * a.x) + (y * a.y) + (z * a.z);
}

inline float hkVector4::dot4(const hkVector4& a) const
{
	return (x * a.x) + (y * a.y) + (z * a.z) + (w * a.w);
}

inline void hkMatrix3::setIdentity()
{
	setZero();
	const float one = 1.0f;
	(*this)(0, 0) = one;
	(*this)(1, 1) = one;
	(*this)(2, 2) = one;
}

template <class T>
class hkThreadLocalData
{
public:
	T getData() const
	{
		return static_cast<T>(TlsGetValue(m_slot));
	}

private:
	DWORD m_slot; // Win32 TLS index
};

extern hkThreadLocalData<hkThreadMemory*> hkThreadMemory__s_threadMemoryInstance;

inline hkThreadMemory* hkThreadMemory::getInstancePtr()
{
	hkThreadMemory* p = hkThreadMemory__s_threadMemoryInstance.getData();
	return p;
}

inline hkThreadMemory& hkThreadMemory::getInstance()
{
	return *hkThreadMemory__s_threadMemoryInstance.getData();
}

inline void* hkReferencedObject::operator new(unsigned int nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(hkThreadMemory::getInstance().allocateChunk(static_cast<int>(nbytes), HK_MEMORY_CLASS_OBJECT));
	b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
	return b;
}

inline void hkReferencedObject::operator delete(void* p)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	hkThreadMemory::getInstance().deallocateChunk(p, b->m_memSizeAndFlags, HK_MEMORY_CLASS_OBJECT);
}

template <class T>
inline void* hkSingleton<T>::operator new(unsigned int nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(hkThreadMemory::getInstance().allocateChunk(static_cast<int>(nbytes), HK_MEMORY_CLASS_SINGLETON));
	b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
	return b;
}

template <class T>
inline void hkSingleton<T>::operator delete(void* p)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	hkThreadMemory::getInstance().deallocateChunk(p, b->m_memSizeAndFlags, HK_MEMORY_CLASS_SINGLETON);
}

// Havok's per-class allocator: objects come from the thread memory's chunk lists and record their size in
// m_memSizeAndFlags, which the matching delete passes back.
#define HK_DECLARE_CLASS_ALLOCATOR(MEMORY_CLASS) \
	static void* operator new(unsigned int nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkThreadMemory::getInstance().allocateChunk(static_cast<int>(nbytes), MEMORY_CLASS)); b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes); return b; } \
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory::getInstance().deallocateChunk(p, b->m_memSizeAndFlags, MEMORY_CLASS); } \
	static void* operator new(unsigned int, void* p) { return p; } \
	static void operator delete(void*, void*) {}
#define HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MEMORY_CLASS, THIS_CLASS) \
	static inline void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(THIS_CLASS), MEMORY_CLASS); } }
inline hkVector4::hkVector4(const hkVector4& v)
{
	*this = v;
}

inline void hkVector4::operator=(const hkVector4& v)
{
	x = v.x;
	y = v.y;
	z = v.z;
	w = v.w;
}


template <class Key, class Value>
inline hkResult hkPointerMap<Key, Value>::remove(Key key)
{
	return m_map.remove((unsigned long)key);
}

template <class Key, class Value>
inline void hkPointerMap<Key, Value>::insert(Key key, Value value)
{
	m_map.insert((unsigned long)key, (unsigned long)value);
}

template <class Key, class Value>
inline Value hkPointerMap<Key, Value>::getWithDefault(Key key, Value defaultValue) const
{
	return (Value)m_map.getWithDefault((unsigned long)key, (unsigned long)defaultValue);
}

inline void* hkThreadMemory::allocateStack(int nbytesin)
{
	enum { STACK_ALIGNMENT = 16 };
	int n = (nbytesin + STACK_ALIGNMENT) & -STACK_ALIGNMENT;
	char* p = m_stack.m_current;
	char* next = p + n;
	if (next <= m_stack.m_end)
	{
		m_stack.m_current = next;
		return p;
	}
	else
	{
		return onStackOverflow(n);
	}
}

inline void hkThreadMemory::deallocateStack(void* ptr)
{
	m_stack.m_current = static_cast<char*>(ptr);
	if (ptr == m_stack.m_base)
	{
		onStackUnderflow(ptr);
	}
}

template <class T>
inline T* hkAllocateStack(int n, const char*)
{
	hkThreadMemory* memory = hkThreadMemory::getInstancePtr();
	return static_cast<T*>(memory->allocateStack(n * sizeof(T)));
}

template <class T>
inline void hkDeallocate(T* ptr)
{
	hkThreadMemory& memory = hkThreadMemory::getInstance();
	memory.deallocate(ptr);
}

template <class T>
inline void hkDeallocateStack(T* ptr)
{
	hkThreadMemory& memory = hkThreadMemory::getInstance();
	memory.deallocateStack(ptr);
}

namespace hkArrayUtil
{
	void _reserve(void* array, int n, int elementSize);
	void _reserveMore(void* array, int elementSize);
}

template <class T>
inline hkArray<T>::hkArray()
	: m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
{
}

template <class T>
inline hkArray<T>::~hkArray()
{
	releaseMemory();
}

template <class T>
inline hkArray<T>& hkArray<T>::operator=(const hkArray<T>& other)
{
	if ((m_capacityAndFlags & CAPACITY_MASK) < other.m_size)
	{
		releaseMemory();
		m_data = static_cast<T*>(hkThreadMemory::getInstance().allocateChunk(other.m_size * static_cast<int>(sizeof(T)), HK_MEMORY_CLASS_ARRAY));

		m_capacityAndFlags = (m_capacityAndFlags & LOCKED_FLAG) | other.m_size;
	}
	m_size = other.m_size;
	copy(m_data, other.m_data, m_size);
	return *this;
}

template <class T>
inline int hkArray<T>::getCapacity() const
{
	return m_capacityAndFlags & CAPACITY_MASK;
}

template <class T>
inline void hkArray<T>::pushBack(const T& value)
{
	if (m_size == getCapacity())
	{
		hkArrayUtil::_reserveMore(this, sizeof(T));
	}
	m_data[m_size++] = value;
}

template <class T>
inline void hkArray<T>::reserve(int n)
{
	int capacity = getCapacity();
	if (capacity < n)
	{
		int doubledCapacity = 2 * capacity;
		int newCapacity = n < doubledCapacity ? doubledCapacity : n;
		hkArrayUtil::_reserve(this, newCapacity, sizeof(T));
	}
}

template <class T>
inline void hkArray<T>::setSize(int n)
{
	reserve(n);
	m_size = n;
}

template <class T>
void hkArray<T>::swap(hkArray& a)
{
	T* d = m_data;
	m_data = a.m_data;
	a.m_data = d;

	int s = m_size;
	m_size = a.m_size;
	a.m_size = s;

	int c = m_capacityAndFlags;
	m_capacityAndFlags = a.m_capacityAndFlags;
	a.m_capacityAndFlags = c;
}
inline int hkString::getLength() const { return m_string.getSize() - 1; }
inline void hkString::setLength(int length)
{
	m_string.setSize(length + 1);
}

template <class T>
inline void hkArray<T>::releaseMemory()
{
	if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
	{
		int capacity = getCapacity();
		hkThreadMemory& memory = hkThreadMemory::getInstance();
		memory.deallocateChunk(m_data, capacity * sizeof(T), HK_MEMORY_CLASS_ARRAY);
	}
}

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
	{
		this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	~hkLocalArray()
	{
		hkDeallocateStack(m_localMemory);
	}

	T* m_localMemory;
};
inline void hkVector4::mul4(float rs) { float s = float(rs); x *= s; y *= s; z *= s; w *= s; }
template <class T, unsigned int N>
class hkInplaceArray : public hkArray<T>
{
public:
	hkInplaceArray(int size = 0)
		: hkArray<T>(m_storage, size, N)
	{
	}

	T m_storage[N];
};

// hkErrStream formats into a caller buffer (HK_WARN, HK_ASSERT); its implicit destructor is emitted where an
// unwind needs it.
class hkErrStream : public hkOstream { public: hkErrStream(void* buf, int bufSize); };

#define HK_MULTILINE_MACRO_BEGIN if (1) {
#define HK_MULTILINE_MACRO_END } else
#define HK_WARN(id, TEXT) HK_MULTILINE_MACRO_BEGIN char assertBuf[512]; hkErrStream ostr(assertBuf, sizeof(assertBuf)); ostr << TEXT; hkError::getInstance().message(hkError::MESSAGE_WARNING, id, assertBuf, __FILE__, __LINE__); HK_MULTILINE_MACRO_END

#endif
