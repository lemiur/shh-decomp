#ifndef SHV_ISILENTHILLCHECKPOINT_H
#define SHV_ISILENTHILLCHECKPOINT_H

#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/IPoint.h"
#include "../../SrcCore/GCore/GObjects/IEntity.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TScriptDef;
struct TArchive;
struct TGTickParams;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
struct TInstRenderData;
struct ICharacter;

struct ISilentHillCheckpoint : public IPointSpawnPlayer /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillCheckpoint, IPointSpawnPlayer, true)
	ISilentHillCheckpoint(); // shv_isilenthillcheckpoint.cpp:45
	virtual bool Init(); // override, shv_isilenthillcheckpoint.cpp:50
	virtual void Trigger(); // override, shv_isilenthillcheckpoint.cpp:67
	virtual void Event_Touch(const TEventParams_Touch& params); // override, shv_isilenthillcheckpoint.cpp:79
	virtual bool SerializePersistentData(TArchive& aArchive); // override, shv_isilenthillcheckpoint.cpp:104
	virtual void Prop_Serialize(); // override, shv_isilenthillcheckpoint.cpp:140
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, shv_isilenthillcheckpoint.cpp:150
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, shv_isilenthillcheckpoint.cpp:160
protected:
	void SendMessageToUserInterface(); // shv_isilenthillcheckpoint.cpp:112
	void SaveCheckpoint(); // shv_isilenthillcheckpoint.cpp:120
	virtual void SpawnPlayer(ICharacter* pPlayer); // override, shv_isilenthillcheckpoint.cpp:134
	void CreateBound(); // shv_isilenthillcheckpoint.cpp:60
	bool IgnoreBound() const { return m_bIgnoreBound; } // shv_isilenthillcheckpoint.h:28
	virtual bool AutoActivate() const { return true; } // FUNCTION: SHH 0x10e339c0 // vtbl slot 133, shv_isilenthillcheckpoint.h:29
private:
	float m_radius; /* +0x260 */
	float m_height; /* +0x264 */
	bool m_bSilent; /* +0x268 */
	bool m_bSpawningPlayer; /* +0x269 */
	bool m_bTriggerOnlyOnce; /* +0x26A */
	bool m_bTriggered; /* +0x26B */
	bool m_bIgnoreBound; /* +0x26C */
}; // sizeof 0x270

struct ISilentHillSavePoint : public ISilentHillCheckpoint /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillSavePoint, ISilentHillCheckpoint, true)
	ISilentHillSavePoint(); // shv_isilenthillcheckpoint.cpp:171
	virtual void Tick(const TGTickParams& params); // override, shv_isilenthillcheckpoint.cpp:188
	virtual void Event_Touch(const TEventParams_Touch& params); // override, shv_isilenthillcheckpoint.cpp:247
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, shv_isilenthillcheckpoint.cpp:263
	virtual void Prop_Serialize(); // override, shv_isilenthillcheckpoint.cpp:176
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, shv_isilenthillcheckpoint.cpp:297
protected:
	bool IsActive(); // shv_isilenthillcheckpoint.cpp:287
	void Activate(); // shv_isilenthillcheckpoint.cpp:273
	void Deactivate(); // shv_isilenthillcheckpoint.cpp:280
	void LaunchSaveScreen(); // shv_isilenthillcheckpoint.cpp:292
	virtual bool AutoActivate() const { return false; } // FUNCTION: SHH 0x10e33bb0 // override, shv_isilenthillcheckpoint.h:61
private:
	IInstancePtr<IObject> m_pTriggerWhenPlayerSaves; /* +0x270 */
}; // sizeof 0x280

struct ISilentHillGameOver : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillGameOver, IEntity, true)
	virtual void Trigger(); // override, shv_isilenthillcheckpoint.cpp:307
	virtual void Prop_Serialize(); // override, shv_isilenthillcheckpoint.cpp:313
	virtual const char* SlayEd_QueryDrawSpriteID(); // vtbl slot 130, shv_isilenthillcheckpoint.cpp:319
private:
	TIDString m_textTag; /* +0x210 */
}; // sizeof 0x220

#endif
