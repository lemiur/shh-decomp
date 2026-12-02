#include "IWoundManager.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXInstance.h"
#include "StdRTTI.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "StdIDString.hpp"

#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
struct TRTTI;











































IWoundManager::TWoundXML::TBase::TBase() : m_bInited(false), m_bDontUpdateRelative(false), m_startVelocity(0.0f), m_acceleration(0.0f), m_overrideDistanceFromCapsuleCenter(-1.0f), m_overrideDirection(0.0f, 0.0f, 0.0f), m_offset(true), m_bConstantOverrideDirection(false), m_relativeTo(TIDStringLiteral("Character")) // FUNCTION: SHH 0x102be4b0
{}


// STUB: SHH 0x102be5e0 ?XML_Serialize@TBase@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.















bool IWoundManager::TWoundXML::TBase::Init() // FUNCTION: SHH 0x102be770
{
	m_bInited = true;
	return true;
}

void IWoundManager::TWoundXML::TBase::PreCache() // FUNCTION: SHH 0x102be790
{
}













IWoundManager::TWoundXML::TSeverConstraint::TSeverConstraint() : m_bOverridePhysics(false), m_mass(30.0f), m_friction(150.0f), m_angularDamping(5.0f), m_linearDamping(1.0f), m_restitution(0.4f), m_bUseBoneLinearVelocity(false), m_linearVelocity(0.0f, 0.0f, 0.0f), m_angularVelocity(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x102be7a0
{}


void IWoundManager::TWoundXML::TSeverConstraint::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102be900 // XML helper expansion and temporary layout still differ.
{
	TBase::XML_Serialize(f);
	f.XML_Attr("BoneName", m_strBoneName);
	f.XML_Attr("RigidBodyName", m_strRigidBodyName);
	f.XML_Attr("OverridePhysics", m_bOverridePhysics);
	f.XML_Attr("Mass", m_mass);
	f.XML_Attr("Friction", m_friction);
	f.XML_Attr("AngularDamping", m_angularDamping);
	f.XML_Attr("LinearDamping", m_linearDamping);
	f.XML_Attr("Restitution", m_restitution);
	f.XML_Attr("UseBoneLinearVelocity", m_bUseBoneLinearVelocity);
	f.XML_Element("LinearVelocity", m_linearVelocity, 0, "id");
	f.XML_Element("AngularVelocity", m_angularVelocity, 0, "id");
}














IWoundManager::TWoundXML::TChunk::TChunk() : m_idsChunkType(TIDStringLiteral("RandomMeshIndex")), m_subMeshIndex(0), m_bUseBoneLinearVelocity(false), m_linearVelocity(0.0f, 0.0f, 0.0f), m_impactForce(0.0f), m_randomVelocityVerticalBias(0.0f), m_randomVelocityHorizontal(0.0f), m_randomVelocityHorizontalDeviation(0.0f), m_playerCostumeIndex(-1) // FUNCTION: SHH 0x102bea30
{}


void IWoundManager::TWoundXML::TChunk::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102beb90 // XML helper expansion and temporary layout still differ.
{
	TBase::XML_Serialize(f);
	f.XML_Element("chunk:Chunk", m_chunkDef, 0, "id");
	f.XML_Attr("BoneName", m_idsBoneName);
	f.XML_Attr("ChunkType", m_idsChunkType);
	f.XML_Attr("SubMeshIndex", m_subMeshIndex);
	f.XML_Element("LinearVelocity", m_linearVelocity, 0, "id");
	f.XML_Attr("RandomVelocityVerticalBias", m_randomVelocityVerticalBias);
	f.XML_Attr("RandomVelocityHorizontal", m_randomVelocityHorizontal);
	f.XML_Attr("RandomVelocityHorizontalDeviation", m_randomVelocityHorizontalDeviation);
	f.XML_Attr("ImpactForce", m_impactForce);
	f.XML_Attr("UseBoneLinearVelocity", m_bUseBoneLinearVelocity);
	f.XML_Attr("PlayerCostumeIndex", m_playerCostumeIndex);
}

void IWoundManager::TWoundXML::TChunk::PreCache() // FUNCTION: SHH 0x102becc0
{
	TBase::PreCache();
	m_chunkDef.PreCache();
}

// STUB: SHH 0x102becf0 ?Init@TChunk@TWoundXML@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.














void IWoundManager::TWoundXML::TChunk::OnMapUnload() // FUNCTION: SHH 0x102bed60
{
	m_chunkDef.OnMapUnload();
	m_bInited = false;
}







IWoundManager::TWoundXML::TWorldDecal::TWorldDecal() : m_numDecals(1), m_spreadAngle(60.0f), m_rayLength(300.0f) // FUNCTION: SHH 0x102bed80
{}


// STUB: SHH 0x102bee10 ?XML_Serialize@TWorldDecal@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.






















IWoundManager::TWoundXML::TSpawnGroup::TSpawnGroup() : m_numRespawns(0), m_respawnTime(0.0f), m_respawnTimeVariance(0.0f), m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_bSpawnOnWorldImpact(false), m_bSpawnOnCharacterImpact(false), m_bNoWorldDecalTrace(false), m_numPickRandom(0) // FUNCTION: SHH 0x102beed0
{}


// STUB: SHH 0x102bf080 ?XML_Serialize@TSpawnGroup@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.



























// STUB: SHH 0x102bf2d0 ?PreCache@TSpawnGroup@TWoundXML@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.

























































// STUB: SHH 0x102bf720 ?Init@TSpawnGroup@TWoundXML@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.


































































































































































IWoundManager::TWoundXML::TKillGroup::TKillGroup() : m_numRekills(0), m_rekillTime(0.0f), m_rekillTimeVariance(0.0f), m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_numPickRandom(0), m_bAllCharacters(false), m_bAllBones(false), m_bAllMatches(false) // FUNCTION: SHH 0x102c0710
{}


// STUB: SHH 0x102c0880 ?XML_Serialize@TKillGroup@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.


































IWoundManager::TWoundXML::TLimitedLife::TLimitedLife() : m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_fadeInTime(0.0f), m_fadeInTimeVariance(0.0f), m_lifeTime(1.0f), m_lifeTimeVariance(0.0f), m_delayLifeTime(1.0f), m_delayLifeTimeVariance(0.0f), m_fadeOutTime(0.0f), m_fadeOutTimeVariance(0.0f) // FUNCTION: SHH 0x102c0a50
{}


void IWoundManager::TWoundXML::TLimitedLife::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c0b30 // XML helper expansion and temporary layout still differ.
{
	TBase::XML_Serialize(f);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("FadeInTime", m_fadeInTime);
	f.XML_Attr("FadeInTimeVariance", m_fadeInTimeVariance);
	f.XML_Attr("LifeTime", m_lifeTime);
	f.XML_Attr("LifeTimeVariance", m_lifeTimeVariance);
	f.XML_Attr("DelayLifeTime", m_delayLifeTime);
	f.XML_Attr("DelayLifeTimeVariance", m_delayLifeTimeVariance);
	f.XML_Attr("FadeOutTime", m_fadeOutTime);
	f.XML_Attr("FadeOutTimeVariance", m_fadeOutTimeVariance);
}








IWoundManager::TWoundXML::TSound::TSound() : m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_bIs3D(false), m_updatePositionTime(1.0f) // FUNCTION: SHH 0x102c0c30
{}



void IWoundManager::TWoundXML::TSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c0cd0
{
	TBase::XML_Serialize(f);
	f.XML_Attr("SoundCue", m_strSoundCueName);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("Is3D", m_bIs3D);
	f.XML_Attr("UpdatePositionTime", m_updatePositionTime);
}

// STUB: SHH 0x102c0d60 ?Init@TSound@TWoundXML@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.

























IWoundManager::TWoundXML::TFX::TFX() : m_numRespawn(0) // FUNCTION: SHH 0x102c0ed0
{}


void IWoundManager::TWoundXML::TFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c0f40 // XML helper expansion and temporary layout still differ.
{
	TLimitedLife::XML_Serialize(f);
	f.XML_Attr("ImpactParticleFXID", m_idsParticleFX);
	f.XML_Attr("NumRespawn", m_numRespawn);
}

// STUB: SHH 0x102c0f90 ?PreCache@TFX@TWoundXML@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.























IWoundManager::TWoundXML::TBillboard::TBillboard() : m_color(255, 255, 255, 255), m_NumberOfStrips(1), m_HalfHeight(5), m_HalfWidth(10), m_CenterHalfHeight(10), m_CenterHalfWidth(10), m_fUseCenterTexOrMat(0.0f), m_fUse360Angle(0.0f), m_fSquashStretchPercentage(0.0f), m_fCenterSpread(20.0f), m_fSpread(20.0f), m_fTimesThrough(1.0f), m_bUseCenterAndRectangles(false) // FUNCTION: SHH 0x102c0ff0
{}


// STUB: SHH 0x102c1170 ?XML_Serialize@TBillboard@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.

































// STUB: SHH 0x102c1340 ?PreCache@TBillboard@TWoundXML@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.










// STUB: SHH 0x102c1480 ?Init@TBillboard@TWoundXML@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.




































































IWoundManager::TWoundXML::TCharacterDecal::TCharacterDecal() : m_scale(10.0f), m_idsType(TIDStringLiteral("Projected")), m_destinationRect(0.0f, 0.0f, 1.0f, 1.0f) // FUNCTION: SHH 0x102c1a10
{}


void IWoundManager::TWoundXML::TCharacterDecal::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c1b10 // XML helper expansion and temporary layout still differ.
{
	TBase::XML_Serialize(f);
	f.XML_ChildValueList("MeshName", m_dMeshName);
	f.XML_Attr("TextureName", m_strTextureName);
	f.XML_Attr("Type", m_idsType);
	f.XML_Attr("Scale", m_scale);
	f.XML_Element("DestinationRect", m_destinationRect, 0, "id");
}

// STUB: SHH 0x102c1bb0 ?PreCache@TCharacterDecal@TWoundXML@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.





// STUB: SHH 0x102c1c20 ?Init@TCharacterDecal@TWoundXML@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.





















IWoundManager::TWoundXML::TDamageLocation::TDamageLocation() : m_offset(0.0f, 0.0f, 0.0f), m_radius(2.0f) // FUNCTION: SHH 0x102c1d80
{}


void IWoundManager::TWoundXML::TDamageLocation::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c1de0 // XML helper expansion and temporary layout still differ.
{
	f.XML_Attr("BoneName", m_idsBoneName);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Attr("Radius", m_radius);
}




IWoundManager::TWoundXML::TDamage::TDamage() // FUNCTION: SHH 0x102c1e40
{}


void IWoundManager::TWoundXML::TDamage::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c1f80 // XML helper expansion and temporary layout still differ.
{
	f.XML_Attr("Type", m_idsType);
	f.XML_Element("DamageLocation", m_damageLocation, 0, "id");
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("SeverConstraintInstance", m_dSeverConstraintInstance);
	f.XML_ChildValueList("ReattachConstraint", m_dReattachConstraint);
	f.XML_ChildValueList("SoundInstance", m_dSoundInstance);
	f.XML_ChildValueList("FXInstance", m_dFXInstance);
	f.XML_ChildValueList("WorldDecalInstance", m_dWorldDecalInstance);
	f.XML_ChildValueList("ChunkInstance", m_dChunkInstance);
	f.XML_ChildValueList("BillboardInstance", m_dBillboardInstance);
	f.XML_ChildValueList("CharacterDecalInstance", m_dCharacterDecalInstance);
	f.XML_ChildValueList("SpawnGroupInstance", m_dSpawnGroupInstance);
	f.XML_ChildValueList("KillGroupInstance", m_dKillGroupInstance);
	f.XML_ElementList("Damage", m_dDamage, INT_MAX);
}

// STUB: SHH 0x102c20f0 ?PreCache@TDamage@TWoundXML@IWoundManager@@QAEXXZ // The retail body remains to reconstruct.





























































// STUB: SHH 0x102c2590 ?Init@TDamage@TWoundXML@IWoundManager@@QAE_NXZ // The retail body remains to reconstruct.
































































































































































IWoundManager::TWoundXML::TMeshPart::TMeshPart() // FUNCTION: SHH 0x102c3600
{}


// STUB: SHH 0x102c3650 ?XML_Serialize@TMeshPart@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.







void IWoundManager::TWoundXML::TMeshPart::PreCache() // STUB: SHH 0x102c3780 // The array loop and element-access temporaries still differ.
{
	for (unsigned int i = 0, count = m_dDamage.Length(); i < count; ++i)
		m_dDamage[i].PreCache();
}

bool IWoundManager::TWoundXML::TMeshPart::Init() // STUB: SHH 0x102c37d0 // The array loop and element-access temporaries still differ.
{
	bool bResult = true;
	for (unsigned int i = 0, count = m_dDamage.Length(); i < count; ++i)
	{
		if (!m_dDamage[i].Init())
			bResult = false;
	}
	return bResult;
}





IWoundManager::TWoundXML::TDamagablePart::TDamagablePart() : m_hitLocation(0) // FUNCTION: SHH 0x102c3840
{}


// STUB: SHH 0x102c38a0 ?XML_Serialize@TDamagablePart@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.















void IWoundManager::TWoundXML::TDamagablePart::PreCache() // STUB: SHH 0x102c3980 // The array loop and element-access temporaries still differ.
{
	for (unsigned int i = 0, count = m_dMeshPart.Length(); i < count; ++i)
		m_dMeshPart[i].PreCache();
}

bool IWoundManager::TWoundXML::TDamagablePart::Init() // STUB: SHH 0x102c39d0 // The array loop and element-access temporaries still differ.
{
	bool bResult = true;
	for (unsigned int i = 0, count = m_dMeshPart.Length(); i < count; ++i)
	{
		if (!m_dMeshPart[i].Init())
			bResult = false;
	}
	return bResult;
}




IWoundManager::TWoundXML::TCharacter::TRenderTarget::TRenderTarget() // FUNCTION: SHH 0x102c3a40
{}


// STUB: SHH 0x102c3a90 ?XML_Serialize@TRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The retail body remains to reconstruct.














IWoundManager::TWoundXML::TCharacter::TCharacter() // FUNCTION: SHH 0x102c3b10
{}


void IWoundManager::TWoundXML::TCharacter::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c3b70 // XML helper expansion and temporary layout still differ.
{
	f.XML_Attr("Name", m_strName);
	f.XML_ElementList("DamagablePart", m_dDamagablePart, INT_MAX);
	f.XML_ElementList("RenderTarget", m_dRenderTarget, INT_MAX);
}

void IWoundManager::TWoundXML::TCharacter::PreCache() // STUB: SHH 0x102c3be0 // The array loop and element-access temporaries still differ.
{
	for (unsigned int i = 0, count = m_dDamagablePart.Length(); i < count; ++i)
		m_dDamagablePart[i].PreCache();
}

bool IWoundManager::TWoundXML::TCharacter::Init() // STUB: SHH 0x102c3c30 // The array loop and element-access temporaries still differ.
{
	bool bResult = true;
	for (unsigned int i = 0, count = m_dDamagablePart.Length(); i < count; ++i)
	{
		if (!m_dDamagablePart[i].Init())
			bResult = false;
	}
	return bResult;
}





IWoundManager::TWoundXML::TWoundXML() : m_bLoaded(false) // FUNCTION: SHH 0x102c3ca0
{}


void IWoundManager::TWoundXML::Reset() // FUNCTION: SHH 0x102c3d90
{
	m_bLoaded = false;
	m_dWorldDecal.Reset();
	m_dSound.Reset();
	m_dFX.Reset();
	m_dSeverConstraint.Reset();
	m_dChunk.Reset();
	m_dBillboard.Reset();
	m_dCharacterDecal.Reset();
	m_dSpawnGroup.Reset();
	m_dKillGroup.Reset();
	m_dCharacter.Reset();
}

// STUB: SHH 0x102c3e50 ?Load@TWoundXML@IWoundManager@@QAE_NXZ // The retail body remains to reconstruct.

































































































void IWoundManager::TWoundXML::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x102c4580 // XML helper expansion and temporary layout still differ.
{
	f.XML_ElementList("WorldDecal", m_dWorldDecal, INT_MAX);
	f.XML_ElementList("Sound", m_dSound, INT_MAX);
	f.XML_ElementList("FX", m_dFX, INT_MAX);
	f.XML_ElementList("SeverConstraint", m_dSeverConstraint, INT_MAX);
	f.XML_ElementList("Chunk", m_dChunk, INT_MAX);
	f.XML_ElementList("Billboard", m_dBillboard, INT_MAX);
	f.XML_ElementList("CharacterDecal", m_dCharacterDecal, INT_MAX);
	f.XML_ElementList("SpawnGroup", m_dSpawnGroup, INT_MAX);
	f.XML_ElementList("KillGroup", m_dKillGroup, INT_MAX);
	f.XML_ElementList("Character", m_dCharacter, INT_MAX);
}










IWoundManager::TInstance::TInstance() : m_charID(0), m_pBase(0), m_matWorldImpact(true), m_matBoneLocal(true), m_boneIndex(0), m_velocity(0.0f) // FUNCTION: SHH 0x102c46a0
{}


IWoundManager::TInstance::~TInstance() // FUNCTION: SHH 0x102c4760
{
	Kill();
}

// STUB: SHH 0x102c47c0 ?Init@TInstance@IWoundManager@@UAE_NPAUICharacter@@PAUTBase@TWoundXML@2@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.












































































































































































void IWoundManager::TInstance::Kill() // FUNCTION: SHH 0x102c7350
{
	m_charID = 0;
}

void IWoundManager::TInstance::PreTick() // FUNCTION: SHH 0x102c7370
{
}


// STUB: SHH 0x102c7380 ?Tick@TInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.











































































IWoundManager::TChunkInstance::TChunkInstance() : m_bChunked(false), m_pXMLChunk(0), m_lastBoneWorldMatrix(true), m_overrideBoneIndex(0) // FUNCTION: SHH 0x102c7fa0
{}


IWoundManager::TChunkInstance::~TChunkInstance() // FUNCTION: SHH 0x102c8040
{
	Kill();
}

// STUB: SHH 0x102c80b0 ?Init@TChunkInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.





























// STUB: SHH 0x102c82c0 ?Tick@TChunkInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.









































































































// STUB: SHH 0x102c9030 ?Kill@TChunkInstance@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.


















IWoundManager::TSeverConstraintInstance::TSeverConstraintInstance() : m_pXMLSeverConstraint(0), m_lastBoneWorldMatrix(true), m_linearVelocity(0.0f, 0.0f, 0.0f), m_overrideBoneIndex(0) // FUNCTION: SHH 0x102c90f0
{}


// STUB: SHH 0x102c91b0 ?Init@TSeverConstraintInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.





























void IWoundManager::TSeverConstraintInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c9420
{
	TInstance::Tick(elapsed);
	Kill();
}




















































































































IWoundManager::TLimitedLifeInstance::TLimitedLifeInstance() : m_delayTime(0.0f), m_fadeInTime(0.0f), m_lifeTime(0.0f), m_delayLifeTime(0.0f), m_fadeOutTime(0.0f), m_delayTimer(0.0f), m_lifeTimer(0.0f), m_delayLifeTimer(0.0f), m_fadeInTimer(0.0f), m_fadeOutTimer(0.0f) // FUNCTION: SHH 0x102c9450
{}


// STUB: SHH 0x102c9530 ?Init@TLimitedLifeInstance@IWoundManager@@UAE_NPAUICharacter@@PAUTLimitedLife@TWoundXML@2@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.









































// STUB: SHH 0x102c97c0 ?Tick@TLimitedLifeInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.


















































IWoundManager::TSpawnGroupInstance::TSpawnGroupInstance() : m_pSpawnGroup(0), m_numRespawns(0), m_delayTime(0.0f), m_respawnTime(0.0f), m_delayTimer(0.0f), m_respawnTimer(0.0f), m_lastWorldMatrix(true), m_surfaceMaterialId(0) // FUNCTION: SHH 0x102c99f0
{}


// STUB: SHH 0x102c9ad0 ?Init@TSpawnGroupInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.
































// STUB: SHH 0x102c9d40 ?Tick@TSpawnGroupInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.































































// STUB: SHH 0x102ca2d0 ?SpawnGroup@TSpawnGroupInstance@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.









































































































































































































































IWoundManager::TKillGroupInstance::TKillGroupInstance() : m_pKillGroup(0), m_numRekills(0), m_delayTime(0.0f), m_rekillTime(0.0f), m_delayTimer(0.0f), m_rekillTimer(0.0f) // FUNCTION: SHH 0x102cbaf0
{}


// STUB: SHH 0x102cbb80 ?Init@TKillGroupInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@F@Z // The retail body remains to reconstruct.































// STUB: SHH 0x102cbe20 ?Tick@TKillGroupInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.
































// STUB: SHH 0x102cbfb0 ?KillGroup@TKillGroupInstance@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.

















































































































































































































































IWoundManager::TSoundInstance::TSoundInstance() : m_pSound(0), m_soundHandle(0), m_bPlayed(false), m_delayTime(0), m_updatePositionTimer(0.5f), m_checkTimer(10.0f) // FUNCTION: SHH 0x102ce390
{}


// STUB: SHH 0x102ce410 ?Init@TSoundInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.































// STUB: SHH 0x102ce610 ?Tick@TSoundInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.



































// STUB: SHH 0x102ce7e0 ?Kill@TSoundInstance@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.















IWoundManager::TFXInstance::TFXInstance() : m_pFX(0), m_timer(0.0f), m_numTimes(0), m_fxID(0) // FUNCTION: SHH 0x102ce840
{}


IWoundManager::TFXInstance::~TFXInstance() // FUNCTION: SHH 0x102ce8a0
{
	Kill();
}

// STUB: SHH 0x102ce900 ?Init@TFXInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.























// STUB: SHH 0x102cea40 ?Tick@TFXInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.








































































































































// STUB: SHH 0x102cf080 ?Kill@TFXInstance@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.


















IWoundManager::TBillboardInstance::TBillboardInstance() : m_FramesElapsed(0) // FUNCTION: SHH 0x102cf100
{}


// STUB: SHH 0x102cf190 ?Init@TBillboardInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.































































































































// STUB: SHH 0x102d0830 ?Tick@TBillboardInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.












































































































































































IWoundManager::TCharacterDecalInstance::TCharacterDecalInstance() : m_pCharacterDecal(0), m_matProjection(true), m_timer(10.0f) // FUNCTION: SHH 0x102d2500
{}


// STUB: SHH 0x102d2590 ?FilterMaterial@@YA?AW4TRndMaterialType@@PAUTRndMeshStatic@@W41@@Z // The retail body remains to reconstruct.



















































// STUB: SHH 0x102d2820 ?Init@TCharacterDecalInstance@IWoundManager@@UAE_NPAUICharacter@@UTIDString@@ABUTMatrix4@@F@Z // The retail body remains to reconstruct.


































































































































































































void IWoundManager::TCharacterDecalInstance::Kill() // FUNCTION: SHH 0x102d3cc0
{
	TInstance::Kill();
}

// STUB: SHH 0x102d3ce0 ?Tick@TCharacterDecalInstance@IWoundManager@@UAEXM@Z // The retail body remains to reconstruct.





















IWoundManager::TWoundRenderTarget::TWoundRenderTarget() : m_charID(0), m_renderTargetFormat(-1), m_pRenderTarget(0) // FUNCTION: SHH 0x102d3d60
{}

// GLOBAL: SHH 0x11a93900
TRndCamera* IWoundManager::s_pTmpCam;

INSTANCE_IMPLEMENT(IWoundManager, IEntity) // FUNCTION: SHH 0x102d3da0 // FUNCTION: SHH 0x102d3db0 // FUNCTION: SHH 0x102d3dc0 // FUNCTION: SHH 0x102d3dd0 // FUNCTION: SHH 0x102d3de0




IWoundManager* GetWoundManager() // FUNCTION: SHH 0x102d3e20
{
	return static_cast<IWoundManager*>(IWoundManager::GetSingleton());
}


// STUB: SHH 0x102d3e30 ??0IWoundManager@@QAE@XZ // The compiler does not emit this member until its owning caller or copy operation is reconstructed.








IWoundManager::~IWoundManager() // FUNCTION: SHH 0x102d3f40
{
	KillAll(-1);
	s_pTmpCam->MarkForDeletion();
	s_pTmpCam = 0;
}

// STUB: SHH 0x102d4010 ?PreCache@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.






























// STUB: SHH 0x102d41f0 ?Init@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.









// STUB: SHH 0x102d42e0 ?Load@IWoundManager@@UAE_NXZ // The retail body remains to reconstruct.


















bool IWoundManager::Reload() // FUNCTION: SHH 0x102d4480
{
	m_woundXML.Reset();
	return Load();
}





// STUB: SHH 0x102d44b0 ?FindRenderTarget@IWoundManager@@QAEPAUTRndDynamicTexture@@HUTIDString@@AA_N@Z // The retail body remains to reconstruct.






































// STUB: SHH 0x102d46c0 ?DumpAllRenderTargets@IWoundManager@@QAEXH@Z // The retail body remains to reconstruct.
















// STUB: SHH 0x102d4750 ?PreCacheCharacterWounds@IWoundManager@@UAEXPAUTScriptCharacter@scripting@@@Z // The retail body remains to reconstruct.




































// STUB: SHH 0x102d4870 ?InitCharacterWounds@IWoundManager@@UAE_NPAUICharacter@@@Z // The retail body remains to reconstruct.






































// STUB: SHH 0x102d49a0 ?ResetCharacterWounds@IWoundManager@@UAE_NPAUICharacter@@_N@Z // The retail body remains to reconstruct.




































































// STUB: SHH 0x102d4b20 ?Test@IWoundManager@@QAEXUTString@@@Z // The retail body remains to reconstruct.











// STUB: SHH 0x102d4bd0 ?KillAll@IWoundManager@@UAEXH@Z // The retail body remains to reconstruct.








// STUB: SHH 0x102d4c80 ?Tick@IWoundManager@@UAEXABUTGTickParams@@@Z // The retail body remains to reconstruct.






































// STUB: SHH 0x102d4e70 ?SpawnWorldDecals@IWoundManager@@UAEXUTIDString@@ABUTVector@@1HMM@Z // The retail body remains to reconstruct.









































// STUB: SHH 0x102d5590 ?CleanupSingleton@IWoundManager@@UAEXXZ // The retail body remains to reconstruct.





























// STUB: SHH 0x102d56d0 ?EnableParts@IWoundManager@@QAEXPAUICharacter@@AAU?$TArray@UTIDString@@@@_N@Z // The retail body remains to reconstruct.














void IWoundManager::ReattachConstraint(ICharacter* pChar, TArray<TString>& dConstraintName) // FUNCTION: SHH 0x102d5790
{





























}


// STUB: SHH 0x102d57a0 ?WoundCharacter@IWoundManager@@UAEXPAUICharacter@@IUTIDString@@1@Z // The retail body remains to reconstruct.





















// STUB: SHH 0x102d5910 ?WoundCharacter@IWoundManager@@UAEXPAUICharacter@@IUTIDString@@FABUTVector@@2@Z // The retail body remains to reconstruct.























































































































































































































// STUB: SHH 0x102d7060 ?FindCharacter@IWoundManager@@QAEPAUTCharacter@TWoundXML@1@PBD@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7110 ?FindWorldDecal@IWoundManager@@QAEPAUTWorldDecal@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d72a0 ?FindSound@IWoundManager@@QAEPAUTSound@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7430 ?FindFX@IWoundManager@@QAEPAUTFX@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d75c0 ?FindSeverConstraint@IWoundManager@@QAEPAUTSeverConstraint@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7750 ?FindChunk@IWoundManager@@QAEPAUTChunk@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d78e0 ?FindBillboard@IWoundManager@@QAEPAUTBillboard@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7a70 ?FindCharacterDecal@IWoundManager@@QAEPAUTCharacterDecal@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7c00 ?FindSpawnGroup@IWoundManager@@QAEPAUTSpawnGroup@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.













// STUB: SHH 0x102d7d90 ?FindKillGroup@IWoundManager@@QAEPAUTKillGroup@TWoundXML@1@UTIDString@@@Z // The retail body remains to reconstruct.




















IWoundManager::TDamageChoice::TDamageChoice(IWoundManager::TPart* pPart, IWoundManager::TWoundXML::TDamage* pDamage) : m_pPart(pPart), m_pDamage(pDamage), m_boneIndex(-1), m_distance(0.0f) // FUNCTION: SHH 0x102d7f20
{}







IWoundManager::TPart::TPart() : m_pDamagablePart(0), m_pMeshPart(0) // FUNCTION: SHH 0x102d7f60
{}


// STUB: SHH 0x102d7fd0 ?FindDamageChoices@TPart@IWoundManager@@QAEXUTIDString@@AAU?$TArray@UTDamageChoice@IWoundManager@@@@@Z // The retail body remains to reconstruct.









// STUB: SHH 0x102d80f0 ?UseDamage@TPart@IWoundManager@@QAEXPAUTDamage@TWoundXML@2@@Z // The retail body remains to reconstruct.



















IWoundManager::TWounds::TWounds() : m_pICharacter(0), m_bInited(false) // FUNCTION: SHH 0x102d81a0
{}


// STUB: SHH 0x102d8200 ?GetActiveParts@TWounds@IWoundManager@@QAEXPAUICharacter@@IAAU?$TArray@PAUTPart@IWoundManager@@@@@Z // The retail body remains to reconstruct.


















// STUB: SHH 0x102d83f0 ?FindMeshPart@TWounds@IWoundManager@@QAEPAUTPart@2@UTIDString@@@Z // The retail body remains to reconstruct.










// STUB: SHH 0x102d8520 ?Reset@TWounds@IWoundManager@@QAEXXZ // The retail body remains to reconstruct.









// STUB: SHH 0x102d8590 ?AddWoundCharacterWounds@TWounds@IWoundManager@@QAE_NPAUICharacter@@AAU?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@@Z // The retail body remains to reconstruct.






























































// FUNCTION: SHH 0x102df860 // ??_GTBase@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102df8a0 // ??1TBase@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102dfa30 // ??_GTSeverConstraint@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102dfbd0 // ??_ETChunk@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102dfc80 // ??1TChunk@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102dffb0 // ??_GTWorldDecal@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0130 // ??_GTSpawnGroup@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0180 // ??1TSpawnGroup@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0420 // ??_ETKillGroup@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0470 // ??1TKillGroup@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e06c0 // ??_ETLimitedLife@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0800 // ??_GTSound@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0980 // ??1TLimitedLife@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e09a0 // ??_ETFX@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0b20 // ??_ETBillboard@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0b60 // ??1TBillboard@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0d10 // ??_ETCharacterDecal@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0d50 // ??1TCharacterDecal@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0df0 // ??1TDamageLocation@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102e0f30 // ??_ETInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e12e0 // ??_ETChunkInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1590 // ??_GTSeverConstraintInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e16e0 // ??_GTLimitedLifeInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1830 // ??_ETSpawnGroupInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1980 // ??_GTKillGroupInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1ad0 // ??_GTSoundInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1c20 // ??_ETFXInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e1d90 // ??_ETBillboardInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e2520 // ??_ETCharacterDecalInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e2690 // ??_GIWoundManager@@UAEPAXI@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102e26d0 // ??1TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// STUB: SHH 0x102e2810 ??1TWoundRenderTarget@IWoundManager@@QAE@XZ // The compiler does not emit this member until its owning caller or copy operation is reconstructed.
// STUB: SHH 0x102e2830 ??1TPart@IWoundManager@@QAE@XZ // The compiler does not emit this member until its owning caller or copy operation is reconstructed.
// FUNCTION: SHH 0x102f3550 // ??1TWorldDecal@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f3bb0 // ??1TSound@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f4210 // ??1TFX@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f4890 // ??1TSeverConstraint@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f72e0 // ??1TDamage@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f74b0 // ??1TMeshPart@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f7510 // ??1TDamagablePart@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102f7570 // ??1TRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// STUB: SHH 0x102f75d0 ??4TWoundXML@IWoundManager@@QAEAAU01@ABU01@@Z // The compiler does not emit this member until its owning caller or copy operation is reconstructed.
// FUNCTION: SHH 0x102f7700 // ??1TCharacter@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x102faae0 // ??0TDamage@TWoundXML@IWoundManager@@QAE@ABU012@@Z is emitted by the compiler when used.
// STUB: SHH 0x102fad80 ??0TWorldDecal@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fae20 ??0TSound@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102faf10 ??0TSeverConstraint@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fb0f0 ??0TChunk@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fb310 ??0TBillboard@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fb550 ??0TCharacterDecal@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fb6b0 ??0TSpawnGroup@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fb980 ??0TKillGroup@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// FUNCTION: SHH 0x102fbbf0 // ??0TCharacter@TWoundXML@IWoundManager@@QAE@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x102fbc80 // ??_GTCharacter@TWoundXML@IWoundManager@@QAEPAXI@Z is emitted by the compiler when used.
// STUB: SHH 0x102fbd20 ??0TBase@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// STUB: SHH 0x102fbec0 ??0TLimitedLife@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs.
// FUNCTION: SHH 0x10302970 // ??4TDamage@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10302b70 // ??4TWorldDecal@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10302c00 // ??4TSound@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10302ca0 // ??4TSeverConstraint@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// STUB: SHH 0x10302e00 ??4TChunk@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z // The compiler-generated member copy sequence still differs.
// FUNCTION: SHH 0x10302fb0 // ??4TBillboard@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10303190 // ??4TCharacterDecal@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10303270 // ??4TSpawnGroup@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x103034c0 // ??4TKillGroup@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x103036c0 // ??4TCharacter@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10303710 // ??4TBase@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// FUNCTION: SHH 0x10303820 // ??4TLimitedLife@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used.
// STUB: SHH 0x10306870 ??4TPart@IWoundManager@@QAEAAU01@ABU01@@Z // The compiler does not emit this member until its owning caller or copy operation is reconstructed.
// FUNCTION: SHH 0x10307530 // ?CreateInstance@?$TScriptDefTemplate@UIWoundManager@@@@UAEPAUIInstance@@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x103076b0 // ?GetTypeInfo@?$TScriptDefTemplate@UIWoundManager@@@@UAE?AUTTypeInfoPrim@@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x103076e0 // ?CreateDefaultInstance@?$TScriptDefTemplate@UIWoundManager@@@@MAEPAUIInstance@@XZ is emitted by the compiler when used.
// FUNCTION: SHH 0x10307880 // ??_G?$TScriptDefTemplate@UIWoundManager@@@@UAEPAXI@Z is emitted by the compiler when used.


// FUNCTION: SHH 0x102e2a00 ??0?$TArray@_N@@QAE@XZ
template TArray<bool>::TArray();
// FUNCTION: SHH 0x102e2c30 ??0?$TArray@PAUTChunk@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TChunk*>::TArray();
// FUNCTION: SHH 0x102e2cb0 ??1?$TArray@PAUTChunk@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TChunk*>::~TArray();
// FUNCTION: SHH 0x102e2da0 ?OnHeapSwitch@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunk*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e2de0 ?OnHeapReset@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunk*>::OnHeapReset();
// FUNCTION: SHH 0x102e2ea0 ?Add@?$TArray@PAUTChunk@ChunkSystem@@@@QAEHABQAUTChunk@ChunkSystem@@@Z
template int TArray<ChunkSystem::TChunk*>::Add(ChunkSystem::TChunk* const&);
// FUNCTION: SHH 0x102e3000 ?Contains@?$TArray@PAUTChunk@ChunkSystem@@@@QBE_NABQAUTChunk@ChunkSystem@@@Z
template bool TArray<ChunkSystem::TChunk*>::Contains(ChunkSystem::TChunk* const&)const ;
// FUNCTION: SHH 0x102e9ca0 ??0?$TArray@UTFileName@@@@QAE@XZ
template TArray<TFileName>::TArray();
// FUNCTION: SHH 0x102edc30 ?At@?$TArray@PAUTChunk@ChunkSystem@@@@QAEAAPAUTChunk@ChunkSystem@@H@Z
template ChunkSystem::TChunk*& TArray<ChunkSystem::TChunk*>::At(int);
// FUNCTION: SHH 0x102edd20 ?Expand@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TChunk*>::Expand(int);
// FUNCTION: SHH 0x102eddc0 ?MoveToNewBuffer@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TChunk*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102ede70 ?At@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial>& TArray<TResource<TRndMaterial> >::At(int);
// FUNCTION: SHH 0x102f7780 ?SetAllocLength@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TChunk*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f7930 ?Allocate@?$TArray@PAUTChunk@ChunkSystem@@@@CAPAPAUTChunk@ChunkSystem@@H@Z
template ChunkSystem::TChunk** TArray<ChunkSystem::TChunk*>::Allocate(int);
// FUNCTION: SHH 0x102f7980 ??0?$TArray@UTIDString@@@@QAE@ABU0@@Z
template TArray<TIDString>::TArray(TArray<TIDString> const&);
// FUNCTION: SHH 0x102fc390 ?Erase@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXPAPAUTChunk@ChunkSystem@@0@Z
template void TArray<ChunkSystem::TChunk*>::Erase(ChunkSystem::TChunk**, ChunkSystem::TChunk**);
// FUNCTION: SHH 0x102fc470 ??0?$TArray@U?$TResource@UTRndMaterial@@@@@@QAE@ABU0@@Z
template TArray<TResource<TRndMaterial> >::TArray(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x103068d0 ?Reset@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXXZ
template void TArray<TResource<TRndMaterial> >::Reset();
// FUNCTION: SHH 0x103069a0 ??$Add@PBU?$TResource@UTRndMaterial@@@@@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXPBU?$TResource@UTRndMaterial@@@@0@Z
template void TArray<TResource<TRndMaterial> >::Add<TResource<TRndMaterial> const*>(TResource<TRndMaterial> const*, TResource<TRndMaterial> const*);
// FUNCTION: SHH 0x102ecbd0 ??_G?$TArray@PAUTChunk@ChunkSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10303ce0 ?Add@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXABU1@@Z
template void TArray<TResource<TRndMaterial> >::Add(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x10303c00 ??4?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU0@ABU0@@Z
template TArray<TResource<TRndMaterial> >& TArray<TResource<TRndMaterial> >::operator=(TArray<TResource<TRndMaterial> > const&);


// FUNCTION: SHH 0x102d8c00 static ValidateName
// STUB: SHH 0x102e9020 ??$XML_Attr@I@TXMLPropertyFormatter@@QAE_NPBDAAI@Z // XML helper expansion and temporary layout still differ.
template bool TXMLPropertyFormatter::XML_Attr<unsigned int>(const char*, unsigned int&);
// STUB: SHH 0x102f0d00 ??$XML_Attr@I@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAI@Z // XML helper expansion and temporary layout still differ.

// FUNCTION: SHH 0x102e5e30 ??0?$TArray@PAUTInstance@IWoundManager@@@@QAE@XZ
template TArray<IWoundManager::TInstance*>::TArray();
// FUNCTION: SHH 0x102e5eb0 ??1?$TArray@PAUTInstance@IWoundManager@@@@UAE@XZ
template TArray<IWoundManager::TInstance*>::~TArray();
// FUNCTION: SHH 0x102e5fa0 ?OnHeapSwitch@?$TArray@PAUTInstance@IWoundManager@@@@UAEXXZ
template void TArray<IWoundManager::TInstance*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e5fe0 ?OnHeapReset@?$TArray@PAUTInstance@IWoundManager@@@@UAEXXZ
template void TArray<IWoundManager::TInstance*>::OnHeapReset();
// FUNCTION: SHH 0x102e60a0 ?Add@?$TArray@PAUTInstance@IWoundManager@@@@QAEHABQAUTInstance@IWoundManager@@@Z
template int TArray<IWoundManager::TInstance*>::Add(IWoundManager::TInstance* const&);
// FUNCTION: SHH 0x102e6200 ?Remove@?$TArray@PAUTInstance@IWoundManager@@@@QAE_NH@Z
template bool TArray<IWoundManager::TInstance*>::Remove(int);
// FUNCTION: SHH 0x102ec1b0 ??$rtti_cast@UTFXInstance@IWoundManager@@@@YAPAUTFXInstance@IWoundManager@@PAUTRTTI@@@Z
template IWoundManager::TFXInstance* rtti_cast<IWoundManager::TFXInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec450 ??1?$TArray@PAUTPart@IWoundManager@@@@UAE@XZ
template TArray<IWoundManager::TPart*>::~TArray();
// FUNCTION: SHH 0x102ec540 ?OnHeapSwitch@?$TArray@PAUTPart@IWoundManager@@@@UAEXXZ
template void TArray<IWoundManager::TPart*>::OnHeapSwitch();
// FUNCTION: SHH 0x102ec580 ?OnHeapReset@?$TArray@PAUTPart@IWoundManager@@@@UAEXXZ
template void TArray<IWoundManager::TPart*>::OnHeapReset();
// FUNCTION: SHH 0x102ec640 ?Add@?$TArray@PAUTPart@IWoundManager@@@@QAEHABQAUTPart@IWoundManager@@@Z
template int TArray<IWoundManager::TPart*>::Add(IWoundManager::TPart* const&);
// FUNCTION: SHH 0x102eefa0 ?At@?$TArray@PAUTInstance@IWoundManager@@@@QAEAAPAUTInstance@IWoundManager@@H@Z
template IWoundManager::TInstance*& TArray<IWoundManager::TInstance*>::At(int);
// FUNCTION: SHH 0x102ef090 ?Erase@?$TArray@PAUTInstance@IWoundManager@@@@QAEXPAPAUTInstance@IWoundManager@@0@Z
template void TArray<IWoundManager::TInstance*>::Erase(IWoundManager::TInstance**, IWoundManager::TInstance**);
// FUNCTION: SHH 0x102ef170 ?Expand@?$TArray@PAUTInstance@IWoundManager@@@@AAEXH@Z
template void TArray<IWoundManager::TInstance*>::Expand(int);
// FUNCTION: SHH 0x102ef210 ?MoveToNewBuffer@?$TArray@PAUTInstance@IWoundManager@@@@AAEXXZ
template void TArray<IWoundManager::TInstance*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f6e20 ?At@?$TArray@PAUTPart@IWoundManager@@@@QAEAAPAUTPart@IWoundManager@@H@Z
template IWoundManager::TPart*& TArray<IWoundManager::TPart*>::At(int);
// FUNCTION: SHH 0x102f6f10 ?Expand@?$TArray@PAUTPart@IWoundManager@@@@AAEXH@Z
template void TArray<IWoundManager::TPart*>::Expand(int);
// FUNCTION: SHH 0x102f6fb0 ?MoveToNewBuffer@?$TArray@PAUTPart@IWoundManager@@@@AAEXXZ
template void TArray<IWoundManager::TPart*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f9640 ?SetAllocLength@?$TArray@PAUTInstance@IWoundManager@@@@QAEXH@Z
template void TArray<IWoundManager::TInstance*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f97f0 ?Allocate@?$TArray@PAUTInstance@IWoundManager@@@@CAPAPAUTInstance@IWoundManager@@H@Z
template IWoundManager::TInstance** TArray<IWoundManager::TInstance*>::Allocate(int);
// FUNCTION: SHH 0x102fa640 ?SetAllocLength@?$TArray@PAUTPart@IWoundManager@@@@QAEXH@Z
template void TArray<IWoundManager::TPart*>::SetAllocLength(int);
// FUNCTION: SHH 0x102fa7f0 ?Allocate@?$TArray@PAUTPart@IWoundManager@@@@CAPAPAUTPart@IWoundManager@@H@Z
template IWoundManager::TPart** TArray<IWoundManager::TPart*>::Allocate(int);
// FUNCTION: SHH 0x10302780 ?Erase@?$TArray@PAUTPart@IWoundManager@@@@QAEXPAPAUTPart@IWoundManager@@0@Z
template void TArray<IWoundManager::TPart*>::Erase(IWoundManager::TPart**, IWoundManager::TPart**);

// FUNCTION: SHH 0x102ed290 ??_G?$TArray@PAUTInstance@IWoundManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102ed3d0 ??_G?$TArray@PAUTPart@IWoundManager@@@@UAEPAXI@Z
