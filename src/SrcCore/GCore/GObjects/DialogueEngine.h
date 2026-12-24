#ifndef DIALOGUEENGINE_H
#define DIALOGUEENGINE_H
#include "XMLHeader.h"
#include "StdArchive.h"
#include "GOTypes.h"
#include "StdDynArray.h"
#include "StdList.h"
#include "StdMathQuat.h"
#include "../DialogueInput.h"
#include "../../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "StdGlobalResource.h"

struct TSequenceUsageTracker;
struct ICharacter;
struct IObject;
struct GSound;
struct TPhonemeData;
struct TMatrix4;
struct TPackFile;
struct TDialogueInputFuncTable;
struct TArchive;
struct TFileName;
struct IDialogCondition;
struct TDialogueEngine;






// Message log of the dialogue system: information in white, warnings in yellow and errors in red. Keeps about
// the last 200 entries.
struct TFeedbackEngine
{


	enum E_FEEDBACK_LEVEL
	{
		E_FB_INFO = 0,
		E_FB_WARNING = 1,
		E_FB_ERROR = 2,
	}; // sizeof 0x4
	void Add(TFeedbackEngine::E_FEEDBACK_LEVEL level, const char* prefix, const TString& string); // dialogueengine.cpp:124
	void GetColorStrings(TArray<TColorString>& dStrings, const int max, const float maxElapsed); // dialogueengine.cpp:163
	int NumEntries();
	struct TFeedbackEntry
	{
		TFeedbackEntry(const TColorString& colorString, float time) { m_colorString = colorString; m_timeAdded = time; }
		TColorString m_colorString;
		float m_timeAdded;
	}; // sizeof 0x18
	TArray<TFeedbackEngine::TFeedbackEntry> m_dEntries;
}; // sizeof 0x20

extern TFeedbackEngine g_feedbackEngine;


















































































// Direction that sets a named condition to true or false or, with the value -1, runs an event: depth of field,
// a facial expression, head tracking or, for any other name, a trigger for the objects with that name.
struct TEventDirection
{
	TString m_event;
	int m_value;


	TEventDirection() {}
	bool operator==(const TEventDirection&) const;
	TString Desc(); // dialoguedirection.cpp:572
	void Activate(TString& tag, TDialogueEngine& engine) const; // dialoguedirection.cpp:388
}; // sizeof 0x8

// Reads or writes an event direction.
inline TArchive& operator<<(TArchive& aArchive, TEventDirection& ED)
{
	aArchive << ED.m_event;
	aArchive << ED.m_value;
	return aArchive;
}










// Direction with the volume, range and centering for the sound of a line. The engine notes which one is
// current, but applies none of the three values.
struct TSoundDirection
{
	float m_volume;
	float m_range;
	bool m_bCentered;
	TSoundDirection() {}
	bool operator==(const TSoundDirection&) const;
	TString Desc(); // dialoguedirection.cpp:579
	void Activate(TString& tag, TDialogueEngine& engine) const; // dialoguedirection.cpp:361
}; // sizeof 0xC
inline TArchive& operator<<(TArchive& aArchive, TSoundDirection& SD) // FUNCTION: SHH 0x10135790
{
	aArchive << SD.m_volume;
	aArchive << SD.m_range;
	aArchive << SD.m_bCentered;
	return aArchive;
}












// Direction for the dialogue camera: where it stands or how it frames the focus character, with field of view,
// zoom and dolly. The tilt, pan and roll values are loaded but not used.
struct TCameraDirection
{
	unsigned int Flags;
	TVector Pos;
	TQuat Rot;
	float FOV;
	float Distance;
	float Height;
	float Zoom;
	float Dolly;
	TVector TiltPanRoll;


	TCameraDirection() : Flags(0) {}
	bool operator==(const TCameraDirection&) const;
	TString Desc(); // dialoguedirection.cpp:586
	void Activate(TString& tag, TDialogueEngine& engine) const; // dialoguedirection.cpp:352
}; // sizeof 0x60
inline TArchive& operator<<(TArchive& aArchive, TCameraDirection& CD) // FUNCTION: SHH 0x10134f00
{

	aArchive << CD.Flags;
	aArchive << CD.Pos;
	aArchive << CD.Rot;
	aArchive << CD.FOV;
	aArchive << CD.Distance;
	aArchive << CD.Height;
	aArchive << CD.Zoom;
	aArchive << CD.Dolly;
	aArchive << CD.TiltPanRoll;
	return aArchive;
}
















