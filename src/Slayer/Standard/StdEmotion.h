#ifndef STDEMOTION_H
#define STDEMOTION_H

#include "StdIDString.hpp"
#include "StdMap.h"
#include "TXMLPropertyFormatter.h"
#include <limits.h>
enum { CHANNEL_COUNT = 5 };
struct TXMLPropertyFormatter;
struct TEmotionSystem_Pose {
	TEmotionSystem_Pose(); // stdemotion.h:101
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:112
	static const char* XML_GetName() { return "Pose"; } // stdemotion.h:121
	void Tick(float);
	unsigned short m_iTween;
	unsigned short m_iStart;
	unsigned short m_iLength;
	unsigned char m_iChannel;
	unsigned char m_iFrame;
	unsigned char m_iWeight;
}; // sizeof 0xA
struct TXMLPropertyFormatter;
struct TEmotionSystem_FacialSequence;
struct TEmotionSystem_Pose;
struct TEmotionSystem_Expression {
	TEmotionSystem_Expression(); // stdemotion.h:26
	~TEmotionSystem_Expression(); // stdemotion.h:51
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:62
	static const char* XML_GetName() { return "Expression"; } // stdemotion.h:71
	unsigned char Tick(float elapsed); // stdemotion.cpp:159
	float GetCurrentTween(unsigned char iChannel); // stdemotion.cpp:323
	float GetCurrentFrame(unsigned char iChannel); // stdemotion.cpp:335
	float GetCurrentWeight(unsigned char iChannel); // stdemotion.cpp:345
	void Play(); // stdemotion.cpp:310
	TEmotionSystem_FacialSequence* m_pSequence;
	TEmotionSystem_Pose* m_pPoses[5];
	unsigned short m_iPoseCounters[5];
	TIDString m_strSequenceName;
	unsigned char m_iChance;
	bool m_bDialogueDisable;
	unsigned short m_iMinimumRepeat;
	bool m_bAllOrNone;
	unsigned char m_iSpeed;
	unsigned short m_iCurrentTime;
	unsigned short m_iTimeSinceLastPlayed;
	bool m_bIsPlaying;
	bool m_bCurrentlyEligible;
	unsigned char m_iCurrentlyControllingChannels;
	bool m_bAlreadyTicked;
}; // sizeof 0x40
struct TXMLPropertyFormatter;
struct TEmotionSystem_Pose;
struct TEmotionSystem_FacialSequence {
	TEmotionSystem_FacialSequence(); // stdemotion.h:185
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:192
	static const char* XML_GetName() { return "FacialSequence"; } // stdemotion.h:197
	void Init(); // stdemotion.cpp:53
	TArray<TEmotionSystem_Pose> m_Poses;
	TIDString m_strName;
	unsigned char m_iChannels;
}; // sizeof 0x30
struct TXMLPropertyFormatter;
struct TEmotionSystem_FacialSequence;
struct TEmotionSystem_FacialMood {
	TEmotionSystem_FacialMood(); // stdemotion.h:136
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:151
	static const char* XML_GetName() { return "FacialMood"; } // stdemotion.h:156
	void Init(); // stdemotion.cpp:63
	void Tick(float elapsed); // stdemotion.cpp:118
	void SelectExpression(unsigned char iChannel); // stdemotion.cpp:216
	unsigned short CalculateTotalChance(unsigned char iChannel); // stdemotion.cpp:266
	float GetPoseTweenTime(short iChannel); // stdemotion.cpp:431
	float GetPoseFrame(short iChannel); // stdemotion.cpp:368
	float GetPoseWeight(short iChannel); // stdemotion.cpp:399
	void PlaySequence(TEmotionSystem_FacialSequence* pSequence, unsigned short iSpeed); // stdemotion.cpp:80
	bool IsAnimationImportant(unsigned short i); // stdemotion.h:169
	TArray<TEmotionSystem_Expression> m_aExpressions;
	TEmotionSystem_Expression m_aDirections[4];
	TIDString m_strMoodName;
	unsigned char m_iChannelStatus;
	bool m_bInDialogue;
	unsigned char m_iNewPoses;
	unsigned char m_iNewDirections;
	short m_iCurrentExpressionIndex[5];
}; // sizeof 0x13C
struct TXMLPropertyFormatter;
struct TIDString;
struct TEmotionSystem_FacialSequence;
struct TEmotionSystem_FacialMood;
struct TEmotionSystem {
	TEmotionSystem(); // stdemotion.h:209
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:215
	void Init(); // stdemotion.cpp:5
	void ReMapExpression(unsigned short iMood, unsigned short iExpression); // stdemotion.cpp:39
	TEmotionSystem_FacialSequence* GetSequenceByName(TIDString); // stdemotion.cpp:355
	TEmotionSystem_FacialSequence* GetSequenceByID(unsigned short);
	TMap<TIDString,unsigned short> m_SequenceNameToIndex;
	TMap<TIDString,unsigned short> m_MoodNameToIndex;
	TArray<TEmotionSystem_FacialSequence> m_aFacialSequences;
	TArray<TEmotionSystem_FacialMood> m_aFacialMoods;
	bool m_bInitialized;
}; // sizeof 0xC4
// Starts idle, with a chance of 100, normal speed and no repeat delay.
inline TEmotionSystem_Expression::TEmotionSystem_Expression() // FUNCTION: SHH 0x10879520
{
	m_iCurrentTime = 0;
	m_iTimeSinceLastPlayed = 0;
	m_iCurrentlyControllingChannels = 0;
	m_bAlreadyTicked = false;
	m_bIsPlaying = false;
	m_bCurrentlyEligible = false;
	m_pSequence = 0;
	m_iChance = 100;
	m_iMinimumRepeat = 0;
	m_bDialogueDisable = false;
	m_bAllOrNone = false;
	m_iSpeed = 100;
	for (int i = 0; i < CHANNEL_COUNT; ++i)
	{
		m_pPoses[i] = 0;
		m_iPoseCounters[i] = 0;
	}
	m_strSequenceName = TIDString("Untitled");
}
// Clears the pointers to the sequence and its poses; the expression does not own them.
inline TEmotionSystem_Expression::~TEmotionSystem_Expression() // FUNCTION: SHH 0x10879680
{
	for (int i = 0; i < CHANNEL_COUNT; ++i)
	{
		m_pPoses[i] = 0;
		m_iPoseCounters[i] = 0;
	}
	m_pSequence = 0;
}
// Reads the sequence to play, its chance, speed and repeat delay, and whether it is off during dialogue.
inline void TEmotionSystem_Expression::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1087f6f0 // Open. The six attribute calls agree. The inline formatter uses different scratch slots.
{
	f.XML_Attr("SequenceName", m_strSequenceName);
	f.XML_Attr("Chance", m_iChance);
	f.XML_Attr("DialogueDisable", m_bDialogueDisable);
	f.XML_Attr("MinRepeat", m_iMinimumRepeat);
	f.XML_Attr("AllOrNone", m_bAllOrNone);
	f.XML_Attr("Speed", m_iSpeed);
}
// Reads the face channel, frame and weight of the pose, and its start, length and blend time in milliseconds.
inline void TEmotionSystem_Pose::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1087e8d0 // Open. The six attribute calls agree. The inline formatter uses different scratch slots.
{
	f.XML_Attr("Channel", m_iChannel);
	f.XML_Attr("Frame", m_iFrame);
	f.XML_Attr("Weight", m_iWeight);
	f.XML_Attr("Length", m_iLength);
	f.XML_Attr("TweenTime", m_iTween);
	f.XML_Attr("StartTime", m_iStart);
}
// Starts outside dialogue, with all face channels free.
inline TEmotionSystem_FacialMood::TEmotionSystem_FacialMood() // FUNCTION: SHH 0x108793e0
{
	for (int i = 0; i < CHANNEL_COUNT; ++i)
	{
		m_iCurrentExpressionIndex[i] = 0;
	}
	m_iChannelStatus = 0;
	m_iNewPoses = 0;
	m_iNewDirections = 0;
	m_bInDialogue = false;
	m_strMoodName = TIDString("Untitled Mood");
}
inline bool TEmotionSystem_FacialMood::IsAnimationImportant(unsigned short i) { // FUNCTION: SHH 0x10879af0
	ASSERT(i < CHANNEL_COUNT);
	return m_iCurrentExpressionIndex[i] < 0;
}
// Starts without poses; Init() works out the channels once the poses are loaded.
inline TEmotionSystem_FacialSequence::TEmotionSystem_FacialSequence() // FUNCTION: SHH 0x1087e5a0
{
	m_iChannels = 0;
	m_strName = TIDString("Untitled Sequence");
}
// Starts empty; Init() must be called after the sequences and moods have been read.
inline TEmotionSystem::TEmotionSystem() // FUNCTION: SHH 0x10882220
{
	m_bInitialized = false;
}
// Starts as frame 0 on channel 0 at almost full weight, held for 250 milliseconds.
inline TEmotionSystem_Pose::TEmotionSystem_Pose()
{
	m_iChannel = 0;
	m_iFrame = 0;
	m_iWeight = 255;
	m_iTween = 0;
	m_iStart = 0;
	m_iLength = 250;
}
// Reads the sequence's name and its list of poses.
inline void TEmotionSystem_FacialSequence::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Name", m_strName);
	f.XML_ElementList(TEmotionSystem_Pose::XML_GetName(), m_Poses, INT_MAX);
}
// Reads the mood's name and the list of expressions it chooses from.
inline void TEmotionSystem_FacialMood::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Name", m_strMoodName);
	f.XML_ElementList(TEmotionSystem_Expression::XML_GetName(), m_aExpressions, INT_MAX);
}
// Reads the facial sequences and the moods that use them.
inline void TEmotionSystem::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList(TEmotionSystem_FacialSequence::XML_GetName(), m_aFacialSequences, INT_MAX);
	f.XML_ElementList(TEmotionSystem_FacialMood::XML_GetName(), m_aFacialMoods, INT_MAX);
}

#endif
