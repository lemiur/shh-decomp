#include "RenderAPI.h"
#include "XMLHeader.h"
#include "IProjectileManager.h"
#include "InstanceManager.h"
#include "../../GScriptCore/ProjectileMacro.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdTimer.h"
#include "StdSimple.h"
#include "../../GScriptCore/ScriptAPIDefs.h"
#include "TWeaponProjectile.h"
#include "XMLDataLoader.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ReactionSystem.h"
#include "GPhysicsData.h"
#include "TXMLPropertyFormatter.hpp"
#include "GObjectBind.h"
#include "ICharacter.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../GOPhysics.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
static const double DEGREES_TO_RADIANS = 0.017453292f;
const char* BULLET_IMPACT_SOUND_BANK = "Bullets";















INSTANCE_IMPLEMENT(TProjectileManager, IObject) // FUNCTION: SHH 0x104bb4b0 // FUNCTION: SHH 0x104bb4c0 // FUNCTION: SHH 0x104bb4d0 // FUNCTION: SHH 0x104bb4e0 // FUNCTION: SHH 0x104bb4f0





// Creates a projectile template from a WPTemplate element of the XML file. Returns null for any other element.
inline TProjectileTemplate* TProjectileTemplateController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x104c1190
{
	if (StrICmp(name, "WPTemplate") == 0)
	{
		TProjectileTemplate* pTemplate = new TWeaponProjectileTemplate;
		pTemplate->XML_Serialize(f);
		return pTemplate;
	}
	return 0;
}







