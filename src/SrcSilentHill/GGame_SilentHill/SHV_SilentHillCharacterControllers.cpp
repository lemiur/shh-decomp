#include "SHV_IType.h"
#include "SHV_IAlex.h"
#include "SHV_ISepulcher.h"
#include "../../SrcCore/GCore/GObjects/AI.h"
#include "../../SrcCore/GCore/AIAttributes.h"

// The macro names are not recorded. Each DefineControllers body opens with the character's attribute set,
// the default controllers when the class derives directly from ICharacter, and the parent's controllers.
#define CONTROLLERS_ATTRIBUTES(pChar) \
	TAIAttributes* pAttribs = (pChar)->GetAI()->GetAttributes(); \
	ICharacter* pOwner = (pChar);
#define CONTROLLERS_INHERIT() \
	CONTROLLERS_ATTRIBUTES(this) \
	bool bOverride = false; \
	if (Parent::GetRTTI() == ICharacter::GetRTTI()) DefineDefaultControllers(this); Parent::DefineControllers();
void DefineDefaultControllers(ICharacter* pCharacter) // FUNCTION: SHH 0x10ce7450
{
	CONTROLLERS_ATTRIBUTES(pCharacter)



	pAttribs->Set_GoalSetName("HumanBasic");
	pAttribs->Set_ActionSetName("HumanBasic");
	pAttribs->Set_TargetActionSetName("HumanBasicTargeting");
	pAttribs->Set_ActivitySetName("TestSet");
	pAttribs->LoadSet("HumanBasic");

}



void ICharacterSilentHill::DefineControllers() // STUB: SHH 0x10ce74d0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

}










void IAlex::DefineControllers() // STUB: SHH 0x10ce7550 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

	pAttribs->LoadSet("AlexBasic");

}










void IElle::DefineControllers() // STUB: SHH 0x10ce75e0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Elle");
	pAttribs->Set_ActionSetName("Elle");
	pAttribs->Set_TargetActionSetName("ElleTargeting");
	pAttribs->Set_ActivitySetName("Elle");

	pAttribs->LoadSet("Elle");

	pAttribs->Set_Accuracy(0.05f);

}



void ISheriff::DefineControllers() // STUB: SHH 0x10ce76d0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Sheriff");
	pAttribs->Set_ActionSetName("Sheriff");
	pAttribs->Set_TargetActionSetName("SheriffTargeting");
	pAttribs->Set_ActivitySetName("Sheriff");

	pAttribs->LoadSet("Sheriff");



}










void IDoctor::DefineControllers() // STUB: SHH 0x10ce77b0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Doctor");
	pAttribs->Set_ActionSetName("Doctor");
	pAttribs->Set_TargetActionSetName("DoctorTargeting");
	pAttribs->Set_ActivitySetName("Doctor");

	pAttribs->LoadSet("Doctor");

	pAttribs->Set_Accuracy(0.05f);

}



void ICurtis::DefineControllers() // STUB: SHH 0x10ce78a0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Curtis");
	pAttribs->Set_ActionSetName("Curtis");
	pAttribs->Set_TargetActionSetName("CurtisTargeting");
	pAttribs->Set_ActivitySetName("Curtis");

	pAttribs->LoadSet("Curtis");

	pAttribs->Set_Accuracy(0.05f);

}



void IJoshua::DefineControllers() // STUB: SHH 0x10ce7990 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

	pAttribs->Set_GoalSetName("Joshua");
	pAttribs->Set_ActionSetName("Joshua");
	pAttribs->Set_TargetActionSetName("JoshuaTargeting");
	pAttribs->Set_ActivitySetName("Joshua");

	pAttribs->LoadSet("Joshua");

	pAttribs->Set_Accuracy(0.05f);

}



void IAdam::DefineControllers() // STUB: SHH 0x10ce7a80 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

}


void IMayor::DefineControllers() // STUB: SHH 0x10ce7b00 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

}



void IJudge::DefineControllers() // STUB: SHH 0x10ce7b80 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

}



void ILillian::DefineControllers() // STUB: SHH 0x10ce7c00 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

}









void IFeral::DefineControllers() // STUB: SHH 0x10ce7c80 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Feral");
	pAttribs->Set_ActionSetName("Feral");
	pAttribs->Set_TargetActionSetName("FeralTargeting");
	pAttribs->Set_ActivitySetName("Feral");

	pAttribs->LoadSet("Feral");

	pAttribs->Set_Accuracy(0.05f);

}



void IAxeHead::DefineControllers() // STUB: SHH 0x10ce7d70 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("AxeHead");
	pAttribs->Set_ActionSetName("AxeHead");
	pAttribs->Set_TargetActionSetName("AxeHeadTargeting");
	pAttribs->Set_ActivitySetName("AxeHead");

	pAttribs->LoadSet("AxeHead");

	pAttribs->Set_Accuracy(0.05f);

}



void ILurker::DefineControllers() // STUB: SHH 0x10ce7e60 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Lurker");
	pAttribs->Set_ActionSetName("Lurker");
	pAttribs->Set_TargetActionSetName("LurkerTargeting");
	pAttribs->Set_ActivitySetName("Lurker");

	pAttribs->LoadSet("Lurker");

	pAttribs->Set_Accuracy(0.05f);

}



