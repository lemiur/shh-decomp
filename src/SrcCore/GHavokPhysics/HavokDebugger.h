#ifndef HAVOKDEBUGGER_H
#define HAVOKDEBUGGER_H

class hkpWorld;
class hkpShape;
class hkpPhysicsContext;
class hkVisualDebugger;
struct TConsoleDebugDisplay;

namespace physics
{

struct TCollisionRep;

struct TRenderPrim
{
	hkpShape* m_shape;
	const TCollisionRep* m_rep;
	float m_distFromCamera;
};

struct TVisualDebugger
{
	TVisualDebugger(hkpWorld* world);
	~TVisualDebugger();
	void BeginFrame();
	void EndFrame(float elapsed);
	void Render(int flags);
	void RenderCtrlF1Style();

private:
	hkpWorld* m_world;
	hkpPhysicsContext* m_physicsContext;
	hkVisualDebugger* m_debugger;
};

TConsoleDebugDisplay* CreateMemoryDebugDisplay();

}
#include "HavokRigidBodyApi.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
class hkProcessContext
{
public:
	virtual ~hkProcessContext() {}
	unsigned char m_pad[0x4c];
};

class hkpPhysicsContext : public hkReferencedObject, public hkProcessContext
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x34);
	hkpPhysicsContext();
	static void registerAllPhysicsProcesses();
	void addWorld(hkpWorld* world);
	unsigned char m_pad[0x2c];
};

class hkVisualDebugger : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x34);
	hkVisualDebugger(const hkArray<hkProcessContext*>& contexts, const hkVtableClassRegistry* classReg = 0);
	void serve(int port = 25001);
	void addDefaultProcess(const char* name);
	virtual void step(float frameTimeInMs = 0.0f);
	unsigned char m_pad[0x88];
};

class hkStructureLayout
{
public:
	struct LayoutRules { unsigned char m_bytesInPointer; unsigned char m_littleEndian; unsigned char m_reusePaddingOptimization; unsigned char m_emptyBaseClassOptimization; }; static const LayoutRules Xbox360LayoutRules; static const LayoutRules GccPs3LayoutRules;
	static const LayoutRules MsvcWin32LayoutRules; hkStructureLayout(); hkStructureLayout(const LayoutRules& rules); LayoutRules m_rules; };

class hkpHavokSnapshot
{
public:
	static hkBool __cdecl save(const hkpWorld* world, hkStreamWriter* stream, hkBool binary, const hkStructureLayout::LayoutRules* rules = 0, bool saveAsTagfile = false);
};

class hkClassEnum;
struct hkVariant;

class hkStringMapBase
{
public:
	hkStringMapBase();
	~hkStringMapBase();

protected:
	unsigned long* m_elem;
	int m_numElems;
	int m_hashMod;
};

template <class Value>
class hkStringMap
{
protected:
	hkStringMapBase m_map;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE);

	struct Options
	{
		Options() : m_userTag(0), m_writeMetaInfo(true), m_contentsVersion(0) {}
		unsigned int m_userTag;
		hkStructureLayout m_layout;
		hkBool m_writeMetaInfo;
		const char* m_contentsVersion;
	};
	class AddObjectListener;

	hkPackfileWriter();
	virtual ~hkPackfileWriter();
	virtual void setContentsWithRegistry(const void* pointerToTopLevelObject, const hkClass& theClass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener = 0);
	virtual void setContents(const void* pointerToTopLevelObject, const hkClass& theClass, AddObjectListener* addListener = 0);
	virtual void addImport(const void* address, const char* name);
	virtual void addExport(const void* address, const char* name);
	virtual hkResult save(hkStreamWriter* stream, const Options& options) = 0;
	virtual void addSection(const char* tag);
	virtual void setSectionForPointer(const void* address, const char* tag);
	virtual void setSectionForClass(const hkClass& klass, const char* tag);

protected:
	struct PendingWrite;
	hkArray<PendingWrite> m_pendingWrites;
	hkPointerMap<const void*, int> m_knownObjects;
	hkPointerMap<const void*, const char*> m_imports;
	hkPointerMap<const void*, const char*> m_exports;
	hkStringMap<const hkClass*> m_knownClasses;
	hkStringMap<const hkClassEnum*> m_knownEnums;
	hkPointerMap<const void*, const void*> m_replacements;
	hkArray<char*> m_knownSections;
	hkStringMap<int> m_sectionTagToIndex;
	hkArray<hkVariant> m_objectsWithUnregisteredClass;
	int m_contentsPtrPWIndex;
	int m_contentsClassPWIndex;
	int m_numDataInstances;
	int m_numClassInstances;
	hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;
	hkStringMap<unsigned int> m_sectionOverrideByType;
};

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
	hkBinaryPackfileWriter();
	virtual ~hkBinaryPackfileWriter();
	virtual hkResult save(hkStreamWriter* stream, const Options& options);
};

