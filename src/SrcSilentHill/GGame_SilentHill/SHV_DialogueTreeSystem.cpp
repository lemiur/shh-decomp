#include "XMLHeader.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "SHV_DialogueTreeSystem.h"
#include "GO.h"
#include "DialogueEngine.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "ICameraControl.h"
#include "TCharacterHeadTracker.h"
#include "../../SrcCore/GMesh/GMAnimMesh.h"
#include "SHV_ICharacterSilentHill.h"
#include "XMLDataLoader.h"
// The PDB records each trigger factory branch on one line. The macro name is unrecorded.
#define DESERIALIZE_DIALOGUE_TRIGGER(TriggerType) \
	if (StrICmp(name, TriggerType::XML_GetName()) == 0) \
	{ \
		TriggerType* pTrigger = new TriggerType; \
		pTrigger->XML_Serialize(f); \
		return pTrigger; \
	}
#include "SHV_Swarm.h"
#include "../../SrcCore/GCore/GObjects/XMLSpecialFXManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "RenderAPI.h"
// GLOBAL: SHH 0x118f8538
const char* DIALOGUE_TREE_COMMANDS[] = { "Up", "Right", "Down", "Left", 0 };
// GLOBAL: SHH 0x118f854c
const char* NEW_DIALOGUE_TREE_COMMANDS[] = { "Y", "X", "A", "B", 0 };
struct TDialogueTreeResponseSerializer
{
	TDialogueTreeResponseSerializer();
	TDialogueTreeResponse* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
struct TDialogueTreeTopicSerializer
{
	TDialogueTreeTopicSerializer();
	TDialogueTreeTopic* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
struct TDialogueTreeConversationSerializer
{
	TDialogueTreeConversationSerializer();
	TDialogueTreeConversation* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
struct TDialogueTreeVariableListenerSerializer
{
	TDialogueTreeVariableListenerSerializer();
	TDialogueTreeVariableListener* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
// Creates the right kind of trigger for each trigger element in a dialogue tree file.
struct TDialogueTreeTriggerSerializer
{
	TDialogueTreeTriggerSerializer();
	TDialogueTreeTrigger* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
TDialogueTreeResponseSerializer::TDialogueTreeResponseSerializer() // FUNCTION: SHH 0x10d3f460
{

}
// Creates and reads a response if the element is one. Returns null for any other element.
TDialogueTreeResponse* TDialogueTreeResponseSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f470
{
	if (StrICmp(name, TDialogueTreeResponse::XML_GetName()) == 0)
	{
		TDialogueTreeResponse* pItem = new TDialogueTreeResponse;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeTopicSerializer::TDialogueTreeTopicSerializer() // FUNCTION: SHH 0x10d3f510
{
}
// Creates and reads a topic if the element is one. Returns null for any other element.
TDialogueTreeTopic* TDialogueTreeTopicSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f520
{
	if (StrICmp(name, TDialogueTreeTopic::XML_GetName()) == 0)
	{
		TDialogueTreeTopic* pItem = new TDialogueTreeTopic;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeConversationSerializer::TDialogueTreeConversationSerializer() // FUNCTION: SHH 0x10d3f5c0
{
}
// Creates and reads a conversation if the element is one. Returns null for any other element.
TDialogueTreeConversation* TDialogueTreeConversationSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f5d0
{
	if (StrICmp(name, TDialogueTreeConversation::XML_GetName()) == 0)
	{
		TDialogueTreeConversation* pItem = new TDialogueTreeConversation;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeVariableListenerSerializer::TDialogueTreeVariableListenerSerializer() // FUNCTION: SHH 0x10d3f670
{
}
// Creates and reads a variable listener if the element is one. Returns null for any other element.
TDialogueTreeVariableListener* TDialogueTreeVariableListenerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f680
{
	if (StrICmp(name, TDialogueTreeVariableListener::XML_GetName()) == 0)
	{
		TDialogueTreeVariableListener* pItem = new TDialogueTreeVariableListener;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeTriggerSerializer::TDialogueTreeTriggerSerializer() // FUNCTION: SHH 0x10d3f720
{
}

// Creates and reads the trigger type that the element names. Returns null for an unknown type.
TDialogueTreeTrigger* TDialogueTreeTriggerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f730
{
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerStartConversation)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeTopic)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerGhostResponse)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerUnghostResponse)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerExitTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerGameObject)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerDisableTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerEnableTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeFirstConversation)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeFirstTopic)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeRefusal)

	return 0;
}
#undef DESERIALIZE_DIALOGUE_TRIGGER


// Starts without a variable to watch and without triggers.
TDialogueTreeVariableListener::TDialogueTreeVariableListener() // FUNCTION: SHH 0x10d3fd10
{
}

// Deletes the triggers it owns.
TDialogueTreeVariableListener::~TDialogueTreeVariableListener() // FUNCTION: SHH 0x10d3fd70
{
	ClearAndDelete(m_dTriggerList);
}
// Reads or writes the name of the watched game variable and the triggers that depend on it.
void TDialogueTreeVariableListener::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d3fde0
{
	f.XML_Attr("VariableName", m_variableName);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}
// Fires the triggers if the watched variable is true.
void TDialogueTreeVariableListener::Stimulate() // FUNCTION: SHH 0x10d3fe40
{
	if (TestVariable() == true)
		SendTriggers();
}
// Returns the variable's value. An unknown one, or one that is not a bool (with a warning), counts as false.
bool TDialogueTreeVariableListener::TestVariable() const // FUNCTION: SHH 0x10d3fe70
{
	TVariableDefinition variable;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(m_variableName, variable))
	{
		if (variable.m_eType == VARTYPE_Bool)
			return variable.m_bValue;

		Warning(WARNING_LevelDesign, TString("Dialogue Tree Testing variable which is not a boolean."));
		return false;
	}
	return false;
}

// Fires all triggers of this listener.
void TDialogueTreeVariableListener::SendTriggers() // FUNCTION: SHH 0x10d40000
{
	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)
	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}



// Starts as a selectable answer on the A button that does not end the dialogue.
TDialogueTreeResponse::TDialogueTreeResponse() // FUNCTION: SHH 0x10d40060
	: m_eCommand(DTC_A), m_bGhosted(false), m_bIsExitResponse(false)
{
}

// Deletes the triggers it owns.
TDialogueTreeResponse::~TDialogueTreeResponse() // FUNCTION: SHH 0x10d400f0
{
	ClearAndDelete(m_dTriggerList);
}
// Reads or writes the answer: its text, triggers and flags. "Command" and "Button" both set the button.
void TDialogueTreeResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d40170
{
	f.XML_Attr("StartGhosted", m_bGhosted);
	f.XML_Attr("IsExitResponse", m_bIsExitResponse);
	f.XML_Attr("Name", m_responseName);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_EnumAttr("Command", reinterpret_cast<int&>(m_eCommand), DIALOGUE_TREE_COMMANDS);
	f.XML_EnumAttr("Button", reinterpret_cast<int&>(m_eCommand), NEW_DIALOGUE_TREE_COMMANDS);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}
// Saves or restores whether the answer is ghosted, that is, not on offer.
void TDialogueTreeResponse::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d40220
{
	archive << m_bGhosted;
}
// Plays the answer's "chosen" animation on the HUD and fires its triggers.
void TDialogueTreeResponse::Select() // FUNCTION: SHH 0x10d40250
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_AnimateResponse(GetButton());
	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)


	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}
int TDialogueTreeResponse::GetButton() const // FUNCTION: SHH 0x10d402d0
{
	switch (m_eCommand)
	{
	case DTC_A: return 46;
	case DTC_B: return 49;
	case DTC_X: return 54;
	case DTC_Y: return 55;
	}

	return 93;
}



// Starts without a line to speak and without triggers.
TDialogueTreeConversation::TDialogueTreeConversation() // FUNCTION: SHH 0x10d40330
{
}

// Deletes the triggers it owns.
TDialogueTreeConversation::~TDialogueTreeConversation() // FUNCTION: SHH 0x10d403d0
{
	ClearAndDelete(m_dTriggerList);
}
// Reads or writes the spoken line (type, tag, line id, speaker), the name, and the triggers for its end.
void TDialogueTreeConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d40480
{
	f.XML_Attr("DialogueType", m_dialogueType);
	f.XML_Attr("DialogueTag", m_dialogueTag);
	f.XML_Attr("LineID", m_lineID);
	f.XML_Attr("SpeakerTag", m_speakerTag);
	f.XML_Attr("Name", m_conversationName);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}
// Stores nothing: a conversation keeps no state in a saved game.
void TDialogueTreeConversation::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d40510
{
}

// Speaks the line, unless it already plays. If no speaker is named, the line is found by its tag alone.
void TDialogueTreeConversation::Play() // FUNCTION: SHH 0x10d40520
{
	if (IsPlaying())
		return;

	IObject* pSpeaker = TGO::Interface_DialogueEngine()->GetActorFromTag(m_speakerTag);
	TString listenerTag;

	if (m_speakerTag.IsEmpty())
		TGO::Interface_DialogueEngine()->SetDialogueTreeActive(true);

	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(pSpeaker, m_dialogueType, m_dialogueTag, listenerTag, m_speakerTag, m_lineID);
}




// Fires the triggers that follow the line, which can open the next topic or start another line. Does nothing
// while the line is still being spoken.
void TDialogueTreeConversation::End() // FUNCTION: SHH 0x10d40620
{
	if (IsPlaying())
		return;



	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);

	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)
	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}

