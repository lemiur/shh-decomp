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

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
class hkpPhysicsContext : public hkReferencedObject {};
class hkVisualDebugger : public hkReferencedObject {};

template <class T> class hkThreadLocalData;

class hkMonitorStreamAnalyzer
{
public:
	struct Node;
};

class hkMonitorStream
{
public:
	static hkMonitorStream& getInstance();
	void __cdecl reset();
	void __cdecl resize(int newSize);
	char* getStart() { return m_start; }
	char* getCapacity() { return m_capacity; }

	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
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
