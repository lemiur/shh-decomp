#ifndef IEVENTDIALOGUE_H
#define IEVENTDIALOGUE_H

#include "IEntity.h"

struct IEventDialogue : public IEntity
{














	INSTANCE_DECLARE(IEventDialogue, IEntity, true) // FUNCTION: SHH 0x104bafb0 // FUNCTION: SHH 0x104bafe0 // FUNCTION: SHH 0x104bb070 // FUNCTION: SHH 0x104bb0a0 // FUNCTION: SHH 0x104bb0c0
	IInstancePtr<IObject> m_pObject; /* +0x220 */
	TString m_strType; /* +0x224 */
	TString m_strSpeakerTag; /* +0x228 */
	TString m_strListenerTag; /* +0x22C */
	TString m_strLineTag; /* +0x230 */
	bool m_bFreezeCinematic; /* +0x234 */
	bool m_bUseDialogueEngineCamera; /* +0x235 */
	bool m_bShowLetterbox; /* +0x236 */
	bool m_IsForcedToPlay; /* +0x237 */
	bool m_forceAudioToCutOffOnUnTrigger; /* +0x238 */
	int m_playingThread; /* +0x23C */
	TArray<IInstancePtr<IObject> > m_dTriggerOnFinish; /* +0x240 */
	IEventDialogue(); // ieventdialogue.cpp:25
	virtual ~IEventDialogue(); // ieventdialogue.cpp:37
	virtual void Tick(const TGTickParams& params); // ieventdialogue.cpp:42
	virtual void Prop_Serialize(); // ieventdialogue.cpp:116
	virtual void Trigger(); // ieventdialogue.cpp:58
	virtual void UnTrigger(); // ieventdialogue.cpp:106
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
}; // sizeof 0x260 (X360: 0x250)

#endif
