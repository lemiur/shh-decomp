#include "SHV_IType.h"
#include "SHV_IAlex.h"
#include "SHV_ISepulcher.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIAttributes.h"

// The macro names are not recorded. Each DefineControllers body opens with the character's attribute set,
// the default controllers when the class derives directly from ICharacter, and the parent's controllers.
#define CONTROLLERS_ATTRIBUTES(pChar) \
	TAIAttributes* pAttribs = (pChar)->GetAI()->GetAttributes(); \
	ICharacter* pOwner = (pChar);
#define CONTROLLERS_INHERIT() \
	CONTROLLERS_ATTRIBUTES(this) \
	bool bUse = false; \
	if (bUse) {} if (Parent::GetRTTI() == ICharacter::GetRTTI()) DefineDefaultControllers(this); Parent::DefineControllers();
void DefineDefaultControllers(ICharacter* pCharacter) // FUNCTION: SHH 0x10ce7450
{
	CONTROLLERS_ATTRIBUTES(pCharacter)



	pAttribs->Set_GoalSetName("HumanBasic");
	pAttribs->Set_ActionSetName("HumanBasic");
	pAttribs->Set_TargetActionSetName("HumanBasicTargeting");
	pAttribs->Set_ActivitySetName("TestSet");
	pAttribs->LoadSet("HumanBasic");

}

// Gives every Silent Hill character the basic human AI setup. Most of the classes below replace it with their
// own.
void ICharacterSilentHill::DefineControllers() // FUNCTION: SHH 0x10ce74d0
{

	CONTROLLERS_INHERIT();

}









// Loads Alex's AI attributes on top of the basic human goals and actions.
void IAlex::DefineControllers() // FUNCTION: SHH 0x10ce7550
{

	CONTROLLERS_INHERIT();

	pAttribs->LoadSet("AlexBasic");

}









// Gives Elle her own goals, actions and AI attributes, and very poor aim (5 percent accuracy).
void IElle::DefineControllers() // FUNCTION: SHH 0x10ce75e0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Elle");
	pAttribs->Set_ActionSetName("Elle");
	pAttribs->Set_TargetActionSetName("ElleTargeting");
	pAttribs->Set_ActivitySetName("Elle");

	pAttribs->LoadSet("Elle");

	pAttribs->Set_Accuracy(0.05f);

}


// Gives the sheriff his own goals, actions and AI attributes. His accuracy comes from the attribute set.
void ISheriff::DefineControllers() // FUNCTION: SHH 0x10ce76d0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Sheriff");
	pAttribs->Set_ActionSetName("Sheriff");
	pAttribs->Set_TargetActionSetName("SheriffTargeting");
	pAttribs->Set_ActivitySetName("Sheriff");

	pAttribs->LoadSet("Sheriff");



}









// Gives the doctor his own goals, actions and AI attributes, with 5 percent accuracy.
void IDoctor::DefineControllers() // FUNCTION: SHH 0x10ce77b0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Doctor");
	pAttribs->Set_ActionSetName("Doctor");
	pAttribs->Set_TargetActionSetName("DoctorTargeting");
	pAttribs->Set_ActivitySetName("Doctor");

	pAttribs->LoadSet("Doctor");

	pAttribs->Set_Accuracy(0.05f);

}


// Gives Curtis his own goals, actions and AI attributes, with 5 percent accuracy.
void ICurtis::DefineControllers() // FUNCTION: SHH 0x10ce78a0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Curtis");
	pAttribs->Set_ActionSetName("Curtis");
	pAttribs->Set_TargetActionSetName("CurtisTargeting");
	pAttribs->Set_ActivitySetName("Curtis");

	pAttribs->LoadSet("Curtis");

	pAttribs->Set_Accuracy(0.05f);

}