// Setting of one facial morph channel: which morph frame to show and the blend-in time. The frame is shown if
// the weight is not 0; the size of the weight and the blend-out time have no effect.
struct TMorphDirection
{
	int m_frame;
	float m_tweenIn;
	float m_tweenOut;
	float m_weight;
	TMorphDirection() : m_frame(0), m_tweenIn(0.5f), m_tweenOut(0.5f), m_weight(0.0f) {}
	bool operator==(const TMorphDirection&) const;
}; // sizeof 0x10
// Reads or writes the setting of one facial morph channel.
inline TArchive& operator<<(TArchive& aArchive, TMorphDirection& MD) // FUNCTION: SHH 0x10135440
{
	aArchive << MD.m_frame;
	aArchive << MD.m_tweenIn;
	aArchive << MD.m_tweenOut;
	aArchive << MD.m_weight;
	return aArchive;
}









// Direction for an actor: the animation to play, a facial expression and facial morphs, with a blend-in time.
// The action, head tracking and blend-out settings are loaded but not acted on.
struct TAnimationDirection
{
	TString m_animName;
	int m_expression;
	int m_action;
	int m_priority;
	float m_tweenIn;
	float m_tweenOut;
	float m_headTrackTime;
	TString m_headTrackTag;
	TMorphDirection m_morphs[4];
	TAnimationDirection() {} // FUNCTION: SHH 0x10135250
	bool operator==(const TAnimationDirection&) const;
	TString Desc(); // dialoguedirection.cpp:593
	void Activate(TString& tag, TDialogueEngine& engine, float duration) const; // dialoguedirection.cpp:233
}; // sizeof 0x60
inline TArchive& operator<<(TArchive& aArchive, TAnimationDirection& AD) // FUNCTION: SHH 0x10135330
{

	aArchive << AD.m_animName;
	aArchive << AD.m_expression;
	aArchive << AD.m_action;
	aArchive << AD.m_priority;
	aArchive << AD.m_tweenIn;
	aArchive << AD.m_tweenOut;
	aArchive << AD.m_headTrackTime;
	aArchive << AD.m_headTrackTag;
	for (int i = 0; i < 4; ++i)
		aArchive << AD.m_morphs[i];
	return aArchive;
}





















// All camera, animation, event and sound directions of the loaded dialogue. Dialogue events refer to them by
// index.
struct TDialogueDirection
{
	TArray<TCameraDirection> m_cameraDirections;
	TArray<TAnimationDirection> m_animationDirections;
	TArray<TEventDirection> m_eventDirections;
	TArray<TSoundDirection> m_soundDirections;
	void Reset() { m_cameraDirections.Reset(); m_animationDirections.Reset(); m_eventDirections.Reset(); m_soundDirections.Reset(); } // FUNCTION: SHH 0x10133650
}; // sizeof 0x80


// Reads or writes all four lists of directions.
inline TArchive& operator<<(TArchive& aArchive, TDialogueDirection& DD) // FUNCTION: SHH 0x101337c0
{
	aArchive << DD.m_cameraDirections;
	aArchive << DD.m_animationDirections;
	aArchive << DD.m_eventDirections;
	aArchive << DD.m_soundDirections;
	return aArchive;
}


enum DDType
{
	DD_Camera = 0,
	DD_Animation = 1,
	DD_Event = 2,
	DD_Sound = 3,
}; // sizeof 0x4

// Activates one camera, animation, event or sound direction at a set time, or after a set word, while a line
// plays.
struct TDialogueEvent
{
	DDType m_type;
	float m_startTime;
	float m_duration;
	float m_lastTimeTriggered;
	int m_startAfterWord;
	int m_index;
	TString m_tag;
	int m_count;
	TDialogueEvent() {}
	TDialogueEvent(DDType, float, float, int, int, TString);
	TString Desc(); // dialoguedirection.cpp:39
	void QueryEvent(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine); // dialoguedirection.cpp:85
	bool IsEventMoreRecent(const TDialogueEvent* newEvent, const TDialogueEvent* oldEvent, float currentTime); // dialoguedirection.cpp:74
}; // sizeof 0x20