// Stops the line without firing its triggers, but lets its sound play on. Does nothing if it is not playing.
void TDialogueTreeConversation::Abort() // FUNCTION: SHH 0x10d406a0
{
	if (!IsPlaying())
		return;



	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);


	TGO::Interface_DialogueEngine()->StopDialogLine(m_playingThread, false);
}
// Returns true while the line is being spoken.
bool TDialogueTreeConversation::IsPlaying() const // FUNCTION: SHH 0x10d406f0
{
	return TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread);
}
// Returns the topic that the first topic-changing trigger leads to, or an empty name if there is none.
TIDString TDialogueTreeConversation::GetNextTopicName() const // FUNCTION: SHH 0x10d40710
{
	for (int i = 0; i < m_dTriggerList.Length(); ++i)
	{
		TDialogueTreeTriggerChangeTopic* pTrigger = rtti_cast<TDialogueTreeTriggerChangeTopic>(m_dTriggerList[i]);
		if (pTrigger)
			return pTrigger->GetTargetTopicName();
	}
	return TIDStringLiteral("");
}
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "input.h"
#include "StdGlobalResource.h"
#include <dinput.h>
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
TDialogueTreeTopic::TDialogueTreeTopic() // FUNCTION: SHH 0x10d407b0
{
	for (int i = 0; i < DTC_Count; ++i)
		m_dCurrentResponseList[i] = 0;
}


// Deletes the responses it owns.
TDialogueTreeTopic::~TDialogueTreeTopic() // FUNCTION: SHH 0x10d40850
{
	ClearAndDelete(m_dResponseList);
}
// Reads or writes the topic's name, description tag and responses.
void TDialogueTreeTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d408d0
{
	f.XML_Attr("Name", m_topicName);
	f.XML_Attr("DescriptionTag", m_descriptionTag);
	f.XML_ElementInstanceList(TDialogueTreeResponseSerializer(), m_dResponseList, INT_MAX);
}
// Saves or restores which of the topic's answers are ghosted.
void TDialogueTreeTopic::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d40940
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
		m_dResponseList[i]->SerializePersistentData(aArchive);
}


// Offers the topic's answers on the HUD. If none is left to choose, it closes the dialogue tree instead.
void TDialogueTreeTopic::Activate() // FUNCTION: SHH 0x10d409a0
{
	UpdateResponses();


	bool bEmpty = true;


	for (int i = 0; i < DTC_Count; ++i)
		if (m_dCurrentResponseList[i])
			bEmpty = false;

	if (bEmpty)
		IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, 0, 0, 0);
	else
		UpdateUserInterface();
}
// Removes the answers from the HUD.
void TDialogueTreeTopic::Deactivate() // FUNCTION: SHH 0x10d40a20
{
	ClearUserInterface();
}
// Refills each button that has no answer, or a ghosted one, with the next answer available for it.
void TDialogueTreeTopic::UpdateResponses() // FUNCTION: SHH 0x10d40a40
{
	for (int i = 0; i < DTC_Count; ++i)
	{
		if (!m_dCurrentResponseList[i] || m_dCurrentResponseList[i]->IsGhosted())
			m_dCurrentResponseList[i] = GetNextAvailableResponse(static_cast<TDialogueTreeCommand>(i));
	}
}
// Returns the first answer for a button that is neither ghosted nor shown already, or null.
TDialogueTreeResponse* TDialogueTreeTopic::GetNextAvailableResponse(TDialogueTreeCommand eCommand) const // FUNCTION: SHH 0x10d40ab0
{
	for (int i = 0, maxLength = m_dResponseList.Length(); i < maxLength; ++i)
	{
		if (m_dResponseList[i]->IsGhosted() == true)
			continue;

		if (m_dResponseList[i]->GetCommand() != eCommand)
			continue;

		bool bAlreadyUsed = false;

		for (int j = 0; j < DTC_Count; ++j)
		{
			if (m_dResponseList[i] == m_dCurrentResponseList[j])
			{
				bAlreadyUsed = true;
			}
		}

		if (bAlreadyUsed)
			continue;

		return m_dResponseList[i];
	}
	return 0;
}
// Sends the text and button of the four current answers to the HUD. Unused places get an empty text.
void TDialogueTreeTopic::UpdateUserInterface() // FUNCTION: SHH 0x10d40bb0
{
	TArray<TDialogueTreeUIData> dResponseList;

	for (int i = 0; i < DTC_Count; ++i)
	{
		TDialogueTreeUIData newData;
		if (m_dCurrentResponseList[i])
		{
			newData.textTag = m_dCurrentResponseList[i]->GetTextTag();
			newData.eCommand = m_dCurrentResponseList[i]->GetButton();
		}
		else
		{
			newData.textTag = TIDStringLiteral("");
			newData.eCommand = 93;
		}
		dResponseList.Add(newData);
	}
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_ActivateResponseList(dResponseList);
}


// Hides the answers on the HUD.
void TDialogueTreeTopic::ClearUserInterface() // FUNCTION: SHH 0x10d40d00
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_DeactivateResponseList();
}
// Selects the answer whose button is pressed or that the mouse clicks on. Returns true if one was chosen.
bool TDialogueTreeTopic::ScanTopicInput() // FUNCTION: SHH 0x10d40d20
{
	bool bClicked = false;
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		bClicked = TGO::GetButton(static_cast<unsigned char>(79), static_cast<unsigned char>(INPUT_STREAM_INVALID), true);
	for (int i = 0; i < DTC_Count; ++i)
	{
		if (!m_dCurrentResponseList[i]) continue;
		unsigned char eCommand = static_cast<unsigned char>(m_dCurrentResponseList[i]->GetButton());
		bool hovered = false;
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			TIDString hoverControllers[DTC_Count] = { TIDStringLiteral("DialogueHover_First"), TIDStringLiteral("DialogueHover_Second"), TIDStringLiteral("DialogueHover_Third"), TIDStringLiteral("DialogueHover_Fourth") };
			_UI::TUICursorHoverController* pHoverController = static_cast<_UI::TUICursorHoverController*>(_UI::IUIManager::Instance()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(hoverControllers[i]));
			if (pHoverController) hovered = pHoverController->IsHovering();
		}
		if (TGO::GetButton(eCommand, static_cast<unsigned char>(INPUT_STREAM_INVALID), true) || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bClicked && hovered))
		{ m_dCurrentResponseList[i]->Select(); Deactivate(); return true; }
	}
	return false;
}
TDialogueTreeResponse* TDialogueTreeTopic::GetResponse(TIDString name) const // FUNCTION: SHH 0x10d40f70
{
	for (int i = 0, maxLength = m_dResponseList.Length(); i < maxLength; ++i)
	{
		if (m_dResponseList[i]->GetResponseName() == name)
			return m_dResponseList[i];
	}
	return 0;
}

// Returns true if at least one answer is not ghosted.
bool TDialogueTreeTopic::HasAvailableResponse() const // FUNCTION: SHH 0x10d410c0
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
	{
		if (m_dResponseList[i] && !m_dResponseList[i]->IsGhosted())
			return true;
	}
	return false;
}

// Returns true if an answer is left that does not simply end the dialogue.
bool TDialogueTreeTopic::HasAvailableNonExitResponse() const // FUNCTION: SHH 0x10d41140
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
	{
		if (m_dResponseList[i] && !m_dResponseList[i]->IsGhosted() && !m_dResponseList[i]->IsExitResponse())
			return true;
	}
	return false;
}







// Starts empty and enabled, with the standard "talk" text as the prompt that invites the player.
TDialogueTreeData::TDialogueTreeData() // FUNCTION: SHH 0x10d411e0
	: m_pActiveTopic(0), m_pActiveConversation(0), m_refusalThread(-1), m_bDisabled(false)
{
	m_invitationTextTag = TIDStringLiteral("IDS_DIALOGUE_TREE_TALK");
}
// Deletes the topics, conversations and variable listeners it owns.
TDialogueTreeData::~TDialogueTreeData() // FUNCTION: SHH 0x10d41350
{
	ClearAndDelete(m_dTopicList);
	ClearAndDelete(m_dConversationList);
	ClearAndDelete(m_dVariableListenerList);
}
// Reads or writes the whole tree: starting point, prompt, refusal line, topics, conversations and listeners.
void TDialogueTreeData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d41480
{
	f.XML_Attr("FirstTopic", m_firstTopic);
	f.XML_Attr("FirstConversation", m_firstConversation);
	f.XML_Attr("Name", m_treeName);
	f.XML_Attr("InvitationTextTag", m_invitationTextTag);
	f.XML_Attr("RefusalDialogueType", m_refusalDialogueType);
	f.XML_Attr("RefusalDialogueTag", m_refusalDialogueTag);
	f.XML_Attr("RefusalLineID", m_refusalLineID);
	f.XML_Attr("RefusalSpeakerTag", m_refusalSpeakerTag);
	f.XML_Attr("RefusalListenerTag", m_refusalListenerTag);
	f.XML_ElementInstanceList(TDialogueTreeTopicSerializer(), m_dTopicList, INT_MAX);
	f.XML_ElementInstanceList(TDialogueTreeConversationSerializer(), m_dConversationList, INT_MAX);
	f.XML_ElementInstanceList(TDialogueTreeVariableListenerSerializer(), m_dVariableListenerList, INT_MAX);
}

