#include "HavokDebugger.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "GPhysicsData.h"
#include "HavokPhantom.h"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../GCore/GObjects/GO.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "StdMem_Track.h"
inline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream__m_instance.getData(); }
namespace physics
{

















































































TVisualDebugger::~TVisualDebugger() // FUNCTION: SHH 0x10f87250
{

	if (m_debugger)
		m_debugger->removeReference();
	m_debugger = 0;


	if (m_physicsContext)
		m_physicsContext->removeReference();
	m_physicsContext = 0;


}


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

void PrintMonitors(hkMonitorStreamAnalyzer::Node* node, int depth, hkMonitorStreamAnalyzer::Node* activeNode, TVector2& offset, const TRectangle& rect, const TVector2& textExtent, void* hDbgWnd);

void TConsoleDebugDisplayHavokPerf::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // STUB: SHH 0x10f8a0b0 // ~hkString() inlining and getStart/getEnd temp slots differ
{
	hkMonitorStreamFrameInfo frameInfo;
	frameInfo.m_indexOfTimer0 = 0;
	frameInfo.m_indexOfTimer1 = -1;
	frameInfo.m_timerFactor0 = static_cast<float>(1000.0 / hkStopwatch::getTicksPerSecond());
	frameInfo.m_timerFactor1 = 1.0f;
	frameInfo.m_absoluteTimeCounter = hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0;

	char* frameStart = hkMonitorStream::getInstance().getStart();
	char* frameEnd = hkMonitorStream::getInstance().getEnd();

	if (!m_statsTree)
	{
		hkObjectArray<hkString> streamNames;
		streamNames.pushBack("Main");
		m_statsTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		m_activeNode = 0;
	}
	else
	{
		hkMonitorStreamAnalyzer::Node* currentTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(m_statsTree, currentTree, 0, 0, 0.8f);
		delete currentTree;
	}

	hkMonitorStream::getInstance().reset();

	if (!m_activeNode && m_statsTree && m_statsTree->m_children.getSize() > 0)
	{
		m_statsTree->m_userFlags |= 1;
		m_activeNode = m_statsTree->m_children[0];
	}

	hkMonitorStreamAnalyzer::CursorKeys keys;
	keys.m_upPressed = IStandard->base.pIF->pInput->DebugKeyState(0xc8) == 1;
	keys.m_downPressed = IStandard->base.pIF->pInput->DebugKeyState(0xd0) == 1;
	keys.m_leftPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcb) == 1;
	keys.m_rightPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcd) == 1;

	m_activeNode = hkMonitorStreamAnalyzer::navigateMonitors(keys, m_activeNode);

	TVector2 offset;
	offset.x = 0.0f;
	offset.y = 0.0f;
	PrintMonitors(m_statsTree, 0, m_activeNode, offset, rect, textExtent, m_hDbgWnd);
}



























































void CreateMemorySnapshot() // FUNCTION: SHH 0x10f8a610
{
	TString outputName("physicsmem_%s.txt", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());
	hkOstream ostr(outputName.GetBufPtr());
	hkMemory::getInstance().printStatistics(&ostr);
}


TConsoleDebugDisplay* CreatePerformanceDebugDisplay() // FUNCTION: SHH 0x10f8a6c0
{
	return new TConsoleDebugDisplayHavokPerf;
}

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

class hkProcessContext;

hkString::hkString(const char* s) // FUNCTION: SHH 0x10f8b950
{
	if (s)
	{
		setLength(strLen(s));
		memCpy(m_string.begin(), s, m_string.getSize());
	}
	else
	{
		setLength(0);
		m_string[0] = 0;
	}
}

hkString::~hkString() // FUNCTION: SHH 0x10f8ba40
{
}

// FUNCTION: SHH 0x10f8bc50 ??1?$hkArray@D@@QAE@XZ
template hkArray<char>::~hkArray();
// FUNCTION: SHH 0x10f8bc70 ?setSize@?$hkArray@D@@QAEXH@Z
template void hkArray<char>::setSize(int);
// FUNCTION: SHH 0x10f8bcf0 ??1?$hkArray@VhkVector4@@@@QAE@XZ
template hkArray<hkVector4>::~hkArray();
// FUNCTION: SHH 0x10f8bd10 ??1?$hkArray@PAVhkProcessContext@@@@QAE@XZ
template hkArray<hkProcessContext*>::~hkArray();
// FUNCTION: SHH 0x10f8bd30 ?pushBack@?$hkArray@PAVhkProcessContext@@@@QAEXABQAVhkProcessContext@@@Z
template void hkArray<hkProcessContext*>::pushBack(hkProcessContext* const&);
// FUNCTION: SHH 0x10f8c7a0 ?releaseMemory@?$hkArray@D@@IAEXXZ
template void hkArray<char>::releaseMemory();
// FUNCTION: SHH 0x10f8c800 ?releaseMemory@?$hkArray@VhkVector4@@@@IAEXXZ
template void hkArray<hkVector4>::releaseMemory();
// FUNCTION: SHH 0x10f8c870 ?releaseMemory@?$hkArray@PAVhkProcessContext@@@@IAEXXZ
template void hkArray<hkProcessContext*>::releaseMemory();

hkString::hkString(const hkString& other) // FUNCTION: SHH 0x10f8c630
{
	m_string.setSize(other.m_string.getSize());
	memCpy(m_string.begin(), other.m_string.begin(), other.m_string.getSize());
}

// FUNCTION: SHH 0x10f8cd70 ??1?$hkArray@VhkString@@@@QAE@XZ
template hkArray<hkString>::~hkArray();
// FUNCTION: SHH 0x10f8d040 ?releaseMemory@?$hkArray@VhkString@@@@IAEXXZ
template void hkArray<hkString>::releaseMemory();
// FUNCTION: SHH 0x10f8d1c0 ?swap@?$hkArray@VhkString@@@@QAEXAAV1@@Z
template void hkArray<hkString>::swap(hkArray<hkString>&);
