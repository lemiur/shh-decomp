#ifndef SHV_DIALOGUETREESYSTEM_H
#define SHV_DIALOGUETREESYSTEM_H

#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdString.h"

struct TXMLPropertyFormatter;
struct TDialogueTreeTrigger;
struct TDialogueTreeVariableListener {
	// vfptr /* +0x000 */, 1-slot vtable
	static const char* XML_GetName(); // shv_dialoguetreesystem.h:70
	virtual const char* XML_GetInstName() const; // vtbl slot 0, shv_dialoguetreesystem.h:70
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

struct TArchive;
struct TDialogueTreeConversation {
	// vfptr /* +0x000 */, 1-slot vtable
	static const char* XML_GetName(); // shv_dialoguetreesystem.h:91
	virtual const char* XML_GetInstName() const; // vtbl slot 0, shv_dialoguetreesystem.h:91
	TDialogueTreeConversation(); // shv_dialoguetreesystem.cpp:249
	~TDialogueTreeConversation(); // shv_dialoguetreesystem.cpp:254
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_dialoguetreesystem.cpp:259
	void SerializePersistentData(TArchive& archive); // shv_dialoguetreesystem.cpp:269
	TIDString GetConversationName() const; // shv_dialoguetreesystem.h:98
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

#endif