// Saves or restores what the dialogue has changed so far: the starting topic and conversation, whether the tree
// is disabled, and which answers are ghosted.
void TDialogueTreeData::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d415b0
{
	m_firstTopic.Serialize(archive);
	m_firstConversation.Serialize(archive);
	archive << m_bDisabled;

	for (int i = 0; i < m_dTopicList.Length(); ++i)
	{
		m_dTopicList[i]->SerializePersistentData(archive);
	}

	for (int i = 0; i < m_dConversationList.Length(); ++i)
	{
		m_dConversationList[i]->SerializePersistentData(archive);
	}
}
// Ends the current conversation once its line is over, and counts down its minimum time.
void TDialogueTreeData::Tick(float elapsed) // FUNCTION: SHH 0x10d41680
{
	TickActiveConversation();
	m_minimumConversationCountdown -= elapsed;
}

// Ends the current conversation when it no longer plays, but not before its minimum time is over.
void TDialogueTreeData::TickActiveConversation() // FUNCTION: SHH 0x10d416c0
{
	if (!GetActiveConversation())
		return;

	if (m_minimumConversationCountdown > 0.0)
		return;

	if (!GetActiveConversation()->IsPlaying())
		EndActiveConversation();
}

// Ends the current conversation and lets its triggers run, which may already have started another one.
void TDialogueTreeData::EndActiveConversation() // FUNCTION: SHH 0x10d41720
{
	TDialogueTreeConversation* pConversation = m_pActiveConversation;
	if (pConversation)
		pConversation->End();

	// End can trigger a change of conversation.
	if (m_pActiveConversation == pConversation)
		m_pActiveConversation = 0;
}



// Lets every variable listener check its game variable and fire its triggers if the variable is true.
void TDialogueTreeData::StimulateVariableListeners() // FUNCTION: SHH 0x10d41760
{
	for (int i = 0, nListeners = m_dVariableListenerList.Length(); i < nListeners; ++i)
		m_dVariableListenerList[i]->Stimulate();
}


// Returns true if the tree is switched off, or if its first topic is missing or has nothing left to talk about.
bool TDialogueTreeData::IsDisabled() const // FUNCTION: SHH 0x10d417b0
{
	if (m_bDisabled)
		return true;

	TDialogueTreeTopic* pTopic = GetFirstTopic();
	if (!pTopic)
		return true;

	if (!pTopic->HasAvailableNonExitResponse())
		return true;

	return false;
}

// Speaks the line that turns the player away when the tree has nothing to say.
void TDialogueTreeData::PlayRefusal() // FUNCTION: SHH 0x10d41800
{
	IObject* pSpeaker = TGO::Interface_DialogueEngine()->GetActorFromTag(m_refusalSpeakerTag);


	if (m_refusalSpeakerTag.IsEmpty())
	{
		TGO::Interface_DialogueEngine()->SetDialogueTreeActive(true);
	}

	m_refusalThread = TGO::Interface_DialogueEngine()->PlayDialog(pSpeaker, m_refusalDialogueType, m_refusalDialogueTag,
		m_refusalListenerTag, m_refusalSpeakerTag, m_refusalLineID);

	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);

}
bool TDialogueTreeData::IsRefusalPlaying() const // FUNCTION: SHH 0x10d418d0
{
	if (TGO::Interface_DialogueEngine()->IsThreadPlaying(m_refusalThread))
		return true;
	return false;
}

// Starts the dialogue and locks the controls. Returns false if the tree refuses to talk or is still refusing.
bool TDialogueTreeData::Open() // FUNCTION: SHH 0x10d41900
{
	if (IsRefusalPlaying())
		return false;

	StimulateVariableListeners();
	if (IsDisabled())
	{
		PlayRefusal();
		return false;
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_PreEnterDialogueTree"), 0.0f, 0);

		TTargetConditionBase* pCondition = pPlayer->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
		TTC_DialogDirectorControl* pDirector = rtti_cast<TTC_DialogDirectorControl>(pCondition);
		if (pDirector)
		{
			pDirector->TurnOn(pPlayer);
			pDirector->SetDialogueTreeMode(true);
			pDirector->DisableForExpressiveHeadMovement(true, 1.0e38f);
		}
	}

	if (!m_firstConversation.IsEmpty())
		SetActiveConversation(m_firstConversation);
	else
		SetActiveTopic(m_firstTopic);

	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);
	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_EnterDialogueTree"), 0.0f, 0);

	unsigned char inputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, true, true);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_Activate();
	return true;
}










// Ends the dialogue: gives control over camera and character back to the player and stops the directed head
// movement. Hides nothing on the HUD; the answers go when one is chosen. The jump command has to be released
// once before it counts again.
void TDialogueTreeData::Close() // FUNCTION: SHH 0x10d41b30
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_Deactivate();
	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_ExitDialogueTree"), 0.0f, 0);

		TTargetConditionBase* pCondition = pPlayer->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
		TTC_DialogDirectorControl* pDirector = rtti_cast<TTC_DialogDirectorControl>(pCondition);
		if (pDirector)
		{
			pDirector->TurnOff();
			pDirector->SetDialogueTreeMode(false);
		}
	}

	unsigned char inputStream = IStandard->base.pIF->pDynamicParams->inputstream;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, false, false);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(inputStream, false);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, 6, true);

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0.0f, 0);
}













// Opens the topic with the given name.
void TDialogueTreeData::SetActiveTopic(TIDString name) // FUNCTION: SHH 0x10d41cb0
{
	TDialogueTreeTopic* pTopic = GetTopic(name);
	SetActiveTopic(pTopic);
}
























// Makes a topic the current one and offers its answers. If only answers that end the dialogue are left, it
// closes the active tree instead.
void TDialogueTreeData::SetActiveTopic(TDialogueTreeTopic* pTopic) // FUNCTION: SHH 0x10d41d30
{
	ASSERT(pTopic);
	if (pTopic->HasAvailableNonExitResponse())
	{
		m_pActiveTopic = pTopic;
		m_pActiveTopic->Activate();
	}
	else
	{
		if (IDialogueTreeManager::Instance()->GetActiveTree())
		{
			IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, false, 0, false);
		}
	}
}

// Starts the conversation with the given name. The name must exist.
void TDialogueTreeData::SetActiveConversation(TIDString name) // FUNCTION: SHH 0x10d41dd0
{
	TDialogueTreeConversation* pConversation = GetConversation(name);

	ASSERTMSG(pConversation != NULL, TString("Trying to activate invalid conversation %s please fix the Dialogue Trigger xml", name.ToCharPtr()));
	SetActiveConversation(pConversation);
}

// Starts a conversation, which lasts at least half a second, and leaves the current topic.
void TDialogueTreeData::SetActiveConversation(TDialogueTreeConversation* pConversation) // FUNCTION: SHH 0x10d41ef0
{
	ASSERT(pConversation);
	m_pActiveConversation = pConversation;
	m_pActiveConversation->Play();

	if (m_pActiveTopic)
	{
		m_pActiveTopic = 0;
	}


	m_minimumConversationCountdown = 0.5f;
}
// Lets the current topic check the player's input. Returns true if an answer was chosen.
bool TDialogueTreeData::ScanTreeInput() // FUNCTION: SHH 0x10d41f70
{
	if (!GetActiveTopic())
		return false;

	if (GetActiveTopic()->ScanTopicInput() == true)
		return true;
	return false;
}
TDialogueTreeTopic* TDialogueTreeData::GetTopic(TIDString name) const // FUNCTION: SHH 0x10d41fb0
{
	for (int i = 0, maxLength = m_dTopicList.Length(); i < maxLength; ++i)
	{
		if (m_dTopicList[i]->GetTopicName() == name)
			return m_dTopicList[i];
	}
	return 0;
}
// Returns the conversation with the given name, or null.
TDialogueTreeConversation* TDialogueTreeData::GetConversation(TIDString name) const // FUNCTION: SHH 0x10d42100
{
	for (int i = 0, maxLength = m_dConversationList.Length(); i < maxLength; ++i)
	{
		if (m_dConversationList[i]->GetConversationName() == name)
			return m_dConversationList[i];
	}
	return 0;
}
// Returns the first topic to offer: the one the first conversation leads to, if set, or else the first topic.
TDialogueTreeTopic* TDialogueTreeData::GetFirstTopic() const // FUNCTION: SHH 0x10d42250
{
	if (!m_firstConversation.IsEmpty())
	{
		TDialogueTreeConversation* pConversation = GetConversation(m_firstConversation);
		if (pConversation)
		{
			TIDString topicName = pConversation->GetNextTopicName();
			return GetTopic(topicName);
		}
	}

	if (!m_firstTopic.IsEmpty())
		return GetTopic(m_firstTopic);

	return 0;
}




