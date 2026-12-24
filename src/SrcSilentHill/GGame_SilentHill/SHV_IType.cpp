#include "RenderAPI.h"
#include "SHV_IType.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/TWeaponManager.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "StdDynArray.hpp"
IAsphyxia* IAsphyxia::s_pGlobalAsphyxia = 0;
#include "SHV_Swarm.h"










INSTANCE_IMPLEMENT(IAlex, ICharacterSilentHill) // FUNCTION: SHH 0x10cd92b0 // FUNCTION: SHH 0x10cd92c0 // FUNCTION: SHH 0x10cd92d0 // FUNCTION: SHH 0x10cd92e0 // FUNCTION: SHH 0x10cd92f0


INSTANCE_IMPLEMENT(IElle, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9330 // FUNCTION: SHH 0x10cd9340 // FUNCTION: SHH 0x10cd9350 // FUNCTION: SHH 0x10cd9360 // FUNCTION: SHH 0x10cd9370
INSTANCE_IMPLEMENT(ISheriff, ICharacterSilentHill) // FUNCTION: SHH 0x10cd93b0 // FUNCTION: SHH 0x10cd93c0 // FUNCTION: SHH 0x10cd93d0 // FUNCTION: SHH 0x10cd93e0 // FUNCTION: SHH 0x10cd93f0


INSTANCE_IMPLEMENT(IDoctor, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9430 // FUNCTION: SHH 0x10cd9440 // FUNCTION: SHH 0x10cd9450 // FUNCTION: SHH 0x10cd9460 // FUNCTION: SHH 0x10cd9470
INSTANCE_IMPLEMENT(ICurtis, ICharacterSilentHill) // FUNCTION: SHH 0x10cd94b0 // FUNCTION: SHH 0x10cd94c0 // FUNCTION: SHH 0x10cd94d0 // FUNCTION: SHH 0x10cd94e0 // FUNCTION: SHH 0x10cd94f0
INSTANCE_IMPLEMENT(IJoshua, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9530 // FUNCTION: SHH 0x10cd9540 // FUNCTION: SHH 0x10cd9550 // FUNCTION: SHH 0x10cd9560 // FUNCTION: SHH 0x10cd9570
INSTANCE_IMPLEMENT(IAdam, ICharacterSilentHill) // FUNCTION: SHH 0x10cd95b0 // FUNCTION: SHH 0x10cd95c0 // FUNCTION: SHH 0x10cd95d0 // FUNCTION: SHH 0x10cd95e0 // FUNCTION: SHH 0x10cd95f0
INSTANCE_IMPLEMENT(IMayor, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9630 // FUNCTION: SHH 0x10cd9640 // FUNCTION: SHH 0x10cd9650 // FUNCTION: SHH 0x10cd9660 // FUNCTION: SHH 0x10cd9670
INSTANCE_IMPLEMENT(IJudge, ICharacterSilentHill) // FUNCTION: SHH 0x10cd96b0 // FUNCTION: SHH 0x10cd96c0 // FUNCTION: SHH 0x10cd96d0 // FUNCTION: SHH 0x10cd96e0 // FUNCTION: SHH 0x10cd96f0
INSTANCE_IMPLEMENT(ILillian, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9730 // FUNCTION: SHH 0x10cd9740 // FUNCTION: SHH 0x10cd9750 // FUNCTION: SHH 0x10cd9760 // FUNCTION: SHH 0x10cd9770


INSTANCE_IMPLEMENT(INightmareCharacter, ICharacterSilentHill) // FUNCTION: SHH 0x10cd97b0 // FUNCTION: SHH 0x10cd97c0 // FUNCTION: SHH 0x10cd97d0 // FUNCTION: SHH 0x10cd97e0 // FUNCTION: SHH 0x10cd97f0
INSTANCE_IMPLEMENT(IFeral, INightmareCharacter) // FUNCTION: SHH 0x10cd9830 // FUNCTION: SHH 0x10cd9840 // FUNCTION: SHH 0x10cd9850 // FUNCTION: SHH 0x10cd9860 // FUNCTION: SHH 0x10cd9870
INSTANCE_IMPLEMENT(IAxeHead, INightmareCharacter) // FUNCTION: SHH 0x10cd98b0 // FUNCTION: SHH 0x10cd98c0 // FUNCTION: SHH 0x10cd98d0 // FUNCTION: SHH 0x10cd98e0 // FUNCTION: SHH 0x10cd98f0
INSTANCE_IMPLEMENT(ILurker, INightmareCharacter) // FUNCTION: SHH 0x10cd9930 // FUNCTION: SHH 0x10cd9940 // FUNCTION: SHH 0x10cd9950 // FUNCTION: SHH 0x10cd9960 // FUNCTION: SHH 0x10cd9970
INSTANCE_IMPLEMENT(ISwarm, INightmareCharacter) // FUNCTION: SHH 0x10cd99b0 // FUNCTION: SHH 0x10cd99c0 // FUNCTION: SHH 0x10cd99d0 // FUNCTION: SHH 0x10cd99e0 // FUNCTION: SHH 0x10cd99f0
INSTANCE_IMPLEMENT(ISmog, INightmareCharacter) // FUNCTION: SHH 0x10cd9a30 // FUNCTION: SHH 0x10cd9a40 // FUNCTION: SHH 0x10cd9a50 // FUNCTION: SHH 0x10cd9a60 // FUNCTION: SHH 0x10cd9a70
INSTANCE_IMPLEMENT(INeedler, INightmareCharacter) // FUNCTION: SHH 0x10cd9ab0 // FUNCTION: SHH 0x10cd9ac0 // FUNCTION: SHH 0x10cd9ad0 // FUNCTION: SHH 0x10cd9ae0 // FUNCTION: SHH 0x10cd9af0
INSTANCE_IMPLEMENT(INurse, INightmareCharacter) // FUNCTION: SHH 0x10cd9b30 // FUNCTION: SHH 0x10cd9b40 // FUNCTION: SHH 0x10cd9b50 // FUNCTION: SHH 0x10cd9b60 // FUNCTION: SHH 0x10cd9b70
INSTANCE_IMPLEMENT(IOrder, ICharacterSilentHill) // FUNCTION: SHH 0x10cd9bb0 // FUNCTION: SHH 0x10cd9bc0 // FUNCTION: SHH 0x10cd9bd0 // FUNCTION: SHH 0x10cd9be0 // FUNCTION: SHH 0x10cd9bf0
INSTANCE_IMPLEMENT(ISiam, INightmareCharacter) // FUNCTION: SHH 0x10cd9c30 // FUNCTION: SHH 0x10cd9c40 // FUNCTION: SHH 0x10cd9c50 // FUNCTION: SHH 0x10cd9c60 // FUNCTION: SHH 0x10cd9c70


INSTANCE_IMPLEMENT(IPyramidHead, INightmareCharacter) // FUNCTION: SHH 0x10cd9cb0 // FUNCTION: SHH 0x10cd9cc0 // FUNCTION: SHH 0x10cd9cd0 // FUNCTION: SHH 0x10cd9ce0 // FUNCTION: SHH 0x10cd9cf0
INSTANCE_IMPLEMENT(ISepulcher, INightmareCharacter) // FUNCTION: SHH 0x10cd9d30 // FUNCTION: SHH 0x10cd9d40 // FUNCTION: SHH 0x10cd9d50 // FUNCTION: SHH 0x10cd9d60 // FUNCTION: SHH 0x10cd9d70
INSTANCE_IMPLEMENT(IMeatsack, INightmareCharacter) // FUNCTION: SHH 0x10cd9db0 // FUNCTION: SHH 0x10cd9dc0 // FUNCTION: SHH 0x10cd9dd0 // FUNCTION: SHH 0x10cd9de0 // FUNCTION: SHH 0x10cd9df0
INSTANCE_IMPLEMENT(IBloodBoss, INightmareCharacter) // FUNCTION: SHH 0x10cd9e30 // FUNCTION: SHH 0x10cd9e40 // FUNCTION: SHH 0x10cd9e50 // FUNCTION: SHH 0x10cd9e60 // FUNCTION: SHH 0x10cd9e70
INSTANCE_IMPLEMENT(IAsphyxia, INightmareCharacter) // FUNCTION: SHH 0x10cd9eb0 // FUNCTION: SHH 0x10cd9ec0 // FUNCTION: SHH 0x10cd9ed0 // FUNCTION: SHH 0x10cd9ee0 // FUNCTION: SHH 0x10cd9ef0
INSTANCE_IMPLEMENT(IAmnion, INightmareCharacter) // FUNCTION: SHH 0x10cd9f30 // FUNCTION: SHH 0x10cd9f40 // FUNCTION: SHH 0x10cd9f50 // FUNCTION: SHH 0x10cd9f60 // FUNCTION: SHH 0x10cd9f70






























































































// Gives Elle her stapler. Returns false if the base set-up fails.
bool IElle::Init() // FUNCTION: SHH 0x10cd9fb0
{
	if (!ICharacterSilentHill::Init())
		return false;

	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M04_Stapler"), 0, false, true);
	return true;
}
// Loads Elle's stapler ahead of time.
void IElle::PreCache() // FUNCTION: SHH 0x10cda000
{
	ICharacter::PreCache();
	TWeaponManager::GetInstance()->PreCache("M04_Stapler");

}







































// Loads the sheriff's weapons ahead of time: bare hands, pistol and shotgun.
void ISheriff::PreCache() // FUNCTION: SHH 0x10cda030
{
	ICharacter::PreCache();




	TWeaponManager::GetInstance()->PreCache("barehands");


	TWeaponManager::GetInstance()->PreCache("pistol");
	TWeaponManager::GetInstance()->PreCache("shotgun");
}

// Gives the sheriff bare hands, a pistol and a shotgun, unless he already has them.
bool ISheriff::Init() // FUNCTION: SHH 0x10cda080
{
	if (!ICharacterSilentHill::Init())
		return false;

	TCharacterInventory* pInventory = Inventory();
	ASSERT(pInventory);


	if (!pInventory->FindByName("barehands"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("barehands"), 0, false, true);


	if (!pInventory->FindByName("pistol"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pistol"), 0, false, true);

	if (!pInventory->FindByName("shotgun"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("shotgun"), 0, false, true);

	return true;
}














































// Gives the doctor his scalpel. Returns false if the base set-up fails.
bool IDoctor::Init() // FUNCTION: SHH 0x10cda250
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("scalpel"), 0, false, true);

	return true;
}
// Loads the doctor's scalpel ahead of time.
void IDoctor::PreCache() // FUNCTION: SHH 0x10cda2a0
{
	ICharacter::PreCache();




	TWeaponManager::GetInstance()->PreCache("scalpel");
}






























// Gives Curtis bare hands, a saw, a cigarette, a clock and a revolver, and sets up the arm IK for two-handed
// items.
bool ICurtis::Init() // FUNCTION: SHH 0x10cda2d0
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("barehands"), 0, false, true);
	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("saw"), 0, false, true);
	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("Cigarette"), 0, false, true);
	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M04_Clock"), 0, false, true);
	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M04_Revolver_Curtis"), 0, false, true);



	void* pSkel = m_pMesh->GetSkelInst();

	m_pHeldItemIK = new THeldItemIK(pSkel, this);

	TAnimationAPI::Skel_RegisterCallback(pSkel, m_pHeldItemIK);

	m_pMesh->m_updateIK = true;


	return true;
}
// Loads the items that Curtis carries ahead of time.
void ICurtis::PreCache() // FUNCTION: SHH 0x10cda480
{
	ICharacter::PreCache();




	TWeaponManager::GetInstance()->PreCache("barehands");
	TWeaponManager::GetInstance()->PreCache("saw");
	TWeaponManager::GetInstance()->PreCache("Cigarette");
	TWeaponManager::GetInstance()->PreCache("M04_Clock");
	TWeaponManager::GetInstance()->PreCache("M04_Revolver_Curtis");

}





























// Gives Joshua his crayon and sets up the arm IK for two-handed items.
bool IJoshua::Init() // FUNCTION: SHH 0x10cda4f0
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M01_Crayon"), 0, false, true);



	void* pSkel = m_pMesh->GetSkelInst();

	m_pHeldItemIK = new THeldItemIK(pSkel, this);

	TAnimationAPI::Skel_RegisterCallback(pSkel, m_pHeldItemIK);

	m_pMesh->m_updateIK = true;


	return true;
}
// Loads Joshua's crayon ahead of time.
void IJoshua::PreCache() // FUNCTION: SHH 0x10cda600
{
	ICharacter::PreCache();


	TWeaponManager::GetInstance()->PreCache("M01_Crayon");

}
























































// Gives the mayor his wine bottle and sets up the arm IK for two-handed items.
bool IMayor::Init() // FUNCTION: SHH 0x10cda630
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("M05_WineBottle"), 0, false, true);



	void* pSkel = m_pMesh->GetSkelInst();

	m_pHeldItemIK = new THeldItemIK(pSkel, this);

	TAnimationAPI::Skel_RegisterCallback(pSkel, m_pHeldItemIK);

	m_pMesh->m_updateIK = true;


	return true;
}
// Loads the mayor's wine bottle ahead of time.
void IMayor::PreCache() // FUNCTION: SHH 0x10cda740
{
	ICharacter::PreCache();


	TWeaponManager::GetInstance()->PreCache("M05_WineBottle");

}

























































