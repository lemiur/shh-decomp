#ifndef IMOVIETRIGGER_H
#define IMOVIETRIGGER_H

#include "IInstancePtr.hpp"
#include "StdString.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "GObjects/ITrigger.h"

struct TScriptDef;
struct IMesh;
struct TRndRenderable;
struct TRndPlaybackInterface;
struct TRndTexture;
struct TTriggerMessage;
struct TGTickParams;
struct TInstRenderData;

struct TMovieMesh {
	TMovieMesh(); // imovietrigger.cpp:32
	bool Setup(); // imovietrigger.cpp:96
	void SlayEd_QueryDrawInfo(); // imovietrigger.cpp:40
	void Prop_Serialize(TScriptDef* pScriptDef); // imovietrigger.cpp:71
	IInstancePtr<IMesh> m_pMesh; /* +0x000 */
	TString m_SceneMeshName; /* +0x004 */
	TArray<TString> m_dSubMeshList; /* +0x008 */
	TArray<TRndRenderable *> m_dSubMesh; /* +0x028 */
	TArray<TString> m_dMeshNameList; /* +0x048 */
	int m_textureIndex; /* +0x068 */
}; // sizeof 0x6C

struct IMovieTrigger : public ITrigger /* +0x0 */ {
	INSTANCE_DECLARE(IMovieTrigger, ITrigger, true)
	IMovieTrigger(); // imovietrigger.cpp:174
	virtual void PreCache(); // override, imovietrigger.cpp:198
	virtual bool Init(); // override, imovietrigger.cpp:203
	virtual void Object_Remove(); // override, imovietrigger.cpp:220
	virtual void Trigger(); // override, imovietrigger.cpp:233
	virtual void UnTrigger(); // override, imovietrigger.cpp:249
	virtual void ReceiveMessage(TTriggerMessage* pMessage); // override, imovietrigger.cpp:272
	virtual void QueryMessages(TArray<TString>& dMessageList); // override, imovietrigger.cpp:311
	virtual void Tick(const TGTickParams& params); // override, imovietrigger.cpp:319
	virtual void SlayEd_Init(); // override, imovietrigger.cpp:680
	virtual void Prop_Serialize(); // override, imovietrigger.cpp:700
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, imovietrigger.cpp:756
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, imovietrigger.cpp:779
	bool IsLooping() const;
	bool IsFullScreen() const { return m_bFullScreen; } // imovietrigger.h:54
	bool PlayBehindUI() const;
	bool IsKeptInMemory() const { return m_bKeepMovieInMemory; } // imovietrigger.h:56
protected:
	void LoadMovie(); // imovietrigger.cpp:465
	void UnloadMovie(); // imovietrigger.cpp:482
	void PlayMovie(); // imovietrigger.cpp:500
	void StopMovie(); // imovietrigger.cpp:556
	void PauseMovie(); // imovietrigger.cpp:582
	void ResumeMovie(); // imovietrigger.cpp:594
	bool IsMoviePlaying() const; // imovietrigger.cpp:606
	bool IsMovieFinished() const; // imovietrigger.cpp:614
	bool IsMovieLoaded() const; // imovietrigger.cpp:495
	bool CheckUserInput() const; // imovietrigger.cpp:636
	bool SetupMeshList(); // imovietrigger.cpp:442
	void UpdateMeshListFromMovie(); // imovietrigger.cpp:659
private:
	TArray<TMovieMesh> m_dMovieMeshList; /* +0x2D0 */
	TArray<TMovieSubtitleManager::TLineEntry> m_dSubtitleLines; /* +0x2F0 */
	TString m_movieName; /* +0x310 */
	TRndPlaybackInterface* m_pMovieInterface; /* +0x314 */
	IInstancePtr<IObject> m_pTriggerWhenFinished; /* +0x318 */
	TResource<TRndTexture> m_pMovieTexture; /* +0x31C */
	float m_elapsedTime; /* +0x320 */
	int m_currentSubtitle; /* +0x324 */
	int m_firstFrame; /* +0x328 */
	int m_lastFrame; /* +0x32C */
	bool m_bKeepMovieInMemory; /* +0x330 */
	bool m_bLooping; /* +0x331 */
	bool m_bFullScreen; /* +0x332 */
	bool m_bPlayBehindUI; /* +0x333 */
	bool m_bSceneStateChanged; /* +0x334 */
	bool m_bAllowSkipMovie; /* +0x335 */
	float m_endFadeInTime; /* +0x338 */
	float m_endFadeOutTime; /* +0x33C */
	bool m_bFadeOnEnd; /* +0x340 */
	float m_startFadeInTime; /* +0x344 */
	float m_startFadeOutTime; /* +0x348 */
	bool m_bFadeOnStart; /* +0x34C */
	TRGB m_startFadeColor; /* +0x350 */
	TRGB m_endFadeColor; /* +0x35C */
	int m_numHoldFadeInTicks; /* +0x368 */
	int m_numHoldFadeOutTicks; /* +0x36C */
	bool m_stoppedOnce; /* +0x370 */
	int m_fadingInTicks; /* +0x374 */
	bool m_bIsFadingOnStart; /* +0x378 */
	bool m_bIsFadingOnEnd; /* +0x379 */
}; // sizeof 0x380

#endif