INSTANCE_IMPLEMENT(IDialogueTree, IEntity) // FUNCTION: SHH 0x10d42380 // FUNCTION: SHH 0x10d42390 // FUNCTION: SHH 0x10d423a0 // FUNCTION: SHH 0x10d423b0 // FUNCTION: SHH 0x10d423c0
// Starts without a loaded dialogue tree.
IDialogueTree::IDialogueTree() // FUNCTION: SHH 0x10d42400
	: m_pTree(0)
{
	m_timerGroup = 22;
}
// Deletes the dialogue tree and signs off as the active one.
IDialogueTree::~IDialogueTree() // FUNCTION: SHH 0x10d424b0
{
	UnloadDialogueTree();
}
// Closes the dialogue if it is open, without firing the close trigger, before the object is removed.
void IDialogueTree::Object_Remove() // FUNCTION: SHH 0x10d42530
{
	if (IDialogueTreeManager::Instance()->GetActiveTree() == this)
	{

		m_pTriggerOnCloseTree = static_cast<IEntity*>(0);

		UnTrigger();
	}

	IObject::Object_Remove();
}
void IDialogueTree::Prop_Serialize() // FUNCTION: SHH 0x10d425b0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("TreeFileName", m_treeFileName, 0);
	GetClassScriptDef()->Prop_AddInstPtr("TriggerOnOpenTree", m_pTriggerOnOpenTree, 0);
	GetClassScriptDef()->Prop_AddInstPtr("TriggerOnCloseTree", m_pTriggerOnCloseTree, 0);
}
// Draws a blue link to the object triggered on opening and a red one to the object triggered on closing.
void IDialogueTree::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10d42650
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pTriggerOnOpenTree)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnOpenTree, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pTriggerOnCloseTree)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnCloseTree, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}
// Loads the tree's file ahead of time, in the binary version if that is allowed and exists.
void IDialogueTree::PreCache() // FUNCTION: SHH 0x10d42940
{
	if (IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(m_treeFileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(m_treeFileName, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(m_treeFileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(m_treeFileName, RESOURCETYPE_XML, 0);
	}
}

// Saves or restores the progress of the dialogue. Loads the tree from its file first if necessary. Returns
// false on an archive error.
bool IDialogueTree::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d42b10
{
	if (!m_pTree)
		LoadDialogueTreeFromXML();
	m_pTree->SerializePersistentData(aArchive);
	return aArchive.errorMessage == 0;
}


// Loads the dialogue tree from its file, unless that has already happened.
bool IDialogueTree::Init() // FUNCTION: SHH 0x10d42b60
{
	if (!Parent::Init())
		return false;
	if (!m_pTree)
		LoadDialogueTreeFromXML();
	return true;
}
// Updates the open dialogue and, for players with keyboard and mouse, makes sure the cursor is visible.
void IDialogueTree::TickTree(float elapsed) // FUNCTION: SHH 0x10d42ba0
{
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		if (!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			_UI::IUIManager::Instance()->EnableCursor();
	m_pTree->Tick(elapsed);
}
// Returns true if this tree is the dialogue that is open now.
bool IDialogueTree::IsDialogueTreeActive() const // FUNCTION: SHH 0x10d42c20
{
	return this == IDialogueTreeManager::Instance()->GetActiveTree();
}
// Removes the "talk" prompt from the screen and opens the dialogue.
void IDialogueTree::Trigger() // FUNCTION: SHH 0x10d42c50
{
	IObject::Trigger();


	bool bInvitationShown = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(GetTreeData()->GetInvitationTextTag()) || static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsInQueue(GetTreeData()->GetInvitationTextTag());

	if (bInvitationShown) static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(GetTreeData()->GetInvitationTextTag());


	OpenTree();
}
// Closes the dialogue and turns off the head tracking and facial settings that belong to it.
void IDialogueTree::UnTrigger() // FUNCTION: SHH 0x10d42e10
{
	g_bHackStickyHeadTracking = false;
	g_bHackForceProceduralFacial = false;
	IObject::UnTrigger();
	CloseTree();
}
// Reads the tree from its XML file. Warns if the result has no name, which means that the setup is wrong.
void IDialogueTree::LoadDialogueTreeFromXML() // FUNCTION: SHH 0x10d42e40
{
	m_pTree = new TDialogueTreeData;

	TXMLDataLoader::XML_Deserialize("DialogueTree", *m_pTree, TFileName(m_treeFileName), true);

	if (m_pTree->GetTreeName().IsEmpty())
	{
		Warning(WARNING_LevelDesign, TString("Invalid Dialogue Tree setup in Dialogue Tree %d with file name %s", GetID(), m_treeFileName.GetBufPtr()));
	}
}
// Deletes the loaded tree. If it was the active dialogue, there is none afterwards.
void IDialogueTree::UnloadDialogueTree() // FUNCTION: SHH 0x10d43040
{
	if (IDialogueTreeManager::GetSingleton() &&
		this == static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->GetActiveTree())
	{
		static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->SetActiveTree(0);
	}


	delete m_pTree;
	m_pTree = 0;
}
void IDialogueTree::OpenTree() // FUNCTION: SHH 0x10d430d0
{
	if (IDialogueTreeManager::Instance()->GetActiveTree())
	{

		return;
	}



	IDialogueTreeManager::m_spInstance->SetActiveTree(this);
	g_bHackStickyHeadTracking = true;
	g_bHackForceProceduralFacial = true;
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(true);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(true);

	if (m_pTree->Open())
	{
		if (m_pTriggerOnOpenTree.GetPtr())
			IObject::GlobalSendTrigger(m_pTriggerOnOpenTree, false, 0, 0, 0, 0);
	}
	else
	{
		IDialogueTreeManager::m_spInstance->ClearCurrentTree();
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(false);
	}
}
// If this dialogue is open, ends it: gives back the controls and HUD wheels and fires the close trigger.
void IDialogueTree::CloseTree() // FUNCTION: SHH 0x10d431d0
{
	if (IDialogueTreeManager::Instance()->GetActiveTree() != this)
		return;

	g_bHackStickyHeadTracking = false;
	g_bHackForceProceduralFacial = false;
	IDialogueTreeManager::m_spInstance->ClearCurrentTree();
	m_pTree->Close();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(false);

	if (m_pTriggerOnCloseTree.GetPtr())
		IObject::GlobalSendTrigger(m_pTriggerOnCloseTree, false, 0, 0, 0, 0);

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(0.0f, 0.0f, 0.0f, 0.0f, false, 0.0f, 6);

	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		_UI::IUIManager::Instance()->DisableCursor();
}
// Lets the player answer; Ctrl+Alt+D reloads the open tree from its file. Returns true if either happened.
bool IDialogueTree::ScanTreeInput() // FUNCTION: SHH 0x10d432f0
{
	if (!IsDialogueTreeActive())
		return false;

	if ((IEngine()->Input()->DebugKeyState(DIK_LCONTROL) || IEngine()->Input()->DebugKeyState(DIK_RCONTROL)) &&
		(IEngine()->Input()->DebugKeyState(DIK_LALT) || IEngine()->Input()->DebugKeyState(DIK_RALT)) &&
		IEngine()->Input()->DebugKeyState(DIK_D) == 1)
	{
		UnloadDialogueTree();
		LoadDialogueTreeFromXML();
		OpenTree();
		return true;
	}

	if (m_pTree->ScanTreeInput() == true)
		return true;
	return false;
}










INSTANCE_IMPLEMENT(IDialogueTreePoint, IPoint) // FUNCTION: SHH 0x10d43550 // FUNCTION: SHH 0x10d43560 // FUNCTION: SHH 0x10d43570 // FUNCTION: SHH 0x10d43580 // FUNCTION: SHH 0x10d43590

// Starts with an allowed distance of 30 units from the player.
IDialogueTreePoint::IDialogueTreePoint() // FUNCTION: SHH 0x10d435d0
{
	m_allowedDistanceFromPlayer = 30.0f;
}
// Nothing to release beyond the members.
IDialogueTreePoint::~IDialogueTreePoint() // FUNCTION: SHH 0x10d43620
{
}

// Exposes the linked dialogue tree and the distance, up to 80 units, from which the player can start it.
void IDialogueTreePoint::Prop_Serialize() // FUNCTION: SHH 0x10d43640
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Linked Dialogue Tree", m_pDialogue_LinkedTree, 0);
	GetClassScriptDef()->Prop_AddFlt("Allowed Distance From Player", m_allowedDistanceFromPlayer, 0, 0.0f, 1.0e38f);
}



// Returns true if the player presses the action button, but not in a first-person view. The press counts only
// once, until the button is released.
bool SimulateScriptInput() // FUNCTION: SHH 0x10d436b0
{
	enum { COMMAND_ROLL = 34, FIRST_PERSON_COMPONENT_ID = 37 };
	if (TGO::GetButton(static_cast<unsigned char>(COMMAND_ROLL), static_cast<unsigned char>(INPUT_STREAM_INVALID), true)
		&& !TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(FIRST_PERSON_COMPONENT_ID))
		return true;

	return false;
}

INSTANCE_IMPLEMENT(IDialogueTreeManager, IEntity) // FUNCTION: SHH 0x10d436f0 // FUNCTION: SHH 0x10d43700 // FUNCTION: SHH 0x10d43710 // FUNCTION: SHH 0x10d43720 // FUNCTION: SHH 0x10d43730
// GLOBAL: SHH 0x11de9460
IDialogueTreeManager* IDialogueTreeManager::m_spInstance;



// Registers as a singleton, with no dialogue open or in reach.
IDialogueTreeManager::IDialogueTreeManager() // FUNCTION: SHH 0x10d43770
	: m_pCurrentBestMatch(0), m_pActiveTree(0), m_elapsedSinceLastUpdate(0.0f), m_elapsedSinceLastInput(0.0f)
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_timerGroup = 22;
}
// Nothing to release beyond the members.
IDialogueTreeManager::~IDialogueTreeManager() // FUNCTION: SHH 0x10d43830
{
}

// Makes this object the instance that Instance() returns.
bool IDialogueTreeManager::Init() // FUNCTION: SHH 0x10d43890
{
	if (!Parent::Init())
		return false;
	m_spInstance = this;
	return true;
}


// Forgets the open dialogue and the one in reach, and resets the timers.
void IDialogueTreeManager::CleanupSingleton() // FUNCTION: SHH 0x10d438c0
{
	m_pActiveTree = 0;
	m_elapsedSinceLastUpdate = 0.0f;
	m_elapsedSinceLastInput = 0.0f;
	m_pCurrentBestMatch = 0;
}
// Runs the open dialogue or, on the action button, opens one in reach. Idle while frozen or without the HUD.
void IDialogueTreeManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d43910
{
	IObject::Tick(params);
	if (TGO::IsGameFrozen())
		return;
	if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->IsHudScreenActive())
		return;

	if (IsDialogueTreeActive())
	{
		m_pActiveTree->TickTree(params.elapsed);
		m_elapsedSinceLastInput += params.elapsed;
		if (m_elapsedSinceLastInput > 0.35f)
			ScanInput();
	}
	else
	{
		m_elapsedSinceLastUpdate += params.elapsed;
		if (m_elapsedSinceLastUpdate > 0.25f)
			UpdateBestMatch();
		if (m_pCurrentBestMatch && SimulateScriptInput() == true)
			ActivateBestMatch();
	}
}














// Opens the dialogue in reach, if there is one, by triggering its tree.
void IDialogueTreeManager::ActivateBestMatch() // FUNCTION: SHH 0x10d43a20
{
	if (m_pCurrentBestMatch)
	{
		IObject::GlobalSendTrigger(m_pCurrentBestMatch, false, 0, 0, 0, 0);

		m_pCurrentBestMatch = 0;
	}
}
// Returns the dialogue tree that is open now, or null.
IDialogueTree* IDialogueTreeManager::GetActiveTree() const // FUNCTION: SHH 0x10d43a60
{
	return m_pActiveTree;
}
// Returns the dialogue tree in reach that the player could open now, or null.
IDialogueTree* IDialogueTreeManager::GetBestMatch() const // FUNCTION: SHH 0x10d43a80
{
	return m_pCurrentBestMatch;
}
// Records which dialogue tree is open. Does not open it.
void IDialogueTreeManager::SetActiveTree(IDialogueTree* pTree) // FUNCTION: SHH 0x10d43aa0
{
	m_pActiveTree = pTree;
}
// Records that no dialogue tree is open. Does not close it.
void IDialogueTreeManager::ClearCurrentTree() // FUNCTION: SHH 0x10d43ac0
{
	m_pActiveTree = 0;
}
// Returns true while a dialogue tree is open.
bool IDialogueTreeManager::IsDialogueTreeActive() const // FUNCTION: SHH 0x10d43ae0
{
	return m_pActiveTree != 0;
}
// Looks for a dialogue in reach at once, instead of waiting for the next quarter of a second.
void IDialogueTreeManager::ForceUpdateBestMatch() // FUNCTION: SHH 0x10d43b00
{
	UpdateBestMatch();
}
// Looks for a dialogue in reach, characters before points, and shows or removes the "talk" prompt.
void IDialogueTreeManager::UpdateBestMatch() // FUNCTION: SHH 0x10d43b20
{



	IDialogueTree* pLastMatch = m_pCurrentBestMatch;

	m_elapsedSinceLastUpdate = 0.0f;
	m_pCurrentBestMatch = 0;

	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());



	if (pPlayer && (pPlayer->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied() || pPlayer->m_script->GetCurrentState()->GetScore() == 5))
	{
		// Retail keeps an empty branch here: no dialogue is offered while the player is held.
	}
	else
	{
		ICharacterSilentHill* pBestCharacter = FindBestCharacter();
		IDialogueTreePoint* pBestPoint = FindBestDialoguePoint();
		if (pBestCharacter)
			m_pCurrentBestMatch = pBestCharacter->Dialogue_GetLinkedTree();
		else if (pBestPoint)
			m_pCurrentBestMatch = pBestPoint->Dialogue_GetLinkedTree();
	}

	if (!TGO::Cine_IsCutsceneRunning())
	{








		if (!pLastMatch && m_pCurrentBestMatch)
		{
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_pCurrentBestMatch->GetTreeData()->GetInvitationTextTag(), TIDStringLiteral("White"), 0.0f, 1, 3, false);
		}
		else if (pLastMatch && !m_pCurrentBestMatch)
		{
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(pLastMatch->GetTreeData()->GetInvitationTextTag());
		}
	}
}
// Checks the player's input for the open dialogue. After an answer, input rests for 0.35 seconds.
void IDialogueTreeManager::ScanInput() // FUNCTION: SHH 0x10d43db0
{
	if (!IsDialogueTreeActive())
		return;

	if (m_pActiveTree->ScanTreeInput() == true)
		m_elapsedSinceLastInput = 0.0f;
}