// Gives the judge her power drill. Returns false if the base set-up fails.
bool IJudge::Init() // FUNCTION: SHH 0x10cda770
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("powerdrill"), 0, false, true);

	return true;
}
// Loads the judge's power drill ahead of time.
void IJudge::PreCache() // FUNCTION: SHH 0x10cda7c0
{
	ICharacter::PreCache();



	TWeaponManager::GetInstance()->PreCache("powerdrill");
}


















































































































































// Creates the attachment manager with which the bug claims a spot to cling to, unless it already has one.
bool ISwarm::Init() // FUNCTION: SHH 0x10cda7f0
{
	if (!ICharacterSilentHill::Init())
		return false;

	if (!m_pSwarmAttachmentManager)
		m_pSwarmAttachmentManager = new TSwarmAttachmentManager(GetID());

	return true;
}


























































// Exposes whether the needler starts on the ceiling.
void INeedler::Prop_Serialize() // FUNCTION: SHH 0x10cda8a0
{
	ICharacterSilentHill::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Start on Ceiling", m_bStartOnCeiling, 0)->SetHelpText("If true Needler will start on the ceiling if possible");
}


// Gives the nurse her knife, unless she already has it, and adds spring physics to her chest.
bool INurse::Init() // FUNCTION: SHH 0x10cda8f0
{
	if (!ICharacterSilentHill::Init())
		return false;

	TCharacterInventory* pInventory = Inventory();


	ASSERT(pInventory);
	if (!pInventory->FindByName("nurseknife"))
		LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("nurseknife"), 0, false, true);



	{
	void* SkelInst = m_pMesh->GetSkelInst();

	HavokAnimationAPI::THavokSpring* pLeftVerticalSpring = new HavokAnimationAPI::THavokSpring(SkelInst, TIDStringLiteral("bind_leftBreast"), 7.0f, 20.0f, 0.35f, 5.0f, HavokAnimationAPI::SpringDirection_Vertical);
	HavokAnimationAPI::THavokSpring* pRightVerticalSpring = new HavokAnimationAPI::THavokSpring(SkelInst, TIDStringLiteral("bind_rightBreast"), 7.0f, 20.0f, 0.35f, 5.0f, HavokAnimationAPI::SpringDirection_Vertical);

	HavokAnimationAPI::THavokSpring* pLeftHorizontalSpring = new HavokAnimationAPI::THavokSpring(SkelInst, TIDStringLiteral("bind_leftBreast"), 3.0f, 15.0f, 0.25f, 5.0f, HavokAnimationAPI::SpringDirection_Horizontal);
	HavokAnimationAPI::THavokSpring* pRightHorizontalSpring = new HavokAnimationAPI::THavokSpring(SkelInst, TIDStringLiteral("bind_rightBreast"), 3.0f, 15.0f, 0.25f, 5.0f, HavokAnimationAPI::SpringDirection_Horizontal);

	TAnimationAPI::Skel_RegisterCallback(SkelInst, pLeftVerticalSpring);
	TAnimationAPI::Skel_RegisterCallback(SkelInst, pLeftHorizontalSpring);
	TAnimationAPI::Skel_RegisterCallback(SkelInst, pRightVerticalSpring);
	TAnimationAPI::Skel_RegisterCallback(SkelInst, pRightHorizontalSpring);

	m_pMesh->m_updateIK = true;
	}

	return true;
}
// Loads the nurse's knife ahead of time.
void INurse::PreCache() // FUNCTION: SHH 0x10cdae20
{
	ICharacter::PreCache();




	TWeaponManager::GetInstance()->PreCache("nurseknife");
}































