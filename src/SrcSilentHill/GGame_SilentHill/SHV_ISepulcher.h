#ifndef SHV_ISEPULCHER_H
#define SHV_ISEPULCHER_H

#include "SHV_ICharacterSilentHill.h"
#include "../../SrcCore/GCore/GObjects/BreakProperties.h"

struct IParticleSynthEffect;
struct TBossGlass;
struct TGTickParams;
struct TEventParams_Die;
struct TEventParams_Bump;
struct TAttackCollision;
namespace scripting { struct TSequence; }

struct ISepulcher : public ICharacterSilentHill
{
	INSTANCE_DECLARE(ISepulcher, ICharacterSilentHill, true)
	virtual void DefineControllers();

private:
	TVector m_origin;
	int m_idGlass;
	scripting::TSequence* m_pGlassAttack;
	int m_nGlassAttackBlend;
	int m_nGlassAttackSkip;
	ChunkSystem::TBreakController m_glassChunks;
	ChunkSystem::TBreakController m_glassAmbientShards;
	TArray<IInstancePtr<IParticleSynthEffect> > m_ambientSceneParticles;
	bool DoGlassAttack(TBossGlass* pGlass, float radius, int targetID);

public:
	ISepulcher();
	virtual void InitInLevel();
	virtual bool Init();
	virtual void PreCache();
	virtual void Prop_Serialize();
	virtual void Tick(const TGTickParams& params);
	virtual void Health_Change(float delta, bool overrideGodMode, IObject* pAttacker);
	virtual void Event_Die(TEventParams_Die& params);
	bool QueueGlassAttack(scripting::TSequence* pAttack, int blend, int skip);
	void UnqueueGlassAttack();
	bool SpawnGlassAttack(const TVector& location, float radius, int targetID);
	void Kill();
};

struct IMeatsack : public ICharacterSilentHill
{
	INSTANCE_DECLARE(IMeatsack, ICharacterSilentHill, true)
	virtual void DefineControllers();

private:
	int m_sepulcherID;

public:
	IMeatsack();
	virtual void InitInLevel();
	virtual bool Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence);
};

#endif
