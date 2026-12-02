#ifndef BREAKPROPERTIES_H
#define BREAKPROPERTIES_H

#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "TProperty.h"

struct TScriptDef;
struct TInstRenderData;
struct TGDamage;
struct IObject;
struct IMesh;

namespace ChunkSystem {

struct TBreakTrait : public TRTTI /* +0x0 */ {
	RTTI_DECLARE(TBreakTrait, TRTTI)
	TBreakTrait(); // breakproperties.h:35
	virtual ~TBreakTrait(); // override, breakproperties.h:36
	virtual void PreCache(); // vtbl slot 5, breakproperties.h:37
	virtual bool Init(IObject* pParent); // vtbl slot 6, breakproperties.h:38
	virtual void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData *>& renderList); // vtbl slot 7, breakproperties.h:39
	virtual void Break(const TGDamage& damage); // vtbl slot 8, breakproperties.h:40
	virtual void TakeDamage(const TGDamage& damage); // vtbl slot 9, breakproperties.h:41
	virtual bool Breakable() const; // vtbl slot 10, breakproperties.h:42
	virtual void Cleanup(); // vtbl slot 11, breakproperties.h:43
	enum TType {
		TYPE_None = 0,
		TYPE_Chunk = 1,
		TYPE_MultiStageChunk = 2,
		TYPE_Glass = 3,
		TYPE_Count = 4,
	}; // sizeof 0x4
protected:
	IObject* m_pParent; /* +0x004 */
}; // sizeof 0x8

struct TBreakController : public TControllerInterface<enum ChunkSystem::TBreakTrait::TType, ChunkSystem::TBreakTrait> /* +0x0 */ {
	TBreakController(); // breakproperties.cpp:259
	~TBreakController(); // breakproperties.cpp:264
	void Prop_Serialize(TScriptDef* pScriptDef); // breakproperties.cpp:270
	void PreCache(); // breakproperties.cpp:286
	bool Init(IObject* pParent); // breakproperties.cpp:298
	void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData *>& renderList); // breakproperties.cpp:352
	bool Break(const TGDamage& damage); // breakproperties.cpp:305
	void TakeDamage(const TGDamage& damage); // breakproperties.cpp:317
	bool Breakable() const; // breakproperties.h:118
	void SetTrait(ChunkSystem::TBreakTrait::TType trait); // breakproperties.cpp:337
	TGDamage CreateBreakDamage(IObject* parent, IObject* instigator) const; // breakproperties.cpp:326
	float GetDamageThreshold() const; // breakproperties.h:121
	void Cleanup(); // breakproperties.cpp:292
	void SetTriggerDamage(float);
	bool m_broken; /* +0x008 */
private:
	float m_triggerDamage; /* +0x00C */
	float m_damageThreshold; /* +0x010 */
}; // sizeof 0x14

} // namespace ChunkSystem

#endif