// Returns the first character near the player who is ready to talk, not necessarily the nearest, or null.
ICharacterSilentHill* IDialogueTreeManager::FindBestCharacter() // FUNCTION: SHH 0x10d43e00
{
	TArray<ICharacterSilentHill*> dCharacterList;
	FindCharacters(dCharacterList);
	FilterCharacters(dCharacterList);

	if (dCharacterList.Length() == 0)
		return 0;



	return dCharacterList[0];
}
// Returns the first dialogue point that the player can use from here, not necessarily the nearest, or null.
IDialogueTreePoint* IDialogueTreeManager::FindBestDialoguePoint() // FUNCTION: SHH 0x10d43ea0
{
	TArray<IDialogueTreePoint*> dPointList;
	FindDialoguePoints(dPointList);
	FilterDialoguePoints(dPointList);

	if (dPointList.Length() == 0)
		return 0;



	return dPointList[0];
}
void IDialogueTreeManager::FindCharacters(TArray<ICharacterSilentHill*>& dCharacterList) // FUNCTION: SHH 0x10d43f40
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
	{

		return;
	}
	TProximity proximity(pPlayer->Mtx_GetWorld().rl, 80.0f);
	m_dObjectList.Clear();

	TGO::List_GetNearObject(m_dObjectList, proximity, ICharacterSilentHill::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0, maxLength = m_dObjectList.Length(); i < maxLength; ++i) dCharacterList.Add(rtti_cast<ICharacterSilentHill>(m_dObjectList[i]));

}
// Keeps only characters with a dialogue on offer, and only if they and the player face each other (60 degrees).
void IDialogueTreeManager::FilterCharacters(TArray<ICharacterSilentHill*>& dCharacterList) // FUNCTION: SHH 0x10d44050
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	for (int i = dCharacterList.Length() - 1; i >= 0; i--)
	{

		if (pPlayer == dCharacterList[i])
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_GetLinkedTree())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_GetLinkedTree()->GetTreeData())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (dCharacterList[i]->Dialogue_GetLinkedTree()->GetTreeData()->IsRefusalPlaying())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_IsConversationEnabled())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!pPlayer->ObjectInFOV(dCharacterList[i], 180.0f, 120.0f, true))
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->ObjectInFOV(pPlayer, 180.0f, 120.0f, true))
		{
			dCharacterList.Remove(i);
			continue;
		}
	}
}
// Lists the dialogue points within 80 units of the player.
void IDialogueTreeManager::FindDialoguePoints(TArray<IDialogueTreePoint*>& dPointList) // FUNCTION: SHH 0x10d44280
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
	{

		return;
	}
	TProximity proximity(pPlayer->Mtx_GetWorld().rl, 80.0f);
	m_dObjectList.Clear();

	TGO::List_GetNearObject(m_dObjectList, proximity, IDialogueTreePoint::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0, maxLength = m_dObjectList.Length(); i < maxLength; ++i) dPointList.Add(rtti_cast<IDialogueTreePoint>(m_dObjectList[i]));

}
// Keeps only points with a loaded tree that are within their own allowed distance and in the player's view.
void IDialogueTreeManager::FilterDialoguePoints(TArray<IDialogueTreePoint*>& dPointList) // FUNCTION: SHH 0x10d44390
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	for (int i = dPointList.Length() - 1; i >= 0; i--)
	{

		if (!dPointList[i]->Dialogue_GetLinkedTree())
		{
			dPointList.Remove(i);
			continue;
		}


		if (!dPointList[i]->Dialogue_GetLinkedTree()->GetTreeData())
		{
			dPointList.Remove(i);
			continue;
		}


		if (dPointList[i]->Dialogue_GetLinkedTree()->GetTreeData()->IsRefusalPlaying())
		{
			dPointList.Remove(i);
			continue;
		}

		TProximity proximity(pPlayer->Mtx_GetWorld().rl, dPointList[i]->GetAllowedDistanceFromPlayer());

		if (!proximity.InProximity(dPointList[i]->Mtx_GetWorld().GetTranslation()))
		{
			dPointList.Remove(i);
			continue;
		}


		if (!pPlayer->ObjectInFOV(dPointList[i], 180.0f, 120.0f, true))
		{
			dPointList.Remove(i);
			continue;
		}
	}
}