// Reads or writes a dialogue event, including the time at which it was last triggered.
inline TArchive& operator<<(TArchive& aArchive, TDialogueEvent& DE) // FUNCTION: SHH 0x1013a250
{
	unsigned int type = DE.m_type;
	aArchive << type;
	DE.m_type = static_cast<DDType>(type);
	aArchive << DE.m_startTime;
	aArchive << DE.m_duration;
	aArchive << DE.m_lastTimeTriggered;
	aArchive << DE.m_startAfterWord;
	aArchive << DE.m_index;
	aArchive << DE.m_tag;
	aArchive << DE.m_count;
	return aArchive;
}








// A dialogue event that is stored under a short name. The engine loads the list of shortcuts but does not use
// it.
struct TDialogueEventShortcut : public TDialogueEvent
{
	TString m_shortCut;
	TDialogueEventShortcut() {}
}; // sizeof 0x24
// Reads or writes only the short name; the event itself is not included.
inline TArchive& operator<<(TArchive& aArchive, TDialogueEventShortcut& DES)
{
	aArchive << DES.m_shortCut;
	return aArchive;
}










// One line of dialogue: its sound, tags, priority and condition, the lines that follow it, and the events that
// run while it plays.
struct TDialogueLine
{
	short Flags;
	short Priority;
	short PlayedCount;
	short Remap;
	short LineNumber;
	short NextLineIndex;
	short ReturnLineIndex;
	short TypeIndex;
	TString SoundName;
	TString Name;
	float Pause;
	TString NextLine;
	TString ReturnLine;
	TString Tag;
	TString Event;
	TString Conditional;
	float LastTimePlayed;
	TSList<TDialogueEvent> DialogueEvents;
	// Initializes only the strings and the event list; the numbers stay undefined until the line is loaded.
	TDialogueLine() {} // FUNCTION: SHH 0x10139e10
	TDialogueLine(const void*);
	void Clear();
	bool IsDummy();
	void TickDialogueLine(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine); // dialoguedirection.cpp:224
	void GatherSequences(TSequenceUsageTracker* pSequences, TArray<ICharacter *>& dList, TDialogueEngine& engine); // dialogueengine.cpp:482
	localization::TText GetLocalizedText(); // dialogueengine.cpp:474
}; // sizeof 0x3C


































// Reads or writes a complete dialogue line, including how often and when it was last played.
inline TArchive& operator<<(TArchive& aArchive, TDialogueLine& DL) // FUNCTION: SHH 0x10139f00
{
	aArchive << DL.Flags;
	aArchive << DL.Priority;
	aArchive << DL.PlayedCount;
	aArchive << DL.Remap;
	aArchive << DL.LineNumber;
	aArchive << DL.NextLineIndex;
	aArchive << DL.ReturnLineIndex;
	aArchive << DL.TypeIndex;
	aArchive << DL.SoundName;
	aArchive << DL.Name;

	aArchive << DL.Pause;
	aArchive << DL.NextLine;
	aArchive << DL.ReturnLine;
	aArchive << DL.Tag;
	aArchive << DL.Event;
	aArchive << DL.Conditional;
	aArchive << DL.LastTimePlayed;



	DL.DialogueEvents.Serialize(aArchive);











	return aArchive;
}























// A line that is playing now: its conversation thread, actor, sound, lip-sync data, and start and stop times.
struct TDialoguePlaying
{
	int Thread;
	short Index;
	short Return;
	float StartTime;
	float StopTime;
	float ErrorTime;
	float Elapsed;
	float AudioLatency;
	IObject* Actor;
	GSound* m_pSound;
	TPhonemeData* Phonemes;
	__forceinline TDialoguePlaying() : Thread(0), Index(0), Return(0), StartTime(0.0f), StopTime(0.0f), ErrorTime(0.0f), Elapsed(0.0f), AudioLatency(0.0f), Actor(NULL), m_pSound(NULL), Phonemes(NULL) {}
	// __forceinline: retail expands this eleven-store constructor in StartLine, past the /Ob1 size limit of a plain inline.





