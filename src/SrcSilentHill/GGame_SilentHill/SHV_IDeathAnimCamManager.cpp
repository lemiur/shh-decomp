#include "SHV_IDeathAnimCamManager.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"











INSTANCE_IMPLEMENT(IDeathCamAnimManager, IObject) // FUNCTION: SHH 0x10d32c90 // FUNCTION: SHH 0x10d32ca0 // FUNCTION: SHH 0x10d32cb0 // FUNCTION: SHH 0x10d32cc0 // FUNCTION: SHH 0x10d32cd0



IDeathCamAnimManager::IDeathCamAnimManager() : m_bInitialized(false) // FUNCTION: SHH 0x10d32d10
{
	managerFlags |= MANAGERFLAG_SINGLETON;

}



IDeathCamAnimManager::~IDeathCamAnimManager() // FUNCTION: SHH 0x10d32d90
{
	for (TDeathCamSpecification** pCamera = m_dDeathCams.Begin(); pCamera != m_dDeathCams.End(); ++pCamera)
	{
		delete *pCamera;
	}
	m_dDeathCams.Clear();
}












































void TDeathCamSpecification::AddCamera(const char* pszCameraCinName) // FUNCTION: SHH 0x10d33040
{
	m_dAvailableCameras.Add(TAvailableCamera(pszCameraCinName));
}

// FUNCTION: SHH 0x10d34410 ??0?$TArray@PAUTDeathCamSpecification@@@@QAE@XZ
// FUNCTION: SHH 0x10d34490 ??1?$TArray@PAUTDeathCamSpecification@@@@UAE@XZ
// FUNCTION: SHH 0x10d34580 ?Clear@?$TArray@PAUTDeathCamSpecification@@@@QAEXXZ
// FUNCTION: SHH 0x10d34600 ?OnHeapSwitch@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34640 ?OnHeapReset@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34700 ??_E?$TArray@PAUTDeathCamSpecification@@@@UAEPAXI@Z

template TArray<TDeathCamSpecification*>::TArray();
template TArray<TDeathCamSpecification*>::~TArray();
template void TArray<TDeathCamSpecification*>::Clear();
template void TArray<TDeathCamSpecification*>::OnHeapSwitch();
template void TArray<TDeathCamSpecification*>::OnHeapReset();

// STUB: SHH 0x10d32e70 ?Init@IDeathCamAnimManager@@UAE_NXZ // Recover the camera table and animation loader.
// STUB: SHH 0x10d33070 ?IsObscured@TAvailableCamera@TDeathCamSpecification@@QAE_NPAUICharacter@@@Z // Recover the camera collision and visibility tests.
// STUB: SHH 0x10d339d0 ?Play@TDeathCamSpecification@@QAE_NPAUICharacter@@@Z // Recover selection of an unobscured camera.
TIDString L_GetAnimNameFromCharacter(ICharacter* lpCharacter) // FUNCTION: SHH 0x10d33af0
{
	return TIDStringLiteral(lpCharacter->m_script->GetPrimarySequence()->GetAnimName());
}
// STUB: SHH 0x10d33b40 ?PlayAppropriateCam@IDeathCamAnimManager@@QAE_NPAUICharacter@@@Z // Recover the death animation dispatch.
// FUNCTION: SHH 0x10d34160 ?GetTypeInfo@IDeathCamAnimManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34190 ?IsTypeOf@IDeathCamAnimManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10d34210 ?GetParentTypeInfo@IDeathCamAnimManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34240 ?GetTypeName@IDeathCamAnimManager@@UAEPBDXZ
// FUNCTION: SHH 0x10d34260 ?IsEditorType@IDeathCamAnimManager@@UBE_NXZ
// FUNCTION: SHH 0x10d34270 ??_EIDeathCamAnimManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d342b0 ?Add@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEHABUTAvailableCamera@TDeathCamSpecification@@@Z
// FUNCTION: SHH 0x10d34740 ?Expand@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@AAEXH@Z
// FUNCTION: SHH 0x10d347e0 ?MoveToNewBuffer@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@AAEXXZ
// FUNCTION: SHH 0x10d348c0 ?SetAllocLength@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEXH@Z
// FUNCTION: SHH 0x10d34af0 ?Allocate@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@CAPAUTAvailableCamera@TDeathCamSpecification@@H@Z
// FUNCTION: SHH 0x10d34b40 ?Erase@?$TArray@UTAvailableCamera@TDeathCamSpecification@@@@QAEXPAUTAvailableCamera@TDeathCamSpecification@@0@Z
// FUNCTION: SHH 0x10d34c40 ?CreateInstance@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d34dc0 ?GetTypeInfo@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d34df0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDeathCamAnimManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d34f90 ??_E?$TScriptDefTemplate@UIDeathCamAnimManager@@@@UAEPAXI@Z

template int TArray<TDeathCamSpecification::TAvailableCamera>::Add(const TDeathCamSpecification::TAvailableCamera&);
template void TArray<TDeathCamSpecification::TAvailableCamera>::Expand(int);
template void TArray<TDeathCamSpecification::TAvailableCamera>::MoveToNewBuffer();
template void TArray<TDeathCamSpecification::TAvailableCamera>::SetAllocLength(int);
template TDeathCamSpecification::TAvailableCamera* TArray<TDeathCamSpecification::TAvailableCamera>::Allocate(int);
template void TArray<TDeathCamSpecification::TAvailableCamera>::Erase(TDeathCamSpecification::TAvailableCamera*, TDeathCamSpecification::TAvailableCamera*);
