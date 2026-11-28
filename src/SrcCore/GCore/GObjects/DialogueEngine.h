#ifndef DIALOGUEENGINE_H
#define DIALOGUEENGINE_H

struct ICharacter;
struct IObject;
struct TString;

// The engine is accessed through TGO. Its private storage is still to be recovered.
struct TDialogueEngine
{
	int PlayDialog(IObject* Actor, const TString& Type, const TString& Tag, const TString& ListenerTag,
		const TString& SpeakerTag, const TString& LineID);
	void SetThreadFlags(int _Thread, int _Flags);
	bool IsThreadPlaying(int _Thread);
	void StopDialogLine(int thread, bool bImmediatelyStopAudio);
	void ClearTypeTimer(ICharacter* pCharacter, const TString& type);
};

#endif