void ISwarm::DefineControllers() // STUB: SHH 0x10ce7f50 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Swarm");
	pAttribs->Set_ActionSetName("Swarm");
	pAttribs->Set_TargetActionSetName("SwarmTargeting");
	pAttribs->Set_ActivitySetName("Swarm");

	pAttribs->LoadSet("Swarm");

	pAttribs->Set_Accuracy(0.05f);

}



void ISmog::DefineControllers() // STUB: SHH 0x10ce8040 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Smog");
	pAttribs->Set_ActionSetName("Smog");
	pAttribs->Set_TargetActionSetName("SmogTargeting");
	pAttribs->Set_ActivitySetName("Smog");

	pAttribs->LoadSet("Smog");

	pAttribs->Set_Accuracy(0.05f);

}



void INeedler::DefineControllers() // STUB: SHH 0x10ce8130 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Needler");
	pAttribs->Set_ActionSetName("Needler");
	pAttribs->Set_TargetActionSetName("NeedlerTargeting");
	pAttribs->Set_ActivitySetName("Needler");

	pAttribs->LoadSet("Needler");

	pAttribs->Set_Accuracy(0.05f);

}



void INurse::DefineControllers() // STUB: SHH 0x10ce8220 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Nurse");
	pAttribs->Set_ActionSetName("Nurse");
	pAttribs->Set_TargetActionSetName("NurseTargeting");
	pAttribs->Set_ActivitySetName("Nurse");

	pAttribs->LoadSet("Nurse");

	pAttribs->Set_Accuracy(0.05f);

}



void IOrder::DefineControllers() // STUB: SHH 0x10ce8310 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Order");
	pAttribs->Set_ActionSetName("Order");
	pAttribs->Set_TargetActionSetName("OrderTargeting");
	pAttribs->Set_ActivitySetName("Order");

	pAttribs->LoadSet("Order");

	pAttribs->Set_Accuracy(0.05f);

}



void ISiam::DefineControllers() // STUB: SHH 0x10ce8400 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Siam");
	pAttribs->Set_ActionSetName("Siam");
	pAttribs->Set_TargetActionSetName("SiamTargeting");
	pAttribs->Set_ActivitySetName("Siam");

	pAttribs->LoadSet("Siam");

	pAttribs->Set_Accuracy(0.05f);

}










void IPyramidHead::DefineControllers() // STUB: SHH 0x10ce84f0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("PyramidHead");
	pAttribs->Set_ActionSetName("PyramidHead");
	pAttribs->Set_TargetActionSetName("PyramidHeadTargeting");
	pAttribs->Set_ActivitySetName("PyramidHead");

	pAttribs->LoadSet("PyramidHead");

	pAttribs->Set_Accuracy(0.05f);

}



void ISepulcher::DefineControllers() // STUB: SHH 0x10ce85e0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Sepulcher");
	pAttribs->Set_ActionSetName("Sepulcher");
	pAttribs->Set_TargetActionSetName("SepulcherTargeting");
	pAttribs->Set_ActivitySetName("Sepulcher");

	pAttribs->LoadSet("Sepulcher");

	pAttribs->Set_Accuracy(0.05f);

}



void IMeatsack::DefineControllers() // STUB: SHH 0x10ce86d0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();

	pAttribs->Set_GoalSetName("Meatsack");
	pAttribs->Set_ActionSetName("Meatsack");
	pAttribs->Set_TargetActionSetName("MeatsackTargeting");
	pAttribs->Set_ActivitySetName("Meatsack");

	pAttribs->LoadSet("Meatsack");

	pAttribs->Set_Accuracy(0.05f);

}



void IBloodBoss::DefineControllers() // STUB: SHH 0x10ce87c0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("BloodBoss");
	pAttribs->Set_ActionSetName("BloodBoss");
	pAttribs->Set_TargetActionSetName("BloodBossTargeting");
	pAttribs->Set_ActivitySetName("BloodBoss");

	pAttribs->LoadSet("BloodBoss");

	pAttribs->Set_Accuracy(0.05f);

}



void IAsphyxia::DefineControllers() // STUB: SHH 0x10ce88b0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Asphyxia");
	pAttribs->Set_ActionSetName("Asphyxia");
	pAttribs->Set_TargetActionSetName("AsphyxiaTargeting");
	pAttribs->Set_ActivitySetName("Asphyxia");

	pAttribs->LoadSet("Asphyxia");

	pAttribs->Set_Accuracy(0.05f);

}



void IAmnion::DefineControllers() // STUB: SHH 0x10ce89a0 // the RTTI compare takes eax where ours takes edx (one register further in the rotation); locals and frame agree
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Amnion");
	pAttribs->Set_ActionSetName("Amnion");
	pAttribs->Set_TargetActionSetName("AmnionTargeting");
	pAttribs->Set_ActivitySetName("Amnion");

	pAttribs->LoadSet("Amnion");

	pAttribs->Set_Accuracy(0.05f);

}