template <class T> class hkThreadLocalData;

class hkStopwatch
{
public:
	static unsigned __int64 getTicksPerSecond();
};

struct hkMonitorStreamFrameInfo
{
	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};
	const char* m_heading;
	int m_indexOfTimer0;
	int m_indexOfTimer1;
	unsigned int m_absoluteTimeCounter;
	float m_timerFactor0;
	float m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
	hkMonitorStreamFrameInfo();
};

template <class T>
class hkObjectArray
{
public:
	hkObjectArray() {}
	~hkObjectArray();
	T& operator[](int i) { return m_array[i]; }
	int getSize() const { return m_array.getSize(); }
	int getCapacity() const { return m_array.getCapacity(); }
	void pushBack(const T& t);
	void reserve(int n);
	void swap(hkObjectArray<T>& a);

protected:
	hkArray<T> m_array;
};

template <class T>
inline hkObjectArray<T>::~hkObjectArray()
{
	int size = m_array.getSize();
	for (int i = 0; i < size; ++i)
	{
		T* p = &m_array[i];
		p->~T();
	}
}

template <class T>
inline void hkObjectArray<T>::reserve(int n)
{
	if (n > m_array.getCapacity())
	{
		int cap2 = 2 * m_array.getCapacity();
		int newCap = n < cap2 ? cap2 : n;
		int size = m_array.getSize();
		hkObjectArray<T> old;
		old.swap(*this);
		m_array.reserve(newCap);
		T* first = m_array.begin();
		for (int i = 0; i < size; ++i)
		{
			T* p = first + i;
			new (p) T(old.m_array[i]);
		}
		m_array.setSizeUnchecked(size);
	}
}

template <class T>
inline void hkObjectArray<T>::pushBack(const T& t)
{
	int size = m_array.getSize();
	if (size == m_array.getCapacity())
		reserve(size ? size * 2 : 1);
	m_array.setSizeUnchecked(size + 1);
	new (&m_array[size]) T(t);

}

template <class T>
void hkObjectArray<T>::swap(hkObjectArray<T>& a)
{
	m_array.swap(a.m_array);
}

class hkMonitorStreamAnalyzer
{
public:
	struct CursorKeys
	{
		hkBool m_upPressed;
		hkBool m_downPressed;
		hkBool m_leftPressed;
		hkBool m_rightPressed;
	};
	struct Node
	{
		float m_value[8];
		unsigned short m_count[8];
		hkArray<Node*> m_children;
		double m_absoluteStartTime;
		Node* m_parent;
		const char* m_name;
		unsigned int m_userFlags;
		unsigned int m_type;
		~Node();
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MONITOR, Node);
	};
	static Node* makeStatisticsTreeForSingleFrame(const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info, const char* rootNodeName, hkBool isSingleFrame);
	static void mergeTreesForCombinedThreadSummary(Node* masterTree, Node* addTree, int index, int numThreads, float smoothingFactor);
	static Node* navigateMonitors(const CursorKeys& keys, Node* currentNode);
};

class hkMonitorStream
{
public:
	static hkMonitorStream& getInstance();
	void __cdecl reset();
	void __cdecl resize(int newSize);
	char* getStart() { return m_start; }
	char* getEnd() { return m_end; }
	char* getCapacity() { return m_capacity; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct AddValueCommand : public Command
	{
		float m_value;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;
		void setTime();
	};

	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;
	};
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

namespace physics
{

bool CheckMonitorStream();

struct TConsoleDebugDisplayHavokPerf : public TConsoleDebugDisplay
{
	RTTI_DECLARE_NO_ID(TConsoleDebugDisplayHavokPerf, TConsoleDebugDisplay) // FUNCTION: SHH 0x10f8b800 // FUNCTION: SHH 0x10f8b830 // FUNCTION: SHH 0x10f8b8b0 // FUNCTION: SHH 0x10f8b8e0
	TConsoleDebugDisplayHavokPerf();
	virtual void Show();
	virtual void Hide();
	virtual void DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent);

private:
	hkMonitorStreamAnalyzer::Node* m_statsTree;
	hkMonitorStreamAnalyzer::Node* m_activeNode;
};

TConsoleDebugDisplay* CreatePerformanceDebugDisplay();
}

#endif
