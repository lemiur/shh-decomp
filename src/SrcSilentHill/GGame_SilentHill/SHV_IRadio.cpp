#include "SHV_IRadio.h"
#include "InstanceManager.h"




































INSTANCE_IMPLEMENT(ISilentHillRadioControl, IEntity) // FUNCTION: SHH 0x10dd75c0 // FUNCTION: SHH 0x10dd75d0 // FUNCTION: SHH 0x10dd75e0 // FUNCTION: SHH 0x10dd75f0 // FUNCTION: SHH 0x10dd7600

ISilentHillRadioControl::ISilentHillRadioControl() // FUNCTION: SHH 0x10dd7640
{

}

bool ISilentHillRadioControl::Init() // FUNCTION: SHH 0x10dd7660
{
	if (!Parent::Init())
		return false;

	return true;
}

void ISilentHillRadioControl::Trigger() // FUNCTION: SHH 0x10dd7680
{
	Parent::Trigger();
	UnGhost();
}

void ISilentHillRadioControl::UnTrigger() // FUNCTION: SHH 0x10dd76b0
{
	Parent::UnTrigger();
	UnGhost();
}




INSTANCE_IMPLEMENT(ISilentHillRadio, IEntity) // FUNCTION: SHH 0x10dd76e0 // FUNCTION: SHH 0x10dd76f0 // FUNCTION: SHH 0x10dd7700 // FUNCTION: SHH 0x10dd7710 // FUNCTION: SHH 0x10dd7720




ISilentHillRadio::ISilentHillRadio() : m_countdownUntilNextPoll(0.25f), m_currentVolume(0.0f), m_bInitialized(false) // FUNCTION: SHH 0x10dd7760
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_SINGLETON;
}

ISilentHillRadio::~ISilentHillRadio() // FUNCTION: SHH 0x10dd7800
{

}









bool ISilentHillRadio::Init() // FUNCTION: SHH 0x10dd7860
{
	if (!Parent::Init())
		return false;

	if (m_bInitialized)
		return true;

	m_radioSound.Set3D(false);
	m_radioSound.Init("static_lp");
	m_bInitialized = true;

	return true;

}

void ISilentHillRadio::Tick(const TGTickParams& params) // STUB: SHH 0x10dd7910
{
	// Pending the nightmare-character and radio-control query helpers.








































}

bool ISilentHillRadio::CheckRadioVariable() const // STUB: SHH 0x10dd7c60
{
	// Pending the radio script-variable lookup.
	return false;







}

void ISilentHillRadio::GetNearbyNightmareCharacterList(TArray<IInstancePtr<IObject> >& dNightmareCharacterList) const // STUB: SHH 0x10dd7e20
{
	// Pending the instance query and nightmare-character filter.

















}

void ISilentHillRadio::GetNearbyRadioControlList(TArray<IInstancePtr<IObject> >& dRadioControlList) const // STUB: SHH 0x10dd7fd0
{
	// Pending the instance query and radio-control filter.













}

float ISilentHillRadio::GetVolumeIntensity(const TArray<IInstancePtr<IObject> >& dMonsterList) const // STUB: SHH 0x10dd8150
{
	// Pending the distance and volume calculations.
	return 0.0f;

















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd8730 ??_EISilentHillRadioControl@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8890 ??_GISilentHillRadio@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8c20 ??_E?$TScriptDefTemplate@UISilentHillRadioControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8fc0 ??_E?$TScriptDefTemplate@UISilentHillRadio@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dd88d0
// FUNCTION: SHH 0x10dd8a50
// FUNCTION: SHH 0x10dd8a80
// FUNCTION: SHH 0x10dd8c70
// FUNCTION: SHH 0x10dd8df0
// FUNCTION: SHH 0x10dd8e20
