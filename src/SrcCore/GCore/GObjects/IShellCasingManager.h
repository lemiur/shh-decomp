#ifndef ISHELLCASINGMANAGER_H
#define ISHELLCASINGMANAGER_H
#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
struct GSound;
struct TRndModel;
namespace physics { struct TRigidBody; }
struct TShellCasing
{
	TShellCasing() : m_pPlinkSound(0), m_collisionRep(0), m_state(STATE_FREE), m_age(0.0f), m_minVelForSfxSq(10000.0f) {} // FUNCTION: SHH 0x1023c150
	~TShellCasing() {} // FUNCTION: SHH 0x1023c1d0
	void Tick(const TGTickParams& params);
	void Init(int ndxInCasingsArray, TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution);
	void UnInit();


	bool IsFree() const { return m_state == STATE_FREE; }
	bool IsAlive() const { return m_state != STATE_FREE; }
	void OnBump(const TEventParams_Bump& params, int ndxInCasingsArray);

	enum eState
	{
		STATE_FREE = 0,
		STATE_ALIVE = 1,
		STATE_FADEOUT = 2
	};
protected:
	GSound* m_pPlinkSound;
	TResource<TRndModel> m_pModel;
	physics::TRigidBody* m_collisionRep;
	eState m_state;
	float m_age;
	float m_stopTime;
	float m_deathTime;
	int m_ndxInCasingsArray;
	float m_minVelForSfxSq;
};














struct IShellCasingManager : public IEntity
{
	INSTANCE_DECLARE(IShellCasingManager, IEntity, false) // FUNCTION: SHH 0x1023c1e0 // FUNCTION: SHH 0x1023c210 // FUNCTION: SHH 0x1023c2a0 // FUNCTION: SHH 0x1023c2d0 // FUNCTION: SHH 0x1023c2f0
	virtual ~IShellCasingManager();
	IShellCasingManager();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Render_Debug(const TDebugDrawOptions& options);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	void CreateShellCasing(TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution);
	virtual void CleanupSingleton();

	enum { MAX_SHELL_CASINGS = 64 };
protected:
	TShellCasing m_shellCasings[MAX_SHELL_CASINGS];
	int m_nextFree;
};

#endif
