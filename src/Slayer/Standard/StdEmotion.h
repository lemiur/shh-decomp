#ifndef STDEMOTION_H
#define STDEMOTION_H

#include "StdIDString.hpp"
#include "StdMap.h"
enum { CHANNEL_COUNT = 5 };
struct TXMLPropertyFormatter;
struct TEmotionSystem_Pose {
	TEmotionSystem_Pose(); // stdemotion.h:101
	void XML_Serialize(TXMLPropertyFormatter& f); // stdemotion.h:112
	static const char* XML_GetName(); // stdemotion.h:121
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
	static const char* XML_GetName(); // stdemotion.h:71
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
	static const char* XML_GetName(); // stdemotion.h:197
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
	static const char* XML_GetName(); // stdemotion.h:156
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

#endif
