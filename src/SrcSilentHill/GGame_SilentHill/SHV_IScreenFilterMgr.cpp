#include "SHV_IScreenFilterMgr.h"
#include "InstanceManager.h"
#include "GOTypes.h"




















INSTANCE_IMPLEMENT(IScreenFilterMgr, IObject) // FUNCTION: SHH 0x10edf3f0 // FUNCTION: SHH 0x10edf400 // FUNCTION: SHH 0x10edf410 // FUNCTION: SHH 0x10edf420 // FUNCTION: SHH 0x10edf430



IScreenFilterMgr::IScreenFilterMgr() // STUB: SHH 0x10edf470
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= MANAGERFLAG_UNK8;
	Sleep_Allow(false);
	// Pending the render ordering member at the retail PC offset.
}



IScreenFilterMgr::~IScreenFilterMgr() // FUNCTION: SHH 0x10edf500
{
}



bool IScreenFilterMgr::Init() // FUNCTION: SHH 0x10edf520
{
	bool bSuccess = true;

	bSuccess = bSuccess && Parent::Init();

	m_bActive = false;

	return bSuccess;
}



void IScreenFilterMgr::SetScreenFilter(const TRGBA& color, float time_overall_including_in_out, float time_fadein, float time_fadeout) // STUB: SHH 0x10edf570
{
	// Pending interpolation state for a new screen filter.




















}


void IScreenFilterMgr::StopScreenFilter() // FUNCTION: SHH 0x10edf710
{
	m_timeRemaining = 0.0f;
}



void IScreenFilterMgr::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10edf730
{
	Parent::Tick(params);
	m_timeRemaining -= params.elapsed;

}


void IScreenFilterMgr::RenderSetup(const TGTickParams& params) // STUB: SHH 0x10edf770
{
	// Pending fade evaluation and screen-filter drawing.































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10edfd20 ??_GIScreenFilterMgr@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee00b0 ??_G?$TScriptDefTemplate@UIScreenFilterMgr@@@@UAEPAXI@Z
// STUB: SHH 0x10edfd60
// FUNCTION: SHH 0x10edfee0
// STUB: SHH 0x10edff10
