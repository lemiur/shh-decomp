#include "StdDynArray.hpp"
#include "SHV_IMasterCameraSilentHill.h"
#include "InstanceManager.h"
#include "SHV_CamComFocus.h"
#include "SHV_CamComBulletCamMode.h"
#include "SHV_CamComConstantBlur.h"
#include "SHV_CamComAlignedMelee.h"
#include "SHV_CamComAnchor.h"
#include "SHV_CamComAim.h"
#include "SHV_CamComNavigationSHV.h"
#include "SHV_CamComCombatSHV.h"
#include "SHV_CamComCombatFixed.h"
#include "SHV_CamComAnim.h"
#include "SHV_CamComInterpPosOverride.h"
#include "SHV_CamComPlayerOpacity.h"
#include "SHV_CamComCockpitHat.h"
#include "SHV_CamComGrapple.h"
#include "SHV_CamComUnroller.h"
#include "SHV_CamComRunBob.h"
#include "SHV_CamComConstPosFocOffset.h"
#include "SHV_CamComInvestigation.h"
#include "SHV_CamComFirstPerson.h"
#include "SHV_CamComSepulcherBossCam.h"
#include "SHV_CamComFlashlight.h"
#include "StdString.h"




























INSTANCE_IMPLEMENT(ICameraControlManagerSilentHill, ICameraControlManager) // FUNCTION: SHH 0x10d34fe0 // FUNCTION: SHH 0x10d34ff0 // FUNCTION: SHH 0x10d35000 // FUNCTION: SHH 0x10d35010 // FUNCTION: SHH 0x10d35020













ICameraControlManagerSilentHill::ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d35060
{

	m_inputSmoothing = 0.5f;
	m_bEnableTraceLineFading = false;
}




ICameraControlManagerSilentHill::~ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d350a0
{
}





