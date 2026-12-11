#ifndef GSOUND_H
#define GSOUND_H

#include "StdString.h"
#include "../../Slayer/StdAudio/Compat/Generic/TSoundTypes.h"

struct TScriptDef;
template <class T> struct TArray;
struct TInstRenderData;
struct TMatrix4;
struct TSoundFadeCtrl;
struct GSound {
	// vfptr /* +0x000 */, 2-slot PC vtable
	GSound(); // gsound.cpp:33

	GSound(const char*, const char*);
	virtual ~GSound(); // vtbl slot 0, gsound.cpp:38
	bool Init(); // gsound.cpp:82
	bool Init(const char* szSoundBankName, const char* szCueName); // gsound.cpp:47
	bool Init(TScriptDef* pObjectScriptDef, const TString& szCueName); // gsound.cpp:62
	bool Init(TScriptDef* pObjectScriptDef, const char* szCueName); // gsound.cpp:55
	bool Init(const TString& szCueName); // gsound.cpp:72
	void Prop_Serialize(TScriptDef* pScriptDef, unsigned short flags = 0); // gsound.cpp:149
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& __formal); // gsound.cpp:158
	void GetDebugVolumeString(TString& str); // gsound.cpp:201
	void Set3D(const bool bIs3D); // gsound.cpp:338
	bool IsStatic() const;
	void Update(float fElapsed); // gsound.cpp:163
	void LinkToObject(int objectID); // gsound.cpp:142
	bool IsValid() const; // gsound.cpp:378
	bool Play(); // gsound.cpp:221
	bool Play(float fVolume); // gsound.cpp:266
	bool Restart(float fVolume); // gsound.cpp:300
	void Stop(); // gsound.cpp:384
	void Set3DPosition(const TMatrix4& position); // gsound.cpp:349
	void InvalidateHandle(); // gsound.cpp:366
	bool IsPlaying(); // gsound.cpp:392
	bool IsPreparing(); // gsound.cpp:398
	bool Is3D() const { return mbIs3D; } // gsound.h:117
	bool IsPaused(); // gsound.cpp:404
	bool IsStopped(); // gsound.cpp:410
	float GetElapsedTimeSincePlay(); // gsound.cpp:372
	void SetVolume(float fVolume); // gsound.cpp:416
	void SetFadeControl(TSoundFadeCtrl* pFadeCtrl); // gsound.cpp:425
	void SetCueAndSoundBankName(const char* szCueAndSoundBankName); // gsound.cpp:432
	TString& GetCueAndSoundBankName() { return mszCueAndSoundBankName; }
	unsigned int GetSoundHandle() const { return mHandle; } // gsound.h:135
	TString& GetSoundBankName() { return mszSoundBankName; }
	TString& GetCueName() { return mszCueName; } // gsound.h:140
	TString& GetSoundName(); // gsound.h:144
private: friend struct TDialogueEngine;
	int mObjectId; /* +0x004 */
	unsigned int mHandle; /* +0x008 */
	TString mszCueAndSoundBankName; /* +0x00C */
	TString mszSoundBankName; /* +0x010 */
	TString mszCueName; /* +0x014 */
	bool mbSoundMoves; /* +0x018 */
	bool mbIs3D; /* +0x019 */
	bool mbPositionInitialised; /* +0x01A */
	TSoundEmitterParams m_EmitterParams; /* +0x01C */
	TSoundFadeCtrl* m_pFadeCtrl; /* +0x024 */
}; // sizeof 0x28

struct TSoundFadeCtrl {
	enum FadeCtrlState {
		FCS_READY = 0,
		FCS_FADING_IN = 1,
		FCS_FADING_OUT = 2,
		FCS_FADED_OUT = 3,
	}; // sizeof 0x4
	enum FadeType {
		FT_LINEAR = 0,
		FT_EQUALPOWER = 1,
	}; // sizeof 0x4
	TSoundFadeCtrl(); // gsound.cpp:439
	void Reset(); // gsound.cpp:449
	TSoundFadeCtrl::FadeCtrlState GetState() { return m_State; } // gsound.h:190
	float GetVolume() { return m_fMultiplier * m_fVolume; } // gsound.h:191
	void BeginFade(float fDuration, TSoundFadeCtrl::FadeType Type, bool bFadeOut); // gsound.cpp:457
	TSoundFadeCtrl::FadeCtrlState Update(float fTimeElapsed); // gsound.cpp:497
protected:
	void CalcFadeInTimeOffset(); // gsound.cpp:541
	void CalcFadeOutTimeOffset(); // gsound.cpp:562
	void CalcFadeInVolume(float fFadeAmount); // gsound.cpp:588
	void CalcFadeOutVolume(float fFadeAmount); // gsound.cpp:606
public:
	TSoundFadeCtrl::FadeType m_Type; /* +0x000 */
	float m_fDuration; /* +0x004 */
	float m_fMultiplier; /* +0x008 */
protected:
	TSoundFadeCtrl::FadeCtrlState m_State; /* +0x00C */
	float m_fVolume; /* +0x010 */
	float m_fElapsed; /* +0x014 */
}; // sizeof 0x18

#endif