// Starts without a name.
TDialogueTreeTrigger::TDialogueTreeTrigger() // FUNCTION: SHH 0x10d44630
{
}

// Reads or writes the trigger's name. Most kinds of trigger replace this and store no name.
void TDialogueTreeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44690
{
	f.XML_Attr("Name", m_triggerName);
}



// Starts without a conversation to go to.
TDialogueTreeTriggerStartConversation::TDialogueTreeTriggerStartConversation() // FUNCTION: SHH 0x10d446c0
{
}

// Reads or writes the name of the conversation to start.
void TDialogueTreeTriggerStartConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44720
{
	f.XML_Attr("TargetConversation", m_targetConversationName);
}
// Starts the named conversation of the open dialogue.
void TDialogueTreeTriggerStartConversation::Trigger() // FUNCTION: SHH 0x10d44750
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->SetActiveConversation(m_targetConversationName);
}



// Starts without a topic to go to.
TDialogueTreeTriggerChangeTopic::TDialogueTreeTriggerChangeTopic() // FUNCTION: SHH 0x10d447a0
{
}

// Reads or writes the name of the topic to open.
void TDialogueTreeTriggerChangeTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44800
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
}
// Opens the named topic of the open dialogue.
void TDialogueTreeTriggerChangeTopic::Trigger() // FUNCTION: SHH 0x10d44830
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->SetActiveTopic(m_targetTopicName);
}



// Starts without a response to ghost.
TDialogueTreeTriggerGhostResponse::TDialogueTreeTriggerGhostResponse() // FUNCTION: SHH 0x10d44880
{
}

// Reads or writes the names of the response to ghost and of its topic.
void TDialogueTreeTriggerGhostResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d448f0
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
	f.XML_Attr("TargetResponse", m_targetResponseName);
}
// Takes the named response off the list of answers on offer. It must exist in the open dialogue.
void TDialogueTreeTriggerGhostResponse::Trigger() // FUNCTION: SHH 0x10d44930
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->GetTopic(m_targetTopicName)->GetResponse(m_targetResponseName)->Ghost();
}



// Starts without a response to bring back.
TDialogueTreeTriggerUnghostResponse::TDialogueTreeTriggerUnghostResponse() // FUNCTION: SHH 0x10d449b0
{
}

// Reads or writes the names of the response to bring back and of its topic.
void TDialogueTreeTriggerUnghostResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44a20
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
	f.XML_Attr("TargetResponse", m_targetResponseName);
}
// Puts the named response back on offer. It must exist in the open dialogue.
void TDialogueTreeTriggerUnghostResponse::Trigger() // FUNCTION: SHH 0x10d44a60
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->GetTopic(m_targetTopicName)->GetResponse(m_targetResponseName)->Unghost();
}



// Needs no settings, since it always closes the open dialogue.
TDialogueTreeTriggerExitTree::TDialogueTreeTriggerExitTree() // FUNCTION: SHH 0x10d44ae0
{
}

// Closes the open dialogue, if there is one.
void TDialogueTreeTriggerExitTree::Trigger() // FUNCTION: SHH 0x10d44b00
{
	if (IDialogueTreeManager::Instance()->GetActiveTree())
		IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, 0, 0, 0);
}



// Starts without an object to trigger.
TDialogueTreeTriggerGameObject::TDialogueTreeTriggerGameObject() // FUNCTION: SHH 0x10d44b50
{
}

// Reads or writes the name of the game object to trigger.
void TDialogueTreeTriggerGameObject::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44bb0
{
	f.XML_Attr("GameObjectName", m_gameObjectName);
}
void TDialogueTreeTriggerGameObject::Trigger() // FUNCTION: SHH 0x10d44be0
{
	IObject* pObject = TGO::GetObjectByName(m_gameObjectName);

	if (!pObject)
		Warning(WARNING_Design, TString("GameObjectTrigger trying to trigger invalid object %s please fix the Dialogue Trigger xml", m_gameObjectName.ToCharPtr()));
	else
		IObject::GlobalSendTrigger(pObject, false, 0, 0, 0, 0);
}











// Needs no settings, since it always acts on the open dialogue.
TDialogueTreeTriggerDisableTree::TDialogueTreeTriggerDisableTree() // FUNCTION: SHH 0x10d44ce0
{
}

// Stores nothing: the trigger has no settings.
void TDialogueTreeTriggerDisableTree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44d00
{
}

// Switches the open dialogue tree off, so that the next attempt to talk only gets the refusal.
void TDialogueTreeTriggerDisableTree::Trigger() // FUNCTION: SHH 0x10d44d10
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->DisableTree();
}



// Needs no settings, since it always acts on the open dialogue.
TDialogueTreeTriggerEnableTree::TDialogueTreeTriggerEnableTree() // FUNCTION: SHH 0x10d44d50
{
}

// Stores nothing: the trigger has no settings.
void TDialogueTreeTriggerEnableTree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44d70
{
}

// Switches the open dialogue tree on again.
void TDialogueTreeTriggerEnableTree::Trigger() // FUNCTION: SHH 0x10d44d80
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->EnableTree();
}



// Starts without a conversation name, which would remove the first conversation.
TDialogueTreeTriggerChangeFirstConversation::TDialogueTreeTriggerChangeFirstConversation() // FUNCTION: SHH 0x10d44dc0
{
}

// Reads or writes the name of the new first conversation.
void TDialogueTreeTriggerChangeFirstConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44e20
{
	f.XML_Attr("NewFirstConversation", m_newFirstConversation);
}
// Sets the conversation that the open dialogue tree starts with the next time.
void TDialogueTreeTriggerChangeFirstConversation::Trigger() // FUNCTION: SHH 0x10d44e50
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeFirstConversation(m_newFirstConversation);
}



// Starts without a topic name.
TDialogueTreeTriggerChangeFirstTopic::TDialogueTreeTriggerChangeFirstTopic() // FUNCTION: SHH 0x10d44ee0
{
}

// Reads or writes the name of the new first topic.
void TDialogueTreeTriggerChangeFirstTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44f40
{
	f.XML_Attr("NewFirstTopic", m_newFirstTopic);
}
// Sets the topic that the open dialogue tree starts with the next time, if it has no first conversation.
void TDialogueTreeTriggerChangeFirstTopic::Trigger() // FUNCTION: SHH 0x10d44f70
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeFirstTopic(m_newFirstTopic);
}



// Starts with an empty refusal line.
TDialogueTreeTriggerChangeRefusal::TDialogueTreeTriggerChangeRefusal() // FUNCTION: SHH 0x10d45000
{
}

// Reads or writes the new refusal line: its type, tag, line id, speaker and listener.
void TDialogueTreeTriggerChangeRefusal::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d450a0
{
	f.XML_Attr("NewRefusalDialogueType", m_newRefusalDialogueType);
	f.XML_Attr("NewRefusalDialogueTag", m_newRefusalDialogueTag);
	f.XML_Attr("NewRefusalLineID", m_newRefusalLineID);
	f.XML_Attr("NewRefusalSpeakerTag", m_newRefusalSpeakerTag);
	f.XML_Attr("NewRefusalListenerTag", m_newRefusalListenerTag);
}
// Replaces the line that the open dialogue tree speaks when it refuses to talk.
void TDialogueTreeTriggerChangeRefusal::Trigger() // FUNCTION: SHH 0x10d45120
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeRefusal(m_newRefusalDialogueType, m_newRefusalDialogueTag, m_newRefusalLineID, m_newRefusalSpeakerTag, m_newRefusalListenerTag);
}

struct TDialogueTreeTrigger;
struct TDialogueTreeResponse;
struct TDialogueTreeTopic;
struct TDialogueTreeConversation;
struct TDialogueTreeVariableListener;
struct ICharacterSilentHill;
struct IDialogueTreePoint;

