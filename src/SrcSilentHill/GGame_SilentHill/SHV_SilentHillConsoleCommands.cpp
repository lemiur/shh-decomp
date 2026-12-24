#include "SHV_SilentHillConsoleCommands.h"
#include "StdDynArray.hpp"
#include "SHV_DialogueTreeSystem.h"
#include "SHV_ITriggerCinematicLoad.h"
#include "../../SrcCore/GCore/GOPhysics.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/DialogueEngine.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/TGameFacialAnimation.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "StdString.h"
#include "StdRtti.h"
#include "VariableOperationNames.h"
bool TConsoleCommandPhysicsSnapshot::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6350
{
	return physics::debug::SnapshotWorld();
}

// Does nothing, although the command's help promises screenshots of all maps in the level.
bool TConsoleCommandCreateMapScreenshots::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6370
{










	return true;
}
// Runs "emo TAG Emotion [duration] [interpTime]": changes the facial expression of a speaker.
bool TConsoleCommandEmo::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10df6380
{
	if (args.Length() < 3)
	{
		g_lpConsole->printf(TString("invalid EMO event parameters: should be \"emo TAG Emotion [duration] [interpTime]\"."));
	}
	else
	{
		TString tag = args[1];
		tag.ToUpper();
		ICharacter* pActorObj = rtti_cast<ICharacter>(TGO::Interface_DialogueEngine()->GetActorFromTag(tag));
		if (!pActorObj)
		{
			g_lpConsole->printf(TString("couldn't find an actor with speaker tag \"%s\".", *tag));
		}
		else
		{
			float duration = (args.Length() >= 4) ? AToF(*args[3]) : 0.0f;
			float interpTime = (args.Length() >= 5) ? AToF(*args[4]) : 0.2f;
			pActorObj->GetFA().SetExpression(*args[2], duration, interpTime);
			g_lpConsole->printf(TString("Speaker %s changed to emotion %s (duration %f interp %f).", *args[1], *args[2], duration, interpTime));
		}
	}
	return true;

}
// Makes all answers in every dialogue tree available again. Selects the first topic if it was not used up.
bool TConsoleCommandResetDialogueTrees::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6650
{
	TArray<IObject*> dList;
	TGO::List_GetAllObjects(dList);
	for (int i = 0; i < dList.Length(); ++i)
	{
		IDialogueTree* pThisDiaTree = rtti_cast<IDialogueTree>(dList[i]);
		if (pThisDiaTree)
		{
			g_lpConsole->printf(TString("Resetting dialogue tree with ID %d", pThisDiaTree->GetID()));
			pThisDiaTree->GetTreeData()->EnableTree();
			pThisDiaTree->GetTreeData()->SetActiveTopic(pThisDiaTree->GetTreeData()->GetFirstTopic());

			TArray<TDialogueTreeTopic*> topics;
			pThisDiaTree->GetTreeData()->GetTopicList(topics);
			for (int topicNdx = 0; topicNdx < topics.Length(); ++topicNdx)
			{
				TDialogueTreeTopic* pThisTopic = topics[topicNdx];
				TArray<TDialogueTreeResponse*> responses;
				pThisTopic->GetResponseList(responses);

				for (int resNdx = 0; resNdx < responses.Length(); ++resNdx)
				{
					TDialogueTreeResponse* pThisRes = responses.At(resNdx);
					pThisRes->Unghost();
				}
			}
		}
	}
	return true;
}
// Meant to set "KilledMom" for the ending, but only changes a local copy, so the variable stays as it was.
bool TConsoleCommandSetMomKilled::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df68d0
{
	TIDString idVar = TIDStringLiteral("KilledMom");
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"KilledMom\" variable!");
	return false;
}
// Meant to set "ForgaveDad" for the ending, but only changes a local copy, so nothing is saved.
bool TConsoleCommandSetDadForgiven::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df69f0
{
	TIDString idVar = TIDStringLiteral("ForgaveDad");
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"ForgaveDad\" variable!");
	return false;
}
// Meant to set "SavedWheeler" for the ending, but only changes a local copy, so nothing is saved.
bool TConsoleCommandSetWheelerSaved::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6b10
{
	TIDString idVar = TIDStringLiteral("SavedWheeler");

	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"SavedWheeler\" variable!");
	return false;
}
// Prints the three choices that decide the ending: Wheeler saved, Dad forgiven and Mom killed.
bool TConsoleCommandShowEndingVars::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6c30
{
	TVariableDefinition varDef;

	TIDString widVar = TIDStringLiteral("SavedWheeler");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(widVar, varDef))
	{
		g_lpConsole->printf(TString("Wheeler Saved (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"SavedWheeler\" variable!");

	TIDString didVar = TIDStringLiteral("ForgaveDad");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(didVar, varDef))
	{
		g_lpConsole->printf(TString("Dad Forgiven (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"ForgaveDad\" variable!");

	TIDString midVar = TIDStringLiteral("KilledMom");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(midVar, varDef))
	{
		g_lpConsole->printf(TString("Mom Killed (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"KilledMom\" variable!");

	return true;
}

// Loads the cinematic with the number given as the first argument. Index 0 loads nothing.
bool TConsoleCommandLoadCinematic::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6ef0
{
	if (dArgs.Length() < 2 || !dArgs[1].IsInt())
		return false;

	int iCinIndex = AToI(*dArgs[1]);
	ITriggerCinematicLoad::LoadCinematicAtIndex(iCinIndex);

	return true;
}

// FUNCTION: SHH 0x10df7270 ??4?$TArray@PAUTDialogueTreeResponse@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10df7350 ??$rtti_cast@UIDialogueTree@@@@YAPAUIDialogueTree@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10df73c0 ?Reset@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ
// FUNCTION: SHH 0x10df7470 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10df7500 ??$Add@PBQAUTDialogueTreeResponse@@@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPBQAUTDialogueTreeResponse@@0@Z