// Gives the Order soldier bare hands, a pipe and a rifle, and sets up the arm IK for two-handed items.
bool IOrder::Init() // FUNCTION: SHH 0x10cdae50
{
	if (!ICharacterSilentHill::Init())
		return false;


	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("barehands"), 0, false, true);
	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("pipe"), 0, false, true);



	LoadInventoryItem(TWeaponManager::GetInstance()->GetWeaponID("rifle"), 0, false, true);









	void* pSkel = m_pMesh->GetSkelInst();

	m_pHeldItemIK = new THeldItemIK(pSkel, this);

	TAnimationAPI::Skel_RegisterCallback(pSkel, m_pHeldItemIK);

	m_pMesh->m_updateIK = true;


	return true;
}
// Loads the Order soldier's weapons ahead of time: bare hands, pipe and rifle.
void IOrder::PreCache() // FUNCTION: SHH 0x10cdafb0
{
	ICharacter::PreCache();




	TWeaponManager::GetInstance()->PreCache("barehands");
	TWeaponManager::GetInstance()->PreCache("pipe");



	TWeaponManager::GetInstance()->PreCache("rifle");
}




























// Exposes the weapon this Order soldier uses: none, pipe or rifle.
void IOrder::Prop_Serialize() // FUNCTION: SHH 0x10cdb000
{
	TArray<const char*> aOrderWeaponArray;
	aOrderWeaponArray.Add("None");
	aOrderWeaponArray.Add("Pipe");
	aOrderWeaponArray.Add("Rifle");

	ICharacterSilentHill::Prop_Serialize();
	GetClassScriptDef()->Prop_AddDrpStr("Order Weapon", m_sOrderWeapon, 0, aOrderWeaponArray)->SetHelpText("Weapon type for this Order");
}




















































































































































