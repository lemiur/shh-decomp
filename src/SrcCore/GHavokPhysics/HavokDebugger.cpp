#include "HavokDebugger.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "GPhysicsData.h"
#include "HavokPhantom.h"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "../GCore/GObjects/GO.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "StdMem_Track.h"
inline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream__m_instance.getData(); }
namespace physics
{

































































































void TVisualDebugger::BeginFrame() // FUNCTION: SHH 0x10f872a0
{
}












































































































































































































































































































































































































































































bool CheckMonitorStream() // FUNCTION: SHH 0x10f89f70
{
	static bool monitorStreamResized = false;
	if (!monitorStreamResized)
	{
		hkMonitorStream& stream = hkMonitorStream::getInstance();
		enum { MonitorBufferSize = 2 * 1024 * 1024 };
		const int bufferSize = stream.getCapacity() - stream.getStart();
		if (bufferSize < MonitorBufferSize)
			stream.resize(MonitorBufferSize);
		stream.reset();
		monitorStreamResized = true;
	}
	return true;
}














TConsoleDebugDisplayHavokPerf::TConsoleDebugDisplayHavokPerf() // FUNCTION: SHH 0x10f89fe0
	: m_statsTree(0), m_activeNode(0)
{
}

void TConsoleDebugDisplayHavokPerf::Show() // FUNCTION: SHH 0x10f8a060
{

	if (!TGO::FullFrameHasElapsed() || !CheckMonitorStream())
		static_cast<TConsoleWindow*>(m_hDbgWnd)->SetVisible(false);

}


void TConsoleDebugDisplayHavokPerf::Hide() // FUNCTION: SHH 0x10f8a0a0
{
}



































































TConsoleDebugDisplay* CreatePerformanceDebugDisplay() // FUNCTION: SHH 0x10f8a6c0
{
	return new TConsoleDebugDisplayHavokPerf;
}

// STUB: SHH 0x10f8a0b0 // TConsoleDebugDisplayHavokPerf::DrawDebugInfo needs the monitor analyzer's node traversal.
// FUNCTION: SHH 0x10f8b900 ??_ETConsoleDebugDisplayHavokPerf@physics@@UAEPAXI@Z


TConsoleDebugDisplay* CreateMemoryDebugDisplay() // FUNCTION: SHH 0x10f8a730
{
	return 0;
}

}




// FUNCTION: SHH 0x10f8bac0 ??0iterator@?$THash@PAUTCollisionRep@physics@@@@QAE@PBU1@@Z // Verify the iterator constructor and post-increment referent.
template THash<physics::TCollisionRep*>::iterator::iterator(const THash<physics::TCollisionRep*>*);
// FUNCTION: SHH 0x10f8bb10 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10f8bbe0 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAE?AU01@H@Z

template THash<physics::TCollisionRep*>::iterator& THash<physics::TCollisionRep*>::iterator::operator++();
template THash<physics::TCollisionRep*>::iterator THash<physics::TCollisionRep*>::iterator::operator++(int);

// FUNCTION: SHH 0x10f8bfb0 ??1?$TArray@UTRenderPrim@physics@@@@UAE@XZ
template TArray<physics::TRenderPrim>::~TArray();
// FUNCTION: SHH 0x10f8c0c0 ?Clear@?$TArray@UTRenderPrim@physics@@@@QAEXXZ
template void TArray<physics::TRenderPrim>::Clear();
// FUNCTION: SHH 0x10f8c160 ?OnHeapSwitch@?$TArray@UTRenderPrim@physics@@@@UAEXXZ
template void TArray<physics::TRenderPrim>::OnHeapSwitch();
// FUNCTION: SHH 0x10f8c1a0 ?OnHeapReset@?$TArray@UTRenderPrim@physics@@@@UAEXXZ
template void TArray<physics::TRenderPrim>::OnHeapReset();
// FUNCTION: SHH 0x10f8c280 ?Add@?$TArray@UTRenderPrim@physics@@@@QAEHABUTRenderPrim@physics@@@Z
template int TArray<physics::TRenderPrim>::Add(physics::TRenderPrim const&);
// FUNCTION: SHH 0x10f8c8e0 ?At@?$TArray@UTRenderPrim@physics@@@@QAEAAUTRenderPrim@physics@@H@Z
template physics::TRenderPrim& TArray<physics::TRenderPrim>::At(int);
// FUNCTION: SHH 0x10f8c9d0 ?Expand@?$TArray@UTRenderPrim@physics@@@@AAEXH@Z
template void TArray<physics::TRenderPrim>::Expand(int);
// FUNCTION: SHH 0x10f8ca70 ?MoveToNewBuffer@?$TArray@UTRenderPrim@physics@@@@AAEXXZ
template void TArray<physics::TRenderPrim>::MoveToNewBuffer();
// FUNCTION: SHH 0x10f8cd90 ?SetAllocLength@?$TArray@UTRenderPrim@physics@@@@QAEXH@Z
template void TArray<physics::TRenderPrim>::SetAllocLength(int);
// FUNCTION: SHH 0x10f8cfd0 ?Allocate@?$TArray@UTRenderPrim@physics@@@@CAPAUTRenderPrim@physics@@H@Z
template physics::TRenderPrim* TArray<physics::TRenderPrim>::Allocate(int);
// FUNCTION: SHH 0x10f8d0b0 ?Erase@?$TArray@UTRenderPrim@physics@@@@QAEXPAUTRenderPrim@physics@@0@Z
template void TArray<physics::TRenderPrim>::Erase(physics::TRenderPrim*, physics::TRenderPrim*);
// FUNCTION: SHH 0x10f8c700 ??_G?$TArray@UTRenderPrim@physics@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10f8c3f0 ??$rtti_cast@$$CBUTPhantom@physics@@@@YAPBUTPhantom@physics@@PBUTRTTI@@@Z
template const physics::TPhantom* rtti_cast<const physics::TPhantom>(const TRTTI*);

void hkVector4::sub4(const hkVector4& a) // FUNCTION: SHH 0x10f8b500
{
	m_quad.m128_f32[0] -= a.m_quad.m128_f32[0];
	m_quad.m128_f32[1] -= a.m_quad.m128_f32[1];
	m_quad.m128_f32[2] -= a.m_quad.m128_f32[2];
	m_quad.m128_f32[3] -= a.m_quad.m128_f32[3];
}
