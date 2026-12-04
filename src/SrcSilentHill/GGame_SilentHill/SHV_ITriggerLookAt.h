#ifndef SHV_ITRIGGERLOOKAT_H
#define SHV_ITRIGGERLOOKAT_H

#include "SHV_IBound.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IObject;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
template <class T> struct TArray;
struct TInstRenderData;
struct ITriggerLookAt : public IBound
{
	INSTANCE_DECLARE(ITriggerLookAt, IBound, true) // FUNCTION: SHH 0x10e3b1a0 // FUNCTION: SHH 0x10e3b1d0 // FUNCTION: SHH 0x10e3b270 // FUNCTION: SHH 0x10e3b2a0 // FUNCTION: SHH 0x10e3b2c0
protected:
	float m_fFOV; /* +0x240 */
	float m_fDelayBeforeLook; /* +0x244 */
	float m_fLookDuration; /* +0x248 */
	bool m_bTrackGhosted; /* +0x24C */
	bool m_bMustHaveLineOfSight; /* +0x24D */
	int m_nPriority; /* +0x250 */
	IInstancePtr<IObject> m_pLookAtObject; /* +0x254 */
	IInstancePtr<IObject> m_pBlurObject; /* +0x258 */
public:
	ITriggerLookAt(); // shv_itriggerlookat.cpp:19
	virtual void Prop_Serialize(); // override, shv_itriggerlookat.cpp:23
	virtual void Event_Touch(const TEventParams_Touch& params); // override, shv_itriggerlookat.cpp:61
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, shv_itriggerlookat.cpp:95
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_itriggerlookat.cpp:119
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itriggerlookat.cpp:136
}; // sizeof 0x260

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ICharacter;
template <class T> struct TArray;
struct TInstRenderData;
struct ICharHeadTracker : public IEntity
{
	INSTANCE_DECLARE(ICharHeadTracker, IEntity, true) // FUNCTION: SHH 0x10e3b310 // FUNCTION: SHH 0x10e3b340 // FUNCTION: SHH 0x10e3b3d0 // FUNCTION: SHH 0x10e3b400 // FUNCTION: SHH 0x10e3b420
protected:
	float m_fFOV; /* +0x210 */
	float m_fLookDuration; /* +0x214 */
	bool m_bMustHaveLineOfSight; /* +0x218 */
	int m_nPriority; /* +0x21C */
	float m_fTrackingDistance; /* +0x220 */
	IInstancePtr<ICharacter> m_pTracker; /* +0x224 */
	IInstancePtr<ICharacter> m_pTracked; /* +0x228 */
public:
	ICharHeadTracker(); // shv_itriggerlookat.cpp:158
	virtual void Prop_Serialize(); // override, shv_itriggerlookat.cpp:162
	virtual void Trigger(); // override, shv_itriggerlookat.cpp:196
	virtual void UnTrigger(); // override, shv_itriggerlookat.cpp:228
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_itriggerlookat.cpp:258
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itriggerlookat.cpp:275
}; // sizeof 0x230

#endif