// Gives Joshua his own goals, actions and AI attributes, with 5 percent accuracy.
void IJoshua::DefineControllers() // FUNCTION: SHH 0x10ce7990
{

	CONTROLLERS_INHERIT();

	pAttribs->Set_GoalSetName("Joshua");
	pAttribs->Set_ActionSetName("Joshua");
	pAttribs->Set_TargetActionSetName("JoshuaTargeting");
	pAttribs->Set_ActivitySetName("Joshua");

	pAttribs->LoadSet("Joshua");

	pAttribs->Set_Accuracy(0.05f);

}


// Adds nothing of its own: Adam keeps the basic human AI.
void IAdam::DefineControllers() // FUNCTION: SHH 0x10ce7a80
{

	CONTROLLERS_INHERIT();

}

// Adds nothing of its own: the mayor keeps the basic human AI.
void IMayor::DefineControllers() // FUNCTION: SHH 0x10ce7b00
{

	CONTROLLERS_INHERIT();

}


// Adds nothing of its own: the judge keeps the basic human AI.
void IJudge::DefineControllers() // FUNCTION: SHH 0x10ce7b80
{

	CONTROLLERS_INHERIT();

}


// Adds nothing of its own: Lillian keeps the basic human AI.
void ILillian::DefineControllers() // FUNCTION: SHH 0x10ce7c00
{

	CONTROLLERS_INHERIT();

}








// Sets up the AI of the Feral: its own goals, actions, targeting and attribute set.
void IFeral::DefineControllers() // FUNCTION: SHH 0x10ce7c80
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Feral");
	pAttribs->Set_ActionSetName("Feral");
	pAttribs->Set_TargetActionSetName("FeralTargeting");
	pAttribs->Set_ActivitySetName("Feral");

	pAttribs->LoadSet("Feral");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the AxeHead: its own goals, actions, targeting and attribute set.
void IAxeHead::DefineControllers() // FUNCTION: SHH 0x10ce7d70
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("AxeHead");
	pAttribs->Set_ActionSetName("AxeHead");
	pAttribs->Set_TargetActionSetName("AxeHeadTargeting");
	pAttribs->Set_ActivitySetName("AxeHead");

	pAttribs->LoadSet("AxeHead");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Lurker: its own goals, actions, targeting and attribute set.
void ILurker::DefineControllers() // FUNCTION: SHH 0x10ce7e60
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Lurker");
	pAttribs->Set_ActionSetName("Lurker");
	pAttribs->Set_TargetActionSetName("LurkerTargeting");
	pAttribs->Set_ActivitySetName("Lurker");

	pAttribs->LoadSet("Lurker");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of a swarm bug: its own goals, actions, targeting and attribute set.
void ISwarm::DefineControllers() // FUNCTION: SHH 0x10ce7f50
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Swarm");
	pAttribs->Set_ActionSetName("Swarm");
	pAttribs->Set_TargetActionSetName("SwarmTargeting");
	pAttribs->Set_ActivitySetName("Swarm");

	pAttribs->LoadSet("Swarm");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Smog: its own goals, actions, targeting and attribute set.
void ISmog::DefineControllers() // FUNCTION: SHH 0x10ce8040
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Smog");
	pAttribs->Set_ActionSetName("Smog");
	pAttribs->Set_TargetActionSetName("SmogTargeting");
	pAttribs->Set_ActivitySetName("Smog");

	pAttribs->LoadSet("Smog");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Needler: its own goals, actions, targeting and attribute set.
void INeedler::DefineControllers() // FUNCTION: SHH 0x10ce8130
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Needler");
	pAttribs->Set_ActionSetName("Needler");
	pAttribs->Set_TargetActionSetName("NeedlerTargeting");
	pAttribs->Set_ActivitySetName("Needler");

	pAttribs->LoadSet("Needler");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Nurse: its own goals, actions, targeting and attribute set.
