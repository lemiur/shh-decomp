#ifndef HAVOKSYSTEMAPI_H
#define HAVOKSYSTEMAPI_H

#include "HavokReflection.h"
#include <xmmintrin.h>
#include <windows.h>

enum hkResult
{
	HK_SUCCESS = 0,
	HK_FAILURE = 1
};

enum HK_MEMORY_CLASS
{
	HK_MEMORY_CLASS_BASE = 1,
	HK_MEMORY_CLASS_ARRAY = 22,
	HK_MEMORY_CLASS_SINGLETON = 23
};

class hkLimitedMemoryListener;
class hkOstream;

struct hkMemoryStatistics
{
	static const unsigned int INFINITE_SIZE;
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
	static hkMemory& getInstance();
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
	void* allocateChunkConstSize(int, HK_MEMORY_CLASS);
	void deallocateChunkConstSize(void*, int, HK_MEMORY_CLASS);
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
	    void put(void*);
	    void* get();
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

	virtual ~hkError();
	virtual int message(Message, int, const char*, const char*, int) = 0;
	virtual void setEnabled(int, hkBool) = 0;
	virtual hkBool isEnabled(int) = 0;
	virtual void enableAll() = 0;
	virtual void sectionBegin(int id, const char* sectionName);
	virtual void sectionEnd();
};

template <class T>
class hkPointerMapBase
{ public: void clear();
protected:
	T* m_elem;
	int m_numElems;
	int m_hashMod;
};

template <class Key, class Value>
class hkPointerMap
{ public: void clear() { m_map.clear(); }
private: hkPointerMapBase<unsigned long> m_map;
};

template <class T>
class hkArray
{
public: void pushBack(const T& value);
	T* m_data;
	int m_size; int getSize() const { return m_size; } void popBack() { --m_size; }
	int m_capacityAndFlags;
	T* begin() { return m_data; }
	const T* begin() const { return m_data; }
	T& operator[](int i) { return m_data[i]; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkDefaultError : public hkError
{
public:
	hkDefaultError(void (*errorReportFunction)(const char*, void*), void* errorReportObject);
	virtual ~hkDefaultError();
	virtual void setEnabled(int id, hkBool enabled);
	virtual hkBool isEnabled(int id);
	virtual void enableAll();
	virtual int message(Message msg, int id, const char* description, const char* file, int line);
	virtual void sectionBegin(int id, const char* sectionName);
	virtual void sectionEnd();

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

class hkVector4
{
public: void mul4(float); void sub4(const hkVector4&); void setZero4() { m_quad.m128_f32[0] = m_quad.m128_f32[1] = m_quad.m128_f32[2] = m_quad.m128_f32[3] = 0.0f; } void setSub4(const hkVector4&, const hkVector4&);
	hkVector4() {} void setAdd4(const hkVector4&, const hkVector4&); void setMul4(const hkVector4&, const hkVector4&);
	hkVector4(const hkVector4& v); hkVector4(float a, float b, float c, float d)
	{
		m_quad.m128_f32[0] = a;
		m_quad.m128_f32[1] = b;
		m_quad.m128_f32[2] = c;
		m_quad.m128_f32[3] = d;
	}
	float& operator()(int i) { return m_quad.m128_f32[i]; } const float& operator()(int i) const; float dot4(const hkVector4&) const; float dot3(const hkVector4&) const;
	void setMul4(float r, const hkVector4& a); void subMul4(float r, const hkVector4& a); void setInterpolate4(const hkVector4& a, const hkVector4& b, float t); void addMul4(float, const hkVector4&); void addMul4(const hkVector4&, const hkVector4&); void operator=(const hkVector4& v); __m128 m_quad;
	inline void set(float a, float b, float c, float d = 0.0f) { m_quad = _mm_set_ps(d, c, b, a); }
};
inline const float& hkVector4::operator()(int i) const { return m_quad.m128_f32[i]; }
class hkMatrix3
{
public:
	void getCols(hkVector4& r0, hkVector4& r1, hkVector4& r2) const; void setZero(); void setIdentity(); hkVector4& getColumn(int i) { return (&m_col0)[i]; } float& operator()(int row, int col) { return getColumn(col)(row); }

protected:
	hkVector4 m_col0;
	hkVector4 m_col1;
	hkVector4 m_col2;
};

class hkDebugDisplay : public hkSingleton<hkDebugDisplay>
{
public:
	void displayArrow(const hkVector4& pos, const hkVector4& dir, int color, int id);
	void setGeometryColor(int color, unsigned long id, int tag = 0);
};

class hkString
{
public:
	static int sprintf(char* buffer, const char* format, ...);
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
	return hkThreadMemory__s_threadMemoryInstance.getData();
}

inline hkThreadMemory& hkThreadMemory::getInstance()
{
	return *getInstancePtr();
}
inline hkVector4::hkVector4(const hkVector4& v)
{
	m_quad.m128_f32[0] = v.m_quad.m128_f32[0];
	m_quad.m128_f32[1] = v.m_quad.m128_f32[1];
	m_quad.m128_f32[2] = v.m_quad.m128_f32[2];
	m_quad.m128_f32[3] = v.m_quad.m128_f32[3];
}

inline void hkVector4::operator=(const hkVector4& v)
{
	m_quad.m128_f32[0] = v.m_quad.m128_f32[0];
	m_quad.m128_f32[1] = v.m_quad.m128_f32[1];
	m_quad.m128_f32[2] = v.m_quad.m128_f32[2];
	m_quad.m128_f32[3] = v.m_quad.m128_f32[3];
}

#endif