// FUNCTION: SHH 0x10d488b0 ??0?$TArray@PAUTDialogueTreeTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x10d48930 ??1?$TArray@PAUTDialogueTreeTrigger@@@@UAE@XZ
// FUNCTION: SHH 0x10d48a20 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x10d48a60 ?OnHeapReset@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x10d48b20 ??0?$TArray@PAUTDialogueTreeResponse@@@@QAE@XZ
// FUNCTION: SHH 0x10d48ba0 ??1?$TArray@PAUTDialogueTreeResponse@@@@UAE@XZ
// FUNCTION: SHH 0x10d48c90 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ
// FUNCTION: SHH 0x10d48cd0 ?OnHeapReset@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ
// FUNCTION: SHH 0x10d48d90 ??0?$TArray@PAUTDialogueTreeTopic@@@@QAE@XZ
// FUNCTION: SHH 0x10d48e10 ??1?$TArray@PAUTDialogueTreeTopic@@@@UAE@XZ
// FUNCTION: SHH 0x10d48f00 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ
// FUNCTION: SHH 0x10d48f40 ?OnHeapReset@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ
// FUNCTION: SHH 0x10d49000 ??0?$TArray@PAUTDialogueTreeConversation@@@@QAE@XZ
// FUNCTION: SHH 0x10d49080 ??1?$TArray@PAUTDialogueTreeConversation@@@@UAE@XZ
// FUNCTION: SHH 0x10d49170 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ
// FUNCTION: SHH 0x10d491b0 ?OnHeapReset@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ
// FUNCTION: SHH 0x10d49270 ??0?$TArray@PAUTDialogueTreeVariableListener@@@@QAE@XZ
// FUNCTION: SHH 0x10d492f0 ??1?$TArray@PAUTDialogueTreeVariableListener@@@@UAE@XZ
// FUNCTION: SHH 0x10d493e0 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ
// FUNCTION: SHH 0x10d49420 ?OnHeapReset@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ
// FUNCTION: SHH 0x10d494e0 ??1?$IInstancePtr@UIEntity@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b330 ??0?$TArray@PAUICharacterSilentHill@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b3b0 ??1?$TArray@PAUICharacterSilentHill@@@@UAE@XZ
// FUNCTION: SHH 0x10d4b4a0 ?OnHeapSwitch@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b4e0 ?OnHeapReset@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b5a0 ?Add@?$TArray@PAUICharacterSilentHill@@@@QAEHABQAUICharacterSilentHill@@@Z
// FUNCTION: SHH 0x10d4b700 ?Remove@?$TArray@PAUICharacterSilentHill@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d4b770 ??0?$TArray@PAUIDialogueTreePoint@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b7f0 ??1?$TArray@PAUIDialogueTreePoint@@@@UAE@XZ
// FUNCTION: SHH 0x10d4b8e0 ?OnHeapSwitch@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b920 ?OnHeapReset@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b9e0 ?Add@?$TArray@PAUIDialogueTreePoint@@@@QAEHABQAUIDialogueTreePoint@@@Z
// FUNCTION: SHH 0x10d4bb40 ?Remove@?$TArray@PAUIDialogueTreePoint@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d4bc20 ??_G?$TArray@PAUTDialogueTreeTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bc60 ??_E?$TArray@PAUTDialogueTreeResponse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bca0 ??_G?$TArray@PAUTDialogueTreeTopic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bce0 ??_E?$TArray@PAUTDialogueTreeConversation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bd20 ??_G?$TArray@PAUTDialogueTreeVariableListener@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bda0 ??_G?$TArray@PAUICharacterSilentHill@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bde0 ??_G?$TArray@PAUIDialogueTreePoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4be20 ?Clear@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXXZ
// FUNCTION: SHH 0x10d4bea0 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QAEAAPAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d4bf90 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QBEABQAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d4c080 ?Clear@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c100 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QAEAAPAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d4c1f0 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QBEABQAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d4c2e0 ?Clear@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c360 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QAEAAPAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d4c450 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QBEABQAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d4c540 ?Clear@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c5c0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QAEAAPAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d4c6b0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QBEABQAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d4c7a0 ?Clear@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c820 ?At@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAPAUTDialogueTreeVariableListener@@H@Z
// FUNCTION: SHH 0x10d4cf40 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEHABQAUTDialogueTreeResponse@@@Z
// FUNCTION: SHH 0x10d4d7b0 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEHABQAUTDialogueTreeTopic@@@Z
// FUNCTION: SHH 0x10d4f1c0 ?At@?$TArray@PAUICharacterSilentHill@@@@QAEAAPAUICharacterSilentHill@@H@Z
// FUNCTION: SHH 0x10d4f2b0 ?Erase@?$TArray@PAUICharacterSilentHill@@@@QAEXPAPAUICharacterSilentHill@@0@Z
// FUNCTION: SHH 0x10d4f390 ?Expand@?$TArray@PAUICharacterSilentHill@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4f430 ?MoveToNewBuffer@?$TArray@PAUICharacterSilentHill@@@@AAEXXZ
// FUNCTION: SHH 0x10d4f4e0 ?At@?$TArray@PAUIDialogueTreePoint@@@@QAEAAPAUIDialogueTreePoint@@H@Z
// FUNCTION: SHH 0x10d4f5d0 ?Erase@?$TArray@PAUIDialogueTreePoint@@@@QAEXPAPAUIDialogueTreePoint@@0@Z
// FUNCTION: SHH 0x10d4f6b0 ?Expand@?$TArray@PAUIDialogueTreePoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4f750 ?MoveToNewBuffer@?$TArray@PAUIDialogueTreePoint@@@@AAEXXZ
// FUNCTION: SHH 0x10d4fa90 ?Reset@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ
// FUNCTION: SHH 0x10d4fbd0 ?Erase@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPAPAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH 0x10d4fcb0 ?Add@?$TArray@PAUTDialogueTreeTrigger@@@@QAEHABQAUTDialogueTreeTrigger@@@Z
// FUNCTION: SHH 0x10d4fe10 ?Expand@?$TArray@PAUTDialogueTreeResponse@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4feb0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeResponse@@@@AAEXXZ
// FUNCTION: SHH 0x10d4ff60 ?Expand@?$TArray@PAUTDialogueTreeTopic@@@@AAEXH@Z
// FUNCTION: SHH 0x10d50000 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTopic@@@@AAEXXZ
// FUNCTION: SHH 0x10d500b0 ??$Add@PBQAUTDialogueTreeTopic@@@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPBQAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH 0x10d501d0 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEHABQAUTDialogueTreeConversation@@@Z
// FUNCTION: SHH 0x10d50410 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEHABQAUTDialogueTreeVariableListener@@@Z
// FUNCTION: SHH 0x10d50c20 ?SetAllocLength@?$TArray@PAUICharacterSilentHill@@@@QAEXH@Z
// FUNCTION: SHH 0x10d50dd0 ?Allocate@?$TArray@PAUICharacterSilentHill@@@@CAPAPAUICharacterSilentHill@@H@Z
// FUNCTION: SHH 0x10d50e20 ?SetAllocLength@?$TArray@PAUIDialogueTreePoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10d50fd0 ?Allocate@?$TArray@PAUIDialogueTreePoint@@@@CAPAPAUIDialogueTreePoint@@H@Z
// FUNCTION: SHH 0x10d51020 ?Expand@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXH@Z
// FUNCTION: SHH 0x10d510c0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXXZ
// FUNCTION: SHH 0x10d51170 ?SetAllocLength@?$TArray@PAUTDialogueTreeResponse@@@@QAEXH@Z
// FUNCTION: SHH 0x10d51320 ?Erase@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPAPAUTDialogueTreeResponse@@0@Z
// FUNCTION: SHH 0x10d51400 ?Allocate@?$TArray@PAUTDialogueTreeResponse@@@@CAPAPAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d51450 ?SetAllocLength@?$TArray@PAUTDialogueTreeTopic@@@@QAEXH@Z
// FUNCTION: SHH 0x10d51600 ?Allocate@?$TArray@PAUTDialogueTreeTopic@@@@CAPAPAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d51650 ?Reset@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ
// FUNCTION: SHH 0x10d51790 ?Erase@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPAPAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH 0x10d51870 ?Expand@?$TArray@PAUTDialogueTreeConversation@@@@AAEXH@Z
// FUNCTION: SHH 0x10d51910 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeConversation@@@@AAEXXZ
// FUNCTION: SHH 0x10d519c0 ?Reset@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ
// FUNCTION: SHH 0x10d51b00 ?Erase@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPAPAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH 0x10d51be0 ?Expand@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXH@Z
// FUNCTION: SHH 0x10d51c80 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXXZ
// FUNCTION: SHH 0x10d520e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXH@Z
// FUNCTION: SHH 0x10d52290 ?Allocate@?$TArray@PAUTDialogueTreeTrigger@@@@CAPAPAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d522e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeConversation@@@@QAEXH@Z
// FUNCTION: SHH 0x10d52490 ?Allocate@?$TArray@PAUTDialogueTreeConversation@@@@CAPAPAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d524e0 ??$Add@PBQAUTDialogueTreeConversation@@@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPBQAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH 0x10d52520 ?SetAllocLength@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXH@Z
// FUNCTION: SHH 0x10d526d0 ?Allocate@?$TArray@PAUTDialogueTreeVariableListener@@@@CAPAPAUTDialogueTreeVariableListener@@H@Z
// FUNCTION: SHH 0x10d52720 ??$Add@PBQAUTDialogueTreeVariableListener@@@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPBQAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH 0x10d52aa0 ?Erase@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXPAPAUTDialogueTreeTrigger@@0@Z
































































