void INurse::DefineControllers() // FUNCTION: SHH 0x10ce8220
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Nurse");
	pAttribs->Set_ActionSetName("Nurse");
	pAttribs->Set_TargetActionSetName("NurseTargeting");
	pAttribs->Set_ActivitySetName("Nurse");

	pAttribs->LoadSet("Nurse");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of an Order soldier: goals, actions, targeting and attributes, with 5 percent accuracy.
void IOrder::DefineControllers() // FUNCTION: SHH 0x10ce8310
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Order");
	pAttribs->Set_ActionSetName("Order");
	pAttribs->Set_TargetActionSetName("OrderTargeting");
	pAttribs->Set_ActivitySetName("Order");

	pAttribs->LoadSet("Order");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Siam: its own goals, actions, targeting and attribute set.
void ISiam::DefineControllers() // FUNCTION: SHH 0x10ce8400
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Siam");
	pAttribs->Set_ActionSetName("Siam");
	pAttribs->Set_TargetActionSetName("SiamTargeting");
	pAttribs->Set_ActivitySetName("Siam");

	pAttribs->LoadSet("Siam");

	pAttribs->Set_Accuracy(0.05f);

}









// Sets up the AI of Pyramid Head: his own goals, actions, targeting and attribute set.
void IPyramidHead::DefineControllers() // FUNCTION: SHH 0x10ce84f0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("PyramidHead");
	pAttribs->Set_ActionSetName("PyramidHead");
	pAttribs->Set_TargetActionSetName("PyramidHeadTargeting");
	pAttribs->Set_ActivitySetName("PyramidHead");

	pAttribs->LoadSet("PyramidHead");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Sepulcher boss: its own goals, actions, targeting and attribute set.
void ISepulcher::DefineControllers() // FUNCTION: SHH 0x10ce85e0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Sepulcher");
	pAttribs->Set_ActionSetName("Sepulcher");
	pAttribs->Set_TargetActionSetName("SepulcherTargeting");
	pAttribs->Set_ActivitySetName("Sepulcher");

	pAttribs->LoadSet("Sepulcher");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the meat sacks that hang around the Sepulcher boss.
void IMeatsack::DefineControllers() // FUNCTION: SHH 0x10ce86d0
{

	CONTROLLERS_INHERIT();

	pAttribs->Set_GoalSetName("Meatsack");
	pAttribs->Set_ActionSetName("Meatsack");
	pAttribs->Set_TargetActionSetName("MeatsackTargeting");
	pAttribs->Set_ActivitySetName("Meatsack");

	pAttribs->LoadSet("Meatsack");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the BloodBoss: its own goals, actions, targeting and attribute set.
void IBloodBoss::DefineControllers() // FUNCTION: SHH 0x10ce87c0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("BloodBoss");
	pAttribs->Set_ActionSetName("BloodBoss");
	pAttribs->Set_TargetActionSetName("BloodBossTargeting");
	pAttribs->Set_ActivitySetName("BloodBoss");

	pAttribs->LoadSet("BloodBoss");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Asphyxia boss: its own goals, actions, targeting and attribute set.
void IAsphyxia::DefineControllers() // FUNCTION: SHH 0x10ce88b0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Asphyxia");
	pAttribs->Set_ActionSetName("Asphyxia");
	pAttribs->Set_TargetActionSetName("AsphyxiaTargeting");
	pAttribs->Set_ActivitySetName("Asphyxia");

	pAttribs->LoadSet("Asphyxia");

	pAttribs->Set_Accuracy(0.05f);

}


// Sets up the AI of the Amnion boss: its own goals, actions, targeting and attribute set.
void IAmnion::DefineControllers() // FUNCTION: SHH 0x10ce89a0
{

	CONTROLLERS_INHERIT();



	pAttribs->Set_GoalSetName("Amnion");
	pAttribs->Set_ActionSetName("Amnion");
	pAttribs->Set_TargetActionSetName("AmnionTargeting");
	pAttribs->Set_ActivitySetName("Amnion");

	pAttribs->LoadSet("Amnion");

	pAttribs->Set_Accuracy(0.05f);

}
