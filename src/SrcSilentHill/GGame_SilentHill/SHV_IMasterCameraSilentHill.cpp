#include "CameraPriorityNames.h"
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
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
























INSTANCE_IMPLEMENT(ICameraControlManagerSilentHill, ICameraControlManager) // FUNCTION: SHH 0x10d34fe0 // FUNCTION: SHH 0x10d34ff0 // FUNCTION: SHH 0x10d35000 // FUNCTION: SHH 0x10d35010 // FUNCTION: SHH 0x10d35020











// Follows the camera input more directly than the base class, and does not fade out objects that stand between
// the camera and the player.
ICameraControlManagerSilentHill::ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d35060
{

	m_inputSmoothing = 0.5f;
	m_bEnableTraceLineFading = false;
}



// Nothing to release beyond the members.
ICameraControlManagerSilentHill::~ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d350a0
{
}



// Adds the game's own camera components to the list the editor offers. The two placeholders keep each entry's
// position equal to its component id.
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
// Replaces the component in Dst with a new one of type nTrait. Types below 18 are left to the base class.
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
#define COPY_CAMERA_TRAIT(Id, Component) case Id: { ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); } break;
void ICameraControlManagerSilentHill::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10d369d0
{
	if (Trait < 18) return ICameraControlManager::CopyTrait(Trait, Src, Dst);
	// R36: the original has a lone break before the first case (X360 _d line 205 holds its one branch).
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



// Loads the default cameras, then triggers the Navigation camera and makes it the default one.
void ICameraControlManagerSilentHill::AddDefaultCameras() // FUNCTION: SHH 0x10d37ec0
{
	ICameraControlManager::AddDefaultCameras();
	TriggerDefaultCamera("Navigation", false, true);
	SetDefaultCamera(FindDefaultCamera("Navigation"));
}


















// When a map unloads, untriggers the Navigation camera and triggers it again, so that it starts afresh.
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

// FUNCTION: SHH 0x10d3ac30 ?Destructor@?$TControllerItemInterface@UTCamComAim@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3ac80 ?Constructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAUTCamComAnim@@XZ

// FUNCTION: SHH 0x10d3ad10 ?Destructor@?$TControllerItemInterface@UTCamComAnim@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3ad60 ?Constructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAUTCamComBulletCamMode@@XZ

// FUNCTION: SHH 0x10d3adf0 ?Destructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3ae40 ?Constructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAUTCamComConstantBlur@@XZ

// FUNCTION: SHH 0x10d3aed0 ?Destructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3af20 ?Constructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAUTCamComAlignedMelee@@XZ

// FUNCTION: SHH 0x10d3afb0 ?Destructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b000 ?Constructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAUTCamComFocus@@XZ

// FUNCTION: SHH 0x10d3b090 ?Destructor@?$TControllerItemInterface@UTCamComFocus@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b0e0 ?Constructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAUTCamComInterpPosOverride@@XZ

// FUNCTION: SHH 0x10d3b170 ?Destructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b1c0 ?Constructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAUTCamComPlayerOpacity@@XZ

// FUNCTION: SHH 0x10d3b250 ?Destructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b2a0 ?Constructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAUTCamComAnchor@@XZ

// FUNCTION: SHH 0x10d3b330 ?Destructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b380 ?Constructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAUTCamComNavigationSHV@@XZ

// FUNCTION: SHH 0x10d3b410 ?Destructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b460 ?Constructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAUTCamComCombatSHV@@XZ

// FUNCTION: SHH 0x10d3b4f0 ?Destructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b540 ?Constructor@?$TControllerItemInterface@UTCamComCombatFixed@@@@SAPAUTCamComCombatFixed@@XZ

// FUNCTION: SHH 0x10d3b5d0 ?Constructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAUTCamComCockpitHat@@XZ

// FUNCTION: SHH 0x10d3b660 ?Destructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b6b0 ?Constructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAUTCamComGrapple@@XZ

// FUNCTION: SHH 0x10d3b740 ?Destructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b790 ?Constructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAUTCamComUnroller@@XZ

// FUNCTION: SHH 0x10d3b820 ?Destructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b870 ?Constructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAUTCamComRunBob@@XZ

// FUNCTION: SHH 0x10d3b900 ?Destructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3b950 ?Constructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAUTCamComConstPosFocOffset@@XZ

// FUNCTION: SHH 0x10d3b9e0 ?Destructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3ba30 ?Constructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAUTCamComInvestigation@@XZ

// FUNCTION: SHH 0x10d3bac0 ?Destructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3bb10 ?Constructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAUTSHVCamComFirstPerson@@XZ

// FUNCTION: SHH 0x10d3bba0 ?Destructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3bbf0 ?Constructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAUTSHVCamComSepulcherBossCam@@XZ

// FUNCTION: SHH 0x10d3bc80 ?Destructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3bcd0 ?Constructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAUTSHVCamComFlashlight@@XZ

// FUNCTION: SHH 0x10d3bd60 ?Destructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAXPAX@Z

// FUNCTION: SHH 0x10d3bdb0 ??4?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3be90 ??4?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3bf70 ??4?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c050 ??4?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c130 ??4?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c210 ??4?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c2f0 ??4?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c3d0 ??4?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c4b0 ??4?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c590 ??4?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c670 ??4?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d3c750 ??4?$TArray@UTBehavior@TCamComGrapple@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3c830 ?PropConstructor@?$TControllerItemInterface@UTCamComAim@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c850 ?PropConstructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c870 ?PropConstructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c890 ?PropConstructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c8b0 ?PropConstructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c8d0 ?PropConstructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c8f0 ?PropConstructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c910 ?PropConstructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c930 ?PropConstructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c950 ?PropConstructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c970 ?PropConstructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c990 ?PropConstructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c9b0 ?PropConstructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c9d0 ?PropConstructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3c9f0 ?PropConstructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3ca10 ?PropConstructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3ca30 ?PropConstructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3ca50 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3ca70 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3ca90 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAXXZ

// FUNCTION: SHH 0x10d3cab0 ?Reset@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXXZ

// FUNCTION: SHH 0x10d3cb70 ?Add@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3cc00 ?Reset@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXXZ

// FUNCTION: SHH 0x10d3ccc0 ?Reset@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXXZ

// FUNCTION: SHH 0x10d3cd80 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3ce10 ?Reset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXXZ

// FUNCTION: SHH 0x10d3cec0 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3cf50 ?Reset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d010 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d0a0 ?Reset@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d160 ?Add@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d1f0 ?Reset@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d2b0 ?Add@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d340 ?Reset@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d400 ?Add@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d490 ?Reset@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d570 ?Add@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d600 ?Reset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d6c0 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d750 ?Reset@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXXZ

// FUNCTION: SHH 0x10d3d810 ?Add@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d3d8a0 ?Reset@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXXZ
// FUNCTION: SHH 0x10d3d970 ?Add@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10d3da00 ??$Add@PBUTSHVCamComAimPath@TCamComAim@@@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXPBUTSHVCamComAimPath@TCamComAim@@0@Z

// FUNCTION: SHH 0x10d3da40 ??$Add@PBUTCameraAnim@TCamComAnim@@@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPBUTCameraAnim@TCamComAnim@@0@Z

// FUNCTION: SHH 0x10d3da80 ??$Add@PBQAUTDeathCamPos@TCamComBulletCamMode@@@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPBQAUTDeathCamPos@TCamComBulletCamMode@@0@Z

// FUNCTION: SHH 0x10d3dac0 ??$Add@PBUTCameraMode@TCamComNavigationSHV@@@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPBUTCameraMode@TCamComNavigationSHV@@0@Z

// FUNCTION: SHH 0x10d3db00 ??$Add@PBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z

// FUNCTION: SHH 0x10d3db40 ??$Add@PBUTSHVCamComCombatPathSet@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z

// FUNCTION: SHH 0x10d3db80 ??$Add@PBUTSHVCamComCombatPath@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z

// FUNCTION: SHH 0x10d3dbc0 ??$Add@PBUTCombatTarget@TCamComCombatSHV@@@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXPBUTCombatTarget@TCamComCombatSHV@@0@Z

// FUNCTION: SHH 0x10d3dc00 ??$Add@PBUTCombatTargetSequenceCategory@TCamComCombatFixed@@@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXPBUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z

// FUNCTION: SHH 0x10d3dc40 ??$Add@PBUTCombatTarget@TCamComCombatFixed@@@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXPBUTCombatTarget@TCamComCombatFixed@@0@Z

// FUNCTION: SHH 0x10d3dc80 ??$Add@PBUTBehavior@TCamComGrapple@@@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXPBUTBehavior@TCamComGrapple@@0@Z
// FUNCTION: SHH 0x10d3f0c0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d3f240 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d3f270 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@MAEPAUIInstance@@XZ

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
