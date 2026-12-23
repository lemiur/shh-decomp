#include "IEventDialogue.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "DialogueEngine.h"
#include "GO.h"
#include "ICharacter.h"
#include "../../../Slayer/Standard/StdMem_Helper.h"
#include "VariableOperationNames.h"

enum
{
	DIALOGUE_FREEZE_CINEMATIC = 0x01000000,
	DIALOGUE_CONTROL_CAMERA = 0x02000000,
	DIALOGUE_SHOW_LETTERBOX = 0x04000000
}; // Names describe the corresponding dialogue properties.



INSTANCE_IMPLEMENT(IEventDialogue, IEntity) // FUNCTION: SHH 0x104ba150 // FUNCTION: SHH 0x104ba160 // FUNCTION: SHH 0x104ba170 // FUNCTION: SHH 0x104ba180 // FUNCTION: SHH 0x104ba190


// Starts with no dialogue playing, no speaker object and every option off.
IEventDialogue::IEventDialogue() // FUNCTION: SHH 0x104ba1d0
{
	m_pObject = static_cast<IObject*>(0);
	m_bFreezeCinematic = false;
	m_bUseDialogueEngineCamera = false;
	m_bShowLetterbox = false;
	m_playingThread = 0;
	m_IsForcedToPlay = false;
	m_forceAudioToCutOffOnUnTrigger = false;
}

// Nothing to release beyond the members.
IEventDialogue::~IEventDialogue() // FUNCTION: SHH 0x104ba310
{
}

// When the dialogue ends, triggers the "Trigger On Finish" objects once and stops ticking.
void IEventDialogue::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104ba3c0
{
	if (m_playingThread && !TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread))
	{
		m_playingThread = 0;

		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

		for (unsigned int i = 0; i < m_dTriggerOnFinish.Length(); i++)
			SendTrigger(m_dTriggerOnFinish[i], false);

		m_dTriggerOnFinish.Clear(); // Retail declines the inline expansion of Clear.
	}
}

// Plays the dialogue if enabled and not playing yet. If no line can play, the finish triggers fire at once.
void IEventDialogue::Trigger() // FUNCTION: SHH 0x104ba4a0
{
	if (!EnablerEnabled())
		return;

	if (m_playingThread > 0)
		return;


	TString temp;


	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && (pPlayer->m_health.isDead || pPlayer->m_health.current <= 0.0f))
		if (StrICmp(*pPlayer->m_SpeakerTag, *m_strSpeakerTag) == 0)
			return;


	if (m_IsForcedToPlay && m_pObject && m_pObject->IsTypeOf(ICharacter::GetRTTI()))
		TGO::Interface_DialogueEngine()->ClearTypeTimer(static_cast<ICharacter*>(m_pObject.GetPtr()), m_strType);

	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(m_pObject, m_strType, m_strLineTag, m_strListenerTag, m_strSpeakerTag, temp);



	if (m_playingThread)
	{
		int flags = 0;
		if (m_bFreezeCinematic)
			flags |= DIALOGUE_FREEZE_CINEMATIC;
		if (m_bUseDialogueEngineCamera)
			flags |= DIALOGUE_CONTROL_CAMERA;
		if (m_bShowLetterbox) flags |= DIALOGUE_SHOW_LETTERBOX;
		TGO::Interface_DialogueEngine()->SetThreadFlags(m_playingThread, flags);

		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	}
	else
	{
		for (unsigned int i = 0; i < m_dTriggerOnFinish.Length(); i++)
			SendTrigger(m_dTriggerOnFinish[i], false);

		m_dTriggerOnFinish.Clear(); // Retail declines the inline expansion of Clear.
	}
}

// Stops the dialogue, after the line now playing or at once if it is set to cut off the audio.
void IEventDialogue::UnTrigger() // FUNCTION: SHH 0x104ba790
{
	if (m_playingThread)

		TGO::Interface_DialogueEngine()->StopDialogLine(m_playingThread, m_forceAudioToCutOffOnUnTrigger);

}

// Exposes the tags that pick the line, speaker and listener, how the dialogue plays (camera, letterbox, frozen
// cinematics), and the objects to trigger when it ends.
void IEventDialogue::Prop_Serialize() // FUNCTION: SHH 0x104ba7d0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Speaker Object", m_pObject, 0)->SetHelpText("The object that will speak (optional, dialogue engine can automatically determine best speaker)");
	GetClassScriptDef()->Prop_AddStr("Type Tag", m_strType, 0)->SetHelpText("The type of line to speak (must be set)");
	GetClassScriptDef()->Prop_AddStr("Speaker Tag", m_strSpeakerTag, 0)->SetHelpText("The speakers 'm_SpeakerTag' (either this, 'Speaker Object' or 'Line Tag' must be set)");
	GetClassScriptDef()->Prop_AddStr("Listener Tag", m_strListenerTag, 0)->SetHelpText("The listeners 'm_SpeakerTag' (totally optional)");
	GetClassScriptDef()->Prop_AddStr("Line Tag", m_strLineTag, 0)->SetHelpText("A special tag specified in the dialogue database 'Tag' field or the actual 6 letter recording ID. (either this, 'Speaker Object' or 'Speaker Tag' must be set)");
	GetClassScriptDef()->Prop_AddBool("Freeze Playing Cinematics", m_bFreezeCinematic, 0)->SetHelpText("Freeze time on any playing cinematics while this dialogue thread plays out");
	GetClassScriptDef()->Prop_AddBool("Use Dialogue Camera", m_bUseDialogueEngineCamera, 0)->SetHelpText("Allow the dialogue engine to control the camera");
	GetClassScriptDef()->Prop_AddBool("Show letterbox", m_bShowLetterbox, 0)->SetHelpText("Use letter box mode for the dialogue thread");
	GetClassScriptDef()->Prop_AddBool("Force to play", m_IsForcedToPlay, 0)->SetHelpText("Should the dialogue play regardless of dialogue rules.");
	GetClassScriptDef()->Prop_AddBool("Cut Off Audio On UnTrigger", m_forceAudioToCutOffOnUnTrigger, 0)->SetHelpText("Whether receiving an UnTrigger event when this thread is audibly playing will immediately cut off the playing speech, or just ensure that the thread does not continue after the currently playing line is done");
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger On Finish", m_dTriggerOnFinish, 256, 0)->SetHelpText("Triggers whn the dialogue ends");
}



// Shows the dialogue icon in the editor, with a white link to the speaker object.
void IEventDialogue::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104baa80
{
	dList.Add(new TInstRenderDataSprite("EventDialogue", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
	if (m_pObject)
		dList.Add(new TInstRenderDataLink(this, m_pObject, TRGB(1.0f, 1.0f, 1.0f), true, 1.0f, false));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104bb0d0 ??_GIEventDialogue@@UAEPAXI@Z
// FUNCTION: SHH 0x104bb460 ??_G?$TScriptDefTemplate@UIEventDialogue@@@@UAEPAXI@Z
