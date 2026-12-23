#ifndef IPROJECTILEMANAGER_H
#define IPROJECTILEMANAGER_H
#include "VariableOperationNames.h"
#include "IObject.h"
#include "StdDynArray.h"

struct TWeaponProjectile;
struct TProjectileTemplate;
struct TReactionTable;
struct TXMLPropertyFormatter;
struct TString;
struct TProjectileInfo;
struct IProjectileFX;
struct TEventParams_ProjImpact;

struct TProjectileTemplateController {
	TProjectileTemplate* operator()(TXMLPropertyFormatter& f, const char* name) const; // iprojectilemanager.cpp:37
}; // sizeof 0x1

struct TProjectileManager : public IObject
{
	INSTANCE_DECLARE(TProjectileManager, IObject, false) // FUNCTION: SHH 0x104be140 // FUNCTION: SHH 0x104be170 // FUNCTION: SHH 0x104be1f0 // FUNCTION: SHH 0x104be220 // FUNCTION: SHH 0x104be240

protected:
	int m_projectileId;
	TArray<TWeaponProjectile*> m_dpProjectiles;
	TArray<TWeaponProjectile*> m_dpDeadProjectiles;
	TArray<TProjectileTemplate*> m_dpTemplates;
	TArray<const char*> m_dpszTemplates;
	TReactionTable* m_pReactionTable;
	const TProjectileTemplate* m_CollidingProjectileTemplate;
	const TWeaponProjectile* m_CollidingProjectile;
	const IObject* m_CollidingObject;
	bool m_bPlayingSounds;
	bool m_bPlayingFX;
	TArray<TProjectileTemplate*> tempProjTemplates;
	virtual void LoadTemplates();

public:
	TProjectileManager();
	virtual ~TProjectileManager();
	virtual void LoadProjectileXML();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void AddTemplate(unsigned int ulTemplate, TProjectileTemplate* pData);
	virtual TWeaponProjectile* GetNewProjectile();
	virtual unsigned int GetTemplateId(TString& name);
	TProjectileTemplate* GetTemplate(unsigned int ulTemplate);
	TProjectileTemplate* GetProjectileId(const char* ProjectileName);
	const TArray<TWeaponProjectile*>& GetActiveProjectiles() const { return m_dpProjectiles; }
	virtual bool Init();
	virtual void Render_Debug();
	virtual void PreCache();
	virtual bool PreCache(unsigned int ulTemplate);
	virtual IObject* Spawn(unsigned int ulTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion);
	virtual IObject* Spawn(TProjectileTemplate* pTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion);
	void PopulateDeadPool(int count);
	TWeaponProjectile* FindProjectileById(int Id, bool includeDead);
	void SetCollidingProjectileTemplate(const TProjectileTemplate* P) { m_CollidingProjectileTemplate = P; }
	const TProjectileTemplate* GetCollidingProjectileTemplate() const { return m_CollidingProjectileTemplate; }
	void SetCollidingProjectile(const TWeaponProjectile* P) { m_CollidingProjectile = P; }
	const TWeaponProjectile* GetCollidingProjectile() const { return m_CollidingProjectile; }
	void SetCollidingObject(const IObject* P) { m_CollidingObject = P; }
	const IObject* GetCollidingObject() const { return m_CollidingObject; }
	static void GetAxis(TVector* pvAxis, const TMatrix4& mOrigin, IObject* pobjTarget, const TProjectileInfo& target);
	static void GetOrigin(TMatrix4* pmOrigin, IObject* pobjOrigin, const TProjectileInfo& origin);
	virtual void Event_Impact(const TEventParams_ProjImpact& params);
	static TProjectileManager* GetInstance();
	TReactionTable* GetReactionTable() { return m_pReactionTable; }
	const TArray<const char*>& GetTemplateNames() { return m_dpszTemplates; }
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	void Event_CutsceneStart();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Tick(const TGTickParams& params);
	virtual void CleanupSingleton();
	virtual void Singleton_OnMapEvent(const char* szMapName, EMapEvent eEvent, unsigned int flags);
};

extern const char* BULLET_IMPACT_SOUND_BANK;

#endif
