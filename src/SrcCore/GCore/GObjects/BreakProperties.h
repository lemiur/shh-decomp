#ifndef BREAKPROPERTIES_H
#define BREAKPROPERTIES_H

#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include "ChunkMeshTemplate.h"

struct TScriptDef;
struct TInstRenderData;
struct TGDamage;
struct IObject;
struct IMesh;

namespace ChunkSystem
{

struct TBreakTrait : public TRTTI
{
	RTTI_DECLARE(TBreakTrait, TRTTI) // FUNCTION: SHH 0x104fe520 // FUNCTION: SHH 0x104fe550 // FUNCTION: SHH 0x104fe5f0 // FUNCTION: SHH 0x104fe620 // Verify the base trait RTTI family.
	TBreakTrait() : m_pParent(0) {}
	virtual ~TBreakTrait() {} // FUNCTION: SHH 0x104fe640 // Verify the base destructor.
	virtual void PreCache() {} // FUNCTION: SHH 0x104fe670 // Verify the default callback.
	virtual bool Init(IObject* pParent) { m_pParent = pParent; return true; } // FUNCTION: SHH 0x104fe680 // Verify the parent assignment and success return.
	virtual void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList) {} // FUNCTION: SHH 0x104fe6a0 // Verify the default draw callback.
	virtual void Break(const TGDamage& damage) {} // FUNCTION: SHH 0x104fe6b0 // Verify the default break callback.
	virtual void TakeDamage(const TGDamage& damage) {} // FUNCTION: SHH 0x104fe6c0 // Verify the default damage callback.
	virtual bool Breakable() const { return false; } // FUNCTION: SHH 0x104fe6d0 // Verify the default breakability.
	virtual void Cleanup() {} // FUNCTION: SHH 0x104fe6e0 // Verify the default cleanup callback.
	enum TType
	{
		TYPE_None = 0,
		TYPE_Chunk = 1,
		TYPE_MultiStageChunk = 2,
		TYPE_Glass = 3,
		TYPE_Count = 4
	};
protected:
	IObject* m_pParent;
};

struct TBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TBreakChunkTrait>
{
	RTTI_DECLARE(TBreakChunkTrait, TBreakTrait) // FUNCTION: SHH 0x104fe740 // FUNCTION: SHH 0x104fe770 // FUNCTION: SHH 0x104fe7f0 // FUNCTION: SHH 0x104fe820 // Verify the chunk trait RTTI family.
	TBreakChunkTrait();
	virtual ~TBreakChunkTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void PreCache();
	virtual bool Init(IObject* pParent);
	virtual void Break(const TGDamage& damage);
	virtual bool Breakable() const { return true; } // FUNCTION: SHH 0x104fe840 // Verify breakability.
	virtual void TakeDamage(const TGDamage& damage);
	TSharedPhysicsProperties& GetPhysicsProps();
	TArray<TChunkMeshTemplate>& GetMeshTemplates();
	void AddMeshTemplate(const TString& chunkFile);
	virtual void Cleanup();
private:
	bool m_distributeInVolume;
	TSharedPhysicsProperties m_physicsProps;
	TArray<TChunkMeshTemplate> m_meshTemplates;
};

struct TMultiStageBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TMultiStageBreakChunkTrait>
{
	RTTI_DECLARE(TMultiStageBreakChunkTrait, TBreakTrait) // FUNCTION: SHH 0x104fe8b0 // FUNCTION: SHH 0x104fe8e0 // FUNCTION: SHH 0x104fe960 // FUNCTION: SHH 0x104fe990 // Verify the multi-stage trait RTTI family.
	TMultiStageBreakChunkTrait();
	virtual ~TMultiStageBreakChunkTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void PreCache();
	virtual bool Init(IObject* pParent);
	virtual void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList);
	virtual void Break(const TGDamage& damage);
	virtual void TakeDamage(const TGDamage& damage);
	virtual bool Breakable() const { return true; } // FUNCTION: SHH 0x104fe9b0 // Verify breakability.
	float GetTotalHealthPercent() const;
	TSharedPhysicsProperties& GetPhysicsProps();
private:
	bool m_applyOutwardVelocity;
	float m_impactVelocityScalar;
	float m_startingChunkHealth;
	TSharedPhysicsProperties m_physicsProps;
	TArray<TChunkMeshTemplate> m_meshTemplates;
	TArray<TChunk*> m_chunks;
	TArray<float> m_chunkHealths;
};

struct TBreakController : public TControllerInterface<TBreakTrait::TType, TBreakTrait>
{
	TBreakController();
	~TBreakController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void PreCache();
	bool Init(IObject* pParent);
	void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList);
	bool Break(const TGDamage& damage);
	void TakeDamage(const TGDamage& damage);
	bool Breakable() const { return GetData() ? GetData()->Breakable() : 0; } // breakproperties.h:118 // FUNCTION: SHH 0x10422340
	void SetTrait(TBreakTrait::TType trait);
	TGDamage CreateBreakDamage(IObject* parent, IObject* instigator) const;
	float GetDamageThreshold() const { return m_damageThreshold; } // breakproperties.h:121
	void Cleanup();
	void SetTriggerDamage(float);
	bool m_broken;
private:
	float m_triggerDamage;
	float m_damageThreshold;
};

}

#endif