// Exposes the cinematics for the change from two legs to four, and for the boss's death.
void IBloodBoss::Prop_Serialize() // FUNCTION: SHH 0x10cdb0d0
{
	ICharacterSilentHill::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("BipedToQuadCine", m_pTriggerCine1, 0)->SetHelpText("Cinematic from biped to quadruped");
	GetClassScriptDef()->Prop_AddInstPtr("DeathCine", m_pTriggerCine2, 0)->SetHelpText("Death cinematic");
}





































#define ADD_HAVOK_SPRING(skel, bone, a, b, c, d, dir) { HavokAnimationAPI::THavokSpring* pBreast = new HavokAnimationAPI::THavokSpring(skel, TIDStringLiteral(bone), a, b, c, d, dir); TAnimationAPI::Skel_RegisterCallback(skel, pBreast); }
// Adds spring physics to the breasts on her body, so that they sway as she moves.
bool IAsphyxia::Init() // FUNCTION: SHH 0x10cdb150
{
	if (!ICharacterSilentHill::Init())
		return false;


	void* SkelInst = m_pMesh->GetSkelInst();

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_A", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_A", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_A", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_A", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_B", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_B", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_B", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_B", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_D", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_D", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_D", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_D", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_E", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_E", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_E", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_E", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_F", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_F", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_F", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_F", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "leftBreast_G", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "leftBreast_G", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "rightBreast_G", 8.0f, 15.0f, 0.65f, 4.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "rightBreast_G", 9.0f, 20.0f, 0.45f, 1.0f, HavokAnimationAPI::SpringDirection_Vertical);


	m_pMesh->m_updateIK = true;

	return true;
}
// Exposes the cinematic to play just as her death grapple ends.
void IAsphyxia::Prop_Serialize() // FUNCTION: SHH 0x10cdccd0
{
	ICharacterSilentHill::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("TriggerCine", m_pTriggerCine, 0)->SetHelpText("Set this to the Cine that should be played just her death grapple ends.");
}































