// Starts with no projectiles or templates. It is a singleton that ticks and never sleeps.
TProjectileManager::TProjectileManager() // FUNCTION: SHH 0x104bb530
	: m_projectileId(0), m_pReactionTable(0), m_CollidingProjectileTemplate(0), m_CollidingProjectile(0), m_CollidingObject(0), m_bPlayingSounds(false), m_bPlayingFX(false)
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8 | MANAGERFLAG_UNK40;
	m_timerGroup = TIMERCAT_AI;
	m_bCanSleep = false;
}
// Releases the reaction table and deletes all projectiles and templates.
TProjectileManager::~TProjectileManager() // FUNCTION: SHH 0x104bb650
{
	if (m_pReactionTable)
		TReactionTable::Uncache(m_pReactionTable, true);
	m_pReactionTable = 0;

	CleanupSingleton();
	ClearAndDelete(m_dpTemplates);
}
// Deletes all projectiles on any map event; the templates are kept.
void TProjectileManager::Singleton_OnMapEvent(const char* szMapName, EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x104bb740
{
	CleanupSingleton();
}
// Deletes all projectiles, both those in flight and those in the pool.
void TProjectileManager::CleanupSingleton() // FUNCTION: SHH 0x104bb760
{
	ClearAndDelete(m_dpProjectiles);
	ClearAndDelete(m_dpDeadProjectiles);
}
// Requests the projectile definitions, in binary form if that is enabled and the file exists.
void TProjectileManager::PreCache() // FUNCTION: SHH 0x104bb790
{

	bool bBinary = IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists("gameinfo\\weapons\\projectiles.xml", RESOURCETYPE_BINARY_XML);

	if (bBinary)

		IStandard->base.pIF->pRes->PreCache("gameinfo\\weapons\\projectiles.xml", RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache("gameinfo\\weapons\\projectiles.xml", RESOURCETYPE_XML, 0);

}
// Does nothing and returns true; single projectile types need no loading ahead of time.
bool TProjectileManager::PreCache(unsigned int ulTemplate) // FUNCTION: SHH 0x104bb8f0
{
	return true;
}







// Returns the one projectile manager.
TProjectileManager* TProjectileManager::GetInstance() // FUNCTION: SHH 0x104bb900
{
	return static_cast<TProjectileManager*>(GetSingleton());
}

// Fills the pool with 20 unused projectiles and loads the projectile templates.
bool TProjectileManager::Init() // FUNCTION: SHH 0x104bb910
{
	Mem_PushCategory("Projectile Manager", MEMORYGROUP_PROGRAMMING);
	PopulateDeadPool(20);
	LoadTemplates();
	Mem_PopCategory("Projectile Manager");

	return IObject::Init();
}



// Works out where a projectile starts or aims on an object: the object's own matrix, moved to the named bone if
// there is one, plus the local offset. With a bone, the offset is added twice: once along the bone's axes and
// once along the object's.
void TProjectileManager::GetOrigin(TMatrix4* pmOrigin, IObject* pobjOrigin, const TProjectileInfo& origin) // FUNCTION: SHH 0x104bb960
{
	ASSERT(pobjOrigin);
	ASSERT(pmOrigin);

	*pmOrigin = pobjOrigin->Mtx_GetWorld();

	if (!origin.boneName.IsEmpty())
	{
		TAttachmentInfo info(pobjOrigin->GetID(), origin.boneName, origin.offset.x, origin.offset.y, origin.offset.z);
		if (!TGObjectBind::GetBindPosition(info, pmOrigin->rl))
			Log(TString("TProjectileManager: Bone name '%s' specified for projectile, but not found in object", origin.boneName.ToCharPtr()));
	}
	else if (pobjOrigin->IsTypeOf(ICharacter::GetRTTI()))
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(pobjOrigin);
	}

	pmOrigin->rl += *pmOrigin->Get_Matrix3() * origin.offset;
}





// Works out the direction of a shot. Pan and tilt angles come first, then a given direction, then the line to
// the target. Without any of these it is straight ahead.
void TProjectileManager::GetAxis(TVector* pvAxis, const TMatrix4& mOrigin, IObject* pobjTarget, const TProjectileInfo& target) // FUNCTION: SHH 0x104bbcf0
{
	if (target.bAngledShot)
	{
		float fPan = target.pan * DEGREES_TO_RADIANS;
		float fTilt = target.tilt * DEGREES_TO_RADIANS;

		float fCosPan = cosf(fPan);
		float fSinPan = sinf(fPan);
		TVector vFlat(fSinPan, 0.0f, fCosPan);

		float fSinTilt = sinf(fTilt);
		TVector vAxis = vFlat * sqrtf(1.0f - fSinTilt * fSinTilt);
		vAxis.y = fSinTilt;

		*pvAxis = *mOrigin.Get_Matrix3() * vAxis;
	}
	else if (target.bUseDirection)
	{
		if (target.m_bWorldDirection)
			*pvAxis = target.vDirection;
		else
			*pvAxis = *mOrigin.Get_Matrix3() * target.vDirection;
	}
	else if (pobjTarget)
	{
		TMatrix4 mTarget;
		GetOrigin(&mTarget, pobjTarget, target);
		*pvAxis = (mTarget.rl - mOrigin.rl).Normal();
	}
	else
		*pvAxis = mOrigin.rz;
}





// Removes all projectiles in flight when a cutscene starts and returns them to the pool.
void TProjectileManager::Event_CutsceneStart() // FUNCTION: SHH 0x104bbfd0
{


	int numProjectiles = m_dpProjectiles.Length();
	for (int i = numProjectiles - 1; i >= 0; --i)
	{
		if (m_dpProjectiles[i]->GetCollisionRep())
			physics::collision::DeletePhysicsEntity(m_dpProjectiles[i]->GetCollisionRep());
		TWeaponProjectile* pDeleted = m_dpProjectiles[i];
		pDeleted->Reset();
		m_dpDeadProjectiles.Add(pDeleted);
	}


	m_dpProjectiles.Clear();
}
// Moves the projectiles and returns finished ones to the pool once their light has faded out.
void TProjectileManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104bc0b0
{


	TTimerManager::PushTimer(__FILE__, __LINE__, "LOSProjectiles");



	int numProjectiles = m_dpProjectiles.Length();

	for (int i = numProjectiles - 1; i >= 0; --i)
	{
		if (m_dpProjectiles[i]->m_bDeleteMe)
		{
			if (m_dpProjectiles[i]->IsLightOff())
			{
				if (m_dpProjectiles[i]->GetCollisionRep())
					physics::collision::DeletePhysicsEntity(m_dpProjectiles[i]->GetCollisionRep());
				TWeaponProjectile* pDeleted = m_dpProjectiles[i];
				pDeleted->Reset();
				m_dpProjectiles.Remove(i);
				m_dpDeadProjectiles.Add(pDeleted);
				--numProjectiles;
			}
			else
				m_dpProjectiles[i]->FadeLight();
		}
	}

	m_dpProjectiles.SetLength(numProjectiles, 0);

	for (int i = 0; i < m_dpProjectiles.Length(); ++i)
	{
		if (!m_dpProjectiles[i]->Tick(params.elapsed))
			m_dpProjectiles[i]->m_bDeleteMe = true;
	}

	if (m_dpProjectiles.IsEmpty())
	{
		m_bPlayingSounds = false;
		m_bPlayingFX = false;
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Draws debug information for the projectiles in flight, if that option is on.
void TProjectileManager::Render_Debug() // FUNCTION: SHH 0x104bc2f0
{
	if (IStandard->base.pIF->pDynamicParams->drawProjectiles)
	{
		for (int i = 0; i < m_dpProjectiles.Length(); ++i)
			m_dpProjectiles[i]->Render_Debug();
	}
}



// Loads the projectile templates, unless that has been done already.
void TProjectileManager::LoadTemplates() // FUNCTION: SHH 0x104bc370
{
	if (m_dpTemplates.Length() == 0)
	{
		LoadProjectileXML();
	}
}

// Reads the projectile definitions from gameinfo\weapons\projectiles.xml.
void TProjectileManager::LoadProjectileXML() // FUNCTION: SHH 0x104bc3a0
{
	TFileName xmlfile("gameinfo\\weapons\\projectiles.xml", LOWERCASE);
	TXMLDataLoader::XML_Deserialize("Projectiles", *this, xmlfile, true);
}

// Reads the list of projectile templates and numbers them in file order.
void TProjectileManager::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104bc400
{



	f.XML_ElementInstanceList(TProjectileTemplateController(), tempProjTemplates, 0x7fffffff);
	if (f.XML_IsReading())
	{
		for (int i = 0; i < tempProjTemplates.Length(); ++i)
		{
			AddTemplate(i, tempProjTemplates[i]);
		}
	}
}
// Stores a template under its ID. Any gap before it is filled with undefined entries.
void TProjectileManager::AddTemplate(unsigned int ulTemplate, TProjectileTemplate* pData) // FUNCTION: SHH 0x104bc4b0
{
	ASSERT(pData);


	if (m_dpTemplates.Length() <= ulTemplate)
	{

		int nOldLength = m_dpTemplates.Length();
		m_dpTemplates.SetLength(ulTemplate + 1, 0);

		m_dpszTemplates.SetLength(ulTemplate + 1, 0);

		for (int i = nOldLength; i < m_dpTemplates.Length(); i++)
		{
			m_dpTemplates[i] = 0;
			m_dpszTemplates[i] = "(Undefined)";
		}
	}

	pData->m_TypeId = ulTemplate;
	m_dpTemplates[ulTemplate] = pData;
	m_dpszTemplates[ulTemplate] = *pData->m_strName;
}
// Plays the surface's impact sound and effect, but only once until no projectiles are left.
void TProjectileManager::Event_Impact(const TEventParams_ProjImpact& params) // FUNCTION: SHH 0x104bc5f0
{
	const TBaseProperty* pMaterial = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(params.impactSurfaceMaterialId);

	if (pMaterial && pMaterial->GetType() == PROPERTY_FACE_HAVOK && !m_bPlayingSounds && !m_bPlayingFX)
	{
		TMatrix4 pos(true);
		pos.rz = params.impactNormal;
		pos.rz.Normalize();
		if (MAbs((pos.rz ^ g_vY)) > 0.95f) // the parenthesised product is copied into MAbs's argument, as in retail and the X360 _d build
			pos.rx = pos.rz % g_vZ;
		else
			pos.rx = pos.rz % g_vY;
		pos.ry = pos.rz % pos.rx;
		pos.rl = params.impactLocation;

		const THavokFaceProperty* pSurfaceMaterial = static_cast<const THavokFaceProperty*>(pMaterial);
		const TProjectileTemplate& Template = *m_dpTemplates[params.typeId];
		TFXHandle* pFX = 0;

		if (Template.m_idsName == TIDStringLiteral("PISTOL_BULLET"))
		{
			m_bPlayingSounds = TSoundAPI::GetSingleton()->PlayAndForget(BULLET_IMPACT_SOUND_BANK, pSurfaceMaterial->m_bulletImpactSound, 0, &pos, 0);
			pFX = IFXHandleManager::SpawnTransientEffect(pSurfaceMaterial->m_idsBulletImpactVFX);
		}
		else if (Template.m_idsName == TIDStringLiteral("SHOTGUN_SHELL"))
		{
			m_bPlayingSounds = TSoundAPI::GetSingleton()->PlayAndForget(BULLET_IMPACT_SOUND_BANK, pSurfaceMaterial->m_shotgunImpactSound, 0, &pos, 0);
			pFX = IFXHandleManager::SpawnTransientEffect(pSurfaceMaterial->m_idsShotgunImpactVFX);
		}
		else if (Template.m_idsName == TIDStringLiteral("RIFLE_BULLET"))
		{
			m_bPlayingSounds = TSoundAPI::GetSingleton()->PlayAndForget(BULLET_IMPACT_SOUND_BANK, pSurfaceMaterial->m_rifleImpactSound, 0, &pos, 0);
			pFX = IFXHandleManager::SpawnTransientEffect(pSurfaceMaterial->m_idsRifleImpactVFX);
		}
		else if (Template.m_idsName == TIDStringLiteral("LASER_BLAST"))
		{
			m_bPlayingSounds = TSoundAPI::GetSingleton()->PlayAndForget(BULLET_IMPACT_SOUND_BANK, pSurfaceMaterial->m_laserImpactSound, 0, &pos, 0);
			pFX = IFXHandleManager::SpawnTransientEffect(pSurfaceMaterial->m_idsLaserImpactVFX);
		}

		if (pFX)
		{
			m_bPlayingFX = true;
			pFX->UpdatePosition(pos);
			pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
		}
	}
}



// Fires a projectile of the type with this ID from one object at a target or in a given direction. Without an
// owner, the object it starts from is the owner. Returns this manager, not the projectile, or null if there is
// no such type.
IObject* TProjectileManager::Spawn(unsigned int ulTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // FUNCTION: SHH 0x104bcf10
{


	if (!m_pReactionTable)
	{
		m_pReactionTable = TReactionTable::Cache("R_Projectile", 0);
		ASSERT(m_pReactionTable);

		m_pReactionTable->InitAfterLoad();
	}

	if (ulTemplate >= m_dpTemplates.Length())
	{
		Log(TString("TProjectileManager: There is no projectile data with ID %d", ulTemplate));
		return 0;
	}

	TProjectileTemplate* pTemplate = m_dpTemplates[ulTemplate];

	if (!pTemplate)
	{
		Log(TString("TProjectileManager: There is no projectile data with ID %d", ulTemplate));
		return 0;
	}

	if (!pobjOwner)
		pobjOwner = pobjOrigin;

	pTemplate->Spawn(pobjOrigin, origin, pTarget, target, lFXType, pobjOwner, pExplosion);
	return this;
}

// Fires a projectile from a template given directly. Returns this manager, not the projectile.
IObject* TProjectileManager::Spawn(TProjectileTemplate* pTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // FUNCTION: SHH 0x104bd130
{
	ASSERT(pTemplate);
	if (!m_pReactionTable)
	{

		m_pReactionTable = TReactionTable::Cache("R_Projectile", 0);
		ASSERT(m_pReactionTable);

		m_pReactionTable->InitAfterLoad();
	}

	if (!pobjOwner)
		pobjOwner = pobjOrigin;


	pTemplate->Spawn(pobjOrigin, origin, pTarget, target, lFXType, pobjOwner, pExplosion);

	return this;
}
// Takes an unused projectile from the pool, or creates one if it is empty, and makes it active.
TWeaponProjectile* TProjectileManager::GetNewProjectile() // FUNCTION: SHH 0x104bd210
{
	if (m_dpDeadProjectiles.IsEmpty())
	{
		TWeaponProjectile* toReturn = new TWeaponProjectile;
		toReturn->SetId(m_projectileId++);
		m_dpProjectiles.Add(toReturn);
		return toReturn;
	}
	else
	{
		TWeaponProjectile* toReturn = m_dpDeadProjectiles.Pop();
		toReturn->m_bDeleteMe = false;
		m_dpProjectiles.Add(toReturn);
		return toReturn;
	}
}
// Creates a number of unused projectiles ahead of time, unless the pool already has some.
void TProjectileManager::PopulateDeadPool(int count) // FUNCTION: SHH 0x104bd320
{
	if (m_dpDeadProjectiles.Length())
		return;


	m_dpDeadProjectiles.Reserve(count);
	for (int i = 0; i < count; ++i)
	{
		TWeaponProjectile* pProjectileToCreate = new TWeaponProjectile;
		pProjectileToCreate->SetId(m_projectileId++);
		pProjectileToCreate->m_bDeleteMe = true;
		m_dpDeadProjectiles.Add(pProjectileToCreate);
	}
}
// Returns the projectile with this ID, or null. Unused ones are only searched if includeDead is set.
TWeaponProjectile* TProjectileManager::FindProjectileById(int Id, bool includeDead) // FUNCTION: SHH 0x104bd450
{

	if (Id < 0 || Id >= m_projectileId)
		return 0;

	for (int numProjectiles = m_dpProjectiles.Length(), i = 0; i < numProjectiles; ++i)
	{
		if (m_dpProjectiles[i]->GetID() == Id)
		{
			return m_dpProjectiles[i];
		}
	}
	if (includeDead)
	{
		for (int numProjectiles = m_dpDeadProjectiles.Length(), i = 0; i < numProjectiles; ++i)
		{
			if (m_dpDeadProjectiles[i]->GetID() == Id)
			{
				return m_dpDeadProjectiles[i];
			}
		}
	}
	return 0;
}
// Returns the template with this ID, or null if the ID is too high.
TProjectileTemplate* TProjectileManager::GetTemplate(unsigned int ulTemplate) // FUNCTION: SHH 0x104bd550
{
	if (ulTemplate >= m_dpTemplates.Length())
	{
		if (!IStandard->base.pIF->pRes->IsLoadComplete())
			Log(TString("TProjectileManager: There is no projectile data with ID %d", ulTemplate));
		return 0;
	}

	return m_dpTemplates[ulTemplate];
}
// Returns the template with this exact name, or null. Despite its name, it does not return an ID.
TProjectileTemplate* TProjectileManager::GetProjectileId(const char* ProjectileName) // FUNCTION: SHH 0x104bd650
{
	for (int i = 0; i < m_dpTemplates.Length(); ++i)
	{
		if (StrCmp(*m_dpTemplates[i]->m_strName, ProjectileName) == 0)
			return m_dpTemplates[i];
	}
	return 0;
}
// Passes a collision on to the projectile that hit something, unless it is already finished.
void TProjectileManager::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104bd6e0
{
	TProjectile* pProjectile = (TProjectile*)params.m_rep->GetUserData();
	if (pProjectile)
	{
		TWeaponProjectile* pWeaponProjectile = (TWeaponProjectile*)pProjectile;
		if (!pWeaponProjectile->m_bDeleteMe)
			pWeaponProjectile->Event_Bump(params, output);
	}
}
// Passes a touch on to the projectile it belongs to, unless that is already finished.
void TProjectileManager::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104bd730
{
	int i = params.m_handle;
	if (i >= 0)
	{
		if (!m_dpProjectiles[i]->m_bDeleteMe)
			m_dpProjectiles[i]->Event_Touch(params);
	}
}
// Returns the ID of the template with this exact name, or 0xFFFFFFFF if there is none.
unsigned int TProjectileManager::GetTemplateId(TString& name) // FUNCTION: SHH 0x104bd7a0
{
	if (name.IsEmpty())
		return static_cast<unsigned int>(-1);

	for (int i = 0; i < m_dpTemplates.Length(); ++i)
	{
		if (StrCmp(*m_dpTemplates[i]->m_strName, *name) == 0)
			return i;
	}

	return static_cast<unsigned int>(-1);
}






























#include "StdDynArray.hpp"

struct TWeaponProjectile;
struct TProjectileTemplate;






























































































#include "TWeaponProjectile.h"
#include "TXMLPropertyFormatter.hpp"












#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x104be390 ??0?$TArray@PAUTWeaponProjectile@@@@QAE@XZ
// FUNCTION: SHH 0x104be410 ??1?$TArray@PAUTWeaponProjectile@@@@UAE@XZ
// FUNCTION: SHH 0x104be500 ?Clear@?$TArray@PAUTWeaponProjectile@@@@QAEXXZ
// FUNCTION: SHH 0x104be580 ?OnHeapSwitch@?$TArray@PAUTWeaponProjectile@@@@UAEXXZ
// FUNCTION: SHH 0x104be5c0 ?OnHeapReset@?$TArray@PAUTWeaponProjectile@@@@UAEXXZ
// FUNCTION: SHH 0x104be680 ?SetLength@?$TArray@PAUTWeaponProjectile@@@@QAEXHABQAUTWeaponProjectile@@@Z
// FUNCTION: SHH 0x104be780 ?Add@?$TArray@PAUTWeaponProjectile@@@@QAEHABQAUTWeaponProjectile@@@Z
// FUNCTION: SHH 0x104be8e0 ?Remove@?$TArray@PAUTWeaponProjectile@@@@QAE_NH@Z
// FUNCTION: SHH 0x104be950 ?Pop@?$TArray@PAUTWeaponProjectile@@@@QAEPAUTWeaponProjectile@@XZ
// FUNCTION: SHH 0x104be9b0 ??0?$TArray@PAUTProjectileTemplate@@@@QAE@XZ
// FUNCTION: SHH 0x104bea30 ??1?$TArray@PAUTProjectileTemplate@@@@UAE@XZ
// FUNCTION: SHH 0x104beb20 ?OnHeapSwitch@?$TArray@PAUTProjectileTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x104beb60 ?OnHeapReset@?$TArray@PAUTProjectileTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x104bec20 ?SetLength@?$TArray@PAUTProjectileTemplate@@@@QAEXHABQAUTProjectileTemplate@@@Z
// FUNCTION: SHH 0x104bfe20 ??_G?$TArray@PAUTWeaponProjectile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104bfe60 ??_E?$TArray@PAUTProjectileTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104bfea0 ?At@?$TArray@PAUTWeaponProjectile@@@@QAEAAPAUTWeaponProjectile@@H@Z
// FUNCTION: SHH 0x104bff90 ?Erase@?$TArray@PAUTWeaponProjectile@@@@QAEXPAPAUTWeaponProjectile@@0@Z
// FUNCTION: SHH 0x104c0070 ?SetAllocLength@?$TArray@PAUTWeaponProjectile@@@@QAEXH@Z
// FUNCTION: SHH 0x104c0220 ?Expand@?$TArray@PAUTWeaponProjectile@@@@AAEXH@Z
// FUNCTION: SHH 0x104c02c0 ?MoveToNewBuffer@?$TArray@PAUTWeaponProjectile@@@@AAEXXZ
// FUNCTION: SHH 0x104c0370 ?Clear@?$TArray@PAUTProjectileTemplate@@@@QAEXXZ
// FUNCTION: SHH 0x104c03f0 ?At@?$TArray@PAUTProjectileTemplate@@@@QAEAAPAUTProjectileTemplate@@H@Z
// FUNCTION: SHH 0x104c04e0 ?Erase@?$TArray@PAUTProjectileTemplate@@@@QAEXPAPAUTProjectileTemplate@@0@Z
// FUNCTION: SHH 0x104c05c0 ?Expand@?$TArray@PAUTProjectileTemplate@@@@AAEXH@Z
// FUNCTION: SHH 0x104c1900 ?Allocate@?$TArray@PAUTWeaponProjectile@@@@CAPAPAUTWeaponProjectile@@H@Z
// FUNCTION: SHH 0x104c1a30 ?Add@?$TArray@PAUTProjectileTemplate@@@@QAEHABQAUTProjectileTemplate@@@Z
// FUNCTION: SHH 0x104c1b90 ?SetAllocLength@?$TArray@PAUTProjectileTemplate@@@@QAEXH@Z
// FUNCTION: SHH 0x104c21c0 ?Reset@?$TArray@PAUTWeaponProjectile@@@@QAEXXZ
// FUNCTION: SHH 0x104c2300 ?Reset@?$TArray@PAUTProjectileTemplate@@@@QAEXXZ
// FUNCTION: SHH 0x104c2440 ?Allocate@?$TArray@PAUTProjectileTemplate@@@@CAPAPAUTProjectileTemplate@@H@Z
// FUNCTION: SHH 0x104c2490 ?MoveToNewBuffer@?$TArray@PAUTProjectileTemplate@@@@AAEXXZ
// FUNCTION: SHH 0x104c2760 ??$Add@PBQAUTWeaponProjectile@@@?$TArray@PAUTWeaponProjectile@@@@QAEXPBQAUTWeaponProjectile@@0@Z
// FUNCTION: SHH 0x104c27a0 ??$Add@PBQAUTProjectileTemplate@@@?$TArray@PAUTProjectileTemplate@@@@QAEXPBQAUTProjectileTemplate@@0@Z
// FUNCTION: SHH 0x104c2270 ?Add@?$TArray@PAUTWeaponProjectile@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x104c23b0 ?Add@?$TArray@PAUTProjectileTemplate@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x104c1820 ??4?$TArray@PAUTWeaponProjectile@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104c1950 ??4?$TArray@PAUTProjectileTemplate@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104be250 ??_ETProjectileManager@@UAEPAXI@Z
// FUNCTION: SHH 0x104bed20 ??$ClearAndDelete@U?$TArray@PAUTProjectileTemplate@@@@@@YAXAAU?$TArray@PAUTProjectileTemplate@@@@@Z
// FUNCTION: SHH 0x104c2b20 ?CreateInstance@?$TScriptDefTemplate@UTProjectileManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104c2ca0 ?GetTypeInfo@?$TScriptDefTemplate@UTProjectileManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104c2cd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTProjectileManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104c2e70 ??_G?$TScriptDefTemplate@UTProjectileManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104bee40 ??$ClearAndDelete@U?$TArray@PAUTWeaponProjectile@@@@@@YAXAAU?$TArray@PAUTWeaponProjectile@@@@@Z
// FUNCTION: SHH 0x104c27e0 ??$Serialize@UTProjectileManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTProjectileManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x104bfcc0 ??$XML_ElementInstanceList@UTProjectileTemplate@@UTProjectileTemplateController@@@TXMLPropertyFormatter@@QAEXABUTProjectileTemplateController@@AAU?$TArray@PAUTProjectileTemplate@@@@H@Z
// FUNCTION: SHH 0x104c0660 ??$Res_DeserializeBinary@UTProjectileManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x104c0b70 ??$Res_DeserializeText@UTProjectileManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x104c10a0 ??$XML_ElementInstanceList@UTProjectileTemplate@@UTProjectileTemplateController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTProjectileTemplateController@@AAU?$TArray@PAUTProjectileTemplate@@@@H@Z
// FUNCTION: SHH 0x104c1270 ??$XML_ElementInstanceList@UTProjectileTemplate@@UTProjectileTemplateController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTProjectileTemplateController@@AAU?$TArray@PAUTProjectileTemplate@@@@H@Z
// FUNCTION: SHH 0x104c1390 ??$XML_ElementInstanceList@UTProjectileTemplate@@UTProjectileTemplateController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTProjectileTemplateController@@AAU?$TArray@PAUTProjectileTemplate@@@@H@Z
// FUNCTION: SHH 0x104c1590 ??$XML_ElementInstanceList@UTProjectileTemplate@@UTProjectileTemplateController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTProjectileTemplateController@@AAU?$TArray@PAUTProjectileTemplate@@@@H@Z
// FUNCTION: SHH 0x104c1d40 ??$XML_DeserializeBinary@UTProjectileManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTProjectileManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x104c1f90 ??$XML_DeserializeText@UTProjectileManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTProjectileManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x104c20c0 ??$XML_SerializeBinary@UTProjectileManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTProjectileManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x104c2540 ??$Serialize@UTProjectileManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTProjectileManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x104c2670 ??$XML_DeserializeText@UTProjectileManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTProjectileManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x104c2940 ??$Deserialize@UTProjectileManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTProjectileManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x104bef00 ??$XML_Deserialize@UTProjectileManager@@@TXMLDataLoader@@SA_NPBDAAUTProjectileManager@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x104c0800 ??$XML_DeserializeDelegate@UTProjectileManager@@@TXMLDataLoader@@SA_NPBDAAUTProjectileManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x104c0d30 ??$XML_SerializeBinaryOnlyIfNeeded@UTProjectileManager@@@TXMLDataLoader@@SAXAAUTProjectileManager@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x104be370 ??1TAttachmentInfo@@QAE@XZ
// FUNCTION: SHH 0x104c16c0 ??4TProjectileManager@@QAEAAU0@ABU0@@Z
