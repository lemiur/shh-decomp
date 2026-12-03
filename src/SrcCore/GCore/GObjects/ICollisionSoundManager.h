#ifndef ICOLLISIONSOUNDMANAGER_H
#define ICOLLISIONSOUNDMANAGER_H

#include "IEntity.h"
#include "../../../Slayer/Standard/StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "../GSound.h"

struct TXMLPropertyFormatter;
struct TMatrix4;
struct TGTickParams;
struct TEventParams_Bump;

enum TCollisionEventType {
	CollisionEventType_None = 0,
	CollisionEventType_Bounce = 1,
	CollisionEventType_Slide = 2,
	CollisionEventType_Crash = 3,
	CollisionEventType_Roll = 4,
	CollisionEventType_Count = 5,
};

struct TActiveCollisionSound {
	TActiveCollisionSound(int objectID, TCollisionEventType eEventType, const TString& soundBankName, const TString& soundCueName); // icollisionsoundmanager.cpp:32
	bool IsPlaying(); // icollisionsoundmanager.cpp:45
	void Play(const TMatrix4& position, float volume, int objectID); // icollisionsoundmanager.cpp:39
	int GetObjectID() const { return m_objectID; } // icollisionsoundmanager.h:26
	TCollisionEventType GetCollisionEventType() const { return m_eEventType; } // icollisionsoundmanager.h:27
private:
	int m_objectID; /* +0x000 */
	TCollisionEventType m_eEventType; /* +0x004 */
	GSound m_sound; /* +0x008 */
}; // sizeof 0x30

struct TCollisionSound {
	void XML_Serialize(TXMLPropertyFormatter& f); // icollisionsoundmanager.cpp:54
	void DetermineSoundName(TString& soundBankName, TString& soundCueName); // icollisionsoundmanager.cpp:60
private:
	TString m_soundBankName; /* +0x000 */
	TString m_soundCueName; /* +0x004 */
}; // sizeof 0x8

struct TCollisionEvent {
	void XML_Serialize(TXMLPropertyFormatter& f); // icollisionsoundmanager.cpp:70
	void DetermineSoundName(TString& soundBankName, TString& soundCueName); // icollisionsoundmanager.cpp:76
	TCollisionEventType GetEventType() const { return m_eEventType; } // icollisionsoundmanager.h:50
private:
	TArray<TCollisionSound> m_dSoundList; /* +0x000 */
	TCollisionEventType m_eEventType; /* +0x020 */
}; // sizeof 0x24

struct TCollisionMaterial {
	void XML_Serialize(TXMLPropertyFormatter& f); // icollisionsoundmanager.cpp:85
	void DetermineSoundName(TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName); // icollisionsoundmanager.cpp:91
	const TIDString& GetMaterialName() const { return m_materialName; } // icollisionsoundmanager.h:62
private:
	TArray<TCollisionEvent> m_dEventList; /* +0x000 */
	TIDString m_materialName; /* +0x020 */
}; // sizeof 0x2C

struct TCollisionSoundEntry {
	TCollisionSoundEntry(const TString& entryName) { m_entryName = entryName; } // icollisionsoundmanager.h:71
	void XML_Serialize(TXMLPropertyFormatter& f); // icollisionsoundmanager.cpp:103
	void DetermineSoundName(const TIDString& materialName, TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName); // icollisionsoundmanager.cpp:108
	const char* GetName() const { return *m_entryName; } // icollisionsoundmanager.h:79
private:
	TArray<TCollisionMaterial> m_dMaterialList; /* +0x000 */
	TString m_entryName; /* +0x020 */
}; // sizeof 0x24

struct ICollisionSoundManager : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ICollisionSoundManager, IEntity, false)
	ICollisionSoundManager(); // icollisionsoundmanager.cpp:124
	virtual ~ICollisionSoundManager(); // override, icollisionsoundmanager.cpp:129
	virtual bool Init(); // override, icollisionsoundmanager.cpp:192
	virtual void InitInLevel(); // override, icollisionsoundmanager.cpp:201
	virtual void CleanupSingleton(); // override, icollisionsoundmanager.cpp:134
	virtual void Tick(const TGTickParams& params); // override, icollisionsoundmanager.cpp:217
	void PreCacheSoundEntry(const TString& entryName); // icollisionsoundmanager.cpp:164
	void PlaySound(int objectID, const TEventParams_Bump& params, const TString& entryName); // icollisionsoundmanager.cpp:288
	TCollisionSoundEntry* FindEntry(const TString& entryName) const; // icollisionsoundmanager.cpp:140
	TActiveCollisionSound* FindActiveSound(int objectID, TCollisionEventType eEventType) const; // icollisionsoundmanager.cpp:153
protected:
	void CleanupStoppedSounds(); // icollisionsoundmanager.cpp:229
	bool LoadCollisionEntryList(); // icollisionsoundmanager.cpp:181
	void DetermineSoundPosition(const TEventParams_Bump& params, TMatrix4& matrix); // icollisionsoundmanager.cpp:277
	void DetermineSoundVolume(const TEventParams_Bump& params, float& volume); // icollisionsoundmanager.cpp:283
	void DetermineEventType(const TEventParams_Bump& params, TCollisionEventType& eEventType); // icollisionsoundmanager.cpp:242
private:
	TArray<TCollisionSoundEntry *> m_dEntryList; /* +0x220 */
	TArray<TActiveCollisionSound *> m_dActiveSoundList; /* +0x240 */
	float m_TimeActive; /* +0x260 */
}; // sizeof 0x270 (X360: 0x260)

#endif