// Adds spring physics to Amnion's breasts and stomach, so that they sway as it moves.
bool IAmnion::Init() // FUNCTION: SHH 0x10cdcd10
{
	if (!ICharacterSilentHill::Init())
		return false;


	void* SkelInst = m_pMesh->GetSkelInst();

	ADD_HAVOK_SPRING(SkelInst, "left_breast1", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "left_breast1", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "right_breast1", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "right_breast1", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "left_breast2", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "left_breast2", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "right_breast2", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "right_breast2", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);

	ADD_HAVOK_SPRING(SkelInst, "left_breast3", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "left_breast3", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);
	ADD_HAVOK_SPRING(SkelInst, "right_breast3", 2.0f, 3.75f, 0.65f, 1.0f, HavokAnimationAPI::SpringDirection_Horizontal); ADD_HAVOK_SPRING(SkelInst, "right_breast3", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);



	HavokAnimationAPI::THavokSpring* pStomach = new HavokAnimationAPI::THavokSpring(SkelInst, TIDStringLiteral("stomach"), 10.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);
	TAnimationAPI::Skel_RegisterCallback(SkelInst, pStomach);
	ADD_HAVOK_SPRING(SkelInst, "stomach", 4.0f, 8.0f, 0.45f, 10.0f, HavokAnimationAPI::SpringDirection_Vertical);


	m_pMesh->m_updateIK = true;

	return true;
}
// Exposes the cinematic for the change from head forward to belly forward.
void IAmnion::Prop_Serialize() // FUNCTION: SHH 0x10cddd10
{
	ICharacterSilentHill::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("HFtoBF", m_pTriggerCine1, 0)->SetHelpText("Cinematic from head forward to belly forward");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10cdf350 ??_G?$TScriptDefTemplate@UIAlex@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cdf840 ??_EIElle@@UAEPAXI@Z
// FUNCTION: SHH 0x10cdf880 ??_E?$TScriptDefTemplate@UIElle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cdfd70 ??_EISheriff@@UAEPAXI@Z
// FUNCTION: SHH 0x10cdfdb0 ??_E?$TScriptDefTemplate@UISheriff@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce02a0 ??_EIDoctor@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce02e0 ??_E?$TScriptDefTemplate@UIDoctor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce07d0 ??_GICurtis@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce0810 ??_E?$TScriptDefTemplate@UICurtis@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce0d00 ??_EIJoshua@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce0d40 ??_G?$TScriptDefTemplate@UIJoshua@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce1230 ??_EIAdam@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce1270 ??_G?$TScriptDefTemplate@UIAdam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce1760 ??_GIMayor@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce17a0 ??_E?$TScriptDefTemplate@UIMayor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce1c90 ??_GIJudge@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce1cd0 ??_G?$TScriptDefTemplate@UIJudge@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce21c0 ??_GILillian@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce2200 ??_G?$TScriptDefTemplate@UILillian@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce26e0 ??_GINightmareCharacter@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce2720 ??_E?$TScriptDefTemplate@UINightmareCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce2c20 ??_EIFeral@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce2c60 ??_G?$TScriptDefTemplate@UIFeral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce3160 ??_GIAxeHead@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce31a0 ??_G?$TScriptDefTemplate@UIAxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce36a0 ??_GILurker@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce36e0 ??_G?$TScriptDefTemplate@UILurker@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce3be0 ??_EISwarm@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce3c20 ??_G?$TScriptDefTemplate@UISwarm@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce4120 ??_EISmog@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce4160 ??_G?$TScriptDefTemplate@UISmog@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce4690 ??_EINeedler@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce46d0 ??_E?$TScriptDefTemplate@UINeedler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce4bd0 ??_EINurse@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce4c10 ??_E?$TScriptDefTemplate@UINurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce5120 ??_EIOrder@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce51a0 ??_E?$TScriptDefTemplate@UIOrder@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce56a0 ??_GISiam@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce56e0 ??_G?$TScriptDefTemplate@UISiam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce5be0 ??_EIPyramidHead@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce5c20 ??_E?$TScriptDefTemplate@UIPyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce5fc0 ??_E?$TScriptDefTemplate@UISepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce6360 ??_E?$TScriptDefTemplate@UIMeatsack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce68e0 ??_EIBloodBoss@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce6920 ??_G?$TScriptDefTemplate@UIBloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce6e40 ??_EIAsphyxia@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce6e90 ??_G?$TScriptDefTemplate@UIAsphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce73c0 ??_GIAmnion@@UAEPAXI@Z
// FUNCTION: SHH 0x10ce7400 ??_E?$TScriptDefTemplate@UIAmnion@@@@UAEPAXI@Z

// Header-owned in this object:
// FUNCTION: SHH 0x10cdf000 ?CreateInstance@?$TScriptDefTemplate@UIAlex@@@@UAEPAUIInstance@@XZ // Needs the IAlex declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10cdf180 ?GetTypeInfo@?$TScriptDefTemplate@UIAlex@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the IAlex declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10cdf1b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAlex@@@@MAEPAUIInstance@@XZ // Needs the IAlex declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10cdf3a0 ?CreateInstance@?$TScriptDefTemplate@UIElle@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf520 ?GetTypeInfo@?$TScriptDefTemplate@UIElle@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf550 ?CreateDefaultInstance@?$TScriptDefTemplate@UIElle@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf710 ?GetTypeInfo@IElle@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf740 ?IsTypeOf@IElle@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf7e0 ?GetParentTypeInfo@IElle@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf810 ?GetTypeName@IElle@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf830 ?IsEditorType@IElle@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdf8d0 ?CreateInstance@?$TScriptDefTemplate@UISheriff@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfa50 ?GetTypeInfo@?$TScriptDefTemplate@UISheriff@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfa80 ?CreateDefaultInstance@?$TScriptDefTemplate@UISheriff@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfc40 ?GetTypeInfo@ISheriff@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfc70 ?IsTypeOf@ISheriff@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfd10 ?GetParentTypeInfo@ISheriff@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfd40 ?GetTypeName@ISheriff@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfd60 ?IsEditorType@ISheriff@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdfe00 ?CreateInstance@?$TScriptDefTemplate@UIDoctor@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdff80 ?GetTypeInfo@?$TScriptDefTemplate@UIDoctor@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10cdffb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDoctor@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0170 ?GetTypeInfo@IDoctor@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce01a0 ?IsTypeOf@IDoctor@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0240 ?GetParentTypeInfo@IDoctor@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0270 ?GetTypeName@IDoctor@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0290 ?IsEditorType@IDoctor@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0330 ?CreateInstance@?$TScriptDefTemplate@UICurtis@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce04b0 ?GetTypeInfo@?$TScriptDefTemplate@UICurtis@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce04e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICurtis@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce06a0 ?GetTypeInfo@ICurtis@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce06d0 ?IsTypeOf@ICurtis@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0770 ?GetParentTypeInfo@ICurtis@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce07a0 ?GetTypeName@ICurtis@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce07c0 ?IsEditorType@ICurtis@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0860 ?CreateInstance@?$TScriptDefTemplate@UIJoshua@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce09e0 ?GetTypeInfo@?$TScriptDefTemplate@UIJoshua@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0a10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIJoshua@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0bd0 ?GetTypeInfo@IJoshua@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0c00 ?IsTypeOf@IJoshua@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0ca0 ?GetParentTypeInfo@IJoshua@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0cd0 ?GetTypeName@IJoshua@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0cf0 ?IsEditorType@IJoshua@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0d90 ?CreateInstance@?$TScriptDefTemplate@UIAdam@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0f10 ?GetTypeInfo@?$TScriptDefTemplate@UIAdam@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce0f40 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAdam@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1100 ?GetTypeInfo@IAdam@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1130 ?IsTypeOf@IAdam@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce11d0 ?GetParentTypeInfo@IAdam@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1200 ?GetTypeName@IAdam@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1220 ?IsEditorType@IAdam@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce12c0 ?CreateInstance@?$TScriptDefTemplate@UIMayor@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1440 ?GetTypeInfo@?$TScriptDefTemplate@UIMayor@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1470 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMayor@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1630 ?GetTypeInfo@IMayor@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1660 ?IsTypeOf@IMayor@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1700 ?GetParentTypeInfo@IMayor@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1730 ?GetTypeName@IMayor@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1750 ?IsEditorType@IMayor@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce17f0 ?CreateInstance@?$TScriptDefTemplate@UIJudge@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1970 ?GetTypeInfo@?$TScriptDefTemplate@UIJudge@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce19a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIJudge@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1b60 ?GetTypeInfo@IJudge@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1b90 ?IsTypeOf@IJudge@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1c30 ?GetParentTypeInfo@IJudge@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1c60 ?GetTypeName@IJudge@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1c80 ?IsEditorType@IJudge@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1d20 ?CreateInstance@?$TScriptDefTemplate@UILillian@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1ea0 ?GetTypeInfo@?$TScriptDefTemplate@UILillian@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce1ed0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILillian@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2090 ?GetTypeInfo@ILillian@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce20c0 ?IsTypeOf@ILillian@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2160 ?GetParentTypeInfo@ILillian@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2190 ?GetTypeName@ILillian@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce21b0 ?IsEditorType@ILillian@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2250 ?CreateInstance@?$TScriptDefTemplate@UINightmareCharacter@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce23d0 ?GetTypeInfo@?$TScriptDefTemplate@UINightmareCharacter@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2400 ?CreateDefaultInstance@?$TScriptDefTemplate@UINightmareCharacter@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce25b0 ?GetTypeInfo@INightmareCharacter@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce25e0 ?IsTypeOf@INightmareCharacter@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2680 ?GetParentTypeInfo@INightmareCharacter@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce26b0 ?GetTypeName@INightmareCharacter@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce26d0 ?IsEditorType@INightmareCharacter@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2770 ?CreateInstance@?$TScriptDefTemplate@UIFeral@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce28f0 ?GetTypeInfo@?$TScriptDefTemplate@UIFeral@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2920 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFeral@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2af0 ?GetTypeInfo@IFeral@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2b20 ?IsTypeOf@IFeral@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2bc0 ?GetParentTypeInfo@IFeral@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2bf0 ?GetTypeName@IFeral@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2c10 ?IsEditorType@IFeral@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2cb0 ?CreateInstance@?$TScriptDefTemplate@UIAxeHead@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2e30 ?GetTypeInfo@?$TScriptDefTemplate@UIAxeHead@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce2e60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAxeHead@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3030 ?GetTypeInfo@IAxeHead@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3060 ?IsTypeOf@IAxeHead@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3100 ?GetParentTypeInfo@IAxeHead@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3130 ?GetTypeName@IAxeHead@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3150 ?IsEditorType@IAxeHead@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce31f0 ?CreateInstance@?$TScriptDefTemplate@UILurker@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3370 ?GetTypeInfo@?$TScriptDefTemplate@UILurker@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce33a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILurker@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3570 ?GetTypeInfo@ILurker@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce35a0 ?IsTypeOf@ILurker@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3640 ?GetParentTypeInfo@ILurker@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3670 ?GetTypeName@ILurker@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3690 ?IsEditorType@ILurker@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3730 ?CreateInstance@?$TScriptDefTemplate@UISwarm@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce38b0 ?GetTypeInfo@?$TScriptDefTemplate@UISwarm@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce38e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISwarm@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3ab0 ?GetTypeInfo@ISwarm@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3ae0 ?IsTypeOf@ISwarm@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3b80 ?GetParentTypeInfo@ISwarm@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3bb0 ?GetTypeName@ISwarm@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3bd0 ?IsEditorType@ISwarm@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3c70 ?CreateInstance@?$TScriptDefTemplate@UISmog@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3df0 ?GetTypeInfo@?$TScriptDefTemplate@UISmog@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3e20 ?CreateDefaultInstance@?$TScriptDefTemplate@UISmog@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce3ff0 ?GetTypeInfo@ISmog@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4020 ?IsTypeOf@ISmog@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce40c0 ?GetParentTypeInfo@ISmog@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce40f0 ?GetTypeName@ISmog@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4110 ?IsEditorType@ISmog@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce41b0 ?CreateInstance@?$TScriptDefTemplate@UINeedler@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4330 ?GetTypeInfo@?$TScriptDefTemplate@UINeedler@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4360 ?CreateDefaultInstance@?$TScriptDefTemplate@UINeedler@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4540 ?GetTypeInfo@INeedler@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4570 ?IsTypeOf@INeedler@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4610 ?GetParentTypeInfo@INeedler@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4640 ?GetTypeName@INeedler@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4660 ?IsEditorType@INeedler@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4670 ?Movement_Drop@INeedler@@UAE_NAAUTVector@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4720 ?CreateInstance@?$TScriptDefTemplate@UINurse@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce48a0 ?GetTypeInfo@?$TScriptDefTemplate@UINurse@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce48d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UINurse@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4aa0 ?GetTypeInfo@INurse@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4ad0 ?IsTypeOf@INurse@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4b70 ?GetParentTypeInfo@INurse@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4ba0 ?GetTypeName@INurse@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4bc0 ?IsEditorType@INurse@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4c60 ?CreateInstance@?$TScriptDefTemplate@UIOrder@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4de0 ?GetTypeInfo@?$TScriptDefTemplate@UIOrder@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4e10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIOrder@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce4ff0 ?GetTypeInfo@IOrder@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5020 ?IsTypeOf@IOrder@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce50c0 ?GetParentTypeInfo@IOrder@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce50f0 ?GetTypeName@IOrder@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5110 ?IsEditorType@IOrder@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce51f0 ?CreateInstance@?$TScriptDefTemplate@UISiam@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5370 ?GetTypeInfo@?$TScriptDefTemplate@UISiam@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce53a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISiam@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5570 ?GetTypeInfo@ISiam@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce55a0 ?IsTypeOf@ISiam@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5640 ?GetParentTypeInfo@ISiam@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5670 ?GetTypeName@ISiam@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5690 ?IsEditorType@ISiam@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5730 ?CreateInstance@?$TScriptDefTemplate@UIPyramidHead@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce58b0 ?GetTypeInfo@?$TScriptDefTemplate@UIPyramidHead@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce58e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPyramidHead@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5ab0 ?GetTypeInfo@IPyramidHead@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5ae0 ?IsTypeOf@IPyramidHead@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5b80 ?GetParentTypeInfo@IPyramidHead@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5bb0 ?GetTypeName@IPyramidHead@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5bd0 ?IsEditorType@IPyramidHead@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce5c70 ?CreateInstance@?$TScriptDefTemplate@UISepulcher@@@@UAEPAUIInstance@@XZ // Needs the ISepulcher declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce5df0 ?GetTypeInfo@?$TScriptDefTemplate@UISepulcher@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the ISepulcher declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce5e20 ?CreateDefaultInstance@?$TScriptDefTemplate@UISepulcher@@@@MAEPAUIInstance@@XZ // Needs the ISepulcher declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce6010 ?CreateInstance@?$TScriptDefTemplate@UIMeatsack@@@@UAEPAUIInstance@@XZ // Needs the IMeatsack declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce6190 ?GetTypeInfo@?$TScriptDefTemplate@UIMeatsack@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the IMeatsack declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce61c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMeatsack@@@@MAEPAUIInstance@@XZ // Needs the IMeatsack declaration and the complete character hierarchy.
// FUNCTION: SHH 0x10ce63b0 ?CreateInstance@?$TScriptDefTemplate@UIBloodBoss@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6530 ?GetTypeInfo@?$TScriptDefTemplate@UIBloodBoss@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6560 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBloodBoss@@@@MAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6700 ??0IBloodBoss@@QAE@XZ
// FUNCTION: SHH 0x10ce6790 ?GetTypeInfo@IBloodBoss@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce67c0 ?IsTypeOf@IBloodBoss@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6860 ?GetParentTypeInfo@IBloodBoss@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6890 ?GetTypeName@IBloodBoss@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce68b0 ?IsEditorType@IBloodBoss@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce68c0 ?Movement_Drop@IBloodBoss@@UAE_NAAUTVector@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6970 ?CreateInstance@?$TScriptDefTemplate@UIAsphyxia@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6af0 ?GetTypeInfo@?$TScriptDefTemplate@UIAsphyxia@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6b20 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAsphyxia@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ce6d10 ?GetTypeInfo@IAsphyxia@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6d40 ?IsTypeOf@IAsphyxia@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6de0 ?GetParentTypeInfo@IAsphyxia@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6e10 ?GetTypeName@IAsphyxia@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6e30 ?IsEditorType@IAsphyxia@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce6ee0 ?CreateInstance@?$TScriptDefTemplate@UIAmnion@@@@UAEPAUIInstance@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce7060 ?GetTypeInfo@?$TScriptDefTemplate@UIAmnion@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce7090 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAmnion@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ce7290 ?GetTypeInfo@IAmnion@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce72c0 ?IsTypeOf@IAmnion@@UBE_NUTTypeInfoPrim@@@Z // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce7360 ?GetParentTypeInfo@IAmnion@@UBE?AUTTypeInfoPrim@@XZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce7390 ?GetTypeName@IAmnion@@UAEPBDXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.
// FUNCTION: SHH 0x10ce73b0 ?IsEditorType@IAmnion@@UBE_NXZ // Needs the complete ICharacter and ICharacterSilentHill layouts and vtables.

// GLOBAL: SHH 0x118f4c18
TCharacterInformation Info_Alex =
{
	"Alex", 69, 18, 69, 20, 30,
	{ 0 },
	{
		{ "Alex", "alex", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "youngAlex", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "alexSheriff", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "Truckeralex", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "alexOrderly", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "alexorder", 0, "ALX", 0, "alex\\alex" },
		{ "Alex", "alexPyramidHead", 0, "ALX", 0, "alex\\alex" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f4d40
TCharacterInformation Info_Elle =
{
	"Elle", 69, 10, 69, 10, 30,
	{ 0 },
	{
		{ "elle", "elle\\elle", 0, "ELE", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f4e68
TCharacterInformation Info_Sheriff =
{
	"Sheriff", 69, 10, 69, 10, 30,
	{ 0 },
	{
		{ "sjwheeler", "sjwheeler\\sjwheeler", 0, "WHE", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f4f90
TCharacterInformation Info_Doctor =
{
	"Doctor", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Doctor", "doctor\\doctor", 0, "FIT", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f50b8
TCharacterInformation Info_Curtis =
{
	"Curtis", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Curtis", "curtisackers\\curtisackers", 0, "CUR", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f51e0
TCharacterInformation Info_Joshua =
{
	"Joshua", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Joshua", "joshua\\joshua", 0, "JOS", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5308
TCharacterInformation Info_Adam =
{
	"Adam", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Adam", "adamsheperd\\adamsheperd", 0, "ADA", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5430
TCharacterInformation Info_Mayor =
{
	"Mayor", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Mayor", "mayorsb\\mayorsb", 0, "MAY", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5558
TCharacterInformation Info_Judge =
{
	"Judge", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "MargaretHolloway", "margaretholloway\\MargaretHolloway", 0, "JUD", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5680
TCharacterInformation Info_Lillian =
{
	"Lillian", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Lillian", "lillian\\lillian", 0, "LIL", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f57a8
TCharacterInformation Info_Feral =
{
	"Feral", 60, 18, 20, 18, 40,
	{ 0 },
	{
		{ "Feral", "feral", 0, "FRL", 0, "feral\\feral" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f58d0
TCharacterInformation Info_AxeHead =
{
	"AxeHead", 69, 15, 69, 25, 40,
	{ 0 },
	{
		{ "AxeHead", "axehead", 0, "AXH", 0, "axehead" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f59f8
TCharacterInformation Info_Lurker =
{
	"Lurker", 42, 10, 42, 10, 40,
	{ 0 },
	{
		{ "Lurker", "lurker\\lurker", 0, "LUR", 0, "lurker" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5b20
TCharacterInformation Info_Swarm =
{
	"Swarm", 12, 5, 12, 5, 20,
	{ 0 },
	{
		{ "Swarm", "swarm\\swarm", 0, "SWA", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5c48
TCharacterInformation Info_Smog =
{
	"Smog", 69, 10, 69, 17, 40,
	{ 0 },
	{
		{ "Smog", "smog\\smog", 0, "SMO", 0, "smog" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5d70
TCharacterInformation Info_Needler =
{
	"Needler", 85, 20, 50, 25, 40,
	{ 0 },
	{
		{ "Needler", "needler\\needler", 0, "NEE", 0, "needler" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5e98
TCharacterInformation Info_Nurse =
{
	"Nurse", 69, 10, 69, 15, 40,
	{ 0 },
	{
		{ "Nurse", "nurse\\nurse", 0, "NUR", 0, "nurse" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f5fc0
TCharacterInformation Info_Order =
{
	"Order", 69, 10, 69, 16, 30,
	{ 0 },
	{
		{ "Order", "order", 0, "OS1", 0, "alex" },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f60e8
TCharacterInformation Info_Siam =
{
	"Siam", 40, 5, 40, 25, 60,
	{ 0 },
	{
		{ "Siam", "siam\\siam", 0, "SIA", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f6210
TCharacterInformation Info_PyramidHead =
{
	"PyramidHead", 120, 32, 120, 10, 40,
	{ 0 },
	{
		{ "PyramidHead", "pyramidhead\\pyramidhead", 0, "PYR", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f6338
TCharacterInformation Info_Sepulcher =
{
	"Sepulcher", 150, 40, 150, 80, 40,
	{ 0 },
	{
		{ "Sepulcher", "sepulcher", 0, "SEP", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f6460
TCharacterInformation Info_Meatsack =
{
	"Meatsack", 65, 10, 65, 15, 35,
	{ 0 },
	{
		{ "meatsacks", "meatsacks", 0, "SEP", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f6588
TCharacterInformation Info_BloodBoss =
{
	"BloodBoss", 120, 30, 100, 18, 96,
	{ 0 },
	{
		{ "BloodBoss", "bloodboss", 0, "SCA", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f66b0
TCharacterInformation Info_Asphyxia =
{
	"Asphyxia", 120, 10, 120, 32, 40,
	{ 0 },
	{
		{ "Asphyxia", "asphyxia\\asphyxia", 0, "ASP", 0, 0 },
		{ 0 }
	},
	0
};

// GLOBAL: SHH 0x118f67d8
TCharacterInformation Info_Amnion =
{
	"Amnion", 69, 90, 69, 20, 40,
	{ 0 },
	{
		{ "Amnion", "amnion", 0, "AMN", 0, 0 },
		{ 0 }
	},
	0
};