void ICameraControlManagerSilentHill::Prop_SerializeControllerItems(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d350c0
{
	ICameraControlManager::Prop_SerializeControllerItems(pScriptDef);

	TCamComFocus tCamComFocus;
	TCamComBulletCamMode tCamComBulletCamMode;
	TCamComConstantBlur tCamComConstantBlur;
	TCamComAlignedMelee tCamComAlignedMelee;
	TCamComInterpPosOverride tCamComInterpPosOverride;
	TCamComPlayerOpacity tCamComPlayerOpacity;
	TCamComAnchor tCamComAnchor;
	TCamComCockpitHat tCamComCockpitHat;
	TCamComGrapple tCamComGrapple;
	TCamComUnroller tCamComUnroller;
	TCamComRunBob tCamComRunBob;
	TCamComConstPosFocOffset tCamComConstPosFocOffset;
	TCamComInvestigation tCamComInvestigation;
	TCamComNavigationSHV SHVNavigation;
	TCamComCombatSHV SHVCombat;
	TCamComAim SHVAim;
	TCamComAnim SHVAnim;
	TSHVCamComFirstPerson SHVFirstPerson;
	TSHVCamComSepulcherBossCam SHVSepulcherBossCam;
	TSHVCamComFlashlight SHVFlashlight;

	pScriptDef->Prop_Controller_Add_("Focus with blending", tCamComFocus, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Bullet Cam Mode", tCamComBulletCamMode, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Blur Camera", tCamComConstantBlur, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Aligned Melee Camera", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("_placeholder_1", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Anchor", tCamComAnchor, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Aim", SHVAim, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Navigation", SHVNavigation, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Combat", SHVCombat, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("_placeholder_2", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Anim", SHVAnim, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("InterpPosOverride", tCamComInterpPosOverride, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("PlayerOpacity", tCamComPlayerOpacity, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("CockPitHat", tCamComCockpitHat, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Grapple", tCamComGrapple, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Unroller", tCamComUnroller, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("RunBob", tCamComRunBob, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("ConstPosFocOffset", tCamComConstPosFocOffset, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Investigation", tCamComInvestigation, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV First Person", SHVFirstPerson, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Sepulcher Boss Cam", SHVSepulcherBossCam, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Flashlight", SHVFlashlight, __FILE__, __LINE__);
}

// The trait switch macros are recovered from the repeated destruction and construction sequences.
#define DESTROY_CAMERA_TRAIT(Id, Component) case Id: if (TraitDestroy.GetData()) Component::Destructor(TraitDestroy.GetData()); TraitDestroy.SetData(0, 0); break;
#define CONSTRUCT_CAMERA_TRAIT(Id, Component) case Id: TraitConstruct.SetData(Id, Component::Constructor()); ASSERT(TraitConstruct.GetData()); break;

void ICameraControlManagerSilentHill::SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10d357b0
{
	if (nTrait < 18) return ICameraControlManager::SetTrait(nTrait, Dst);
	else if (Dst.GetTrait() < 18) ICameraControlManager::SetTrait(nTrait, Dst);
	TCameraControlComponentController& TraitDestroy = Dst; switch (TraitDestroy.GetTrait()) {
	case 0: TraitDestroy.SetData(0, 0); break;
		DESTROY_CAMERA_TRAIT(0x12, TCamComFocus)
		DESTROY_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		DESTROY_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		DESTROY_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		DESTROY_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		DESTROY_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		DESTROY_CAMERA_TRAIT(0x17, TCamComAnchor)
		DESTROY_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		DESTROY_CAMERA_TRAIT(0x20, TCamComGrapple)
		DESTROY_CAMERA_TRAIT(0x21, TCamComUnroller)
		DESTROY_CAMERA_TRAIT(0x22, TCamComRunBob)
		DESTROY_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		DESTROY_CAMERA_TRAIT(0x24, TCamComInvestigation)
		DESTROY_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		DESTROY_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		DESTROY_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		DESTROY_CAMERA_TRAIT(0x18, TCamComAim)
		DESTROY_CAMERA_TRAIT(0x1c, TCamComAnim)
		DESTROY_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		DESTROY_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		DESTROY_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)
	default: TraitDestroy.SetData(0, 0); break;
	}
	TCameraControlComponentController& TraitConstruct = Dst;
	TraitConstruct.SetData(nTrait, 0);
	switch (TraitConstruct.GetTrait()) {
	case 0: TraitConstruct.SetData(0, 0); break;
		CONSTRUCT_CAMERA_TRAIT(0x12, TCamComFocus)
		CONSTRUCT_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		CONSTRUCT_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		CONSTRUCT_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		CONSTRUCT_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		CONSTRUCT_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		CONSTRUCT_CAMERA_TRAIT(0x17, TCamComAnchor)
		CONSTRUCT_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		CONSTRUCT_CAMERA_TRAIT(0x20, TCamComGrapple)
		CONSTRUCT_CAMERA_TRAIT(0x21, TCamComUnroller)
		CONSTRUCT_CAMERA_TRAIT(0x22, TCamComRunBob)
		CONSTRUCT_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		CONSTRUCT_CAMERA_TRAIT(0x24, TCamComInvestigation)
		CONSTRUCT_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		CONSTRUCT_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		CONSTRUCT_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		CONSTRUCT_CAMERA_TRAIT(0x18, TCamComAim)
		CONSTRUCT_CAMERA_TRAIT(0x1c, TCamComAnim)
		CONSTRUCT_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		CONSTRUCT_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		CONSTRUCT_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)
	default: TraitConstruct.SetData(-1, 0); break;
	}
}
#undef CONSTRUCT_CAMERA_TRAIT
#undef DESTROY_CAMERA_TRAIT
// The copy cases repeat the same assertion and typed assignment.
#define COPY_CAMERA_TRAIT(Id, Component) case Id: ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); break;
void ICameraControlManagerSilentHill::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // STUB: SHH 0x10d369d0 // R17 limit (owner ruling 2026-12-11): matched only with five code-free statements (lines 228-229) at X360 _d lines 228-229; the lone break before the first case is the one branch on X360 _d line 205; parked, since R17 allows one code-free statement per X360 code-less line
{
	if (Trait < 18) return ICameraControlManager::CopyTrait(Trait, Src, Dst);

	const TCameraControlComponentBase& CopyTraitSrc = Src;
	TCameraControlComponentController& CopyTraitDst = Dst;
	SetTrait(Trait, CopyTraitDst); switch (Trait) { break;
		COPY_CAMERA_TRAIT(0x12, TCamComFocus)
		COPY_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		COPY_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		COPY_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		COPY_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		COPY_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		COPY_CAMERA_TRAIT(0x17, TCamComAnchor)
		COPY_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		COPY_CAMERA_TRAIT(0x20, TCamComGrapple)
		COPY_CAMERA_TRAIT(0x21, TCamComUnroller)
		COPY_CAMERA_TRAIT(0x22, TCamComRunBob)
		COPY_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		COPY_CAMERA_TRAIT(0x24, TCamComInvestigation)
		COPY_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		COPY_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		COPY_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		COPY_CAMERA_TRAIT(0x18, TCamComAim)
		COPY_CAMERA_TRAIT(0x1c, TCamComAnim)
		COPY_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		COPY_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		COPY_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)


	}
}

#undef COPY_CAMERA_TRAIT
// Each component supplies its serialized name through XML_GetName.
#define READ_CAMERA_COMPONENT(Component) if (StrICmp(name, Component::XML_GetName()) == 0) { TCameraControlComponentBase* pComponent = new Component; pComponent->XML_Serialize(f); return pComponent; }
TCameraControlComponentBase* ICameraControlManagerSilentHill::SetupInstanceController(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10d372a0
{
	TCameraControlComponentBase* pComponent = ICameraControlManager::SetupInstanceController(f, name);
	if (pComponent) return pComponent;

	READ_CAMERA_COMPONENT(TCamComFocus)
	READ_CAMERA_COMPONENT(TCamComBulletCamMode)

	READ_CAMERA_COMPONENT(TCamComConstantBlur)
	READ_CAMERA_COMPONENT(TCamComAlignedMelee)
	READ_CAMERA_COMPONENT(TCamComInterpPosOverride)
	READ_CAMERA_COMPONENT(TCamComPlayerOpacity)
	READ_CAMERA_COMPONENT(TCamComAnchor)
	READ_CAMERA_COMPONENT(TCamComCockpitHat)
	READ_CAMERA_COMPONENT(TCamComGrapple)
	READ_CAMERA_COMPONENT(TCamComUnroller)
	READ_CAMERA_COMPONENT(TCamComRunBob)
	READ_CAMERA_COMPONENT(TCamComConstPosFocOffset)
	READ_CAMERA_COMPONENT(TCamComNavigationSHV)
	READ_CAMERA_COMPONENT(TCamComCombatSHV)
	READ_CAMERA_COMPONENT(TCamComCombatFixed)
	READ_CAMERA_COMPONENT(TCamComInvestigation)
	READ_CAMERA_COMPONENT(TCamComAim)
	READ_CAMERA_COMPONENT(TCamComAnim)
	READ_CAMERA_COMPONENT(TSHVCamComFirstPerson)
	READ_CAMERA_COMPONENT(TSHVCamComSepulcherBossCam)
	READ_CAMERA_COMPONENT(TSHVCamComFlashlight)

	return 0;
}
#undef READ_CAMERA_COMPONENT




void ICameraControlManagerSilentHill::AddDefaultCameras() // FUNCTION: SHH 0x10d37ec0
{
	ICameraControlManager::AddDefaultCameras();
	TriggerDefaultCamera("Navigation", false, true);
	SetDefaultCamera(FindDefaultCamera("Navigation"));
}



















void ICameraControlManagerSilentHill::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d37f00
{
	switch (eEvent)
	{
	case MAPEVENT_Unload:








		SendTrigger(FindDefaultCamera("Navigation"), true);
		TriggerDefaultCamera("Navigation", false, true);
		break;
	}

	ICameraControlManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}




// FUNCTION: SHH 0x10d38ca0 ??_GICameraControlManagerSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10d38ce0 ??1TCamComBulletCamMode@@UAE@XZ // The destructor needs emission from controller property registration.
// FUNCTION: SHH 0x10d38d70 ??4TCamComFocus@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d38ed0 ??4TCamComBulletCamMode@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d390a0 ??4TCamComConstantBlur@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39130 ??4TCamComAlignedMelee@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39440 ??4TCamComCockpitHat@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39620 ??4TCamComGrapple@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39810 ??4TCamComRunBob@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39880 ??4TCamComConstPosFocOffset@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39970 ??4TCamComInvestigation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d39c50 ??4TCamComNavigationSHV@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3a0b0 ??4TCamComCombatSHV@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3a4f0 ??4TCamComCombatFixed@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3a680 ??4TCamComAim@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3a890 ??4TCamComAnim@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3a9e0 ??4TSHVCamComFirstPerson@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3aa80 ??4TSHVCamComSepulcherBossCam@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3ab70 ??4TCameraControlComponentBase@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3aba0 ?Constructor@?$TControllerItemInterface@UTCamComAim@@@@SAPAUTCamComAim@@XZ
template TCamComAim* TControllerItemInterface<TCamComAim>::Constructor();
// FUNCTION: SHH 0x10d3ac30 ?Destructor@?$TControllerItemInterface@UTCamComAim@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComAim>::Destructor(void*);
// FUNCTION: SHH 0x10d3ac80 ?Constructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAUTCamComAnim@@XZ
template TCamComAnim* TControllerItemInterface<TCamComAnim>::Constructor();
// FUNCTION: SHH 0x10d3ad10 ?Destructor@?$TControllerItemInterface@UTCamComAnim@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComAnim>::Destructor(void*);
// FUNCTION: SHH 0x10d3ad60 ?Constructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAUTCamComBulletCamMode@@XZ
template TCamComBulletCamMode* TControllerItemInterface<TCamComBulletCamMode>::Constructor();
// FUNCTION: SHH 0x10d3adf0 ?Destructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComBulletCamMode>::Destructor(void*);
// FUNCTION: SHH 0x10d3ae40 ?Constructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAUTCamComConstantBlur@@XZ
template TCamComConstantBlur* TControllerItemInterface<TCamComConstantBlur>::Constructor();
// FUNCTION: SHH 0x10d3aed0 ?Destructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstantBlur>::Destructor(void*);
// FUNCTION: SHH 0x10d3af20 ?Constructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAUTCamComAlignedMelee@@XZ
template TCamComAlignedMelee* TControllerItemInterface<TCamComAlignedMelee>::Constructor();
// FUNCTION: SHH 0x10d3afb0 ?Destructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComAlignedMelee>::Destructor(void*);
// FUNCTION: SHH 0x10d3b000 ?Constructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAUTCamComFocus@@XZ
template TCamComFocus* TControllerItemInterface<TCamComFocus>::Constructor();
// FUNCTION: SHH 0x10d3b090 ?Destructor@?$TControllerItemInterface@UTCamComFocus@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComFocus>::Destructor(void*);
// FUNCTION: SHH 0x10d3b0e0 ?Constructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAUTCamComInterpPosOverride@@XZ
template TCamComInterpPosOverride* TControllerItemInterface<TCamComInterpPosOverride>::Constructor();
// FUNCTION: SHH 0x10d3b170 ?Destructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComInterpPosOverride>::Destructor(void*);
// FUNCTION: SHH 0x10d3b1c0 ?Constructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAUTCamComPlayerOpacity@@XZ
template TCamComPlayerOpacity* TControllerItemInterface<TCamComPlayerOpacity>::Constructor();
// FUNCTION: SHH 0x10d3b250 ?Destructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComPlayerOpacity>::Destructor(void*);
// FUNCTION: SHH 0x10d3b2a0 ?Constructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAUTCamComAnchor@@XZ
template TCamComAnchor* TControllerItemInterface<TCamComAnchor>::Constructor();
// FUNCTION: SHH 0x10d3b330 ?Destructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComAnchor>::Destructor(void*);
// FUNCTION: SHH 0x10d3b380 ?Constructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAUTCamComNavigationSHV@@XZ
template TCamComNavigationSHV* TControllerItemInterface<TCamComNavigationSHV>::Constructor();
// FUNCTION: SHH 0x10d3b410 ?Destructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComNavigationSHV>::Destructor(void*);
// FUNCTION: SHH 0x10d3b460 ?Constructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAUTCamComCombatSHV@@XZ
template TCamComCombatSHV* TControllerItemInterface<TCamComCombatSHV>::Constructor();
// FUNCTION: SHH 0x10d3b4f0 ?Destructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComCombatSHV>::Destructor(void*);
// FUNCTION: SHH 0x10d3b540 ?Constructor@?$TControllerItemInterface@UTCamComCombatFixed@@@@SAPAUTCamComCombatFixed@@XZ
template TCamComCombatFixed* TControllerItemInterface<TCamComCombatFixed>::Constructor();
// FUNCTION: SHH 0x10d3b5d0 ?Constructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAUTCamComCockpitHat@@XZ
template TCamComCockpitHat* TControllerItemInterface<TCamComCockpitHat>::Constructor();
// FUNCTION: SHH 0x10d3b660 ?Destructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComCockpitHat>::Destructor(void*);
// FUNCTION: SHH 0x10d3b6b0 ?Constructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAUTCamComGrapple@@XZ
template TCamComGrapple* TControllerItemInterface<TCamComGrapple>::Constructor();
// FUNCTION: SHH 0x10d3b740 ?Destructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComGrapple>::Destructor(void*);
// FUNCTION: SHH 0x10d3b790 ?Constructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAUTCamComUnroller@@XZ
template TCamComUnroller* TControllerItemInterface<TCamComUnroller>::Constructor();
// FUNCTION: SHH 0x10d3b820 ?Destructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComUnroller>::Destructor(void*);
// FUNCTION: SHH 0x10d3b870 ?Constructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAUTCamComRunBob@@XZ
template TCamComRunBob* TControllerItemInterface<TCamComRunBob>::Constructor();
// FUNCTION: SHH 0x10d3b900 ?Destructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComRunBob>::Destructor(void*);
// FUNCTION: SHH 0x10d3b950 ?Constructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAUTCamComConstPosFocOffset@@XZ
template TCamComConstPosFocOffset* TControllerItemInterface<TCamComConstPosFocOffset>::Constructor();
// FUNCTION: SHH 0x10d3b9e0 ?Destructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstPosFocOffset>::Destructor(void*);
// FUNCTION: SHH 0x10d3ba30 ?Constructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAUTCamComInvestigation@@XZ
template TCamComInvestigation* TControllerItemInterface<TCamComInvestigation>::Constructor();
// FUNCTION: SHH 0x10d3bac0 ?Destructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComInvestigation>::Destructor(void*);
// FUNCTION: SHH 0x10d3bb10 ?Constructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAUTSHVCamComFirstPerson@@XZ
template TSHVCamComFirstPerson* TControllerItemInterface<TSHVCamComFirstPerson>::Constructor();
// FUNCTION: SHH 0x10d3bba0 ?Destructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAXPAX@Z
template void TControllerItemInterface<TSHVCamComFirstPerson>::Destructor(void*);
// FUNCTION: SHH 0x10d3bbf0 ?Constructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAUTSHVCamComSepulcherBossCam@@XZ
template TSHVCamComSepulcherBossCam* TControllerItemInterface<TSHVCamComSepulcherBossCam>::Constructor();
// FUNCTION: SHH 0x10d3bc80 ?Destructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAXPAX@Z
template void TControllerItemInterface<TSHVCamComSepulcherBossCam>::Destructor(void*);
// FUNCTION: SHH 0x10d3bcd0 ?Constructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAUTSHVCamComFlashlight@@XZ
template TSHVCamComFlashlight* TControllerItemInterface<TSHVCamComFlashlight>::Constructor();
// FUNCTION: SHH 0x10d3bd60 ?Destructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAXPAX@Z
template void TControllerItemInterface<TSHVCamComFlashlight>::Destructor(void*);
// FUNCTION: SHH 0x10d3bdb0 ??4?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComAim::TSHVCamComAimPath>& TArray<TCamComAim::TSHVCamComAimPath>::operator=(TArray<TCamComAim::TSHVCamComAimPath> const&);
// FUNCTION: SHH 0x10d3be90 ??4?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComAim::TSHVCamComAimWaypoint>& TArray<TCamComAim::TSHVCamComAimWaypoint>::operator=(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10d3bf70 ??4?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComAnim::TCameraAnim>& TArray<TCamComAnim::TCameraAnim>::operator=(TArray<TCamComAnim::TCameraAnim> const&);
// FUNCTION: SHH 0x10d3c050 ??4?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComBulletCamMode::TDeathCamPos*>& TArray<TCamComBulletCamMode::TDeathCamPos*>::operator=(TArray<TCamComBulletCamMode::TDeathCamPos*> const&);
// FUNCTION: SHH 0x10d3c130 ??4?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComNavigationSHV::TCameraMode>& TArray<TCamComNavigationSHV::TCameraMode>::operator=(TArray<TCamComNavigationSHV::TCameraMode> const&);
// FUNCTION: SHH 0x10d3c210 ??4?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint> const&);
// FUNCTION: SHH 0x10d3c2f0 ??4?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPathSet> const&);
// FUNCTION: SHH 0x10d3c3d0 ??4?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComCombatPath>& TArray<TCamComCombatSHV::TSHVCamComCombatPath>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPath> const&);
// FUNCTION: SHH 0x10d3c4b0 ??4?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TCombatTarget>& TArray<TCamComCombatSHV::TCombatTarget>::operator=(TArray<TCamComCombatSHV::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3c590 ??4?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>& TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::operator=(TArray<TCamComCombatFixed::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d3c670 ??4?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatFixed::TCombatTarget>& TArray<TCamComCombatFixed::TCombatTarget>::operator=(TArray<TCamComCombatFixed::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3c750 ??4?$TArray@UTBehavior@TCamComGrapple@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3c830 ?PropConstructor@?$TControllerItemInterface@UTCamComAim@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComAim>::PropConstructor();
// FUNCTION: SHH 0x10d3c850 ?PropConstructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComAnim>::PropConstructor();
// FUNCTION: SHH 0x10d3c870 ?PropConstructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComBulletCamMode>::PropConstructor();
// FUNCTION: SHH 0x10d3c890 ?PropConstructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstantBlur>::PropConstructor();
// FUNCTION: SHH 0x10d3c8b0 ?PropConstructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComAlignedMelee>::PropConstructor();
// FUNCTION: SHH 0x10d3c8d0 ?PropConstructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComFocus>::PropConstructor();
// FUNCTION: SHH 0x10d3c8f0 ?PropConstructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComInterpPosOverride>::PropConstructor();
// FUNCTION: SHH 0x10d3c910 ?PropConstructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComPlayerOpacity>::PropConstructor();
// FUNCTION: SHH 0x10d3c930 ?PropConstructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComAnchor>::PropConstructor();
// FUNCTION: SHH 0x10d3c950 ?PropConstructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComNavigationSHV>::PropConstructor();
// FUNCTION: SHH 0x10d3c970 ?PropConstructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComCombatSHV>::PropConstructor();
// FUNCTION: SHH 0x10d3c990 ?PropConstructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComCockpitHat>::PropConstructor();
// FUNCTION: SHH 0x10d3c9b0 ?PropConstructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComGrapple>::PropConstructor();
// FUNCTION: SHH 0x10d3c9d0 ?PropConstructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComUnroller>::PropConstructor();
// FUNCTION: SHH 0x10d3c9f0 ?PropConstructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComRunBob>::PropConstructor();
// FUNCTION: SHH 0x10d3ca10 ?PropConstructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstPosFocOffset>::PropConstructor();
// FUNCTION: SHH 0x10d3ca30 ?PropConstructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComInvestigation>::PropConstructor();
// FUNCTION: SHH 0x10d3ca50 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAXXZ
template void* TControllerItemInterface<TSHVCamComFirstPerson>::PropConstructor();
// FUNCTION: SHH 0x10d3ca70 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAXXZ
template void* TControllerItemInterface<TSHVCamComSepulcherBossCam>::PropConstructor();
// FUNCTION: SHH 0x10d3ca90 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAXXZ
template void* TControllerItemInterface<TSHVCamComFlashlight>::PropConstructor();
// FUNCTION: SHH 0x10d3cab0 ?Reset@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXXZ
template void TArray<TCamComAim::TSHVCamComAimPath>::Reset();
// FUNCTION: SHH 0x10d3cb70 ?Add@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXABU1@@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::Add(TArray<TCamComAim::TSHVCamComAimPath> const&);
// FUNCTION: SHH 0x10d3cc00 ?Reset@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXXZ
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Reset();
// FUNCTION: SHH 0x10d3ccc0 ?Reset@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXXZ
template void TArray<TCamComAnim::TCameraAnim>::Reset();
// FUNCTION: SHH 0x10d3cd80 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXABU1@@Z
template void TArray<TCamComAnim::TCameraAnim>::Add(TArray<TCamComAnim::TCameraAnim> const&);
// FUNCTION: SHH 0x10d3ce10 ?Reset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXXZ
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Reset();
// FUNCTION: SHH 0x10d3cec0 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXABU1@@Z
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Add(TArray<TCamComBulletCamMode::TDeathCamPos*> const&);
// FUNCTION: SHH 0x10d3cf50 ?Reset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::Reset();
// FUNCTION: SHH 0x10d3d010 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXABU1@@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Add(TArray<TCamComNavigationSHV::TCameraMode> const&);
// FUNCTION: SHH 0x10d3d0a0 ?Reset@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Reset();
// FUNCTION: SHH 0x10d3d160 ?Add@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint> const&);
// FUNCTION: SHH 0x10d3d1f0 ?Reset@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Reset();
// FUNCTION: SHH 0x10d3d2b0 ?Add@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPathSet> const&);
// FUNCTION: SHH 0x10d3d340 ?Reset@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Reset();
// FUNCTION: SHH 0x10d3d400 ?Add@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPath> const&);
// FUNCTION: SHH 0x10d3d490 ?Reset@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TCombatTarget>::Reset();
// FUNCTION: SHH 0x10d3d570 ?Add@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::Add(TArray<TCamComCombatSHV::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3d600 ?Reset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXXZ
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Reset();
// FUNCTION: SHH 0x10d3d6c0 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXABU1@@Z
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Add(TArray<TCamComCombatFixed::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d3d750 ?Reset@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXXZ
template void TArray<TCamComCombatFixed::TCombatTarget>::Reset();
// FUNCTION: SHH 0x10d3d810 ?Add@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXABU1@@Z
template void TArray<TCamComCombatFixed::TCombatTarget>::Add(TArray<TCamComCombatFixed::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3d8a0 ?Reset@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXXZ
// FUNCTION: SHH 0x10d3d970 ?Add@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10d3da00 ??$Add@PBUTSHVCamComAimPath@TCamComAim@@@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXPBUTSHVCamComAimPath@TCamComAim@@0@Z
template void TArray<TCamComAim::TSHVCamComAimPath>::Add<TCamComAim::TSHVCamComAimPath const*>(TCamComAim::TSHVCamComAimPath const*, TCamComAim::TSHVCamComAimPath const*);
// FUNCTION: SHH 0x10d3da40 ??$Add@PBUTCameraAnim@TCamComAnim@@@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPBUTCameraAnim@TCamComAnim@@0@Z
template void TArray<TCamComAnim::TCameraAnim>::Add<TCamComAnim::TCameraAnim const*>(TCamComAnim::TCameraAnim const*, TCamComAnim::TCameraAnim const*);
// FUNCTION: SHH 0x10d3da80 ??$Add@PBQAUTDeathCamPos@TCamComBulletCamMode@@@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPBQAUTDeathCamPos@TCamComBulletCamMode@@0@Z
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Add<TCamComBulletCamMode::TDeathCamPos* const*>(TCamComBulletCamMode::TDeathCamPos* const*, TCamComBulletCamMode::TDeathCamPos* const*);
// FUNCTION: SHH 0x10d3dac0 ??$Add@PBUTCameraMode@TCamComNavigationSHV@@@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPBUTCameraMode@TCamComNavigationSHV@@0@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Add<TCamComNavigationSHV::TCameraMode const*>(TCamComNavigationSHV::TCameraMode const*, TCamComNavigationSHV::TCameraMode const*);
// FUNCTION: SHH 0x10d3db00 ??$Add@PBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add<TCamComCombatSHV::TSHVCamComCombatWaypoint const*>(TCamComCombatSHV::TSHVCamComCombatWaypoint const*, TCamComCombatSHV::TSHVCamComCombatWaypoint const*);
// FUNCTION: SHH 0x10d3db40 ??$Add@PBUTSHVCamComCombatPathSet@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add<TCamComCombatSHV::TSHVCamComCombatPathSet const*>(TCamComCombatSHV::TSHVCamComCombatPathSet const*, TCamComCombatSHV::TSHVCamComCombatPathSet const*);
// FUNCTION: SHH 0x10d3db80 ??$Add@PBUTSHVCamComCombatPath@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add<TCamComCombatSHV::TSHVCamComCombatPath const*>(TCamComCombatSHV::TSHVCamComCombatPath const*, TCamComCombatSHV::TSHVCamComCombatPath const*);
// FUNCTION: SHH 0x10d3dbc0 ??$Add@PBUTCombatTarget@TCamComCombatSHV@@@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXPBUTCombatTarget@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::Add<TCamComCombatSHV::TCombatTarget const*>(TCamComCombatSHV::TCombatTarget const*, TCamComCombatSHV::TCombatTarget const*);
// FUNCTION: SHH 0x10d3dc00 ??$Add@PBUTCombatTargetSequenceCategory@TCamComCombatFixed@@@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXPBUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Add<TCamComCombatFixed::TCombatTargetSequenceCategory const*>(TCamComCombatFixed::TCombatTargetSequenceCategory const*, TCamComCombatFixed::TCombatTargetSequenceCategory const*);
// FUNCTION: SHH 0x10d3dc40 ??$Add@PBUTCombatTarget@TCamComCombatFixed@@@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXPBUTCombatTarget@TCamComCombatFixed@@0@Z
template void TArray<TCamComCombatFixed::TCombatTarget>::Add<TCamComCombatFixed::TCombatTarget const*>(TCamComCombatFixed::TCombatTarget const*, TCamComCombatFixed::TCombatTarget const*);
// FUNCTION: SHH 0x10d3dc80 ??$Add@PBUTBehavior@TCamComGrapple@@@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXPBUTBehavior@TCamComGrapple@@0@Z
// FUNCTION: SHH 0x10d3f0c0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlManagerSilentHill>::CreateInstance();
// FUNCTION: SHH 0x10d3f240 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICameraControlManagerSilentHill>::GetTypeInfo();
// FUNCTION: SHH 0x10d3f270 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlManagerSilentHill>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d3f410 ??_E?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d3dcc0 ??$Prop_Controller_Add__@UTCamComFocus@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFocus@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3ddc0 ??$Prop_Controller_Add__@UTCamComBulletCamMode@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComBulletCamMode@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3dec0 ??$Prop_Controller_Add__@UTCamComConstantBlur@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstantBlur@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3dfc0 ??$Prop_Controller_Add__@UTCamComAlignedMelee@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAlignedMelee@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e0c0 ??$Prop_Controller_Add__@UTCamComAnchor@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnchor@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e1c0 ??$Prop_Controller_Add__@UTCamComAim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAim@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e2c0 ??$Prop_Controller_Add__@UTCamComNavigationSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComNavigationSHV@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e3c0 ??$Prop_Controller_Add__@UTCamComCombatSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCombatSHV@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e4c0 ??$Prop_Controller_Add__@UTCamComAnim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnim@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e5c0 ??$Prop_Controller_Add__@UTCamComInterpPosOverride@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComInterpPosOverride@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e6c0 ??$Prop_Controller_Add__@UTCamComPlayerOpacity@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPlayerOpacity@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e7c0 ??$Prop_Controller_Add__@UTCamComCockpitHat@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCockpitHat@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e8c0 ??$Prop_Controller_Add__@UTCamComGrapple@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComGrapple@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3e9c0 ??$Prop_Controller_Add__@UTCamComUnroller@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComUnroller@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3eac0 ??$Prop_Controller_Add__@UTCamComRunBob@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComRunBob@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3ebc0 ??$Prop_Controller_Add__@UTCamComConstPosFocOffset@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstPosFocOffset@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3ecc0 ??$Prop_Controller_Add__@UTCamComInvestigation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComInvestigation@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3edc0 ??$Prop_Controller_Add__@UTSHVCamComFirstPerson@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3eec0 ??$Prop_Controller_Add__@UTSHVCamComSepulcherBossCam@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComSepulcherBossCam@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10d3efc0 ??$Prop_Controller_Add__@UTSHVCamComFlashlight@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComFlashlight@@P6APAXXZP6AXPAX@Z0H@Z
