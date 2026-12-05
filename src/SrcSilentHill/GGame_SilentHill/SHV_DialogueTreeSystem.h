#ifndef SHV_DIALOGUETREESYSTEM_H
#define SHV_DIALOGUETREESYSTEM_H

#include "IPoint.h"
#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdRTTI.h"
#include "StdString.h"

struct ICharacterSilentHill;
struct IDialogueTreePoint;
struct TArchive;
struct TDialogueTreeTrigger;
struct TXMLPropertyFormatter;

enum TDialogueTreeCommand
{
	DTC_Y = 0,
	DTC_X = 1,
	DTC_A = 2,
	DTC_B = 3,
	DTC_Count = 4,
}; // sizeof 0x4

struct TDialogueTreeVariableListener
{
	// vfptr /* +0x000 */, 1-slot vtable
	static const char* XML_GetName() { return "VariableListener"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d46a90
	TDialogueTreeVariableListener(); // shv_dialoguetreesystem.cpp:148
	~TDialogueTreeVariableListener(); // shv_dialoguetreesystem.cpp:153
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:158
	void Stimulate(); // shv_dialoguetreesystem.cpp:164
protected:
	bool TestVariable() const; // shv_dialoguetreesystem.cpp:170
	void SendTriggers(); // shv_dialoguetreesystem.cpp:185
private:
	TArray<TDialogueTreeTrigger *> m_dTriggerList; /* +0x004 */
	TIDString m_variableName; /* +0x024 */
}; // sizeof 0x30

struct TDialogueTreeConversation
{
	// vfptr /* +0x000 */, 1-slot vtable
	static const char* XML_GetName() { return "Conversation"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d46ad0
	TDialogueTreeConversation(); // shv_dialoguetreesystem.cpp:249
	~TDialogueTreeConversation(); // shv_dialoguetreesystem.cpp:254
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:259
	void SerializePersistentData(TArchive& archive); // shv_dialoguetreesystem.cpp:269
	TIDString GetConversationName() const { return m_conversationName; } // FUNCTION: SHH 0x10d46cb0
	void Play(); // shv_dialoguetreesystem.cpp:274
	void End(); // shv_dialoguetreesystem.cpp:293
	void Abort(); // shv_dialoguetreesystem.cpp:309
	bool IsPlaying() const; // shv_dialoguetreesystem.cpp:322
	TIDString GetNextTopicName() const; // shv_dialoguetreesystem.cpp:327
private:
	TArray<TDialogueTreeTrigger *> m_dTriggerList; /* +0x004 */
	TString m_dialogueType; /* +0x024 */
	TString m_dialogueTag; /* +0x028 */
	TString m_lineID; /* +0x02C */
	TString m_speakerTag; /* +0x030 */
	TIDString m_conversationName; /* +0x034 */
	int m_playingThread; /* +0x040 */
}; // sizeof 0x44

struct TDialogueTreeResponse
{
	// vfptr /* +0x000 */, 1-slot vtable
	static const char* XML_GetName() { return "Response"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d46ab0
	TDialogueTreeResponse(); // shv_dialoguetreesystem.cpp:197
	~TDialogueTreeResponse(); // shv_dialoguetreesystem.cpp:202
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:207
	void SerializePersistentData(TArchive& archive); // shv_dialoguetreesystem.cpp:218
	void Select(); // shv_dialoguetreesystem.cpp:223
	void Ghost() { m_bGhosted = true; }
	void Unghost() { m_bGhosted = false; }
	bool IsGhosted() const { return m_bGhosted; }
	bool IsExitResponse() const { return m_bIsExitResponse; }
	TIDString GetResponseName() const { return m_responseName; } // FUNCTION: SHH 0x10d46c10
	TIDString GetTextTag() const { return m_textTag; } // FUNCTION: SHH 0x10d46ba0
	TDialogueTreeCommand GetCommand() const { return m_eCommand; }
	int GetButton() const; // shv_dialoguetreesystem.cpp:233
private:
	TArray<TDialogueTreeTrigger *> m_dTriggerList; /* +0x004 */
	TIDString m_responseName; /* +0x024 */
	TIDString m_textTag; /* +0x030 */
	TDialogueTreeCommand m_eCommand; /* +0x03C */
	bool m_bGhosted; /* +0x040 */
	bool m_bIsExitResponse; /* +0x041 */
}; // sizeof 0x44

struct TDialogueTreeTopic
{
	// vfptr /* +0x000 */, 2-slot vtable
	static const char* XML_GetName() { return "Topic"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d46b40
	TDialogueTreeTopic(); // shv_dialoguetreesystem.cpp:343
	virtual ~TDialogueTreeTopic(); // vtbl slot 1, shv_dialoguetreesystem.cpp:351
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:356
	void SerializePersistentData(TArchive& aArchive); // shv_dialoguetreesystem.cpp:363
	void Activate(); // shv_dialoguetreesystem.cpp:371
	void Deactivate(); // shv_dialoguetreesystem.cpp:389
	void GetResponseList(TArray<TDialogueTreeResponse *>& dResponseList) const { dResponseList = m_dResponseList; } // shv_dialoguetreesystem.h:167
	TIDString GetTopicName() const { return m_topicName; } // FUNCTION: SHH 0x10d46c60
	TIDString GetDescriptionTag() const { return m_descriptionTag; }
	bool ScanTopicInput(); // shv_dialoguetreesystem.cpp:460
	bool HasAvailableResponse() const; // shv_dialoguetreesystem.cpp:491
	bool HasAvailableNonExitResponse() const; // shv_dialoguetreesystem.cpp:502
	TDialogueTreeResponse* GetResponse(TIDString) const; // shv_dialoguetreesystem.cpp:480
protected:
	void UpdateResponses(); // shv_dialoguetreesystem.cpp:394
	void UpdateUserInterface(); // shv_dialoguetreesystem.cpp:430
	void ClearUserInterface(); // shv_dialoguetreesystem.cpp:455
	TDialogueTreeResponse* GetNextAvailableResponse(TDialogueTreeCommand eCommand) const; // shv_dialoguetreesystem.cpp:403
private:
	TArray<TDialogueTreeResponse *> m_dResponseList; /* +0x004 */
	TDialogueTreeResponse* m_dCurrentResponseList[4]; /* +0x024 */
	TIDString m_topicName; /* +0x034 */
	TIDString m_descriptionTag; /* +0x040 */
}; // sizeof 0x4C

struct TDialogueTreeUIData
{
	TIDString textTag; /* +0x000 */
	int eCommand; /* +0x00C */
}; // sizeof 0x10

struct TDialogueTreeData
{
	TDialogueTreeData(); // shv_dialoguetreesystem.cpp:520
	~TDialogueTreeData(); // shv_dialoguetreesystem.cpp:525
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:532
	void SerializePersistentData(TArchive& archive); // shv_dialoguetreesystem.cpp:550
	void Tick(float elapsed); // shv_dialoguetreesystem.cpp:567
	bool Open(); // shv_dialoguetreesystem.cpp:649
	void Close(); // shv_dialoguetreesystem.cpp:703
	void SetActiveTopic(TIDString); // shv_dialoguetreesystem.cpp:744
	void SetActiveTopic(TDialogueTreeTopic* pTopic); // shv_dialoguetreesystem.cpp:750
	void SetActiveConversation(TIDString); // shv_dialoguetreesystem.cpp:766
	void SetActiveConversation(TDialogueTreeConversation* pConversation); // shv_dialoguetreesystem.cpp:777
	void GetTopicList(TArray<TDialogueTreeTopic *>& dTopicList) const { dTopicList = m_dTopicList; } // shv_dialoguetreesystem.h:207
	void DisableTree() { m_bDisabled = true; }
	void EnableTree() { m_bDisabled = false; }
	void ChangeFirstConversation(TIDString newConversation) { m_firstConversation = newConversation; } // shv_dialoguetreesystem.h:210
	void ChangeFirstTopic(TIDString newTopic) { m_firstTopic = newTopic; } // shv_dialoguetreesystem.h:211
	void ChangeRefusal(const TString& newRefusalDialogueType, const TString& newRefusalDialogueTag, const TString& newRefusalLineID, const TString& newRefusalSpeakerTag, const TString& newRefusalListenerTag) { m_refusalDialogueType = newRefusalDialogueType; m_refusalDialogueTag = newRefusalDialogueTag; m_refusalLineID = newRefusalLineID; m_refusalSpeakerTag = newRefusalSpeakerTag; m_refusalListenerTag = newRefusalListenerTag; } // shv_dialoguetreesystem.h:212
	bool ScanTreeInput(); // shv_dialoguetreesystem.cpp:792
	bool IsDisabled() const; // shv_dialoguetreesystem.cpp:609
	bool IsRefusalPlaying() const; // shv_dialoguetreesystem.cpp:641
	TIDString GetTreeName() const { return m_treeName; } // FUNCTION: SHH 0x10d46eb0
	TIDString GetInvitationTextTag() const { return m_invitationTextTag; } // FUNCTION: SHH 0x10d46e60
	TDialogueTreeTopic* GetTopic(TIDString) const; // shv_dialoguetreesystem.cpp:805
	TDialogueTreeTopic* GetActiveTopic() const { return m_pActiveTopic; }
	TDialogueTreeConversation* GetConversation(TIDString) const; // shv_dialoguetreesystem.cpp:816
	TDialogueTreeConversation* GetActiveConversation() const { return m_pActiveConversation; }
	TDialogueTreeTopic* GetFirstTopic() const; // shv_dialoguetreesystem.cpp:827
protected:
	void TickActiveConversation(); // shv_dialoguetreesystem.cpp:574
	void EndActiveConversation(); // shv_dialoguetreesystem.cpp:587
	void StimulateVariableListeners(); // shv_dialoguetreesystem.cpp:601
	void PlayRefusal(); // shv_dialoguetreesystem.cpp:625
private:
	TArray<TDialogueTreeTopic *> m_dTopicList; /* +0x000 */
	TArray<TDialogueTreeConversation *> m_dConversationList; /* +0x020 */
	TArray<TDialogueTreeVariableListener *> m_dVariableListenerList; /* +0x040 */
	TDialogueTreeTopic* m_pActiveTopic; /* +0x060 */
	TDialogueTreeConversation* m_pActiveConversation; /* +0x064 */
	TIDString m_firstTopic; /* +0x068 */
	TIDString m_firstConversation; /* +0x074 */
	TIDString m_treeName; /* +0x080 */
	TIDString m_invitationTextTag; /* +0x08C */
	TString m_refusalDialogueType; /* +0x098 */
	TString m_refusalDialogueTag; /* +0x09C */
	TString m_refusalLineID; /* +0x0A0 */
	TString m_refusalSpeakerTag; /* +0x0A4 */
	TString m_refusalListenerTag; /* +0x0A8 */
	float m_minimumConversationCountdown; /* +0x0AC */
	int m_refusalThread; /* +0x0B0 */
	bool m_bDisabled; /* +0x0B4 */
}; // sizeof 0xB8

struct IDialogueTree : public IEntity
{
	INSTANCE_DECLARE(IDialogueTree, IEntity, true) // FUNCTION: SHH 0x10d46d00 // FUNCTION: SHH 0x10d46d30 // FUNCTION: SHH 0x10d46dc0 // FUNCTION: SHH 0x10d46df0 // FUNCTION: SHH 0x10d46e10
	IDialogueTree(); // shv_dialoguetreesystem.cpp:853
	virtual ~IDialogueTree(); // override, shv_dialoguetreesystem.cpp:858
	virtual void Object_Remove(); // override, shv_dialoguetreesystem.cpp:863
	virtual void Prop_Serialize(); // override, shv_dialoguetreesystem.cpp:875
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 130, shv_dialoguetreesystem.cpp:883
	virtual void PreCache(); // override, shv_dialoguetreesystem.cpp:898
	virtual bool SerializePersistentData(TArchive& aArchive); // override, shv_dialoguetreesystem.cpp:909
	virtual bool Init(); // override, shv_dialoguetreesystem.cpp:919
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:940
	virtual void UnTrigger(); // override, shv_dialoguetreesystem.cpp:953
	bool ScanTreeInput(); // shv_dialoguetreesystem.cpp:1035
	bool IsDialogueTreeActive() const; // shv_dialoguetreesystem.cpp:935
	TDialogueTreeData* GetTreeData() const { return m_pTree; }
	void TickTree(float elapsed); // shv_dialoguetreesystem.cpp:930
protected:
	void LoadDialogueTreeFromXML(); // shv_dialoguetreesystem.cpp:961
	void UnloadDialogueTree(); // shv_dialoguetreesystem.cpp:973
	void OpenTree(); // shv_dialoguetreesystem.cpp:985
	void CloseTree(); // shv_dialoguetreesystem.cpp:1013
private:
	TString m_treeFileName;
	TIDString m_treeName;
	TDialogueTreeData* m_pTree;
	IInstancePtr<IEntity> m_pTriggerOnOpenTree;
	IInstancePtr<IEntity> m_pTriggerOnCloseTree;
};

struct IDialogueTreePoint : public IPoint
{
	INSTANCE_DECLARE(IDialogueTreePoint, IPoint, true) // FUNCTION: SHH 0x10d46f00 // FUNCTION: SHH 0x10d46f30 // FUNCTION: SHH 0x10d46fd0 // FUNCTION: SHH 0x10d47000 // FUNCTION: SHH 0x10d47020
	IDialogueTreePoint(); // shv_dialoguetreesystem.cpp:1067
	virtual ~IDialogueTreePoint(); // override, shv_dialoguetreesystem.cpp:1072
	virtual void Prop_Serialize(); // override, shv_dialoguetreesystem.cpp:1077
	IDialogueTree* Dialogue_GetLinkedTree() const { return m_pDialogue_LinkedTree.GetPtr(); } // shv_dialoguetreesystem.h:309
	float GetAllowedDistanceFromPlayer() const { return m_allowedDistanceFromPlayer; }
private:
	IInstancePtr<IDialogueTree> m_pDialogue_LinkedTree;
	float m_allowedDistanceFromPlayer;
};

struct IDialogueTreeManager : public IEntity
{
	static IDialogueTreeManager* Instance() { return m_spInstance; }
	INSTANCE_DECLARE(IDialogueTreeManager, IEntity, false) // FUNCTION: SHH 0x10d47070 // FUNCTION: SHH 0x10d470a0 // FUNCTION: SHH 0x10d47130 // FUNCTION: SHH 0x10d47160 // FUNCTION: SHH 0x10d47180
	IDialogueTreeManager(); // shv_dialoguetreesystem.cpp:1106
	virtual ~IDialogueTreeManager(); // override, shv_dialoguetreesystem.cpp:1112
	virtual bool Init(); // override, shv_dialoguetreesystem.cpp:1117
	virtual void Tick(const TGTickParams& params); // override, shv_dialoguetreesystem.cpp:1135
	virtual void CleanupSingleton(); // override, shv_dialoguetreesystem.cpp:1127
	IDialogueTree* GetActiveTree() const; // shv_dialoguetreesystem.cpp:1183
	IDialogueTree* GetBestMatch() const; // shv_dialoguetreesystem.cpp:1188
	void SetActiveTree(IDialogueTree* pTree); // shv_dialoguetreesystem.cpp:1193
	void ClearCurrentTree(); // shv_dialoguetreesystem.cpp:1198
	void ForceUpdateBestMatch(); // shv_dialoguetreesystem.cpp:1208
	void ActivateBestMatch(); // shv_dialoguetreesystem.cpp:1173
	bool IsDialogueTreeActive() const; // shv_dialoguetreesystem.cpp:1203
protected:
	void FindCharacters(TArray<ICharacterSilentHill *>& dCharacterList); // shv_dialoguetreesystem.cpp:1299
	void FilterCharacters(TArray<ICharacterSilentHill *>& dCharacterList); // shv_dialoguetreesystem.cpp:1317
	ICharacterSilentHill* FindBestCharacter(); // shv_dialoguetreesystem.cpp:1271
	void FindDialoguePoints(TArray<IDialogueTreePoint *>& dPointList); // shv_dialoguetreesystem.cpp:1374
	void FilterDialoguePoints(TArray<IDialogueTreePoint *>& dPointList); // shv_dialoguetreesystem.cpp:1392
	IDialogueTreePoint* FindBestDialoguePoint(); // shv_dialoguetreesystem.cpp:1285
	void UpdateBestMatch(); // shv_dialoguetreesystem.cpp:1213
	void ScanInput(); // shv_dialoguetreesystem.cpp:1262
private:
	IDialogueTree* m_pCurrentBestMatch;
	IDialogueTree* m_pActiveTree;
	TArray<IObject *> m_dObjectList;
	float m_elapsedSinceLastUpdate;
	float m_elapsedSinceLastInput;
	bool m_bInvitationActive;
	static IDialogueTreeManager* m_spInstance;
	friend struct IDialogueTree; // IDialogueTree::OpenTree reads m_spInstance directly
};

struct TDialogueTreeTrigger : public TRTTI
{
	TDialogueTreeTrigger(); // shv_dialoguetreesystem.cpp:1439
	virtual ~TDialogueTreeTrigger() {} // FUNCTION: SHH 0x10d47280
	static const char* XML_GetName() { return "DoNotUse"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d471d0
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 6, shv_dialoguetreesystem.cpp:1444
	virtual void Trigger() = 0; // vtbl slot 7
	TIDString GetTriggerName() const;
private:
	TIDString m_triggerName; /* +0x004 */
}; // sizeof 0x10

struct TDialogueTreeTriggerStartConversation : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerStartConversation(); // shv_dialoguetreesystem.cpp:1452
	static const char* XML_GetName() { return "StartConversationTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d472f0
	RTTI_DECLARE(TDialogueTreeTriggerStartConversation, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47310 // FUNCTION: SHH 0x10d47340 // FUNCTION: SHH 0x10d473e0 // FUNCTION: SHH 0x10d47410
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1457
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1462
private:
	TIDString m_targetConversationName; /* +0x010 */
}; // sizeof 0x1C

struct TDialogueTreeTriggerChangeTopic : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerChangeTopic(); // shv_dialoguetreesystem.cpp:1470
	static const char* XML_GetName() { return "ChangeTopicTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d474e0
	RTTI_DECLARE(TDialogueTreeTriggerChangeTopic, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47500 // FUNCTION: SHH 0x10d47530 // FUNCTION: SHH 0x10d475d0 // FUNCTION: SHH 0x10d47600
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1475
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1480
	TIDString GetTargetTopicName() const { return m_targetTopicName; } // FUNCTION: SHH 0x10d46af0
private:
	TIDString m_targetTopicName; /* +0x010 */
}; // sizeof 0x1C

struct TDialogueTreeTriggerGhostResponse : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerGhostResponse(); // shv_dialoguetreesystem.cpp:1488
	static const char* XML_GetName() { return "GhostResponseTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d476d0
	RTTI_DECLARE(TDialogueTreeTriggerGhostResponse, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d476f0 // FUNCTION: SHH 0x10d47720 // FUNCTION: SHH 0x10d477c0 // FUNCTION: SHH 0x10d477f0
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1493
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1499
private:
	TIDString m_targetTopicName; /* +0x010 */
	TIDString m_targetResponseName; /* +0x01C */
}; // sizeof 0x28

struct TDialogueTreeTriggerUnghostResponse : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerUnghostResponse(); // shv_dialoguetreesystem.cpp:1507
	static const char* XML_GetName() { return "UnghostResponseTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d478f0
	RTTI_DECLARE(TDialogueTreeTriggerUnghostResponse, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47910 // FUNCTION: SHH 0x10d47940 // FUNCTION: SHH 0x10d479e0 // FUNCTION: SHH 0x10d47a10
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1512
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1518
private:
	TIDString m_targetTopicName; /* +0x010 */
	TIDString m_targetResponseName; /* +0x01C */
}; // sizeof 0x28

struct TDialogueTreeTriggerExitTree : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerExitTree(); // shv_dialoguetreesystem.cpp:1526
	static const char* XML_GetName() { return "ExitTreeTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d47b10
	RTTI_DECLARE(TDialogueTreeTriggerExitTree, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47b30 // FUNCTION: SHH 0x10d47b60 // FUNCTION: SHH 0x10d47c00 // FUNCTION: SHH 0x10d47c30
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1531
}; // sizeof 0x10

struct TDialogueTreeTriggerGameObject : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerGameObject(); // shv_dialoguetreesystem.cpp:1540
	static const char* XML_GetName() { return "GameObjectTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d47ce0
	RTTI_DECLARE(TDialogueTreeTriggerGameObject, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47d00 // FUNCTION: SHH 0x10d47d30 // FUNCTION: SHH 0x10d47dd0 // FUNCTION: SHH 0x10d47e00
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1545
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1550
private:
	TIDString m_gameObjectName; /* +0x010 */
}; // sizeof 0x1C

struct TDialogueTreeTriggerDisableTree : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerDisableTree(); // shv_dialoguetreesystem.cpp:1570
	static const char* XML_GetName() { return "DisableTreeTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d47ed0
	RTTI_DECLARE(TDialogueTreeTriggerDisableTree, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d47ef0 // FUNCTION: SHH 0x10d47f20 // FUNCTION: SHH 0x10d47fc0 // FUNCTION: SHH 0x10d47ff0
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1575
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1580
}; // sizeof 0x10

struct TDialogueTreeTriggerEnableTree : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerEnableTree(); // shv_dialoguetreesystem.cpp:1588
	static const char* XML_GetName() { return "EnableTreeTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d480a0
	RTTI_DECLARE(TDialogueTreeTriggerEnableTree, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d480c0 // FUNCTION: SHH 0x10d480f0 // FUNCTION: SHH 0x10d48190 // FUNCTION: SHH 0x10d481c0
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1593
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1598
}; // sizeof 0x10

struct TDialogueTreeTriggerChangeFirstConversation : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerChangeFirstConversation(); // shv_dialoguetreesystem.cpp:1606
	static const char* XML_GetName() { return "ChangeFirstConversationTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d48270
	RTTI_DECLARE(TDialogueTreeTriggerChangeFirstConversation, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d48290 // FUNCTION: SHH 0x10d482c0 // FUNCTION: SHH 0x10d48360 // FUNCTION: SHH 0x10d48390
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1611
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1616
private:
	TIDString m_newFirstConversation; /* +0x010 */
}; // sizeof 0x1C

struct TDialogueTreeTriggerChangeFirstTopic : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerChangeFirstTopic(); // shv_dialoguetreesystem.cpp:1624
	static const char* XML_GetName() { return "ChangeFirstTopicTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d48460
	RTTI_DECLARE(TDialogueTreeTriggerChangeFirstTopic, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d48480 // FUNCTION: SHH 0x10d484b0 // FUNCTION: SHH 0x10d48550 // FUNCTION: SHH 0x10d48580
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1629
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1634
private:
	TIDString m_newFirstTopic; /* +0x010 */
}; // sizeof 0x1C

struct TDialogueTreeTriggerChangeRefusal : public TDialogueTreeTrigger
{
	TDialogueTreeTriggerChangeRefusal(); // shv_dialoguetreesystem.cpp:1642
	static const char* XML_GetName() { return "ChangeRefusalTrigger"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d48650
	RTTI_DECLARE(TDialogueTreeTriggerChangeRefusal, TDialogueTreeTrigger) // FUNCTION: SHH 0x10d48670 // FUNCTION: SHH 0x10d486a0 // FUNCTION: SHH 0x10d48740 // FUNCTION: SHH 0x10d48770
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_dialoguetreesystem.cpp:1647
	virtual void Trigger(); // override, shv_dialoguetreesystem.cpp:1656
private:
	TString m_newRefusalDialogueType; /* +0x010 */
	TString m_newRefusalDialogueTag; /* +0x014 */
	TString m_newRefusalLineID; /* +0x018 */
	TString m_newRefusalSpeakerTag; /* +0x01C */
	TString m_newRefusalListenerTag; /* +0x020 */
}; // sizeof 0x24

#endif