	TDialoguePlaying(const void*);
}; // sizeof 0x28




























// A line that waits for its turn, with its actor and its conversation thread.
struct TDialogueQueued
{
	int Thread;
	short Index;
	IObject* Actor;
	TDialogueQueued() : Thread(0), Index(0), Actor(NULL) {}

	TDialogueQueued(const void*);
}; // sizeof 0xC



















// A line that has stopped but still has events to run. It is kept until the start time of its last event has
// passed.
struct TDialogueStopped
{
	int m_thread;
	int m_index;
	float m_startTime;
	float m_destroyTime;
	TDialogueStopped();
	TDialogueStopped(int thread, int index, float startTime, float endTime) : m_thread(thread), m_index(index), m_startTime(startTime), m_destroyTime(endTime) {}
}; // sizeof 0x10

































// A category of lines with common rules: minimum pauses, ranges and priority, and whether its lines may queue,
// override others or play at the same time.
struct TDialogueType
{
	TString m_name;
	float m_minTimeAny;
	float m_minTimeChar;
	float m_minTimeSame;
	float m_triggerRange;
	float m_audibleRange;
	float m_lastSpokenTime;
	short m_expressionIndex;
	short m_priority;
	short m_volume;
	short m_facing;
	short m_playerFacing;
	bool m_bMultipleSpeak;
	bool m_bCanQueue;
	bool m_bCanOverride;
	bool m_bRandomize;
	bool m_bLOS;
	bool m_bPlayerSays;
	TDialogueType(const void*);







	TDialogueType() : m_lastSpokenTime(0.0f), m_expressionIndex(0) {}
}; // sizeof 0x2C
// Reads or writes a dialogue type with all its rules.
inline TArchive& operator<<(TArchive& aArchive, TDialogueType& DT) // FUNCTION: SHH 0x10139ac0
{
	aArchive << DT.m_name;
	aArchive << DT.m_minTimeAny;
	aArchive << DT.m_minTimeChar;
	aArchive << DT.m_minTimeSame;
	aArchive << DT.m_triggerRange;
	aArchive << DT.m_audibleRange;
	aArchive << DT.m_lastSpokenTime;
	aArchive << DT.m_expressionIndex;
	aArchive << DT.m_priority;
	aArchive << DT.m_volume;
	aArchive << DT.m_facing;
	aArchive << DT.m_playerFacing;
	aArchive << DT.m_bMultipleSpeak;
	aArchive << DT.m_bCanQueue;
	aArchive << DT.m_bCanOverride;
	aArchive << DT.m_bRandomize;
	aArchive << DT.m_bLOS;
	aArchive << DT.m_bPlayerSays;
	return aArchive;
}






















// What one character has done with one dialogue type: the last attempt, the last line spoken, and whether the
// type is blocked for him.
struct TDialogueCharTable
{
	bool m_bBlocked;
	float m_lastTimeAttempted;
	float m_lastTimeSpoken;
	int m_lastLineSpoken;

	TDialogueCharTable() : m_bBlocked(false), m_lastTimeAttempted(0.0f), m_lastTimeSpoken(0.0f), m_lastLineSpoken(-1) {}
};






// A name with a priority, as used for missions, expressions, actions and channels.
struct TDialogueName
{
	short Priority;
	TString Name;

	TDialogueName() {}
	TDialogueName(short, const TString&);
}; // sizeof 0x8

// Reads or writes the priority and the name.
inline TArchive& operator<<(TArchive& aArchive, TDialogueName& DN)
{
	aArchive << DN.Priority;
	aArchive << DN.Name;
	return aArchive;
}




// A facial expression, given as one morph frame each for the eyebrows, eyeballs, eyelids and mouth.
struct TDialogueExpression
{
	unsigned char m_eyebrowsFrame;
	unsigned char m_eyeballsFrame;
	unsigned char m_eyesFrame;
	unsigned char m_mouthFrame;
	TDialogueExpression() : m_eyebrowsFrame(0), m_eyeballsFrame(0), m_eyesFrame(0), m_mouthFrame(0) {}
	TDialogueExpression(unsigned char, unsigned char, unsigned char, unsigned char);
}; // sizeof 0x4





