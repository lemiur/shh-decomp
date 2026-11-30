#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "GSound.h"

struct ICharacter;
struct IObject;
struct TGMMesh;
struct TGMAnimMesh;
struct TFXRecord;
struct TTextureHintRecord;
struct TStreamedCinematicObject {
	ICharacter* m_pCharacter; /* +0x000 */
	IObject* m_pObject; /* +0x004 */
	TGMMesh* m_mesh; /* +0x008 */
	TGMAnimMesh* m_pAnimMesh; /* +0x00C */
	short m_idxAnim; /* +0x010 */
	bool m_startGhosted; /* +0x012 */
	bool m_startAnimGhosted; /* +0x013 */
	bool m_endGhosted; /* +0x014 */
	bool m_renderDisabled; /* +0x015 */
	bool m_loadedFromFile; /* +0x016 */
	bool m_setPositionAtStartup; /* +0x017 */
	float m_savedScale; /* +0x018 */
	int m_headerIndex; /* +0x01C */
	void* m_hAnim; /* +0x020 */
	TIDString m_name; /* +0x024 */
	TArray<TFXRecord> m_fxList; /* +0x030 */
	TArray<TTextureHintRecord> m_textureHints; /* +0x050 */
	TStreamedCinematicObject(); // istreamedcinematicmanager.cpp:113
	~TStreamedCinematicObject(); // istreamedcinematicmanager.cpp:117
}; // sizeof 0x70

struct IStreamedCinematicManager;
struct TCineMusic {
	TCineMusic(); // istreamedcinematicmanager.cpp:1885
	~TCineMusic(); // istreamedcinematicmanager.cpp:1897
	void Init(IStreamedCinematicManager* manager, const char* name, bool bAutoPlay); // istreamedcinematicmanager.cpp:1903
	void Reset(); // istreamedcinematicmanager.cpp:1925
	void Play(); // istreamedcinematicmanager.cpp:1933
	void Stop(); // istreamedcinematicmanager.cpp:1959
	bool ReadyToStart(float elapsed); // istreamedcinematicmanager.cpp:1946
	void StoreVolume(); // istreamedcinematicmanager.cpp:1977
	void RestoreVolume(); // istreamedcinematicmanager.cpp:1987
	void AdjustElapsed(float time, float& elapsed, float& m_audioTimeElapsedLastFrame); // istreamedcinematicmanager.cpp:1996
	float m_fSavedVolumeMusic; /* +0x000 */
	IStreamedCinematicManager* m_manager; /* +0x004 */
	GSound mSound; /* +0x008 */
	const char* m_name; /* +0x030 */
	unsigned int m_audioHandle; /* +0x034 */
	unsigned int m_fadeBus; /* +0x038 */
	float m_fTimeWaitedForMusic; /* +0x03C */
	bool m_bAutoPlay; /* +0x040 */
	bool m_MusicStarted; /* +0x041 */
}; // sizeof 0x44

#endif