// FUNCTION: SHH 0x10d49ed0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeConversation@@@@@@YAXAAU?$TArray@PAUTDialogueTreeConversation@@@@@Z

// FUNCTION: SHH 0x10d49fb0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeVariableListener@@@@@@YAXAAU?$TArray@PAUTDialogueTreeVariableListener@@@@@Z

// FUNCTION: SHH 0x10d4fb40 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d51700 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d51a70 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10d4f9b0 ??4?$TArray@PAUTDialogueTreeTopic@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d500f0 ??4?$TArray@PAUTDialogueTreeConversation@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10d50330 ??4?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAU0@ABU0@@Z



// FUNCTION: SHH 0x10d494f0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeTrigger@@@@@@YAXAAU?$TArray@PAUTDialogueTreeTrigger@@@@@Z

// FUNCTION: SHH 0x10d49710 ??$rtti_cast@UTDialogueTreeTriggerChangeTopic@@@@YAPAUTDialogueTreeTriggerChangeTopic@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10d49780 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeResponse@@@@@@YAXAAU?$TArray@PAUTDialogueTreeResponse@@@@@Z

// FUNCTION: SHH 0x10d499c0 ??0?$TArray@UTDialogueTreeUIData@@@@QAE@XZ

// FUNCTION: SHH 0x10d49a40 ??1?$TArray@UTDialogueTreeUIData@@@@UAE@XZ

// FUNCTION: SHH 0x10d49b40 ?OnHeapSwitch@?$TArray@UTDialogueTreeUIData@@@@UAEXXZ

// FUNCTION: SHH 0x10d49b80 ?OnHeapReset@?$TArray@UTDialogueTreeUIData@@@@UAEXXZ

// FUNCTION: SHH 0x10d49c50 ?Add@?$TArray@UTDialogueTreeUIData@@@@QAEHABUTDialogueTreeUIData@@@Z

// FUNCTION: SHH 0x10d49e10 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeTopic@@@@@@YAXAAU?$TArray@PAUTDialogueTreeTopic@@@@@Z

// FUNCTION: SHH 0x10d4bbb0 ??$rtti_cast@UIDialogueTreePoint@@@@YAPAUIDialogueTreePoint@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10d4d4d0 ?Expand@?$TArray@UTDialogueTreeUIData@@@@AAEXH@Z

// FUNCTION: SHH 0x10d4d570 ?MoveToNewBuffer@?$TArray@UTDialogueTreeUIData@@@@AAEXXZ

// FUNCTION: SHH 0x10d4d660 ??$Destroy@PAUTDialogueTreeUIData@@@opt@@YAXPAUTDialogueTreeUIData@@0@Z

// FUNCTION: SHH 0x10d50570 ?SetAllocLength@?$TArray@UTDialogueTreeUIData@@@@QAEXH@Z

// FUNCTION: SHH 0x10d50750 ?Allocate@?$TArray@UTDialogueTreeUIData@@@@CAPAUTDialogueTreeUIData@@H@Z

// FUNCTION: SHH 0x10d51d30 ?Erase@?$TArray@UTDialogueTreeUIData@@@@QAEXPAUTDialogueTreeUIData@@0@Z

// FUNCTION: SHH 0x10d52b80 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTree@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d52d00 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTree@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d52d30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTree@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d52f20 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d530a0 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d530d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTreePoint@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d532c0 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d53440 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d53470 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTreeManager@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d4bd60 ??_E?$TArray@UTDialogueTreeUIData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d46b60 ??_ETDialogueTreeTopic@@UAEPAXI@Z
// FUNCTION: SHH 0x10d46bf0 ??1TDialogueTreeUIData@@QAE@XZ
// FUNCTION: SHH 0x10d46e20 ??_GIDialogueTree@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47030 ??_EIDialogueTreePoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47190 ??_EIDialogueTreeManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d471f0 ??_ETDialogueTreeTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47430 ??_ETDialogueTreeTriggerStartConversation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47620 ??_GTDialogueTreeTriggerChangeTopic@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47810 ??_ETDialogueTreeTriggerGhostResponse@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47850 ??1TDialogueTreeTriggerGhostResponse@@UAE@XZ
// FUNCTION: SHH 0x10d47a30 ??_ETDialogueTreeTriggerUnghostResponse@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47a70 ??1TDialogueTreeTriggerUnghostResponse@@UAE@XZ
// FUNCTION: SHH 0x10d47c50 ??_ETDialogueTreeTriggerExitTree@@UAEPAXI@Z
// FUNCTION: SHH 0x10d47e20 ??_GTDialogueTreeTriggerGameObject@@UAEPAXI@Z
// FUNCTION: SHH 0x10d48010 ??_GTDialogueTreeTriggerDisableTree@@UAEPAXI@Z
// FUNCTION: SHH 0x10d481e0 ??_ETDialogueTreeTriggerEnableTree@@UAEPAXI@Z
// FUNCTION: SHH 0x10d483b0 ??_GTDialogueTreeTriggerChangeFirstConversation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d485a0 ??_ETDialogueTreeTriggerChangeFirstTopic@@UAEPAXI@Z
// FUNCTION: SHH 0x10d48790 ??_ETDialogueTreeTriggerChangeRefusal@@UAEPAXI@Z
// FUNCTION: SHH 0x10d487d0 ??1TDialogueTreeTriggerChangeRefusal@@UAE@XZ
// FUNCTION: SHH 0x10d52ed0 ??_E?$TScriptDefTemplate@UIDialogueTree@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d53270 ??_G?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d53610 ??_G?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAEPAXI@Z

// Compiler-generated functions
// FUNCTION: SHH 0x10d51e20 ??$Move@PAUTDialogueTreeUIData@@PAU1@@opt@@YAXPAUTDialogueTreeUIData@@00@Z


// FUNCTION: SHH 0x10d4a4b0 ??$Prop_AddInstPtr@UIEntity@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIEntity@@@@G@Z


// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x10d495b0 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z
// FUNCTION: SHH 0x10d49860 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z
// FUNCTION: SHH 0x10d4a090 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z
// FUNCTION: SHH 0x10d4a1f0 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z
// FUNCTION: SHH 0x10d4a350 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z
// FUNCTION: SHH 0x10d4c910 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z
// FUNCTION: SHH 0x10d4ce50 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z
// FUNCTION: SHH 0x10d4d6c0 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z
// FUNCTION: SHH 0x10d4dd40 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z
// FUNCTION: SHH 0x10d4e260 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z
// FUNCTION: SHH 0x10d52760 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@AAUTArchive@@@Z


// FUNCTION: SHH 0x10d4ca00 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z
// FUNCTION: SHH 0x10d4d0a0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z
// FUNCTION: SHH 0x10d4d910 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z
// FUNCTION: SHH 0x10d4de30 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z
// FUNCTION: SHH 0x10d4e350 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z
// FUNCTION: SHH 0x10d4cb20 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10d4cd20 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z

// FUNCTION: SHH 0x10d4d1c0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z

// FUNCTION: SHH 0x10d4d3b0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z

// FUNCTION: SHH 0x10d4da30 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z

// FUNCTION: SHH 0x10d4dc20 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z

// FUNCTION: SHH 0x10d4df50 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z

// FUNCTION: SHH 0x10d4e140 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z

// FUNCTION: SHH 0x10d4e470 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z

// FUNCTION: SHH 0x10d4e660 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z

// FUNCTION: SHH 0x10d4e780 ??$Res_DeserializeBinary@UTDialogueTreeData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10d4ec90 ??$Res_DeserializeText@UTDialogueTreeData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10d507a0 ??$XML_DeserializeBinary@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDialogueTreeData@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d509f0 ??$XML_DeserializeText@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTDialogueTreeData@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10d50b20 ??$XML_SerializeBinary@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDialogueTreeData@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d51ee0 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyFormatter@@AAEXPBDAAUTDialogueTreeData@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10d51ff0 ??$XML_DeserializeText@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTDialogueTreeData@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10d528c0 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyFormatter@@AAEXPBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x10d4a570 ??$XML_Deserialize@UTDialogueTreeData@@@TXMLDataLoader@@SA_NPBDAAUTDialogueTreeData@@ABUTFileName@@_N@Z

// FUNCTION: SHH 0x10d4e920 ??$XML_DeserializeDelegate@UTDialogueTreeData@@@TXMLDataLoader@@SA_NPBDAAUTDialogueTreeData@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z

// FUNCTION: SHH 0x10d4ee50 ??$XML_SerializeBinaryOnlyIfNeeded@UTDialogueTreeData@@@TXMLDataLoader@@SAXAAUTDialogueTreeData@@ABUTFileName@@I@Z

// FUNCTION: SHH 0x10d4f800 ??4TDialogueTreeData@@QAEAAU0@ABU0@@Z