// Reads or writes the four morph frames of an expression.
inline TArchive& operator<<(TArchive& aArchive, TDialogueExpression& DE) // FUNCTION: SHH 0x10139700
{
	aArchive << DE.m_eyebrowsFrame;
	aArchive << DE.m_eyeballsFrame;
	aArchive << DE.m_eyesFrame;
	aArchive << DE.m_mouthFrame;
	return aArchive;
}







// A speaker known to the dialogue: the short tag used in the data and the full name.
struct TDialogueSpeaker
{
	TString Tag;
	TString FullName;

	TDialogueSpeaker() {}
}; // sizeof 0x8

// Reads or writes the tag and full name of a speaker.
inline TArchive& operator<<(TArchive& aArchive, TDialogueSpeaker& DS)
{
	aArchive << DS.Tag;
	aArchive << DS.FullName;
	return aArchive;
}







// A named true/false condition of the dialogue system with its current value.
struct TDialogueCondition
{
	TString m_name;
	bool m_value;

	TDialogueCondition() {}
}; // sizeof 0x8

// Reads or writes the name and value of a condition.
inline TArchive& operator<<(TArchive& aArchive, TDialogueCondition& DC)
{
	aArchive << DC.m_name;
	aArchive << DC.m_value;
	return aArchive;
}

























// Interface through which the dialogue engine controls the camera. It is told when a line that locks the camera
// begins, and when that lock or the dialogue ends.
struct TDialogueCameraFuncAdaptor
{
	virtual void UpdateAdaptor() = 0;
	virtual void OnBeginDialogue() = 0;
	virtual void OnEndDialogue() = 0;
}; // sizeof 0x4









// Standard camera control for dialogue: moves the master camera according to the current camera direction.
struct TDialogueCameraFuncAdaptor_Default : public TDialogueCameraFuncAdaptor
{
	TDialogueCameraFuncAdaptor_Default(TDialogueEngine* dialogueEngine) : parent(dialogueEngine), forcingCamera(0) {}
	TDialogueEngine* Dialogue() const { return parent; }
	virtual void OnBeginDialogue();
	virtual void OnEndDialogue();
	virtual void UpdateAdaptor();
	bool DoUpdateCamera(); // dialogueengine.cpp:406
	bool GetCameraData(TMatrix4& m, float& FOV, bool bUsedCachedFocus); // dialogueengine.cpp:264
	float GetDialogueTime(bool bUsePauseTime); // dialogueengine.cpp:452
	bool IsHudType(int thread); // dialogueengine.cpp:459
	TDialogueEngine* parent;
	unsigned int forcingCamera;
}; // sizeof 0xC



// Plays spoken dialogue. Picks a line by type, speaker and condition, runs its sound, lip sync and directions,
// and queues or interrupts lines by priority.
struct TDialogueEngine
{
	friend struct TDialogueCameraFuncAdaptor_Default; int m_talker;
	int m_listener;
	TString CurrentLineType;
	int CurrentLineIndex;
	TCameraDirection* CurrentCameraDirection;
	TDialogueEvent* CurrentCameraEvent;
	TString CurrentCameraFocusTag;
	TAnimationDirection* CurrentAnimationDirection;
	TDialogueEvent* CurrentAnimationEvent;
	TString CurrentAnimationDirectionTag;
	TString CurrentEvent;
	TSoundDirection* CurrentSoundDirection;
	TDialogueEvent* CurrentSoundEvent;
	bool m_bDialogTablesLoaded;
	float m_forceTickTime;
	float m_audioLatency;
	bool m_forceQueue;
	bool m_bHudMode;
	bool m_bEnabled;
	bool bInitialized;
	bool m_bSkipping;
	bool m_linePlayingLastTick;
	float m_skipTime;
	bool m_bTriggerSkipEvents;
	short m_cinematicLockCount;
	short m_cameraLockCount;
	short m_letterBoxLockCount;
	short m_playedThisTick;
	int NextThread;
	TDialogueDirection DialogueDirections;
	int DefaultCameraDirectionIndex;
	int DefaultSoundDirectionIndex;
	int lastStoppedIndex;
	localization::TText lastLocalizedText;
	const char* m_pConditionOverride;
	TArray<TTalker> dQueryTalkerList;
	TArray<IObject *> dQueryObjectList;
	TArray<TDialogueEventShortcut> Shortcuts;
	TArray<TDialogueName> Missions;
	TArray<TDialogueSpeaker> Speakers;
	TArray<TDialogueName> Expressions;
	TArray<TDialogueExpression> ExpressionData;
	TArray<TDialogueName> Actions;
	TArray<TDialogueName> Channels;
	TArray<TDialogueCondition> Conditions;
	TArray<TDialogueType> Types;
	TArray<TDialogueLine> Lines;
	TArray<TDialoguePlaying> Playing;
	TArray<TDialogueQueued> Queued;
	TArray<TDialogueStopped> Stopped;
	struct TAudioDeleteMonitor
	{
		GSound* m_pSound;
		float m_timer;
		TAudioDeleteMonitor() : m_pSound(0), m_timer(3.0f) {}
	}; // sizeof 0x8
	TArray<TDialogueEngine::TAudioDeleteMonitor> m_dAudioPendingDelete;
	void* m_hndDialogGeneric;
	void* m_hndDialogMap;
	TResource<TPackFile> m_genericPhonemeData;
	TResource<TPackFile> m_specificPhonemeData;
	TResource<void> m_dialogueData;
	static TDialogueInputFuncTable TypeFuncTable[];
	TDialogueCameraFuncAdaptor* m_cameraAdaptor;
	TDialogueEngine(); // dialogueengine.cpp:682
	~TDialogueEngine(); // dialogueengine.cpp:704
	static void* SerializeBinary(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pExtendedData); // dialogueengine.cpp:3738
	void SetHudMode(bool);
	void OnMapUnload(); // dialogueengine.cpp:2531
	bool IsPauseTimeAbsolute(float pause);
	bool HasCinematicElapsed(float time); // dialogueengine.cpp:1093
	void GetDialogueName(const TString& mapName, TString& DialogueName); // dialogueengine.cpp:2779
	void PreCache(const TString& mapName); // dialogueengine.cpp:2805
	void LoadDialogueDatabase(const TString& mapName); // dialogueengine.cpp:2881
	void MountRPEAudio(bool, const TString&);
	void GatherSequences(TSequenceUsageTracker* pSequences); // dialogueengine.cpp:199
	float GetDialogueTime(bool bUsePauseTime); // dialogueengine.cpp:587
	int FindPlayingIndex(int index); // dialogueengine.cpp:801
	int FindPlayingThread(int thread); // dialogueengine.cpp:811
	void CheckThreadFlags(int flags, int incdec); // dialogueengine.cpp:995
	void SetThreadFlags(int _Thread, int _Flags); // dialogueengine.cpp:931
	void SetCameraAdaptor(TDialogueCameraFuncAdaptor* newAdaptor); // dialogueengine.cpp:979
	void Reset(); // dialogueengine.cpp:2481
	void InitDialog(); // dialogueengine.cpp:2538
	int FindMatchingLines(const TString& LineSpec, TArray<TDialogueLine *>& Matches, short ExcludeFlags); // dialogueengine.cpp:2408
	bool PreDetermineFollowingLine(TString&, short&, short);
	void SkipDialog(bool bTriggerEvents); // dialogueengine.cpp:601
	int PlayDialog(IObject* Actor, const TString& Type, const TString& Tag, const TString& ListenerTag, const TString& SpeakerTag, const TString& LineID); // dialogueengine.cpp:728
	void PlayDialogAsUnmanagedSound(const char* nameID); // dialogueengine.cpp:1861
	void TickDialog(float DeltaTime); // dialogueengine.cpp:1107
	void ForceNextTickTime(float DeltaTime); // dialogueengine.cpp:1084
	int PlayDialogLine(IObject* Actor, const TString& LineSpec, const TString& Tag, short ExcludeFlags, int ExistingSlot); // dialogueengine.cpp:1594
	void StopDialogLine(int thread, bool bImmediatelyStopAudio); // dialogueengine.cpp:1679
	void StopActorThreads(IObject* actor); // dialogueengine.cpp:1690
	void StopTrivialDialogLines(unsigned int killPriority); // dialogueengine.cpp:1664
	void DebugPlayPhonemeLine(ICharacter* pCharacter); // dialogueengine.cpp:3123
	int StartExplicitLine(IObject* Actor, TString); // dialogueengine.cpp:1815
	int StartLine(IObject* Actor, int Index, int ExistingSlot, int ExistingThread, bool bForceOverride); // dialogueengine.cpp:1890
	int CheckMissionType(int Index, bool FindAlternative); // dialogueengine.cpp:2325
	int CreateLineSpec(TString& LineSpec, IObject* Actor, const TString& Type, const TString& ListenerTag, const TString& m_SpeakerTag, const TString& LineID); // dialogueengine.cpp:1340
	int FindBestDialogLine(int& Index, IObject* Actor, const TString& LineSpec, const TString& Tag, short ExcludeFlags, bool* pbTimersBlocked, bool* pbCannotFindListener); // dialogueengine.cpp:1373
	bool IsLineSpecial(int Index); // dialogueengine.cpp:1567
	bool IsThreadPlaying(int _Thread); // dialogueengine.cpp:1514
	bool IsCGCPlaying() const; // dialogueengine.cpp:1532
	bool IsDialoguePlaying(); // dialogueengine.cpp:1542
	bool IsTypePlaying(const char* Type); // dialogueengine.cpp:1557
	float GetAverageAudioLatency();
	int IsObjectTalking(IObject* pObject); // dialogueengine.cpp:1581
	void NoteActorDestroyed(IObject* Actor); // dialogueengine.cpp:836
	void StopLine(int Index, bool bForceStopSound); // dialogueengine.cpp:876
	void StopThread(int index); // dialogueengine.cpp:674
	void ClearTalkerData(); // dialogueengine.cpp:821
	IObject* GetActorFromTag(const TString& tag); // dialogueengine.cpp:1703
	IObject* GetSpeakerActor(const TString& SpeakerTag, const TString& Tag); // dialogueengine.cpp:1727
	IObject* GetListenerActor(IObject* Talker, const TString& ListenerTag); // dialogueengine.cpp:1773
	bool InitializeSpeakerTag(ICharacter* pCharacter); // dialogueengine.cpp:2758
	void QueueStoppedLine(int Index, float deltaTime); // dialogueengine.cpp:861
	bool InitiateCinematicTTP(ICharacter* pTalker, bool testIfAvailable); // dialogueinput.cpp:509
	bool PostInitiateCinematicTTP(); // dialogueinput.cpp:615
	void ClearTypeTimer(ICharacter* pCharacter, const TString& type); // dialogueengine.cpp:2738
	bool IsDialogueLineValid(IObject* Actor, const TString& Type, const TString& Tag, const TString& ListenerTag, const TString& SpeakerTag, const TString& LineID); // dialogueinput.cpp:596
	int GetTypeIndex(const TString& type, int lineNumber); // dialogueengine.cpp:2637
	void ParseType(char*, int);
	bool VerifyCharacterTypeTableExists(ICharacter* pCharacter); // dialogueengine.cpp:2671
	bool CanCharacterPlayType(ICharacter* pCharacter, const TString& type); // dialogueengine.cpp:2654
	bool CanCharacterPlayTypeIndex(ICharacter* pCharacter, int index, bool bReportErrors); // dialogueengine.cpp:2691
	bool WillPlayingLineBlock(const IObject* pObject, const TDialogueType& t); // dialogueengine.cpp:2602
	void SetPlayedTimers(IObject* pObject, int index); // dialogueengine.cpp:2575
	void FixUpTypeJumpTable(); // dialogueinput.cpp:178
	TPhonemeData* GetPhonemeData(const char* name); // dialogueengine.cpp:2971
	TPhonemeData* PlayPhonemeData(IObject* talker, const char* name, GSound* pSound); // dialogueengine.cpp:2988
	int Conditional(IObject* pObject, const char* pCondition, TDialogueType* pType); // dialogueengine.cpp:3243
	int EventConditional(IObject* pObject, TArray<char const *>& dCondition, bool bInvert, TDialogueType* pType); // dialogueengine.cpp:3320
	int TestCondition(IObject* pObject, TArray<char const *>& dCondition, TDialogueType* pType); // dialogueengine.cpp:3383
	void SetConditionOverride(const char* conditionOverride) { m_pConditionOverride = conditionOverride; }
	void ProcessEvent(const char* pEvent); // dialogueengine.cpp:3192
	bool SetConditionValue(const char* condition, bool value); // dialogueengine.cpp:3160
	int GetConditionValue(const char* condition, bool bReportError); // dialogueengine.cpp:3175
	static bool PawnSeesPlayer(ICharacter* p); // dialogueinput.cpp:868
	ICharacter* GetTalkToCharacter(ICharacter* player); // dialogueinput.cpp:230
	void DialogueInputTick(float deltaTime); // dialogueinput.cpp:279
	void TickCharacterDialogue(float deltaTime, ICharacter* p); // dialogueinput.cpp:343
	bool IsHudType(int thread); // dialogueengine.cpp:3730
	void GetExpressionList(TArray<char const *>& names); // dialogueengine.cpp:3041
	const char* GetExpressionName(unsigned int index); // dialogueengine.cpp:3050
	int GetExpressionIndex(const char* name); // dialogueengine.cpp:3058
	void GetExpressionData(unsigned int index, unsigned char& eyebrows, unsigned char& eyeballs, unsigned char& eyelids, unsigned char& mouth); // dialogueengine.cpp:3069
	void GetExpressionData(const char* name, unsigned char& eyebrows, unsigned char& eyeballs, unsigned char& eyelids, unsigned char& mouth); // dialogueengine.cpp:3086
	bool m_bOverideHudType;
	void OverideHudType(const bool& bEnable); // dialogueengine.cpp:3723
	int GetNextThread(int idx); // dialogueengine.cpp:1877
	bool m_bDialogueTreeActive;
	void SetDialogueTreeActive(bool bDialogueTreeActive);
private:
	static bool PGH(ICharacter* p); // dialogueinput.cpp:639
	static bool PGR(ICharacter* p); // dialogueinput.cpp:646
	static bool PHH(ICharacter* p); // dialogueinput.cpp:653
	static bool PHR(ICharacter* p); // dialogueinput.cpp:660
	static bool DIE(ICharacter* p); // dialogueinput.cpp:667
	static bool AMB(ICharacter* p); // dialogueinput.cpp:682
	static bool FSE(ICharacter* p); // dialogueinput.cpp:711
	static bool ANE(ICharacter* p); // dialogueinput.cpp:704
	static bool FHE(ICharacter* p); // dialogueinput.cpp:722
	static bool BAT(ICharacter* p); // dialogueinput.cpp:734
	static bool LSE(ICharacter* p); // dialogueinput.cpp:741
	static bool TNT(ICharacter* p); // dialogueinput.cpp:748
	static bool TTP(ICharacter* p); // dialogueinput.cpp:771
	static bool GPI(ICharacter* p); // dialogueinput.cpp:790
	static bool KIL(ICharacter* p); // dialogueinput.cpp:798
	static bool DWN(ICharacter* p); // dialogueinput.cpp:632
	static bool VCM(ICharacter* p); // dialogueinput.cpp:674
	static bool REP(ICharacter* p); // dialogueinput.cpp:696
	static bool EJP(ICharacter* p); // dialogueinput.cpp:810
	static bool EHG(ICharacter* p); // dialogueinput.cpp:819
	static bool EBL(ICharacter* p); // dialogueinput.cpp:829
	static bool EBH(ICharacter* p); // dialogueinput.cpp:853
	static bool NoDialog(ICharacter* p); // dialogueinput.cpp:624
	int IsObjectTypeOf(IObject* pObject, char* pName); // dialogueengine.cpp:3349
	int IsObjectTypeOf(unsigned int id, char* pName); // dialogueengine.cpp:3373
	TCameraDirection* LastCameraDirection;
	TString LastTalkerTag;
	float HeadPosY;
	TVector TalkerPos;
	float height;
	bool m_bIsPrecached;
	TArray<IDialogCondition *> m_dDialogCondition;
}; // sizeof 0x370



























// Tells the engine whether a dialogue tree is running. While one is, lines are found by their tag alone and
// there is no default camera direction.
inline void TDialogueEngine::SetDialogueTreeActive(bool bDialogueTreeActive) { m_bDialogueTreeActive = bDialogueTreeActive; }




#endif
