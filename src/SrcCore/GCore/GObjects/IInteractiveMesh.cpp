#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "../IInstancePtr.hpp"
#include "IPickup.h"
#include "StdList.h"
#include "TInstRenderData.h"
#include "StdRTTI.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "IObject.h"
#include "IInteractiveMesh.h"
#include "StdSequenceOptimizers.hpp"
#include "../../GScriptCore/ScriptBind.h"
#include "TXMLPropertyFormatter.hpp"
#include "TProperty.h"
#include "InstanceManager.h"
#include "IMesh.h"
#include "../../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"
#include "StdArchive.h"
// path: SrcCore\GCore\gobjects\IInteractiveMesh.cpp
// include: c:\slayer\PC
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "StdTimer.h"
enum { MANAGERFLAG_UNK4000 = 0x4000, MANAGERFLAG_UNK80000 = 0x80000 };
enum { SLAYED_UPDATE_DRAW_INFO = 2 };
#include "../TGCoreInterface.h"
#include "../../GMesh/GMMesh.h"
#include "AI.h"
#include "StdMathTrig.h"
#include "../../GMesh/GMAttachment.h"
#include "../AIAttributes.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../AIMgr.h"
#include "../AIPathFinder.h"
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../AIMovement.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../GHavokPhysics/HavokPhantom.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
struct TXMLPropertyFormatter;
struct TArchive;
struct TProperty;
#include "../../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_UVMod.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
struct TInteractiveMeshAnimation;
struct TInteractiveMeshMount;
#include "IFXHandleManager.h"
struct TIDString;
struct TInteractiveRequirements;
struct IPickup;
struct TRTTI;
struct IInteractiveMeshTrigger;
struct IInteractiveMesh;
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
INSTANCE_IMPLEMENT(IInteractiveMesh, IMesh) // FUNCTION: SHH 0x10383aa0 // FUNCTION: SHH 0x10383ab0 // FUNCTION: SHH 0x10383ac0 // FUNCTION: SHH 0x10383ad0 // FUNCTION: SHH 0x10383ae0
INSTANCE_IMPLEMENT(IInteractiveMeshTrigger, IEntity) // FUNCTION: SHH 0x10383b20 // FUNCTION: SHH 0x10383b30 // FUNCTION: SHH 0x10383b40 // FUNCTION: SHH 0x10383b50 // FUNCTION: SHH 0x10383b60
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "TWeaponManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
void GetCharacterClasses(TArray<EAICharClass>& dCharacterClass, TArray<TString>& dCharacterClassNames) // FUNCTION: SHH 0x10383ba0
{
	int nCharClasses = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfCharacterClasses();
	TString* it;

	for (it = dCharacterClassNames.Begin(); it != dCharacterClassNames.End(); ++it)
	{
		const TString& Name = *it;
		for (int iCharClass = 0; iCharClass < nCharClasses; ++iCharClass)
		{
			const char* szClassName = TGCoreInterface::GetGCoreInterface()->AI_CharacterClassEnumToString(iCharClass);
			if (!StrICmp(szClassName, *Name))
			{
				EAICharClass eCharClass = static_cast<EAICharClass>(iCharClass);
				dCharacterClass.Add(eCharClass);
			}
		}
	}
}

void ModfiyMeshParts(IInteractiveMesh* pIMesh, TArray<TInteractiveMeshModify>& dMeshModify, float LowFrame, float HighFrame) // FUNCTION: SHH 0x10383c70
{
	for (unsigned int i = 0, numi = dMeshModify.Length(); i < numi; ++i)
	{
		if (dMeshModify[i].m_frame >= LowFrame && dMeshModify[i].m_frame <= HighFrame)
		{

			for (unsigned int j = 0, numj = dMeshModify[i].m_dTurnPartOff.Length(); j < numj; ++j)
			{
				unsigned short index;
				if (pIMesh->m_pMesh->m_pModel->GetMesh(dMeshModify[i].m_dTurnPartOff[j], index))
				{
					TRndMeshStatic* pRndMesh = 0;
					pRndMesh = pIMesh->m_pMesh->m_pModel->GetMesh(index);
					if (pRndMesh)
						pRndMesh->SetGhostingStateFlag();
				}
			}


			for (unsigned int j = 0, numj = dMeshModify[i].m_dTurnPartOn.Length(); j < numj; ++j)
			{
				unsigned short index;
				if (pIMesh->m_pMesh->m_pModel->GetMesh(dMeshModify[i].m_dTurnPartOn[j], index))
				{
					TRndMeshStatic* pRndMesh = 0;
					pRndMesh = pIMesh->m_pMesh->m_pModel->GetMesh(index);
					if (pRndMesh)
						pRndMesh->ClearGhostingStateFlag();
				}
			}
		}
	}
}



void UpdateObjectAnimation(IMesh* pIMesh, float time, float& animationTween, float tweenTicks, float elapsed) // FUNCTION: SHH 0x10383ea0
{
	float fTween = 1.0f;
	if (animationTween > 0.0)
	{
		animationTween -= elapsed;
		if (animationTween < 0.0)
			animationTween = 0.0f;
		fTween = MClamp(1.0f - animationTween / tweenTicks, 0.0f, 1.0f);
	}

	pIMesh->m_pMesh->UpdateSlotAnimTime(0, time * TTickTime::m_tps, fTween != 1.0, fTween, elapsed);

	TQuat qRotation;
	TVector vTranslation;
	pIMesh->m_pMesh->ComputeAccumulatedMatrixDelta(qRotation, vTranslation, pIMesh->Mtx_GetWorld(), elapsed);
	vTranslation *= pIMesh->Render_GetScale();
	TMatrix4 m4Delta;
	qRotation.MakeMatrix(m4Delta);
	m4Delta.SetTranslation(vTranslation);
	TMatrix4 world = m4Delta * pIMesh->Mtx_GetWorld();
	pIMesh->Mtx_SetWorld(world, true);
}



void TProfiled::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10384190
{
	f.XML_ChildValueList("ProfileName", m_dProfileName);
}




void TCharacterClassRestrictions::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x103841c0 // The inline restriction list serializers use different frame slots.
{

	f.XML_ChildValueList("AllowCharacterClass", m_dAllowCharacterClassNames);
	if (f.XML_IsReading())
		GetCharacterClasses(m_dAllowCharClasses, m_dAllowCharacterClassNames);


	f.XML_ChildValueList("DisallowCharacterClass", m_dDisallowCharacterClassNames);
	if (f.XML_IsReading())
		GetCharacterClasses(m_dDisallowCharClasses, m_dDisallowCharacterClassNames);
}

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

TInstRenderDataAttachmentHandler::TInstRenderDataAttachmentHandler() // FUNCTION: SHH 0x10384270
	: m_pBound(0)
{
}

TInstRenderDataAttachmentHandler::TInstRenderDataAttachmentHandler(TInteractiveMeshBound* pBound) // FUNCTION: SHH 0x103842a0
	: m_pBound(pBound)
{
	TVector offset;
	offset = m_pBound->m_AttOffset + m_pBound->m_offset;
	if (m_pBound->m_bound.m_idsType == TIDStringLiteral("Cylinder"))
	{
		TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pBound->m_bound.m_cylinder.m_height, 0.0f), m_pBound->m_bound.m_cylinder.m_radius, 4, false);
		pCylinder->m_offset = offset;
		pCylinder->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pCylinder);
	}
	else if (m_pBound->m_bound.m_idsType == TIDStringLiteral("Sphere"))
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pBound->m_bound.m_sphere.m_radius);
		pSphere->m_offset = offset;
		pSphere->m_offset.y += m_pBound->m_bound.m_sphere.m_radius;
		pSphere->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pSphere);
	}
	else if (m_pBound->m_bound.m_idsType == TIDStringLiteral("Box"))
	{
		TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pBound->m_bound.m_box.m_length, m_pBound->m_bound.m_box.m_height, m_pBound->m_bound.m_box.m_width), true, TVector(0.0f, 0.0f, 0.0f));
		pBox->m_offset = offset;
		pBox->originaAtBase = true; // R36: the original sets originaAtBase true twice
		pBox->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pBox);
	}

	TInstRenderDataSphere* pMarker = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), 2.0f);
	pMarker->m_offset = m_pBound->m_AttOffset;
	pMarker->m_nFilter = RENDER_BOUND;
	pMarker->m_rgbColor = TRGB(1.0f, 1.0f, 1.0f);
	m_aInstRenderDataArray.Add(pMarker);

	TInstRenderData3DText* pText = new TInstRenderData3DText(m_pBound->m_idsAttachmentName.ToCharPtr(), TVector2(0.0f, 0.0f));
	pText->m_vPosition = m_pBound->m_pInteractiveMesh->Mtx_GetPosition() + m_pBound->m_AttOffset;
	pText->m_alwaysDraw = false;
	pText->m_nFilter = RENDER_LIGHT;
	m_aInstRenderDataArray.Add(pText);
}










TInteractiveSound::TInteractiveSound() : m_bInited(false), m_frame(0), m_bPlayOnlyOncePerState(true), m_randomness(1.0f) // FUNCTION: SHH 0x103850b0
{
}

void TInteractiveSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10385140 // XML attribute calls agree, but the inline attempts reserve 0xC more stack bytes.
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("SoundCueName", m_strSoundCueName);
	f.XML_Attr("Frame", m_frame);
	f.XML_Attr("PlayOnlyOncePerState", m_bPlayOnlyOncePerState);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("Randomness", m_randomness);
}

void TInteractiveSound::SetPlayingState(TArray<TInteractivePlayState>& dlist, int index) // FUNCTION: SHH 0x103851c0
{


	TInteractivePlayState PlayState;
	if (index == -1)
		PlayState.m_state = IMS_PLAY_ERROR;
	else
		PlayState.m_state = IMS_PLAY_NOTPLAYED;
	PlayState.m_index = index;



	dlist.Add(PlayState);
}

bool TInteractiveSound::Init(IInteractiveMesh* pMesh) // FUNCTION: SHH 0x10385200
{
	if (m_bInited) return true;
	m_bInited = true;


	if (m_strSoundCueName.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Sound Error: Sound Cue Name is Empty", pMesh->m_idsType.ToCharPtr(), pMesh->m_idsState.ToCharPtr()));
		return false;
	}

	return true;
}









TInteractiveFX::TInteractiveFX() : m_bInited(false), m_bPreCached(false), m_frame(0), m_bPlayOnlyOncePerState(true), m_randomness(1.0f) // FUNCTION: SHH 0x10385340
{
}

void TInteractiveFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103853d0 // XML attribute calls agree, but the inline attempts reserve 0xC more stack bytes.
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("FXName", m_idsFXName);
	f.XML_Attr("Frame", m_frame);
	f.XML_Attr("PlayOnlyOncePerState", m_bPlayOnlyOncePerState);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("Randomness", m_randomness);
}

void TInteractiveFX::SetPlayingState(TArray<TInteractivePlayState>& dlist, int index) // FUNCTION: SHH 0x10385450
{
	TInteractivePlayState PlayState;
	if (index == -1)
		PlayState.m_state = IMS_PLAY_ERROR;
	else if (m_bPlayOnlyOncePerState)
		PlayState.m_state = IMS_PLAY_NOTPLAYED;
	else
		PlayState.m_state = IMS_PLAY_INFINITE;
	PlayState.m_index = index;


	dlist.Add(PlayState);
}

bool TInteractiveFX::Init(IInteractiveMesh* pMesh) // FUNCTION: SHH 0x103854b0
{
	if (m_bInited) return true;
	m_bInited = true;


	if (m_idsFXName.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FX Error: FX Name is Empty", pMesh->m_idsType.ToCharPtr(), pMesh->m_idsState.ToCharPtr()));
		return false;
	}

	return true;
}

void TInteractiveFX::PreCache() // FUNCTION: SHH 0x103855f0
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	if (!m_idsFXName.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_idsFXName);
}















TInteractiveChunk::TInteractiveChunk() : m_bInited(false), m_bPreCached(true), m_idsChunkType(TIDStringLiteral("RandomMeshIndex")), m_meshIndex(0), m_frame(0), m_bPlayOnlyOncePerState(true), m_randomness(1.0f), m_randomVelocityVerticalBias(0.0f), m_randomVelocityHorizontal(0.0f), m_randomVelocityHorizontalDeviation(0.0f) // FUNCTION: SHH 0x10385660
{
}

void TInteractiveChunk::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10385780
{
	TProfiled::XML_Serialize(f);
	f.XML_Element("chunk:Chunk", m_chunkDef, 0, "id");
	f.XML_Attr("ChunkType", m_idsChunkType);
	f.XML_Attr("MeshIndex", m_meshIndex);
	f.XML_Attr("Frame", m_frame);
	f.XML_Attr("PlayOnlyOncePerState", m_bPlayOnlyOncePerState);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("Randomness", m_randomness);
	f.XML_Attr("RandomVelocityVerticalBias", m_randomVelocityVerticalBias);
	f.XML_Attr("RandomVelocityHorizontal", m_randomVelocityHorizontal);
	f.XML_Attr("RandomVelocityHorizontalDeviation", m_randomVelocityHorizontalDeviation);
}

void TInteractiveChunk::SetPlayingState(TArray<TInteractivePlayState>& dlist, int index) // FUNCTION: SHH 0x10385890
{
	TInteractivePlayState PlayState;
	if (index == -1)
		PlayState.m_state = IMS_PLAY_ERROR;
	else if (m_bPlayOnlyOncePerState)
		PlayState.m_state = IMS_PLAY_NOTPLAYED;
	else
		PlayState.m_state = IMS_PLAY_INFINITE;
	PlayState.m_index = index;
	PlayState.m_pChunkTemplate = this;


	dlist.Add(PlayState);
}

bool TInteractiveChunk::Init(IInteractiveMesh* pMesh) // FUNCTION: SHH 0x103858f0
{
	if (m_bInited) return true;
	m_bInited = true;

	if (!m_chunkDef.Init())
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Chunk Error: Failed to Init '%s'", pMesh->m_idsType.ToCharPtr(), pMesh->m_idsState.ToCharPtr(), pMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return false;
	}


	return true;
}


void TInteractiveChunk::PreCache() // FUNCTION: SHH 0x10385a20
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;
	m_chunkDef.PreCache();
}






TInteractiveMeshModify::TInteractiveMeshModify() : m_frame(0) // FUNCTION: SHH 0x10385a50
{
}

void TInteractiveMeshModify::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10385ac0
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("Frame", m_frame);
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
}















TInteractiveLinkedMesh::TInteractiveLinkedMesh() : m_bInited(false), m_bPreCached(false), m_lowFrame(-1), m_highFrame(-1), m_objectSkip(0), m_animationSpeed(1.0f), m_animationTween(0.0f), m_bPlayAfterFinished(false), m_bPlayBackward(false), m_bSyncAnimToCharacter(false) // FUNCTION: SHH 0x10385b40
{
}

void TInteractiveLinkedMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10385c60
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("AnimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	f.XML_Attr("PlayAfterFinished", m_bPlayAfterFinished);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("SyncAnimationToCharacter", m_bSyncAnimToCharacter);
	f.XML_ElementList("Sound", m_dSound, INT_MAX);
	f.XML_ElementList("FX", m_dFX, INT_MAX);
	f.XML_ElementList("Chunk", m_dChunk, INT_MAX);
	f.XML_ElementList("MeshModify", m_dMeshModify, INT_MAX);
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_Attr("ObjectSkip", m_objectSkip);
}



TInternalLinkedMesh TInteractiveLinkedMesh::ToInternalLinkedMesh(IMesh* pIMesh) // FUNCTION: SHH 0x10385db0
{
	TInternalLinkedMesh result;
	result.m_idsMountName = m_idsMountName;
	result.m_AnimationHandle = m_AnimationHandle;
	result.m_animationSpeed = m_animationSpeed;
	result.m_tweenTicks = m_animationTween * TTickTime::m_tickTime;
	result.m_animationTween = result.m_tweenTicks;
	result.m_bPlayAfterFinished = m_bPlayAfterFinished;
	result.m_bPlayBackward = m_bPlayBackward;
	result.m_bSyncAnimToCharacter = m_bSyncAnimToCharacter;
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
		m_dSound[i].SetPlayingState(result.m_dSoundState, i);
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
		m_dFX[i].SetPlayingState(result.m_dFXState, i);
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
		m_dChunk[i].SetPlayingState(result.m_dChunkState, i);
	result.m_dMeshModify = m_dMeshModify;
	result.m_pLinkedMesh = this;
	if (m_AnimationHandle.IsPtrValid())
	{
		result.m_totalAnimTime = TAnimationAPI::Anim_GetLength(m_AnimationHandle);
		float lowTime = 0.0f;
		float highTime = result.m_totalAnimTime;
		if (m_lowFrame > 0)
			lowTime = m_lowFrame * TTickTime::m_tickTime;
		if (m_highFrame > 0)
			highTime = m_highFrame * TTickTime::m_tickTime;
		result.m_totalAnimTime = highTime - lowTime;
		if (result.m_bPlayBackward)
		{
			pIMesh->m_pMesh->TweenToAnimation(0, m_AnimationHandle, m_animationTween, (float)m_objectSkip, highTime, lowTime, true, 1.0f);
			result.m_currentAnimTime = result.m_totalAnimTime;
		}
		else
		{
			pIMesh->m_pMesh->TweenToAnimation(0, m_AnimationHandle, m_animationTween, (float)m_objectSkip, lowTime, highTime, true, 1.0f);
			result.m_currentAnimTime = 0.0f;
		}
	}
	return result;
}











void TInteractiveLinkedMesh::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10386240
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);

	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX.At(i).PreCache();
	}

	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk.At(i).PreCache();
	}
}




bool TInteractiveLinkedMesh::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x103863b0
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool bRet = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > LinkedMesh Error: Failed not Init Animation '%s'", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			bRet = false;
		}
	}
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
			if (!m_dSound[i].Init(pInteractiveMesh))
				bRet = false;
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			if (!m_dFX[i].Init(pInteractiveMesh))
				bRet = false;
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			if (!m_dChunk[i].Init(pInteractiveMesh))
				bRet = false;
	return bRet;
}











void TInteractiveLinkedMesh::Cleanup() // FUNCTION: SHH 0x10386790
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
}

void TInteractiveLinkedMesh::ClearFlags() // FUNCTION: SHH 0x103867b0
{
	m_bInited = false;
	m_bPreCached = false;
}





TInteractiveSnapLinkedMesh::TInteractiveSnapLinkedMesh() : m_bContinuousSnap(false) // FUNCTION: SHH 0x103867d0
{
}

void TInteractiveSnapLinkedMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10386830 // Retail initializes an extra formatter temporary before it writes the XML attributes.
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("ContinuousSnap", m_bContinuousSnap);
}






TLinkedMeshMapEntry::TLinkedMeshMapEntry() : m_pIMesh(0), m_bNeedsTick(true) // FUNCTION: SHH 0x10386880
{
}

void TLinkedMeshMapEntry::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x103868f0
{
	if (m_dMountNames.IsEmpty())
	{
		m_dMountNames.Add(TIDStringLiteral("Origin"));
	}

	pScriptDef->Prop_AddDataDrpIDStr("MountName", m_idsMountName, 0, m_dMountNames)->SetHelpText("Select what mount to use for this linked mesh.");
	pScriptDef->Prop_AddInstPtr("LinkedMesh", m_pIMesh, 0)->SetHelpText("Link this to the mesh you want to link to this mount point.");
}





void TLinkedMeshMapEntry::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x103869d0
{
	m_dMountNames.Clear();
	m_dMountNames = pThis->m_dAttachmentNames;
	if (m_dMountNames.IsEmpty())
		m_dMountNames.Add(TIDStringLiteral("Origin"));
	if (!m_dMountNames.Contains(m_idsMountName))
		m_idsMountName = TIDStringLiteral("Origin");
	if (m_pIMesh)
		dList.Add(new TInstRenderDataLink(pThis, m_pIMesh, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}






























TInteractionFailedSequence::TInteractionFailedSequence() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_objectSkip(0), m_lowFrame(-1), m_highFrame(-1), m_bSyncAnimToCharacter(true), m_bLoopIfNotSyncedToCharacter(true), m_skip(0), m_tween(10.0f), m_numAHOInterpFrames(12), m_animationTime(1.0f), m_animationSpeed(1.0f), m_animationTween(0.0f), m_bPlayBackward(false), m_bAutomaticStartNextState(false), m_bAutomaticStartRewindState(false), m_bDoneOnAnimEnd(false), m_bDisableFootIK(false), m_bDisableAllIK(false) // FUNCTION: SHH 0x10386c40
{
}


void TInteractionFailedSequence::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10386ed0
{
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_Attr("CharacterSequence", m_idsCharacterSequence);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("StateOnFail", m_idsStateOnFail);
	f.XML_Attr("StateOnRewind", m_idsStateOnRewind);
	f.XML_Attr("TypeOnFail", m_idsTypeOnFail);
	f.XML_Attr("TypeOnRewind", m_idsTypeOnRewind);
	f.XML_Attr("Skip", m_skip);
	f.XML_Attr("Tween", m_tween);
	f.XML_Attr("NumAHOInterpFrames", m_numAHOInterpFrames);
	f.XML_Attr("AnimationTime", m_animationTime);
	f.XML_Attr("AnimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	f.XML_ElementList("LinkedMesh", m_dLinkedMesh);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("AutomaticStartNextState", m_bAutomaticStartNextState);
	f.XML_Attr("AutomaticStartAttachment", m_automaticStartAttachment);
	f.XML_Attr("AutomaticStartRewindState", m_bAutomaticStartRewindState);
	f.XML_Attr("AutomaticStartRewindAttachment", m_automaticStartRewindAttachment);
	f.XML_ElementList("Sound", m_dSound);
	f.XML_ElementList("FX", m_dFX);
	f.XML_ElementList("Chunk", m_dChunk);
	f.XML_Attr("DoneOnAnimEnd", m_bDoneOnAnimEnd);
	f.XML_ElementList("MeshModify", m_dMeshModify);
	f.XML_Attr("SyncAnimationToCharacter", m_bSyncAnimToCharacter);
	f.XML_Attr("LoopIfNotSyncedToCharacter", m_bLoopIfNotSyncedToCharacter);
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_Attr("ObjectSkip", m_objectSkip);
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
	f.XML_Attr("DisableFootIK", m_bDisableFootIK);
	f.XML_Attr("DisableAllIK", m_bDisableAllIK);
}


void TInteractionFailedSequence::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x103871d0
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;
	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);
	if (!m_idsTypeOnFail.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnFail);
		if (pType != pInteractiveMesh->m_pType)
			pType->PreCache(pInteractiveMesh, bForceLoad);
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType != pInteractiveMesh->m_pType)
			pType->PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
			m_dLinkedMesh[i].PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX[i].PreCache();
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk[i].PreCache();
	}
}

bool TInteractionFailedSequence::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x103874d0
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool ret = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to Init Animation '%s'", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			ret = false;
		}
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find Type on Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnRewind.ToCharPtr()));
		}
		else
		{
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnRewind.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnRewind))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find State On Rewind: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
				}
			}
		}
	}
	else if (!m_idsStateOnRewind.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnRewind))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find State On Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
		}
	}
	if (!m_idsTypeOnFail.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnFail);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find Type on Fail: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnFail.ToCharPtr()));
		}
		else
		{
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnFail.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnFail))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find State On Fail: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnFail.ToCharPtr()));
				}
			}
		}
	}
	else if (!m_idsStateOnFail.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnFail))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > FailedSequence Error: Failed to find State On Fail: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnFail.ToCharPtr()));
		}
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
		{
			if (!m_dLinkedMesh[i].Init(pInteractiveMesh, bForceLoad))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
		{
			if (!m_dSound[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
		{
			if (!m_dFX[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
		{
			if (!m_dChunk[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	// R36: original tracks ret throughout but returns true unconditionally.
	return true;
}

void TInteractionFailedSequence::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x10388250
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	if (!m_idsTypeOnFail.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnFail);
		if (pType != pInteractiveMesh->m_pType)
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}

	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType != pInteractiveMesh->m_pType)
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}

void TInteractionFailedSequence::ClearFlags() // FUNCTION: SHH 0x10388400
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;

	for (unsigned int i = 0, nLength = m_dLinkedMesh.Length(); i < nLength; ++i)
		m_dLinkedMesh.At(i).ClearFlags();
}





























TInteractiveScriptOverride::TInteractiveScriptOverride() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_lowFrame(-1), m_highFrame(-1), m_objectSkip(0), m_bSyncAnimToCharacter(true), m_bLoopIfNotSyncedToCharacter(true), m_skip(0), m_tween(10.0f), m_numAHOInterpFrames(12), m_animationTime(1.0f), m_animationSpeed(1.0f), m_animationTween(0.0f), m_bHasFailedSequence(false), m_pFailedSequence(0), m_bPlayBackward(false), m_bAutomaticStartNextState(false), m_bAutomaticStartRewindState(false), m_bDoneOnAnimEnd(false), m_bHasRequirements(false), m_pRequirements(0), m_bDisableFootIK(false), m_bDisableAllIK(false) // FUNCTION: SHH 0x10388480
{
}



void TInteractiveScriptOverride::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10388750
{
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_Attr("ScriptName", m_idsScriptName);
	f.XML_Attr("CharacterSequence", m_idsCharacterSequence);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("StateOnSucess", m_idsStateOnSucess);
	f.XML_Attr("StateOnRewind", m_idsStateOnRewind);
	f.XML_Attr("TypeOnSucess", m_idsTypeOnSucess);
	f.XML_Attr("TypeOnRewind", m_idsTypeOnRewind);
	f.XML_Attr("Skip", m_skip);
	f.XML_Attr("Tween", m_tween);
	f.XML_Attr("NumAHOInterpFrames", m_numAHOInterpFrames);
	f.XML_Attr("AnimationTime", m_animationTime);
	f.XML_Attr("AnimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
			if (m_bHasFailedSequence)
			{
				m_pFailedSequence = new TInteractionFailedSequence;
				f.XML_Element("FailedSequence", *m_pFailedSequence, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("FailedSequence"))
		{
			f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
			m_bHasFailedSequence = true;
			m_pFailedSequence = new TInteractionFailedSequence;
			f.XML_Element("FailedSequence", *m_pFailedSequence, 0, "id");
		}
	}
	else if (m_pFailedSequence)
	{
		m_bHasFailedSequence = true;
		f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
		m_pFailedSequence->XML_Serialize(f);
	}
	else
	{
		m_bHasFailedSequence = false;
		f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
	}
	f.XML_ElementList("LinkedMesh", m_dLinkedMesh);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("AutomaticStartNextState", m_bAutomaticStartNextState);
	f.XML_Attr("AutomaticStartAttachment", m_automaticStartAttachment);
	f.XML_Attr("AutomaticStartRewindState", m_bAutomaticStartRewindState);
	f.XML_Attr("AutomaticStartRewindAttachment", m_automaticStartRewindAttachment);
	f.XML_ElementList("Sound", m_dSound);
	f.XML_ElementList("FX", m_dFX);
	f.XML_ElementList("Chunk", m_dChunk);
	f.XML_Attr("DoneOnAnimEnd", m_bDoneOnAnimEnd);
	f.XML_ElementList("MeshModify", m_dMeshModify);
	f.XML_Attr("SyncAnimationToCharacter", m_bSyncAnimToCharacter);
	f.XML_Attr("LoopIfNotSyncedToCharacter", m_bLoopIfNotSyncedToCharacter);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_Attr("ObjectSkip", m_objectSkip);
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
	f.XML_Attr("DisableFootIK", m_bDisableFootIK);
	f.XML_Attr("DisableAllIK", m_bDisableAllIK);
}











void TInteractiveScriptOverride::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10388ea0
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;
	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);
	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->PreCache(pInteractiveMesh, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->PreCache(pInteractiveMesh, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			m_pFailedSequence->PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
			m_dLinkedMesh[i].PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX[i].PreCache();
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk[i].PreCache();
	}
}














bool TInteractiveScriptOverride::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10389220
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool ret = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find Animation %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			ret = false;
		}
	}
	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find Type on Success: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnSucess.ToCharPtr()));
		}
		else
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnSucess.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnSucess))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find State On Success: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnSucess.ToCharPtr()));
				}
			}
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	else if (!m_idsStateOnSucess.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnSucess))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find State On Success: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnSucess.ToCharPtr()));
		}
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find Type on Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnRewind.ToCharPtr()));
		}
		else
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnRewind.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnRewind))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find State On Rewind: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
				}
			}
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	else if (!m_idsStateOnRewind.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnRewind))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptOverride Error: Failed to find State On Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
		}
	}
	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			if (!m_pFailedSequence->Init(pInteractiveMesh, bForceLoad))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
			if (!m_dLinkedMesh[i].Init(pInteractiveMesh, bForceLoad))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
			if (!m_dSound[i].Init(pInteractiveMesh))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			if (!m_dFX[i].Init(pInteractiveMesh))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			if (!m_dChunk[i].Init(pInteractiveMesh))
				ret = false;
	}
	return ret;
}


















void TInteractiveScriptOverride::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x1038a040
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}

	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}

	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			m_pFailedSequence->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}









void TInteractiveScriptOverride::ClearFlags() // FUNCTION: SHH 0x1038a290
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;
	if (m_pFailedSequence)
		m_pFailedSequence->ClearFlags();


	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
		m_dLinkedMesh.At(i).ClearFlags();
}



















TInteractiveChangeState::TInteractiveChangeState() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_lowFrame(-1), m_highFrame(-1), m_objectSkip(0), m_bPlayBackward(false), m_animationSpeed(1.0f), m_animationTween(0.0f), m_distance(0.0f), m_time(0.0f), m_bAutomaticStartNextState(false), m_bDoneOnAnimEnd(false), m_bAutomaticInteraction(false) // FUNCTION: SHH 0x1038a320
{
}

void TInteractiveChangeState::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1038a500
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("TypeOnChange", m_idsTypeOnChange);
	f.XML_Attr("StateOnChange", m_idsStateOnChange);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("AanimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	f.XML_Attr("ChangeStateMode", m_idsChangeStateMode);
	f.XML_Attr("ScriptName", m_idsScriptName);
	f.XML_Attr("Distance", m_distance);
	f.XML_Attr("Time", m_time);
	f.XML_ElementList("LinkedMesh", m_dLinkedMesh, INT_MAX);
	f.XML_Attr("AutomaticStartNextState", m_bAutomaticStartNextState);
	f.XML_Attr("AutomaticStartAttachment", m_automaticStartAttachment);
	f.XML_ElementList("Sound", m_dSound, INT_MAX);
	f.XML_ElementList("FX", m_dFX, INT_MAX);
	f.XML_ElementList("Chunk", m_dChunk, INT_MAX);
	f.XML_ChildValueList("SequenceName", m_dSequenceName);
	f.XML_Attr("DoneOnAnimEnd", m_bDoneOnAnimEnd);
	f.XML_ElementList("ModifyMesh", m_dMeshModify, INT_MAX);
	f.XML_Attr("AutomaticInteraction", m_bAutomaticInteraction);
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_Attr("ObjectSkip", m_objectSkip);
}

void TInteractiveChangeState::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x1038a720
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);

	if (!m_idsTypeOnChange.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnChange);
		if (pType)
			pType->PreCache(pInteractiveMesh, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX.At(i).PreCache();
	}

	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk.At(i).PreCache();
	}
}

void TInteractiveChangeState::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x1038a900
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	if (!m_idsTypeOnChange.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnChange);
		if (pType)
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}bool TInteractiveChangeState::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x1038a9a0
{
	if (m_bInited) return true;
	m_bInited = true;
	bool ret = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ChangeState Error: Failed to find Animation %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			ret = false;
		}
	}
	if (!m_idsTypeOnChange.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnChange);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ChangeState Error: Failed to find Type on Change: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnChange.ToCharPtr()));
		}
		else
		{
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnChange.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnChange))
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ChangeState Error: Failed to find State On Change: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnChange.ToCharPtr()));
			}
		}
	}
	else if (!m_idsStateOnChange.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnChange))
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ChangeState Error: Failed to find State On Change: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnChange.ToCharPtr()));
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
		{
			if (!m_dLinkedMesh[i].Init(pInteractiveMesh, bForceLoad))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
		{
			if (!m_dSound[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
		{
			if (!m_dFX[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
		{
			if (!m_dChunk[i].Init(pInteractiveMesh))
				ret = false;
		}
	}
	return ret;
}

void TInteractiveChangeState::Cleanup() // FUNCTION: SHH 0x1038b280
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	for (unsigned int i = 0, nLength = m_dLinkedMesh.Length(); i < nLength; ++i)
		m_dLinkedMesh.At(i).Cleanup();
}


void TInteractiveChangeState::ClearFlags() // FUNCTION: SHH 0x1038b2f0
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;

	for (unsigned int i = 0, nLength = m_dLinkedMesh.Length(); i < nLength; ++i)
		m_dLinkedMesh.At(i).ClearFlags();
}




















TInteractiveAttachmentOverrideBound::TInteractiveAttachmentOverrideBound() : m_bCanPlayerUse(true), m_bCanNPCUse(true), m_bAutomaticInteraction(false), m_bAlignment(false), m_bRadius(false), m_radius(0.1f), m_bWidth(false), m_width(0.1f), m_bLength(false), m_length(0.1f), m_bHeight(false), m_height(0.1f), m_bOffset(false), m_offset(0.0f, 0.0f, 0.0f), m_bDynamicBound(false), m_bEnableDynamicBound(false) // FUNCTION: SHH 0x1038b360
{
	m_idsStateName = TIDStringLiteral("Any");
	m_idsAttachmentName = TIDStringLiteral("Any");
	m_idsAlignmentMode = TIDStringLiteral("AlignNormal");

	m_dAlignmentModes.Add(TIDString("AlignNormal"));
	m_dAlignmentModes.Add(TIDString("AlignToXLine"));
	m_dAlignmentModes.Add(TIDString("AlignFacingBoundCenter"));
	m_dAlignmentModes.Add(TIDString("None"));
}





void TInteractiveAttachmentOverrideBound::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1038b690
{
	if (!m_dStateNames.Length())
		m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dAttachmentNames.Length())
		m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	pScriptDef->Prop_AddDataDrpIDStr("State", m_idsStateName, 0, m_dStateNames)->SetHelpText("Select the State")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddDataDrpIDStr("Attachment", m_idsAttachmentName, 0, m_dAttachmentNames)->SetHelpText("Select the Attachment")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Can Player Use", m_bCanPlayerUse, 0)->SetHelpText("Can the player use this attachment");
	pScriptDef->Prop_AddBool("Can NPC Use", m_bCanNPCUse, 0)->SetHelpText("Can an NPC use this attachment");
	pScriptDef->Prop_AddBool("AutomaticInteraction", m_bAutomaticInteraction, 0)->SetHelpText("This bound should start Automaticly");
	pScriptDef->Prop_AddBool("Override Radius", m_bRadius, 0)->SetHelpText("Set to True to Override the radius of the bound.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("Radius", m_radius, 0, 0.1f, 1e38f)->SetHelpText("Override the radius to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override Width", m_bWidth, 0)->SetHelpText("Set to True to Override the radius of the bound.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("Width", m_width, 0, 0.1f, 1e38f)->SetHelpText("Override the width to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override Length", m_bLength, 0)->SetHelpText("Set to True to Override the length of the bound.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("Length", m_length, 0, 0.1f, 1e38f)->SetHelpText("Override the length to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override Height", m_bHeight, 0)->SetHelpText("Set to True to Override the height of the bound.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("Height", m_height, 0, 0.1f, 1e38f)->SetHelpText("Override the height to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override Offset", m_bOffset, 0)->SetHelpText("Set to True to Override the offset of the bound.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("OffsetX", m_offset.x, 0, -1e38f, 1e38f)->SetHelpText("Override the offset in X to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("OffsetY", m_offset.y, 0, -1e38f, 1e38f)->SetHelpText("Override the offset in Y to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddFlt("OffsetZ", m_offset.z, 0, -1e38f, 1e38f)->SetHelpText("Override the offset in Z to this.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override AlignmentMode", m_bAlignment, 0)->SetHelpText("Set to True to Override the way the character aligns to the attachment point.");
	pScriptDef->Prop_AddDataDrpIDStr("AlignmentMode", m_idsAlignmentMode, 0, m_dAlignmentModes)->SetHelpText("Select the Alignment Mode");
	pScriptDef->Prop_AddBool("Override DynamicBound", m_bDynamicBound, 0)->SetHelpText("Set to True to Override the creation of the dynamic bound.");
	pScriptDef->Prop_AddBool("Enable DynamicBound", m_bEnableDynamicBound, 0)->SetHelpText("Enable the dynamic bound created to keep dyanmic object away from the interaction area.");
}

















void TInteractiveAttachmentOverrideBound::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1038bbb0
{
	m_dStateNames.Clear();
	m_dStateNames = pThis->m_dStateNames;
	m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dStateNames.Contains(m_idsStateName))
		m_idsStateName = TIDStringLiteral("Any");

	m_dAttachmentNames.Clear();
	m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	for (unsigned int i = 0, num = pThis->m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		TInteractiveMeshState& state = pThis->m_pType->m_dMeshState[i];
		if (m_idsStateName == TIDStringLiteral("Any") || m_idsStateName == state.m_idsStateName)
		{
			for (unsigned int j = 0, count = state.m_dMeshAttachment.Length(); j < count; ++j)
			{
				TInteractiveAttachment& att = state.m_dMeshAttachment[j];
				for (unsigned int k = 0, count = att.m_dAttachmentName.Length(); k < count; ++k)
				{
					TIDString& name = att.m_dAttachmentName[k];
					if (!m_dAttachmentNames.Contains(name))
						m_dAttachmentNames.Add(name);
				}
			}
		}
	}
	if (!m_dAttachmentNames.Contains(m_idsAttachmentName))
		m_idsAttachmentName = TIDStringLiteral("Any");
	if (m_idsAttachmentName == TIDStringLiteral("Any"))
		return;

	TInteractiveMeshState* pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pThis->m_pProfile, pThis->m_pType, m_idsStateName);
	if (!pState)
		return;
	TInteractiveAttachment* pAtt = TInteractiveMeshManager::GetSingleton()->GetMeshAttachment(pThis->m_pProfile, pState, m_idsAttachmentName);
	if (!pAtt)
		return;

	if (!m_bAlignment)
		m_idsAlignmentMode = pAtt->m_idsAlignmentMode;
	if (!m_bRadius)
	{
		if (pAtt->m_bound.m_idsType == TIDStringLiteral("Sphere"))
			m_radius = pAtt->m_bound.m_sphere.m_radius;
		else
			m_radius = pAtt->m_bound.m_cylinder.m_radius;
	}
	if (!m_bWidth)
		m_width = pAtt->m_bound.m_box.m_width;
	if (!m_bLength)
		m_length = pAtt->m_bound.m_box.m_length;
	if (!m_bHeight)
	{
		if (pAtt->m_bound.m_idsType == TIDStringLiteral("Box"))
			m_height = pAtt->m_bound.m_box.m_height;
		else
			m_height = pAtt->m_bound.m_cylinder.m_height;
	}
	if (!m_bOffset)
		m_offset = pAtt->m_offset;
}























TInteractiveAttachmentOverrideFeedback::TInteractiveAttachmentOverrideFeedback() : m_idsStateName(TIDStringLiteral("Any")), m_idsAttachmentName(TIDStringLiteral("Any")), m_bOnTouchText(false), m_bOnTouchHasRequirementText(false), m_bOnTouchNotEquipedText(false), m_bOnTouchMissingRequirementText(false), m_bOnSuccessText(false), m_bOnFailedText(false), m_bOnFailedNotEquipedText(false), m_bOnFailedMissingRequirementText(false) // FUNCTION: SHH 0x1038c4f0
{
}



void TInteractiveAttachmentOverrideFeedback::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1038c5e0
{
	if (!m_dStateNames.Length())
		m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dAttachmentNames.Length())
		m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	pScriptDef->Prop_AddDataDrpIDStr("State", m_idsStateName, 0, m_dStateNames)->SetHelpText("Select the State")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddDataDrpIDStr("Attachment", m_idsAttachmentName, 0, m_dAttachmentNames)->SetHelpText("Select the Attachment")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddBool("Override On Touch Not Equiped Text", m_bOnTouchNotEquipedText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Touch Not Equiped Text Feedback", m_dOnTouchNotEquipedText, 8, 0)->SetHelpText("The Text you want when you touch the bound and you dont have the correct item equiped.");
	pScriptDef->Prop_AddFlt("Delay On Touch Not Equiped Text", m_delayOnTouchNotEquipedText, 0, 0.0f, 1e38f)->SetHelpText("Delay the Text you want when you touch the bound and you dont have the correct item equiped.");
	pScriptDef->Prop_AddBool("Override On Touch Missing Requirement Text", m_bOnTouchMissingRequirementText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Touch Missing Requirement Text Feedback", m_dOnTouchMissingRequirementText, 8, 0)->SetHelpText("The Text you want to when you touch the bound and you dont have the requirement.");
	pScriptDef->Prop_AddFlt("Delay On Touch Missing Requirement Text", m_delayOnTouchMissingRequirementText, 0, 0.0f, 1e38f)->SetHelpText("Delay the Text you want to when you touch the bound and you dont have the requirement.");
	pScriptDef->Prop_AddBool("Override On Touch Text", m_bOnTouchText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Touch Text Feedback", m_dOnTouchText, 8, 0)->SetHelpText("The Text you want to when you touch the bound.");
	pScriptDef->Prop_AddFlt("Delay On Touch Text", m_delayOnTouchText, 0, 0.0f, 1e38f)->SetHelpText("Delay the Text you want to when you touch the bound.");
	pScriptDef->Prop_AddBool("Override On Touch Has Requirement Text", m_bOnTouchHasRequirementText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Touch Has Requirement Text Feedback", m_dOnTouchHasRequirementText, 8, 0)->SetHelpText("The Text you want to when you touch the bound and you have the requirments.");
	pScriptDef->Prop_AddFlt("Delay On Touch Has Requirement Text", m_delayOnTouchHasRequirementText, 0, 0.0f, 1e38f)->SetHelpText("Delay the Text you want to when you touch the bound.");
	pScriptDef->Prop_AddBool("Override On Success Text", m_bOnSuccessText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Success Text Feedback", m_dOnSuccessText, 8, 0)->SetHelpText("The Text you want to see when you use the bound sucessfully.");
	pScriptDef->Prop_AddFlt("On Success Text Time", m_onSuccessTextTime, 0, 0.0f, 1e38f)->SetHelpText("The Time the text string you want to see is on.");
	pScriptDef->Prop_AddBool("Override On Failed Text", m_bOnFailedText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Failed Text Feedback", m_dOnFailedText, 8, 0)->SetHelpText("The Text you want to when you stop fail to use the bound.");
	pScriptDef->Prop_AddFlt("On Failed Text Time", m_onFailedTextTime, 0, 0.0f, 1e38f)->SetHelpText("The Time the text string you want to see is on.");
	pScriptDef->Prop_AddBool("Override On Failed Missing Requirement Text", m_bOnFailedMissingRequirementText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Failed Missing Requirement Text Feedback", m_dOnFailedMissingRequirementText, 8, 0)->SetHelpText("The Text you want to when you stop fail to use the bound.");
	pScriptDef->Prop_AddFlt("On Failed Failed Missing Text  Time", m_onFailedMissingRequirementTextTime, 0, 0.0f, 1e38f)->SetHelpText("The Time the text string you want to see is on.");
	pScriptDef->Prop_AddBool("Override On Failed Not Equiped Text", m_bOnFailedNotEquipedText, 0)->SetHelpText("Set to True to Override.")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	pScriptDef->Prop_AddIDStrList("On Failed Not Equiped Text Feedback", m_dOnFailedNotEquipedText, 8, 0)->SetHelpText("The Text you want to when you stop fail to use the bound.");
	pScriptDef->Prop_AddFlt("On Failed Not Equiped Text Time", m_onFailedNotEquipedTextTime, 0, 0.0f, 1e38f)->SetHelpText("The Time the text string you want to see is on.");
}













void TInteractiveAttachmentOverrideFeedback::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1038cbe0
{
	m_dStateNames.Clear();
	m_dStateNames = pThis->m_dStateNames;
	m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dStateNames.Contains(m_idsStateName))
		m_idsStateName = TIDStringLiteral("Any");

	m_dAttachmentNames.Clear();
	m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	for (unsigned int i = 0, num = pThis->m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		TInteractiveMeshState& state = pThis->m_pType->m_dMeshState[i];
		if (m_idsStateName == TIDStringLiteral("Any") || m_idsStateName == state.m_idsStateName)
		{
			for (unsigned int j = 0, count = state.m_dMeshAttachment.Length(); j < count; ++j)
			{
				TInteractiveAttachment& att = state.m_dMeshAttachment[j];
				for (unsigned int k = 0, count = att.m_dAttachmentName.Length(); k < count; ++k)
				{
					TIDString& name = att.m_dAttachmentName[k];
					if (!m_dAttachmentNames.Contains(name))
						m_dAttachmentNames.Add(name);
				}
			}
		}
	}

	if (!m_bOnTouchNotEquipedText)
		m_dOnTouchNotEquipedText.Clear();
	if (!m_bOnTouchMissingRequirementText)
		m_dOnTouchMissingRequirementText.Clear();
	if (!m_bOnTouchText)
		m_dOnTouchText.Clear();
	if (!m_bOnTouchHasRequirementText)
		m_dOnTouchHasRequirementText.Clear();
	if (!m_bOnSuccessText)
		m_dOnSuccessText.Clear();
	if (!m_bOnFailedText)
		m_dOnFailedText.Clear();

	if (!m_dAttachmentNames.Contains(m_idsAttachmentName))
		m_idsAttachmentName = TIDStringLiteral("Any");
	if (m_idsAttachmentName == TIDStringLiteral("Any"))
		return;

	TInteractiveMeshState* pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pThis->m_pProfile, pThis->m_pType, m_idsStateName);
	if (!pState)
		return;
	TInteractiveAttachment* pAtt = TInteractiveMeshManager::GetSingleton()->GetMeshAttachment(pThis->m_pProfile, pState, m_idsAttachmentName);
	if (!pAtt)
		return;

	if (!m_bOnTouchNotEquipedText)
	{
		m_dOnTouchNotEquipedText = pAtt->m_dOnTouchNotEquipedText;
		m_delayOnTouchNotEquipedText = pAtt->m_delayOnTouchNotEquipedText;
	}
	if (!m_bOnTouchMissingRequirementText)
	{
		m_dOnTouchMissingRequirementText = pAtt->m_dOnTouchMissingRequirementText;
		m_delayOnTouchMissingRequirementText = pAtt->m_delayOnTouchMissingRequirementText;
	}
	if (!m_bOnTouchText)
	{
		m_dOnTouchText = pAtt->m_dOnTouchText;
		m_delayOnTouchText = pAtt->m_delayOnTouchText;
	}
	if (!m_bOnTouchHasRequirementText)
	{
		m_dOnTouchHasRequirementText = pAtt->m_dOnTouchHasRequirementText;
		m_delayOnTouchHasRequirementText = pAtt->m_delayOnTouchHasRequirementText;
	}
	if (!m_bOnSuccessText)
	{
		m_dOnSuccessText = pAtt->m_dOnSuccessText;
		m_onSuccessTextTime = pAtt->m_onSuccessTextTime;
	}
	if (!m_bOnFailedText)
	{
		m_dOnFailedText = pAtt->m_dOnFailedText;
		m_onFailedTextTime = pAtt->m_onFailedTextTime;
	}
}



























TInteractiveFeedback::TInteractiveFeedback() : m_indexOnTouchText(-1), m_delayOnTouchText(0.0f), m_indexOnTouchNotEquipedText(-1), m_delayOnTouchNotEquipedText(0.0f), m_indexOnTouchMissingRequirementText(-1), m_delayOnTouchMissingRequirementText(0.0f), m_indexOnTouchHasRequirementText(-1), m_delayOnTouchHasRequirementText(0.0f), m_indexOnSuccessText(-1), m_onSuccessTextTime(3.0f), m_indexOnFailedText(-1), m_onFailedTextTime(3.0f), m_indexOnFailedMissingRequirementText(-1), m_onFailedMissingRequirementTextTime(3.0f), m_indexOnFailedNotEquipedText(-1), m_onFailedNotEquipedTextTime(3.0f) // FUNCTION: SHH 0x1038d480
{
}

void TInteractiveFeedback::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1038d630
{

	f.XML_ChildValueList("OnTouchText", m_dOnTouchText);
	f.XML_Attr("DelayOnTouchText", m_delayOnTouchText);

	f.XML_ChildValueList("OnTouchNotEquipedText", m_dOnTouchNotEquipedText);
	f.XML_Attr("DelayOnTouchNotEquipedText", m_delayOnTouchNotEquipedText);

	f.XML_ChildValueList("OnTouchMissingRequirementText", m_dOnTouchMissingRequirementText);
	f.XML_Attr("DelayOnTouchMissingRequirementText", m_delayOnTouchMissingRequirementText);

	f.XML_ChildValueList("OnTouchHasRequirementText", m_dOnTouchHasRequirementText);
	f.XML_Attr("DelayOnTouchHasRequirementText", m_delayOnTouchHasRequirementText);

	f.XML_ChildValueList("OnSuccessText", m_dOnSuccessText);
	f.XML_Attr("OnSuccessTextTime", m_onSuccessTextTime);

	f.XML_ChildValueList("OnFailedText", m_dOnFailedText);
	f.XML_Attr("OnFailedTextTime", m_onFailedTextTime);

	f.XML_ChildValueList("OnFailedMissingRequirementText", m_dOnFailedMissingRequirementText);
	f.XML_Attr("OnFailedMissingRequirementTextTime", m_onFailedMissingRequirementTextTime);

	f.XML_ChildValueList("OnFailedNotEquipedText", m_dOnFailedNotEquipedText);
	f.XML_Attr("OnFailedNotEquipedTextTime", m_onFailedNotEquipedTextTime);
}




































TInteractiveAttachment::TInteractiveAttachment() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_lowFrame(-1), m_highFrame(-1), m_objectSkip(0), m_bSyncAnimToCharacter(true), m_bLoopIfNotSyncedToCharacter(true), m_skip(0), m_tween(10.0f), m_numAHOInterpFrames(12), m_animationTime(1.0f), m_animationSpeed(1.0f), m_animationTween(0.0f), m_bHasFailedSequence(false), m_pFailedSequence(0), m_bPlayBackward(false), m_bAutomaticStartNextState(false), m_bAutomaticStartRewindState(false), m_bDoneOnAnimEnd(false), m_offset(0.0f, 0.0f, 0.0f), m_facingAngle(90.0f), m_bAutomaticInteraction(false), m_bHasRequirements(false), m_pRequirements(0), m_autoNavOffset(0.0f, 0.0f, 0.0f), m_bDisableFootIK(false), m_bDisableAllIK(false), m_bEnableDynamicBound(true) // FUNCTION: SHH 0x1038d7a0
{
	m_bound.m_idsType = TIDStringLiteral("None");
}

void TInteractiveAttachment::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1038db90
{
	Parent::XML_Serialize(f);
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_ChildValueList("AttachmentName", m_dAttachmentName);
	f.XML_Attr("CharacterSequence", m_idsCharacterSequence);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("TypeOnSucess", m_idsTypeOnSucess);
	f.XML_Attr("TypeOnRewind", m_idsTypeOnRewind);
	f.XML_Attr("StateOnSucess", m_idsStateOnSucess);
	f.XML_Attr("StateOnRewind", m_idsStateOnRewind);
	f.XML_Attr("Skip", m_skip);
	f.XML_Attr("Tween", m_tween);
	f.XML_Attr("NumAHOInterpFrames", m_numAHOInterpFrames);
	f.XML_Attr("AnimationTime", m_animationTime);
	f.XML_Attr("AnimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	f.XML_Attr("FacingAngle", m_facingAngle);
	f.XML_ElementList("ScriptOverride", m_dScriptOverride);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
			if (m_bHasFailedSequence)
			{
				m_pFailedSequence = new TInteractionFailedSequence;
				f.XML_Element("FailedSequence", *m_pFailedSequence, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("FailedSequence"))
		{
			f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
			m_bHasFailedSequence = true;
			m_pFailedSequence = new TInteractionFailedSequence;
			f.XML_Element("FailedSequence", *m_pFailedSequence, 0, "id");
		}
	}
	else if (m_pFailedSequence)
	{
		m_bHasFailedSequence = true;
		f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
		m_pFailedSequence->XML_Serialize(f);
	}
	else
	{
		m_bHasFailedSequence = false;
		f.XML_Attr("HasFailedSequence", m_bHasFailedSequence);
	}
	f.XML_Element("bound:Bound", m_bound, 0, "id");
	f.XML_Attr("AlignmentMode", m_idsAlignmentMode);
	f.XML_Element("OffsetBoundFromAttachment", m_offset, 0, "id");
	f.XML_ElementList("LinkedMesh", m_dLinkedMesh);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("AutomaticStartNextState", m_bAutomaticStartNextState);
	f.XML_Attr("AutomaticStartAttachment", m_automaticStartAttachment);
	f.XML_Attr("AutomaticStartRewindState", m_bAutomaticStartRewindState);
	f.XML_Attr("AutomaticStartRewindAttachment", m_automaticStartRewindAttachment);
	f.XML_ElementList("Sound", m_dSound);
	f.XML_ElementList("FX", m_dFX);
	f.XML_ElementList("Chunk", m_dChunk);
	f.XML_Attr("DoneOnAnimEnd", m_bDoneOnAnimEnd);
	f.XML_Attr("SyncAnimationToCharacter", m_bSyncAnimToCharacter);
	f.XML_Attr("LoopIfNotSyncedToCharacter", m_bLoopIfNotSyncedToCharacter);
	f.XML_ElementList("ModifyMesh", m_dMeshModify);
	f.XML_Attr("AutomaticInteraction", m_bAutomaticInteraction);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_Attr("ObjectSkip", m_objectSkip);
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
	f.XML_Element("AutoNavOffset", m_autoNavOffset, 0, "id");
	f.XML_Attr("DisableFootIK", m_bDisableFootIK);
	f.XML_Attr("DisableAllIK", m_bDisableAllIK);
	f.XML_Attr("EnableDynamicBound", m_bEnableDynamicBound);
}










void TInteractiveAttachment::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x1038e3f0
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;
	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);
	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			m_pFailedSequence->PreCache(pInteractiveMesh, bForceLoad);
	}
	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->PreCache(pInteractiveMesh, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->PreCache(pInteractiveMesh, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
			m_dLinkedMesh[i].PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dScriptOverride.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptOverride[i].m_dProfileName))
			m_dScriptOverride[i].PreCache(pInteractiveMesh, bForceLoad);
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX[i].PreCache();
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk[i].PreCache();
	}
}














bool TInteractiveAttachment::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x1038e850
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool ret = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find Animation %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			ret = false;
		}
	}
	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find Type on Success: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnSucess.ToCharPtr()));
		}
		else
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnSucess.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnSucess))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find State On Success: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnSucess.ToCharPtr()));
				}
			}
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	else if (!m_idsStateOnSucess.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnSucess))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find State On Success: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnSucess.ToCharPtr()));
		}
	}
	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find Type on Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsTypeOnRewind.ToCharPtr()));
		}
		else
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			ret = pType->Init(pInteractiveMesh, bForceLoad);
			if (!m_idsStateOnRewind.IsEmpty())
			{
				if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pType, m_idsStateOnRewind))
				{
					Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find State On Rewind: %s", pType->m_idsTypeName.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
				}
			}
			pInteractiveMesh->m_pType = pOldType;
		}
	}
	else if (!m_idsStateOnRewind.IsEmpty())
	{
		if (!TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pType, m_idsStateOnRewind))
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > Attachment Error: Failed to find State On Rewind: %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsStateOnRewind.ToCharPtr()));
		}
	}
	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			if (!m_pFailedSequence->Init(pInteractiveMesh, bForceLoad))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dScriptOverride.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptOverride[i].m_dProfileName))
			if (!m_dScriptOverride[i].Init(pInteractiveMesh, bForceLoad))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dLinkedMesh[i].m_dProfileName))
			if (!m_dLinkedMesh[i].Init(pInteractiveMesh, bForceLoad))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
			if (!m_dSound[i].Init(pInteractiveMesh))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			if (!m_dFX[i].Init(pInteractiveMesh))
				ret = false;
	}
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			if (!m_dChunk[i].Init(pInteractiveMesh))
				ret = false;
	}
	return ret;
}





















void TInteractiveAttachment::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x1038f730
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	if (m_pFailedSequence)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_pFailedSequence->m_dProfileName))
			m_pFailedSequence->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}

	if (!m_idsTypeOnSucess.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnSucess);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}

	if (!m_idsTypeOnRewind.IsEmpty())
	{
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, m_idsTypeOnRewind);
		if (pType)
		{
			TInteractiveMeshType* pOldType = pInteractiveMesh->m_pType;
			pInteractiveMesh->m_pType = pType;
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
			pInteractiveMesh->m_pType = pOldType;
		}
	}

	for (unsigned int i = 0, num = m_dScriptOverride.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptOverride[i].m_dProfileName))
			m_dScriptOverride.At(i).ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}









void TInteractiveAttachment::ClearFlags() // FUNCTION: SHH 0x1038fa40
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;
	if (m_pFailedSequence)
		m_pFailedSequence->ClearFlags();


	for (unsigned int i = 0, num = m_dScriptOverride.Length(); i < num; ++i)
		m_dScriptOverride.At(i).ClearFlags();

	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
		m_dLinkedMesh.At(i).ClearFlags();
}
























TInteractiveMeshState::TInteractiveMeshState() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_lowFrame(-1), m_highFrame(-1), m_animationSpeed(1.0f), m_animationTween(0.0f), m_bPlayBackward(false), m_bContinueStateSoundsDuringInteraction(true), m_bContinueStateFXDuringInteraction(true), m_bContinueStateChunksDuringInteraction(true), m_bPackHeldItem(false), m_bBlockNavmesh(false), m_bSelectableInEditor(true), m_bShouldAlwaysTick(false), m_bAutomaticInteraction(false), m_bHasRequirements(false), m_pRequirements(0), m_soundAttenuationRange(250000.0f) // FUNCTION: SHH 0x1038fb20
{
}



void TInteractiveMeshState::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1038fd30
{
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_Attr("StateName", m_idsStateName);
	f.XML_ElementList("SnapLinkedMesh", m_dSnapLinkedMesh);
	f.XML_ElementList("MeshAttachment", m_dMeshAttachment);
	f.XML_ElementList("ChangeState", m_dChangeState);
	f.XML_ElementList("Sound", m_dSound);
	f.XML_ElementList("FX", m_dFX);
	f.XML_ElementList("Chunk", m_dChunk);
	f.XML_Attr("MeshAnimation", m_idsMeshAnimation);
	f.XML_Attr("AnimationSpeed", m_animationSpeed);
	f.XML_Attr("AnimationTween", m_animationTween);
	f.XML_Attr("PlayBackward", m_bPlayBackward);
	f.XML_Attr("ContinueStateSoundsDuringInteraction", m_bContinueStateSoundsDuringInteraction);
	f.XML_Attr("ContinueStateFXDuringInteraction", m_bContinueStateFXDuringInteraction);
	f.XML_Attr("PackHeldItem", m_bPackHeldItem);
	f.XML_Attr("BlockNavMesh", m_bBlockNavmesh);
	f.XML_Attr("SelectAbleInEditor", m_bSelectableInEditor);
	f.XML_Attr("ShouldAlwaysTick", m_bShouldAlwaysTick);
	f.XML_Attr("AutomaticInteraction", m_bAutomaticInteraction);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_Attr("LowFrame", m_lowFrame);
	f.XML_Attr("HighFrame", m_highFrame);
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
	f.XML_Attr("SoundAttenuationRange", m_soundAttenuationRange);
}



void TInteractiveMeshState::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10390190
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	if (!m_idsMeshAnimation.IsEmpty())
		IEngine()->Res()->PreCache(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM, 0);

	for (unsigned int i = 0, num = m_dMeshAttachment.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshAttachment[i].m_dProfileName))
			m_dMeshAttachment[i].PreCache(pInteractiveMesh, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dChangeState.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChangeState[i].m_dProfileName))
			m_dChangeState.At(i).PreCache(pInteractiveMesh, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			m_dFX.At(i).PreCache();
	}

	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			m_dChunk.At(i).PreCache();
	}
}





bool TInteractiveMeshState::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10390410
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool bRet = true;
	if (!m_idsMeshAnimation.IsEmpty())
	{
		m_AnimationHandle = IEngine()->Res()->GetResource(m_idsMeshAnimation, RESOURCETYPE_SKELETON_ANIM);
		IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > MeshState Error: Failed to find Animation %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_idsMeshAnimation.ToCharPtr()));
			bRet = false;
		}
	}
	for (unsigned int i = 0, num = m_dMeshAttachment.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshAttachment[i].m_dProfileName))
			if (!m_dMeshAttachment[i].Init(pInteractiveMesh, bForceLoad))
				bRet = false;
	for (unsigned int i = 0, num = m_dChangeState.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChangeState[i].m_dProfileName))
			if (!m_dChangeState[i].Init(pInteractiveMesh, bForceLoad))
				bRet = false;
	for (unsigned int i = 0, num = m_dSound.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dSound[i].m_dProfileName))
			if (!m_dSound[i].Init(pInteractiveMesh))
				bRet = false;
	for (unsigned int i = 0, num = m_dFX.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dFX[i].m_dProfileName))
			if (!m_dFX[i].Init(pInteractiveMesh))
				bRet = false;
	for (unsigned int i = 0, num = m_dChunk.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChunk[i].m_dProfileName))
			if (!m_dChunk[i].Init(pInteractiveMesh))
				bRet = false;
	// Original quirk (R36): tracks bRet above but returns true unconditionally.
	return true;
}


























void TInteractiveMeshState::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x10390970
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	for (unsigned int i = 0, num = m_dMeshAttachment.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshAttachment[i].m_dProfileName))
			m_dMeshAttachment.At(i).ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dChangeState.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dChangeState[i].m_dProfileName))
			m_dChangeState.At(i).ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}

void TInteractiveMeshState::ClearFlags() // FUNCTION: SHH 0x10390b70
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;

	for (unsigned int i = 0, num = m_dMeshAttachment.Length(); i < num; ++i)
		m_dMeshAttachment.At(i).ClearFlags();

	for (unsigned int i = 0, num = m_dChangeState.Length(); i < num; ++i)
		m_dChangeState.At(i).ClearFlags();
}







TInteractiveMeshNPCSettings::TInteractiveMeshNPCSettings() : m_bUseIfBlockingPath(false), m_bMarkNavPolysUpwardOnly(false), m_bMarkNavPolysDownwardOnly(false) // FUNCTION: SHH 0x10390c30
{
	m_vPolyFlagEndLocalOffset.Set(0.0f, 0.0f, 0.0f);
}

void TInteractiveMeshNPCSettings::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10390ce0 // The XML attribute calls agree, but the compiler reserves a different frame.
{
	f.XML_Attr("NPC_AutoUseIfBlockingPath", m_bUseIfBlockingPath);
	f.XML_Attr("NPC_AutoUseSuccessState", m_idsAutoSuccessState);
	f.XML_Attr("NPC_AutoUseFailureState", m_idsAutoFailureState);
	f.XML_Attr("NPC_AutoFlagPolys_StartAttachmentName", m_idsPolyFlagStartAttachmentName);
	f.XML_Attr("NPC_AutoFlagPolys_MarkUpwardOnly", m_bMarkNavPolysUpwardOnly);
	f.XML_Attr("NPC_AutoFlagPolys_MarkDownwardOnly", m_bMarkNavPolysDownwardOnly);
	f.XML_Element("NPC_AutoFlagPolys_EndLocalOffset", m_vPolyFlagEndLocalOffset, 0, "id");
}









TInteractiveMeshAnimation::TInteractiveMeshAnimation() : m_bInited(false), m_bPreCached(false) // FUNCTION: SHH 0x10390d80
{
}

void TInteractiveMeshAnimation::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10390df0 // The inline XML child-list helper body is missing, so VC8 omits the retail formatter frame.
{
	TProfiled::XML_Serialize(f);
	f.XML_ChildValueList("MeshAnimationName", m_dMeshAnimationName);
	if (f.XML_IsReading())
		m_dMeshAnimationHandle.SetLength(m_dMeshAnimationName.Length(), TResource<HavokAnimationAPI::THavokAnimData>());
}

void TInteractiveMeshAnimation::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10390e70
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	for (unsigned int i = 0, num = m_dMeshAnimationName.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dProfileName))
		{
			if (!m_dMeshAnimationName.At(i).IsEmpty())
				IEngine()->Res()->PreCache(m_dMeshAnimationName[i], RESOURCETYPE_SKELETON_ANIM, 0);
		}
	}
}

bool TInteractiveMeshAnimation::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // STUB: SHH 0x10390f60
{ if (m_bInited) return true;
	m_bInited = true;
	bool bRet = true;
	for (unsigned int i = 0, num = m_dMeshAnimationName.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dProfileName))
		{
			m_dMeshAnimationHandle.At(i) = IEngine()->Res()->GetResource(m_dMeshAnimationName[i], RESOURCETYPE_SKELETON_ANIM);
			IEngine()->Res()->Lock(m_dMeshAnimationHandle[i].m_pResBase, 0);
			if (!m_dMeshAnimationHandle[i].IsPtrValid())
			{ Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > MeshAnimation Error: Could not Init Animation '%s'", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_dMeshAnimationName[i].ToCharPtr())); bRet = false; }
		}
	}
	return bRet;
}
void TInteractiveMeshAnimation::Cleanup() // FUNCTION: SHH 0x103911a0
{
	ClearFlags();
	for (unsigned int i = 0; i < m_dMeshAnimationHandle.Length(); ++i)
	{
		m_dMeshAnimationHandle.At(i) = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	}
}
void TInteractiveMeshAnimation::ClearFlags() // FUNCTION: SHH 0x10391200
{
	m_bPreCached = false;
	m_bInited = false;
}







TInteractiveScriptBind::TInteractiveScriptBind() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false) // FUNCTION: SHH 0x10391220
{
}

void TInteractiveScriptBind::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10391290
{
	TProfiled::XML_Serialize(f);
	f.XML_ChildValueList("TypeName", m_dTypeName);
}



void TInteractiveScriptBind::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x103912e0
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;
	TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pGroup)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind PreCache Error: Could not find the Group for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pProfile)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind PreCache Error: Could not find the Profile for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	for (unsigned int i = 0, num = m_dTypeName.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dProfileName))
		{
			TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_dTypeName[i]);
			if (!pType)
			{
				Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind PreCache Error: Could not find the forced Type %s for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_dTypeName[i].ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
				continue;
			}
			pType->PreCache(pInteractiveMesh, bForceLoad);
		}
	}
}





bool TInteractiveScriptBind::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10391740
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool bRet = true;
	TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pGroup)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind Init Error: Could not find the Group for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return false;
	}
	TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pProfile)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind Init Error: Could not find the Profile for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return false;
	}
	for (unsigned int i = 0, num = m_dTypeName.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dProfileName))
		{
			TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_dTypeName[i]);
			if (!pType)
			{
				Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind PreCache Error: Could not find the forced Type %s for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_dTypeName[i].ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
				bRet = false;
				continue;
			}
			if (!pType->Init(pInteractiveMesh, bForceLoad))
				bRet = false;
		}
	}
	return bRet;
}







void TInteractiveScriptBind::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x10391bc0
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;
	TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pGroup)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind ScriptBind Error: Could not find the Group for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (!pProfile)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind ScriptBind Error: Could not find the Profile for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	for (unsigned int i = 0, num = m_dTypeName.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dProfileName))
		{
			TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_dTypeName[i]);
			if (!pType)
			{
				Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ForceScriptBind ScriptBind Error: Could not find the forced Type %s for mesh %s", pInteractiveMesh->m_idsType.ToCharPtr(), pInteractiveMesh->m_idsState.ToCharPtr(), m_dTypeName[i].ToCharPtr(), pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
				continue;
			}
			pType->ScriptBind(pInteractiveMesh, pBind, bForceLoad);
		}
}
void TInteractiveScriptBind::Cleanup() // FUNCTION: SHH 0x10392020
{
	ClearFlags();
}

void TInteractiveScriptBind::ClearFlags() // FUNCTION: SHH 0x10392040
{
	m_bPreCached = false;
	m_bInited = false;
}












TInteractiveMeshType::TInteractiveMeshType() : m_bInited(false), m_bPreCached(false), m_bScriptBound(false), m_bAutomaticInteraction(false), m_bShouldAlwaysTick(false), m_bHasRequirements(false), m_pRequirements(0), m_bPushOthersOutOfTheWay(true) // FUNCTION: SHH 0x10392060
{
}



void TInteractiveMeshType::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10392170
{
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_Attr("TypeName", m_idsTypeName);
	f.XML_Attr("AutomaticInteraction", m_bAutomaticInteraction);
	f.XML_Attr("ShouldAlwaysTick", m_bShouldAlwaysTick);
	f.XML_ElementList("MeshState", m_dMeshState);
	m_NPCSettings.XML_Serialize(f);
	f.XML_ElementList("MeshAnimation", m_dMeshAnimation);
	f.XML_ElementList("ForceScriptBind", m_dScriptBind);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
	f.XML_Attr("PushOthersOutOfTheWay", m_bPushOthersOutOfTheWay);
}






void TInteractiveMeshType::PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10392490
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	for (unsigned int i = 0, num = m_dMeshAnimation.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshAnimation[i].m_dProfileName))
			m_dMeshAnimation.At(i).PreCache(pInteractiveMesh, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dScriptBind.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptBind[i].m_dProfileName))
			m_dScriptBind.At(i).PreCache(pInteractiveMesh, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dMeshState.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshState[i].m_dProfileName))
			m_dMeshState.At(i).PreCache(pInteractiveMesh, bForceLoad);
	}
}



bool TInteractiveMeshType::Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad) // FUNCTION: SHH 0x10392640
{
	if (m_bInited)
		return true;
	m_bInited = true;
	bool bRet = true;
	if (pInteractiveMesh->m_pProfile->m_idsDefaultType.IsEmpty())
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > MeshType Error: Default Type is Empty", pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	if (pInteractiveMesh->m_pProfile->m_idsDefaultState.IsEmpty())
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > MeshType Error: Default State is Empty", pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
	TInteractiveMeshType* pDefaultType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pInteractiveMesh->m_pProfile, pInteractiveMesh->m_pGroup, pInteractiveMesh->m_pProfile->m_idsDefaultType);
	if (!pDefaultType)
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > MeshType Error: Failed to find Default Type %s", pInteractiveMesh->m_pProfile->m_idsDefaultType.ToCharPtr(), pInteractiveMesh->m_pProfile->m_idsDefaultState.ToCharPtr()));
	else
	{
		TInteractiveMeshState* pDefaultState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pInteractiveMesh->m_pProfile, pDefaultType, pInteractiveMesh->m_pProfile->m_idsDefaultState);
		if (!pDefaultState)
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > MeshType Error: Failed to find Default State %s", pInteractiveMesh->m_pProfile->m_idsDefaultType.ToCharPtr(), pInteractiveMesh->m_pProfile->m_idsDefaultState.ToCharPtr()));
	}
	for (unsigned int i = 0, num = m_dMeshAnimation.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshAnimation[i].m_dProfileName))
			if (!m_dMeshAnimation[i].Init(pInteractiveMesh, bForceLoad))
				bRet = false;
	for (unsigned int i = 0, num = m_dScriptBind.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptBind[i].m_dProfileName))
			if (!m_dScriptBind[i].Init(pInteractiveMesh, bForceLoad))
				bRet = false;
	for (unsigned int i = 0, num = m_dMeshState.Length(); i < num; ++i)
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshState[i].m_dProfileName))
			if (!m_dMeshState[i].Init(pInteractiveMesh, bForceLoad))
				bRet = false;
	return bRet;
}


















void TInteractiveMeshType::ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad) // FUNCTION: SHH 0x10392ca0
{
	if (m_bScriptBound)
		return;
	m_bScriptBound = true;

	pBind->m_IMSNames.AddName(m_idsTypeName);

	for (unsigned int i = 0, num = m_dMeshState.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dMeshState[i].m_dProfileName))
			m_dMeshState.At(i).ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}

	for (unsigned int i = 0, num = m_dScriptBind.Length(); i < num; ++i)
	{
		if (bForceLoad || pInteractiveMesh->IsProfile(m_dScriptBind[i].m_dProfileName))
			m_dScriptBind.At(i).ScriptBind(pInteractiveMesh, pBind, bForceLoad);
	}
}

void TInteractiveMeshType::ClearFlags() // FUNCTION: SHH 0x10392ee0
{
	m_bInited = false;
	m_bPreCached = false;
	m_bScriptBound = false;

	for (unsigned int i = 0, num = m_dMeshAnimation.Length(); i < num; ++i)
		m_dMeshAnimation.At(i).ClearFlags();

	for (unsigned int i = 0, num = m_dScriptBind.Length(); i < num; ++i)
		m_dScriptBind.At(i).ClearFlags();

	for (unsigned int i = 0, num = m_dMeshState.Length(); i < num; ++i)
		m_dMeshState.At(i).ClearFlags();
}








TInteractiveMeshProfile::TInteractiveMeshProfile() : m_bInited(false), m_strDefaultCollisionMaterial("Default"), m_bHasRequirements(false), m_pRequirements(0) // FUNCTION: SHH 0x10392fe0
{
}

void TInteractiveMeshProfile::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103930b0
{
	TProfiled::XML_Serialize(f);
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_ChildValueList("MeshName", m_dMeshName);
	f.XML_Attr("DefaultType", m_idsDefaultType);
	f.XML_Attr("DefaultState", m_idsDefaultState);
	f.XML_Attr("DefaultCollisionMaterial", m_strDefaultCollisionMaterial);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_ChildValueList("SelectableProfile", m_dSelectableProfile);
}





bool TInteractiveMeshProfile::Init(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10393370
{
	if (m_bInited) return true;
	m_bInited = true;

	bool bResult = true;

	if (m_idsDefaultType.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > Profile Error: Default Type is Empty", pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		bResult = false;
	}
	if (m_idsDefaultState.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s > Profile Error: Default State is Empty", pInteractiveMesh->mesh.m_file.GetFile(REMOVE_EXT)));
		bResult = false;
	}

	return bResult;
}



bool TInteractiveMeshProfile::IsProfile(TIDString ProfileName) // FUNCTION: SHH 0x10393590
{
	if (ProfileName.IsEmpty())
		return true;
	else
	{
		if (m_dProfileName.Contains(ProfileName))
			return true;
	}
	return false;
}

bool TInteractiveMeshProfile::IsProfile(TArray<TIDString>& dProfileName) // FUNCTION: SHH 0x10393650
{
	if (dProfileName.Length() == 0)
		return true;
	for (unsigned int i = 0, num = dProfileName.Length(); i < num; ++i)
	{
		if (IsProfile(dProfileName[i]))
			return true;
	}
	return false;
}




TInteractiveMeshMount::TInteractiveMeshMount() : m_offset(true) // FUNCTION: SHH 0x103936e0
{
}

void TInteractiveMeshMount::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10393760
{
	TProfiled::XML_Serialize(f);
	f.XML_Attr("MountName", m_idsMountName);
	f.XML_Attr("ParentName", m_idsParentName);
	f.XML_Element("Offset", m_offset, 0, "id");
}










TInteractiveMeshGroup::TInteractiveMeshGroup() : m_bInited(false), m_bPreCached(false), m_bForceLoadAllTypeAssets(false), m_bAutomaticInteraction(false), m_bHasRequirements(false), m_pRequirements(0) // FUNCTION: SHH 0x103937d0
{
}



void TInteractiveMeshGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103938f0
{
	TCharacterClassRestrictions::XML_Serialize(f);
	f.XML_ElementList("MeshProfile", m_dMeshProfile);
	f.XML_ElementList("MeshMount", m_dMeshMount);
	f.XML_ElementList("MeshType", m_dMeshType);
	f.XML_Attr("ScriptDebugOverrideType", m_idsScriptDebugOverrideType);
	f.XML_Attr("ScriptDebugOverrideState", m_idsScriptDebugOverrideState);
	f.XML_Attr("ForceLoadAllTypeAssets", m_bForceLoadAllTypeAssets);
	f.XML_Attr("ProxyMeshName", m_strProxyMeshName);
	f.XML_Attr("AutomaticInteraction", m_bAutomaticInteraction);
	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			if (m_bHasRequirements)
			{
				m_pRequirements = new TInteractiveRequirements;
				f.XML_Element("Requirements", *m_pRequirements, 0, "id");
			}
		}
		else if (f.XML_ChildValueExists("Requirements"))
		{
			f.XML_Attr("HasRequirements", m_bHasRequirements);
			m_bHasRequirements = true;
			m_pRequirements = new TInteractiveRequirements;
			f.XML_Element("Requirements", *m_pRequirements, 0, "id");
		}
	}
	else if (m_pRequirements)
	{
		m_bHasRequirements = true;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
		m_pRequirements->XML_Serialize(f);
	}
	else
	{
		m_bHasRequirements = false;
		f.XML_Attr("HasRequirements", m_bHasRequirements);
	}
	f.XML_ChildValueList("BindCharacterSequence", m_dBindCharacterSequence);
}



void TInteractiveMeshGroup::PreCache() // FUNCTION: SHH 0x10393c10
{
	if (m_bPreCached)
		return;
	m_bPreCached = true;

	if (!m_strProxyMeshName.IsEmpty())
	{
		TFileName GATFileName(m_strProxyMeshName, LOWERCASE);

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(GATFileName, RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(GATFileName, RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(GATFileName, RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(GATFileName, RESOURCETYPE_GAT, 0);
	}
}

bool TInteractiveMeshGroup::Init(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10393d60
{
	if (m_bInited)
		return true;

	m_bInited = true;
	bool ret = true;

	for (unsigned int i = 0, num = m_dMeshType.Length(); i < num; ++i)
	{
		if (!m_dMeshType[i].Init(pInteractiveMesh, true))
			ret = false;
	}

	return ret;
}

void TInteractiveMeshGroup::ClearFlags() // FUNCTION: SHH 0x10393e50
{
	m_bInited = false;
	m_bPreCached = false;

	for (unsigned int i = 0, num = m_dMeshType.Length(); i < num; ++i)
		m_dMeshType.At(i).ClearFlags();
}




TInteractiveMeshXML::TInteractiveMeshXML() // FUNCTION: SHH 0x10393ec0
{
}

void TInteractiveMeshXML::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10393ee0
{
	f.XML_ElementList("MeshGroup", m_dMeshGroup, INT_MAX);
}








#include "StdFile.h"
#include "XMLDataLoader.hpp"
TInteractiveMeshManager::TInteractiveMeshManager() : m_pGuiManager(0), m_pIndexText(0), m_textTimer(-1.0f), m_delayText(-1.0f) // STUB: SHH 0x10393f20 (inline-budget flip on 3rd TErrorString ctor and 2nd TArray<TFileName> ctor)
{
	bool bForceGen = false;
	TFileName PathFilename("gameinfo\\interactivemesh\\*.*");
	TFileName fileName("gameinfo\\InteractiveMesh.xml");
	TFileName finalFile("gameinfo\\FinalInteractiveMesh.xmb");

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bForceGen = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bForceGen && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int binTime = 0;
			if (const TStdFileHandle* pFinalFile = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false))
			{
				binTime = StdFile::TimeAndDate(pFinalFile);
				StdFile::Close(pFinalFile);
			}
			unsigned int fileTime = 0;
			if (const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName.GetFullFilePath(), false))
			{
				fileTime = StdFile::TimeAndDate(fileHandle);
				if (fileTime > binTime)
					bForceGen = true;
				StdFile::Close(fileHandle);
			}
			if (!bForceGen)
			{
				TArray<TFileName> dSearch;
				if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
				{
					for (int i = 0; !bForceGen && i < dSearch.Length(); i++)
					{
						const TStdFileHandle* pSearchFile = StdFile::Open(ReadAccess, dSearch[i].GetFullFilePath(), false);
						if (pSearchFile)
						{
							fileTime = StdFile::TimeAndDate(pSearchFile);
							if (fileTime > binTime)
								bForceGen = true;
							StdFile::Close(pSearchFile);
						}
					}
				}
			}
		}
		if (!bForceGen && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
			if (!TXMLDataLoader::XML_Deserialize("InteractiveMesh", m_XML, finalFile, true))
			{
				Warning(WARNING_Scripting, TString("InteractiveMeshManager: Parse failed for %s file", finalFile.GetFullFilePath()));
			}
			return;
		}
	}

	IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
	if (!TXMLDataLoader::XML_Deserialize("InteractiveMesh", m_XML, fileName, false))
	{
		Warning(WARNING_Scripting, TString("InteractiveMeshManager: Parse failed for %s file", fileName.GetFullFilePath()));
	}
	TArray<TFileName> dSearch;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); i++)
		{
			IStandard->base.pIF->pRes->PreCache(dSearch[i], RESOURCETYPE_XML, 0);
			if (!TXMLDataLoader::XML_Deserialize("InteractiveMesh", m_XML, dSearch[i], false))
			{
				Warning(WARNING_Scripting, TString("InteractiveMeshManager: Parse failed for %s file", dSearch[i].GetFullFilePath()));
			}
		}
	}
	if (bForceGen)
	{
		TXMLDataLoader::XML_SerializeBinary(m_XML, finalFile);
	}
}












// GLOBAL: SHH 0x11a96148
TInteractiveMeshManager* TInteractiveMeshManager::s_pInstance;


TInteractiveMeshManager* TInteractiveMeshManager::GetSingleton() // FUNCTION: SHH 0x103946b0
{
	if (!s_pInstance)
		s_pInstance = new TInteractiveMeshManager;
	return s_pInstance;
}

#include "../IUIManager.h"
void TInteractiveMeshManager::Tick(float elapsed) // FUNCTION: SHH 0x103947a0
{
	if (m_delayText > 0.0)
	{
		m_delayText -= elapsed;
		if (m_delayText <= 0.0)
		{
			m_delayText = -1.0f;
			m_pGuiManager->TriggerText(m_idsText);
		}
	}
	else if (m_textTimer > 0.0)
	{
		m_textTimer -= elapsed;
		if (m_textTimer < 0.0)
			UntriggerText(false);
	}
}



void TInteractiveMeshManager::TriggerText(const TIDString& textTag, int* pIndex, float delay, float time) // FUNCTION: SHH 0x10394890
{
	if (!m_pGuiManager)
		return;
	if (m_textTimer > 0.0)
		return;
	if (!m_idsText.IsEmpty() && m_idsText != textTag)
	{
		m_pGuiManager->UntriggerText(m_idsText);
		m_idsText = TIDString();
	}
	if (m_pIndexText != pIndex)
	{
		if (m_idsText != textTag)
		{
			if (delay <= 0.0)
			{
				m_delayText = -1.0f;
				m_pGuiManager->TriggerText(textTag);
			}
			else
			{
				m_delayText = delay;
			}
		}
		if (m_pIndexText)
			*m_pIndexText = -1;
		if (pIndex)
			m_pIndexText = pIndex;
		m_idsText = textTag;
		m_textTimer = time;
	}
}




void TInteractiveMeshManager::UntriggerText(bool bForce) // FUNCTION: SHH 0x10394b40
{
	if (!bForce && m_textTimer > 0.0)
		return;

	if (!m_pGuiManager)
		return;

	m_pGuiManager->UntriggerText(m_idsText);

	if (m_pIndexText)
		*m_pIndexText = -1;
	m_pIndexText = 0;

	m_idsText = TIDString();
}

void TInteractiveMeshManager::EnableCharacter(int CharID, bool bEnable) // FUNCTION: SHH 0x10394c30
{
	if (bEnable)
	{
		TSList<int>::TNode* pNode = m_dDisabledCharacters.GetHead();
		while (pNode)
		{
			TSList<int>::TNode* pNext = pNode->pNext;
			if (pNode->item == CharID)
				m_dDisabledCharacters.Remove(TSList<int>::iterator(pNode));
			pNode = pNext;
		}
	}
	else
	{
		m_dDisabledCharacters.PushBack(CharID);
	}
}







bool TInteractiveMeshManager::IsCharacterDisabled(int CharID) // FUNCTION: SHH 0x10394ca0
{

	TSList<int>::TNode* pNode = m_dDisabledCharacters.GetHead();
	while (pNode)
	{
		TSList<int>::TNode* pNext = pNode->pNext;

		if (pNode->item == CharID)
			return true;
		pNode = pNext;
	}
	return false;
}




void TInteractiveMeshManager::Cleanup() // FUNCTION: SHH 0x10394740
{
	m_dDisabledCharacters.Clear();
	for (unsigned int i = 0, nGroups = m_XML.m_dMeshGroup.Length(); i < nGroups; ++i)
	{
		m_XML.m_dMeshGroup.At(i).Cleanup();
	}
}





// FUNCTION: SHH 0x103f4590 ??4TLinkedMeshMapEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103f5780 ??1TLinkedMeshMapEntry@@QAE@XZ

void TInteractiveMeshManager::GetCharacterIMSInfo(ICharacter* pCharacter, TInteractiveMeshInfo& info) // STUB: SHH 0x10394ce0 (3151/3025: 3x TVector::Set inlined from StdMathVector.h)
{
	if (!pCharacter)
		return;

	if (pCharacter->GetInteractiveMesh())
		return;

	if (!pCharacter->m_dTouching.Length())
		return;

	if (pCharacter->m_pMesh->IsAHOActive())
		return;

	if (IsCharacterDisabled(pCharacter->GetID()))
		return;

	TVector vFacing;
	vFacing.Set(pCharacter->GetAI()->GetBrain()->Get_MoveDir());
	if (vFacing.IsZero())
		return;
	vFacing.Normalize();

	TVector vForward;
	vForward.Set(pCharacter->Mtx_GetWorld().rz);
	float fCharAngle = MATan(vForward.x, vForward.z); // R36: unused local retained in retail

	for (unsigned int i = 0; i < (unsigned int)pCharacter->m_dTouching.Length(); ++i)
	{
		TOverlapData& overlap = pCharacter->m_dTouching[i];
		IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(TGO::GetObject(overlap.objectId, false));
		if (pIMS)
		{
			if (pIMS->m_imsState == IMS_STATE_INACTIVE)
				continue;

			if (pCharacter == TGO::GetPlayer() && !pIMS->m_bCanPlayerUse)
				continue;

			if (pCharacter != TGO::GetPlayer() && !pIMS->m_bCanNPCUse)
				continue;

			TAI* pAI = pCharacter->GetAI();
			if (!pIMS->CanNPCCurrentlyUseIMS(pAI))
				continue;

			if (pCharacter->IsAIControlled() && !pIMS->GetNPCSettings().m_bUseIfBlockingPath)
				continue;

			if (pCharacter->IsAIControlled())
			{
				TVector vToIMS = pIMS->Mtx_GetPosition() - pCharacter->Mtx_GetPosition();
				float fDistSQ = vToIMS.LengthSquared();
				pCharacter->GetAI()->GetOrientationPlane().ProjectVector(vToIMS, vToIMS);
				vToIMS.Normalize();

				TVector vToDest;
				vToDest.Set(TVector::ZERO);
				if (pCharacter->GetAI()->GetMovement()->IsMoving())
				{
					float fMaxDist = pCharacter->GetAI()->GetBrain()->Get_DistanceToDest();
					fMaxDist = (float)((double)fMaxDist * (double)fMaxDist);
					if (fDistSQ > fMaxDist)
						continue;
					vToDest = pCharacter->GetAI()->GetMovement()->GetMovementDest() - pCharacter->Mtx_GetPosition();
				}
				else
				{
					const TVector& vAvgVel = pCharacter->GetAverageVelocity();
					if (vAvgVel.LengthSquared() > 0.01f)
						vToDest = vAvgVel;
				}

				if (vToDest.IsNonZero())
				{
					pCharacter->GetAI()->GetOrientationPlane().ProjectVector(vToDest, vToDest);
					vToDest.Normalize();
					if ((vToIMS ^ vToDest) < pCharacter->GetAI()->GetAttributes()->Get_Nav_IMSInteractDotCompare())
						continue;
				}
			}

			for (unsigned int j = 0, numj = pIMS->m_dStateBounds.Length(); j < numj; ++j)
			{
				for (unsigned int k = 0, numk = pIMS->m_dStateBounds[j].m_dBound.Length(); k < numk; ++k)
				{
					TInteractiveMeshBound& bound = pIMS->m_dStateBounds[j].m_dBound[k];
					if (bound.m_pPhantom && bound.m_pPhantom->IsEnabled() && bound.m_pPhantom->GetID() == overlap.otherBoundIndex)
					{
						if (TGO::GetPlayer())
						{
							const TArray<TOverlapData>& dPlayerTouch = TGO::GetPlayer()->m_dTouching;
							for (unsigned int l = 0, numl = dPlayerTouch.Length(); l < numl; ++l)
							{
								const TOverlapData& playerTouch = dPlayerTouch[l];
								if (playerTouch.objectId == pIMS->GetID() && playerTouch.otherBoundIndex == bound.m_pPhantom->GetID())
									continue; // R36: empty body in retail
							}
						}

						if (pAI)
						{
							if (bound.m_pInteractiveAttachment->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
								continue;

							if (bound.m_pInteractiveAttachment->m_dAllowCharClasses.Length() &&
								!bound.m_pInteractiveAttachment->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
								continue;
						}

						float fFacingAngle = bound.m_pInteractiveAttachment->m_facingAngle;
						if (bound.m_pMeshAttachment)
						{
							float fDot = TVector(bound.m_pMeshAttachment->GetWorld().rz) ^ vFacing;
							float fRad = MACos(fDot);
							float fAngle = (float)((double)fRad * (double)57.29578f);
							if (fAngle < fFacingAngle)
							{
								TInteractiveMeshEntry& entry = info.m_dUsable.AddAndGet(TInteractiveMeshEntry());
								entry.m_pInteractiveMesh = pIMS;
								entry.m_pInteractiveBound = &pIMS->m_dStateBounds[j].m_dBound[k];
								entry.m_angle = fAngle;
							}
							else
							{
								TInteractiveMeshEntry& entry = info.m_dReady.AddAndGet(TInteractiveMeshEntry());
								entry.m_pInteractiveMesh = pIMS;
								entry.m_pInteractiveBound = &pIMS->m_dStateBounds[j].m_dBound[k];
								entry.m_angle = fAngle;
							}
						}
					}
				}
			}
		}
	}
}






















TInteractiveMeshGroup* TInteractiveMeshManager::GetMeshGroup(const TIDString& meshName) // FUNCTION: SHH 0x103958c0
{

	for (unsigned int i = 0, numi = m_XML.m_dMeshGroup.Length(); i < numi; ++i)
	{
		TInteractiveMeshGroup& group = m_XML.m_dMeshGroup.At(i);

		for (unsigned int j = 0, numj = group.m_dMeshProfile.Length(); j < numj; ++j)
		{
			TInteractiveMeshProfile& profile = group.m_dMeshProfile.At(j);

			for (unsigned int k = 0, numk = profile.m_dMeshName.Length(); k < numk; ++k)
			{
				TIDString& name = profile.m_dMeshName.At(k);

				if (name == meshName)
				{
					return &group;
				}
			}
		}
	}
	return 0;
}
TInteractiveMeshProfile* TInteractiveMeshManager::GetMeshProfile(const TIDString& meshName) // FUNCTION: SHH 0x103959c0
{

	for (unsigned int i = 0, numi = m_XML.m_dMeshGroup.Length(); i < numi; ++i)
	{
		TInteractiveMeshGroup& group = m_XML.m_dMeshGroup.At(i);

		for (unsigned int j = 0, numj = group.m_dMeshProfile.Length(); j < numj; ++j)
		{
			TInteractiveMeshProfile& profile = group.m_dMeshProfile.At(j);

			for (unsigned int k = 0, numk = profile.m_dMeshName.Length(); k < numk; ++k)
			{
				TIDString& name = profile.m_dMeshName.At(k);

				if (name == meshName)
				{
					return &profile;
				}
			}
		}
	}
	return 0;
}
TInteractiveMeshType* TInteractiveMeshManager::GetMeshType(TInteractiveMeshProfile* pProfile, TInteractiveMeshGroup* pGroup, const TIDString& typeName) // FUNCTION: SHH 0x10395ac0
{
	if (!pGroup)
		return 0;

	for (unsigned int i = 0, nTypeCount = pGroup->m_dMeshType.Length(); i < nTypeCount; ++i)
	{
		TInteractiveMeshType& type = pGroup->m_dMeshType.At(i);
		if (type.m_idsTypeName == typeName && pProfile->IsProfile(type.m_dProfileName))
			return &type;
	}
	return 0;
}



TInteractiveMeshType* TInteractiveMeshManager::GetMeshType(const TIDString& meshName, const TIDString& typeName) // FUNCTION: SHH 0x10395b60
{
	return GetMeshType(GetMeshProfile(meshName), GetMeshGroup(meshName), typeName);
}

TInteractiveMeshState* TInteractiveMeshManager::GetMeshState(TInteractiveMeshProfile* pProfile, TInteractiveMeshType* pType, const TIDString& stateName) // FUNCTION: SHH 0x10395ba0
{
	if (!pType)
		return 0;

	for (unsigned int i = 0, nStateCount = pType->m_dMeshState.Length(); i < nStateCount; ++i)
	{
		TInteractiveMeshState& state = pType->m_dMeshState.At(i);
		if (state.m_idsStateName == stateName && pProfile->IsProfile(state.m_dProfileName))
			return &state;
	}
	return 0;
}



TInteractiveMeshState* TInteractiveMeshManager::GetMeshState(const TIDString& meshName, const TIDString& typeName, const TIDString& stateName) // FUNCTION: SHH 0x10395c40
{
	return GetMeshState(GetMeshProfile(meshName), GetMeshType(meshName, typeName), stateName);
}

TInteractiveAttachment* TInteractiveMeshManager::GetMeshAttachment(TInteractiveMeshProfile* pProfile, TInteractiveMeshState* pState, const TIDString& attachmentName) // FUNCTION: SHH 0x10395c80
{
	if (!pState)
		return 0;


	for (unsigned int i = 0, num = pState->m_dMeshAttachment.Length(); i < num; ++i)
	{
		TInteractiveAttachment& attachment = pState->m_dMeshAttachment.At(i);

		for (unsigned int j = 0, count = attachment.m_dAttachmentName.Length(); j < count; ++j)
		{
			const TIDString& name = attachment.m_dAttachmentName.At(j);
			if (name == attachmentName)

				if (pProfile->IsProfile(attachment.m_dProfileName))
					return &attachment;
		}
	}
	return 0;
}

TInteractiveAttachment* TInteractiveMeshManager::GetMeshAttachment(const TIDString& meshName, const TIDString& typeName, const TIDString& stateName, const TIDString& attachmentName) // FUNCTION: SHH 0x10395d60
{
	return GetMeshAttachment(GetMeshProfile(meshName), GetMeshState(meshName, typeName, stateName), attachmentName);
}

TInteractiveMeshMount* TInteractiveMeshManager::GetMeshMount(TInteractiveMeshProfile* pProfile, TInteractiveMeshGroup* pGroup, const TIDString& mountName) // FUNCTION: SHH 0x10395da0
{
	if (!pGroup)
		return 0;

	for (unsigned int j = 0, numj = pGroup->m_dMeshMount.Length(); j < numj; ++j)
	{
		TIDString& name = pGroup->m_dMeshMount.At(j).m_idsMountName;

		if (name == mountName)
			if (pProfile->IsProfile(pGroup->m_dMeshMount[j].m_dProfileName))
				return &pGroup->m_dMeshMount.At(j);
	}
	return 0;
}

TInteractiveMeshMount* TInteractiveMeshManager::GetMeshMount(const TIDString& meshName, const TIDString& mountName) // FUNCTION: SHH 0x10395e60
{
	return GetMeshMount(GetMeshProfile(meshName), GetMeshGroup(meshName), mountName);
}







inline void TInteractiveMeshBindSystem::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Element("ScriptBindListVersion1", m_BindList, 0, "id");
}




void ANDORStrings(TArray<TString>& dBinds, TArray<TString>& dAllows) // FUNCTION: SHH 0x10395ea0
{
	if (dAllows.IsEmpty())
		return;
	TArray<TString> dTemp(dBinds);
	for (unsigned int i = 0, num = dBinds.Length(); i < num; ++i)
		dBinds[i] += TString(" & char%s", *dAllows[0]);
	for (unsigned int i = 1, num = dAllows.Length(); i < num; ++i)
	{
		for (unsigned int j = 0, numj = dTemp.Length(); j < numj; ++j)
		{
			dBinds.Add(TString("%s & char%s", *dTemp[j], *dAllows[i]));
		}
	}
}



void AddBinds(TInteractiveMeshScriptBindsXML& BindXML, TIDString& idsSequence, TArray<TString>& dBinds) // FUNCTION: SHH 0x10396080
{
	TInteractiveMeshScriptBind* pBind = BindXML.FindScriptBind(idsSequence);

	for (unsigned int i = 0, num = dBinds.Length(); i < num; ++i)

		if (!pBind->m_dBindName.Contains(dBinds[i]))
			pBind->m_dBindName.Add(dBinds.At(i));

}






void TInteractiveMeshManager::GenerateScriptBindInfoFile() // STUB: SHH 0x10396110 (we expand TArray<TString>() at dBindNames sites 2-11, retail calls all 11; frame 0x694 vs 0x6d4)
{


	TInteractiveMeshBindSystem BindSystem;
	for (unsigned int a = 0, numa = m_XML.m_dMeshGroup.Length(); a < numa; ++a)
	{
		TInteractiveMeshGroup& group = m_XML.m_dMeshGroup.At(a);
		for (unsigned int b = 0, numb = group.m_dMeshType.Length(); b < numb; ++b)
		{
			TScriptBind& bind = BindSystem.m_BindList.m_Binds.AddAndGet();
			bind.m_strBindType = "IMS";
			bind.m_strBindName = TString("ims%s", group.m_dMeshType[b].m_idsTypeName.ToCharPtr());
			bind.m_strBindString = TString(group.m_dMeshType[b].m_idsTypeName.ToCharPtr());
			bind.m_bExclude = false;
		}
	}
	TFileName ScriptBindsXMLFile("gameinfo\\ScriptBindsIMS.xml", LOWERCASE);
	TXMLDataLoader::XML_SerializeText("ScriptBindSystem", BindSystem, ScriptBindsXMLFile);
	if (IStandard->base.pIF->pStaticParams && (IStandard->base.pIF->pStaticParams->genBinaryXML || IStandard->base.pIF->pStaticParams->forceGenBinaryXML))
	{
		ScriptBindsXMLFile.SetExt("xmb");
		TXMLDataLoader::XML_SerializeBinary(BindSystem, ScriptBindsXMLFile);
	}


	TInteractiveMeshScriptBindsXML Bind;
	for (unsigned int a = 0, numa = m_XML.m_dMeshGroup.Length(); a < numa; ++a)
	{
		TInteractiveMeshGroup& group = m_XML.m_dMeshGroup.At(a);

		for (unsigned int b = 0, numb = group.m_dMeshType.Length(); b < numb; ++b)
		{
			TInteractiveMeshType& type = group.m_dMeshType.At(b);

			TString strType("ims%s", type.m_idsTypeName.ToCharPtr());


			for (unsigned int i = 0, num = group.m_dBindCharacterSequence.Length(); i < num; ++i)
			{
				TArray<TString> dBindNames;
				dBindNames.Add(strType);
				ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
				ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
				AddBinds(Bind, group.m_dBindCharacterSequence.At(i), dBindNames);
			}



			for (unsigned int i = 0, num = type.m_dBindCharacterSequence.Length(); i < num; ++i)
			{
				TArray<TString> dBindNames;
				dBindNames.Add(strType);
				ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
				ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
				AddBinds(Bind, type.m_dBindCharacterSequence.At(i), dBindNames);
			}


			for (unsigned int c = 0, numc = type.m_dMeshState.Length(); c < numc; ++c)
			{
				TInteractiveMeshState& state = type.m_dMeshState.At(c);


				for (unsigned int i = 0, num = state.m_dBindCharacterSequence.Length(); i < num; ++i)
				{
					TArray<TString> dBindNames;
					dBindNames.Add(strType);
					ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
					ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
					ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
					AddBinds(Bind, state.m_dBindCharacterSequence.At(i), dBindNames);
				}


				for (unsigned int d = 0, numd = state.m_dMeshAttachment.Length(); d < numd; ++d)
				{
					TInteractiveAttachment& attachment = state.m_dMeshAttachment.At(d);


					for (unsigned int i = 0, num = attachment.m_dBindCharacterSequence.Length(); i < num; ++i)
					{
						TArray<TString> dBindNames;
						dBindNames.Add(strType);
						ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
						ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
						ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
						AddBinds(Bind, attachment.m_dBindCharacterSequence.At(i), dBindNames);
					}



					if (!attachment.m_idsCharacterSequence.IsEmpty())
					{
						TArray<TString> dBindNames;
						dBindNames.Add(strType);
						ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
						ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
						ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
						ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
						AddBinds(Bind, attachment.m_idsCharacterSequence, dBindNames);
					}
				}


				for (unsigned int d = 0, numd = state.m_dMeshAttachment.Length(); d < numd; ++d)
				{
					TInteractiveAttachment& attachment = state.m_dMeshAttachment.At(d);
					if (attachment.m_pFailedSequence)
					{

						for (unsigned int i = 0, num = attachment.m_pFailedSequence->m_dBindCharacterSequence.Length(); i < num; ++i)
						{
							TArray<TString> dBindNames;
							dBindNames.Add(strType);
							ANDORStrings(dBindNames, attachment.m_pFailedSequence->m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
							AddBinds(Bind, attachment.m_pFailedSequence->m_dBindCharacterSequence[i], dBindNames);
						}



						if (!attachment.m_pFailedSequence->m_idsCharacterSequence.IsEmpty())
						{
							TArray<TString> dBindNames;
							dBindNames.Add(strType);
							ANDORStrings(dBindNames, attachment.m_pFailedSequence->m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
							AddBinds(Bind, attachment.m_pFailedSequence->m_idsCharacterSequence, dBindNames);
						}
					}
				}


				for (unsigned int d = 0, numd = state.m_dMeshAttachment.Length(); d < numd; ++d)
				{
					TInteractiveAttachment& attachment = state.m_dMeshAttachment.At(d);

					for (unsigned int e = 0, nume = attachment.m_dScriptOverride.Length(); e < nume; ++e)
					{
						TInteractiveScriptOverride& override = attachment.m_dScriptOverride.At(e);


						for (unsigned int i = 0, num = override.m_dBindCharacterSequence.Length(); i < num; ++i)
						{
							TArray<TString> dBindNames;
							dBindNames.Add(strType);
							ANDORStrings(dBindNames, override.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
							AddBinds(Bind, override.m_dBindCharacterSequence.At(i), dBindNames);
						}



						if (!override.m_idsCharacterSequence.IsEmpty())
						{
							TArray<TString> dBindNames;
							dBindNames.Add(strType);
							ANDORStrings(dBindNames, override.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
							ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
							AddBinds(Bind, override.m_idsCharacterSequence, dBindNames);
						}
					}
				}


				for (unsigned int d = 0, numd = state.m_dMeshAttachment.Length(); d < numd; ++d)
				{
					TInteractiveAttachment& attachment = state.m_dMeshAttachment.At(d);

					for (unsigned int e = 0, nume = attachment.m_dScriptOverride.Length(); e < nume; ++e)
					{
						TInteractiveScriptOverride& override = attachment.m_dScriptOverride.At(e);
						if (override.m_pFailedSequence)
						{

							for (unsigned int i = 0, num = override.m_pFailedSequence->m_dBindCharacterSequence.Length(); i < num; ++i)
							{
								TArray<TString> dBindNames;
								dBindNames.Add(strType);
								ANDORStrings(dBindNames, override.m_pFailedSequence->m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
								AddBinds(Bind, override.m_pFailedSequence->m_dBindCharacterSequence[i], dBindNames);
							}


							if (!override.m_pFailedSequence->m_idsCharacterSequence.IsEmpty())
							{
								TArray<TString> dBindNames;
								dBindNames.Add(strType);
								ANDORStrings(dBindNames, override.m_pFailedSequence->m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, attachment.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, state.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, type.m_dAllowCharacterClassNames);
								ANDORStrings(dBindNames, group.m_dAllowCharacterClassNames);
								AddBinds(Bind, override.m_pFailedSequence->m_idsCharacterSequence, dBindNames);
							}
						}
					}
				}
			}
		}
	}

	TFileName SequenceBindsIMSXMLFile("gameinfo\\SequenceBindsIMS.xml", LOWERCASE);
	TXMLDataLoader::XML_SerializeText("SequenceBindsIMS", Bind, SequenceBindsIMSXMLFile);
	if (IStandard->base.pIF->pStaticParams && (IStandard->base.pIF->pStaticParams->genBinaryXML || IStandard->base.pIF->pStaticParams->forceGenBinaryXML))
	{
		SequenceBindsIMSXMLFile.SetExt("xmb");
		TXMLDataLoader::XML_SerializeBinary(Bind, SequenceBindsIMSXMLFile);
	}


}









TInteractivePlayState::TInteractivePlayState() : m_state(IMS_PLAY_ERROR), m_index(-1), m_hSound(0), m_soundAttenuationRange(250000.0f), m_pFX(0), m_pChunkTemplate(0), m_pChunk(0) // FUNCTION: SHH 0x10397530
{
}














TInternalLinkedMesh::TInternalLinkedMesh() : m_animationSpeed(1.0f), m_totalAnimTime(0.0f), m_currentAnimTime(0.0f), m_tweenTicks(0.0f), m_animationTween(0.0f), m_bPlayBackward(false), m_bPlayAfterFinished(false), m_bSyncAnimToCharacter(false), m_pLinkedMesh(0) // FUNCTION: SHH 0x10397590
{
}





#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokPhantom.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokShapes.h"




TInteractiveMeshBound::TInteractiveMeshBound() : m_offset(0.0f, 0.0f, 0.0f), m_pRigid(0), m_pPhantom(0), m_pInteractiveMesh(0), m_pMeshAttachment(0), m_pInteractiveAttachment(0), m_bCanPlayerUse(true), m_bCanNPCUse(true), m_bEnableDynamicBound(false), m_bAutomaticInteraction(false) // FUNCTION: SHH 0x103976a0
{
	m_bound.m_idsType = TIDStringLiteral("None");
}


TMatrix4 TInteractiveMeshBound::GetWorld() // FUNCTION: SHH 0x10397870
{
	TMatrix4 mat = m_pMeshAttachment->GetWorld();
	if (m_offset.IsNonZero())
	{
		TVector vOffset;
		Matrix4Transform(&vOffset, &mat, &m_offset);
		mat.rl += m_offset;
	}
	return mat;
}

TInteractiveMeshBound::~TInteractiveMeshBound() // FUNCTION: SHH 0x10397950
{
}






bool TInteractiveMeshBound::Init(TInteractiveAttachment* pInteractiveAttachment, TGMAttachment* pMeshAttachment, IInteractiveMesh* pInteractiveMesh, const TIDString& stateName, const TIDString& attName) // FUNCTION: SHH 0x10397a30
{

	m_idsStateName = stateName;
	m_idsAttachmentName = attName;







	m_pInteractiveAttachment = pInteractiveAttachment;
	m_pMeshAttachment = pMeshAttachment;
	m_pInteractiveMesh = pInteractiveMesh;

	m_bound = pInteractiveAttachment->m_bound;
	m_offset = pInteractiveAttachment->m_offset;
	m_idsAlignmentMode = pInteractiveAttachment->m_idsAlignmentMode;
	m_bEnableDynamicBound = pInteractiveAttachment->m_bEnableDynamicBound;

	TArray<TInteractiveAttachmentOverrideBound>& dOverride = m_pInteractiveMesh->m_dAttachmentOverrideBound;
	for (unsigned int i = 0, numi = dOverride.Length(); i < numi; ++i)
	{
		TInteractiveAttachmentOverrideBound& override = dOverride.At(i);
		if (override.m_idsStateName == TIDStringLiteral("Any") || override.m_idsStateName == stateName)
		{
			if (override.m_idsAttachmentName == TIDStringLiteral("Any") || override.m_idsAttachmentName == attName)
			{
				if (override.m_bRadius)
				{
					m_bound.m_cylinder.m_radius = override.m_radius;
					m_bound.m_sphere.m_radius = override.m_radius;
				}
				if (override.m_bWidth)
					m_bound.m_box.m_width = override.m_width;
				if (override.m_bLength)
					m_bound.m_box.m_length = override.m_length;
				if (override.m_bHeight)
				{
					m_bound.m_box.m_height = override.m_height;
					m_bound.m_cylinder.m_height = override.m_height;
				}
				if (override.m_bOffset)
					m_offset = override.m_offset;
				m_bCanPlayerUse = override.m_bCanPlayerUse;
				m_bCanNPCUse = override.m_bCanNPCUse;
				m_bAutomaticInteraction = override.m_bAutomaticInteraction;
				if (override.m_bAlignment)
					m_idsAlignmentMode = override.m_idsAlignmentMode;
				if (override.m_bDynamicBound)
					m_bEnableDynamicBound = override.m_bEnableDynamicBound;
			}
		}
	}

	m_dOnTouchNotEquipedText = pInteractiveAttachment->m_dOnTouchNotEquipedText;
	m_dOnTouchMissingRequirementText = pInteractiveAttachment->m_dOnTouchMissingRequirementText;
	m_dOnTouchText = pInteractiveAttachment->m_dOnTouchText;
	m_delayOnTouchText = pInteractiveAttachment->m_delayOnTouchText;
	m_dOnTouchHasRequirementText = pInteractiveAttachment->m_dOnTouchHasRequirementText;
	m_delayOnTouchText = pInteractiveAttachment->m_delayOnTouchText; // R36: the original copies the touch delay again here, not m_delayOnTouchHasRequirementText
	m_dOnSuccessText = pInteractiveAttachment->m_dOnSuccessText;
	m_onSuccessTextTime = pInteractiveAttachment->m_onSuccessTextTime;
	m_dOnFailedText = pInteractiveAttachment->m_dOnFailedText;
	m_onFailedTextTime = pInteractiveAttachment->m_onFailedTextTime;
	m_dOnFailedMissingRequirementText = pInteractiveAttachment->m_dOnFailedMissingRequirementText;
	m_onFailedMissingRequirementTextTime = pInteractiveAttachment->m_onFailedMissingRequirementTextTime;
	m_dOnFailedNotEquipedText = pInteractiveAttachment->m_dOnFailedNotEquipedText;
	m_onFailedNotEquipedTextTime = pInteractiveAttachment->m_onFailedNotEquipedTextTime;

	TArray<TInteractiveAttachmentOverrideFeedback>& dOverrideFeedback = m_pInteractiveMesh->m_dAttachmentOverrideFeedback;
	for (unsigned int i = 0, numi = dOverrideFeedback.Length(); i < numi; ++i)
	{
		TInteractiveAttachmentOverrideFeedback& feedback = dOverrideFeedback.At(i);
		if (feedback.m_idsStateName == TIDStringLiteral("Any") || feedback.m_idsStateName == stateName)
		{
			if (feedback.m_idsAttachmentName == TIDStringLiteral("Any") || feedback.m_idsAttachmentName == attName)
			{
				if (feedback.m_bOnTouchNotEquipedText)
				{
					m_dOnTouchNotEquipedText.Clear();
					m_dOnTouchNotEquipedText = feedback.m_dOnTouchNotEquipedText;
					m_delayOnTouchNotEquipedText = feedback.m_delayOnTouchNotEquipedText;
				}
				if (feedback.m_bOnTouchMissingRequirementText)
				{
					m_dOnTouchMissingRequirementText.Clear();
					m_dOnTouchMissingRequirementText = feedback.m_dOnTouchMissingRequirementText;
					m_delayOnTouchMissingRequirementText = feedback.m_delayOnTouchMissingRequirementText;
				}
				if (feedback.m_bOnTouchText)
				{
					m_dOnTouchText.Clear();
					m_dOnTouchText = feedback.m_dOnTouchText;
					m_delayOnTouchText = feedback.m_delayOnTouchText;
				}
				if (feedback.m_bOnTouchHasRequirementText)
				{
					m_dOnTouchHasRequirementText.Clear();
					m_dOnTouchHasRequirementText = feedback.m_dOnTouchHasRequirementText;
					m_delayOnTouchHasRequirementText = feedback.m_delayOnTouchHasRequirementText;
				}
				if (feedback.m_bOnSuccessText)
				{
					m_dOnSuccessText.Clear();
					m_dOnSuccessText = feedback.m_dOnSuccessText;
					m_onSuccessTextTime = feedback.m_onSuccessTextTime;
				}
				if (feedback.m_bOnFailedText)
				{
					m_dOnFailedText.Clear();
					m_dOnFailedText = feedback.m_dOnFailedText;
					m_onFailedTextTime = feedback.m_onFailedTextTime;
				}
				if (feedback.m_bOnFailedMissingRequirementText)
				{
					m_dOnFailedMissingRequirementText.Clear();
					m_dOnFailedMissingRequirementText = feedback.m_dOnFailedMissingRequirementText;
					m_onFailedMissingRequirementTextTime = feedback.m_onFailedMissingRequirementTextTime;
				}
				if (feedback.m_bOnFailedNotEquipedText)
				{
					m_dOnFailedNotEquipedText.Clear();
					m_dOnFailedNotEquipedText = feedback.m_dOnFailedNotEquipedText;
					m_onFailedNotEquipedTextTime = feedback.m_onFailedNotEquipedTextTime;
				}
			}
		}
	}

	int groupIndex = IObject::GetStreamGroupIndexForObject(pInteractiveMesh);
	if (groupIndex == -1 || IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(groupIndex))
		LoadHavokObjects();
	else if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RegisterStreamingCallback(IInteractiveMesh::StreamGroupLoadCallback, pInteractiveMesh);

	return true;
}









bool TInteractiveMeshBound::LoadHavokObjects() // FUNCTION: SHH 0x10398910
{
	if (m_pPhantom || m_pRigid)
		return true;


	physics::TPhantomProps PhantomProps(PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER);

	PhantomProps.m_offset = m_pMeshAttachment->GetOffset().rl + m_offset;

	physics::TRigidBodyProps RigidProps(PHYSICS_CLASS_DYNAMICS_ONLY);

	RigidProps.m_motionType = physics::TRigidBodyProps::Keyframed;
	TVector rigidOffset = PhantomProps.m_offset;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	float playerRadius = pPlayer->GetPrimaryBoundRadius();
	float playerHeight = pPlayer->GetPrimaryBoundHeight();

	if (m_bound.m_idsType == TIDStringLiteral("Cylinder"))
	{
		physics::TCylinderProps CylinderProps(m_bound.m_cylinder.m_radius, m_bound.m_cylinder.m_height);
		m_pPhantom = physics::collision::CreatePhantom(m_pInteractiveMesh, PhantomProps, physics::CreateShape(CylinderProps));
		if (m_bEnableDynamicBound)
		{
			float radius = playerRadius;
			if (m_bound.m_cylinder.m_radius > playerRadius)
				radius = m_bound.m_cylinder.m_radius;
			float height = playerHeight * 0.5f;
			if (m_bound.m_cylinder.m_height > playerHeight * 0.5f)
				height = m_bound.m_cylinder.m_height;
			physics::TCylinderProps RigidCylinderProps(radius, height);
			m_pRigid = physics::collision::CreateRigidBody(m_pInteractiveMesh, RigidProps, physics::CreateShape(RigidCylinderProps, rigidOffset));
			m_pRigid->Enable();
		}
	}
	else if (m_bound.m_idsType == TIDStringLiteral("Sphere"))
	{
		PhantomProps.m_offset.y += m_bound.m_sphere.m_radius;
		physics::TSphereProps SphereProps(m_bound.m_sphere.m_radius);
		m_pPhantom = physics::collision::CreatePhantom(m_pInteractiveMesh, PhantomProps, physics::CreateShape(SphereProps));
		if (m_bEnableDynamicBound)
		{
			float radius = playerRadius;
			if (m_bound.m_cylinder.m_radius > playerRadius) // R36: the sphere bound tests the cylinder radius
				radius = m_bound.m_cylinder.m_radius;
			physics::TSphereProps RigidSphereProps(radius);
			rigidOffset.y += radius;
			m_pRigid = physics::collision::CreateRigidBody(m_pInteractiveMesh, RigidProps, physics::CreateShape(RigidSphereProps, rigidOffset));
			m_pRigid->Enable();
		}
	}
	else if (m_bound.m_idsType == TIDStringLiteral("Box"))
	{
		PhantomProps.m_offset.y += m_bound.m_box.m_height * 0.5f;
		physics::TBoxProps BoxProps(TVector(m_bound.m_box.m_length * 0.5f, m_bound.m_box.m_height * 0.5f, m_bound.m_box.m_width * 0.5f));
		m_pPhantom = physics::collision::CreatePhantom(m_pInteractiveMesh, PhantomProps, physics::CreateShape(BoxProps));
		if (m_bEnableDynamicBound)
		{
			float width = playerRadius;
			if (m_bound.m_box.m_width * 0.5f > playerRadius)
				width = m_bound.m_box.m_width;
			float length = playerRadius;
			if (m_bound.m_box.m_length * 0.5f > playerRadius)
				length = m_bound.m_box.m_length;
			float height = playerHeight * 0.5f;
			if (m_bound.m_box.m_height > playerHeight * 0.5f)
				height = m_bound.m_box.m_height;
			physics::TBoxProps RigidBoxProps(TVector(length * 0.5f, height * 0.5f, width * 0.5f));
			rigidOffset.y += height * 0.5f;
			m_pRigid = physics::collision::CreateRigidBody(m_pInteractiveMesh, RigidProps, physics::CreateShape(RigidBoxProps, rigidOffset));
			m_pRigid->Enable();
		}
	}
	else if (m_bound.m_idsType == TIDStringLiteral("None"))
	{
	}
	else
	{
		return false;
	}

	return true;
}











bool TInteractiveMeshBound::UnloadHavokObjects() // FUNCTION: SHH 0x10399910
{
	if (m_pRigid && m_pInteractiveMesh && m_pInteractiveMesh->m_physicsRep)
	{
		m_pInteractiveMesh->m_physicsRep->DeleteCollision(m_pRigid);
		m_pRigid = 0;
	}

	if (m_pPhantom && m_pInteractiveMesh && m_pInteractiveMesh->m_physicsRep)
	{
		m_pInteractiveMesh->m_physicsRep->DeleteCollision(m_pPhantom);
		m_pPhantom = 0;
	}

	return true;
}
void IInteractiveMesh::StreamGroupLoadCallback(int nGroupIndex, void* pData) // FUNCTION: SHH 0x10398860
{
	IInteractiveMesh* pIMS = (IInteractiveMesh*)pData;
	ASSERT(pIMS);
	if (pIMS && nGroupIndex == IObject::GetStreamGroupIndexForObject(pIMS))
	{
		if (IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(nGroupIndex))
		{
			pIMS->LoadHavokObjects();
			pIMS->DisableStateBounds();
			if (pIMS->m_imsState)
				pIMS->EnableCurrentStateBounds();
		}
		else
		{
			pIMS->DisableStateBounds();
			pIMS->UnloadHavokObjects();
		}
	}
}













bool TInteractiveMeshBound::SlayEdInit(TInteractiveAttachment* pInteractiveAttachment, TMeshAttachmentInfo::TAttachment* pMeshAttachment, IInteractiveMesh* pInteractiveMesh, const TIDString& stateName, const TIDString& attName) // FUNCTION: SHH 0x103999d0
{
	m_idsStateName = stateName;
	m_idsAttachmentName = attName;
	m_bound = pInteractiveAttachment->m_bound;
	m_offset = pInteractiveAttachment->m_offset;
	m_pInteractiveAttachment = pInteractiveAttachment;
	m_pMeshAttachment = 0;
	m_pInteractiveMesh = pInteractiveMesh;
	m_AttRot = pMeshAttachment->m_rotation;
	m_AttOffset = pMeshAttachment->m_translation;

	TArray<TInteractiveAttachmentOverrideBound>& dOverride = m_pInteractiveMesh->m_dAttachmentOverrideBound;
	for (unsigned int i = 0, numi = dOverride.Length(); i < numi; ++i)
	{
		TInteractiveAttachmentOverrideBound& override = dOverride[i];
		if (override.m_idsStateName == TIDStringLiteral("Any") || override.m_idsStateName == stateName)
		{
			if (override.m_idsAttachmentName == TIDStringLiteral("Any") || override.m_idsAttachmentName == attName)
			{
				if (override.m_bRadius)
				{
					m_bound.m_sphere.m_radius = override.m_radius;
					m_bound.m_cylinder.m_radius = override.m_radius;
				}
				if (override.m_bWidth)
					m_bound.m_box.m_width = override.m_width;
				if (override.m_bLength)
					m_bound.m_box.m_length = override.m_length;
				if (override.m_bHeight)
				{
					m_bound.m_box.m_height = override.m_height;
					m_bound.m_cylinder.m_height = override.m_height;
				}
				if (override.m_bOffset)
					m_offset = override.m_offset;
			}
		}
	}
	return true;
}





void TInteractiveMeshBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10399f50
{
	dList.Add(new TInstRenderDataAttachmentHandler(this));
}






TInteractiveItem::TInteractiveItem() // FUNCTION: SHH 0x10399fe0
{
}

void TInteractiveItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1039a050
{
	pScriptDef->Prop_AddClassList("Item Type Requirement", m_dItemType, 16, 0, IPickup::GetRTTI())->SetHelpText("Type of IPickup Item");










	if (TGO::RunningEditor())
		pScriptDef->Prop_AddDynDrpStrList("Weapon Name Requirement", m_dWeaponName, 16, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The Name of the IWeapon");
	else
		pScriptDef->Prop_AddStrList("Weapon Name Requirement", m_dWeaponName, 16, 0)->SetHelpText("The Name of the IWeapon");
	pScriptDef->Prop_AddInstPtrList("Specific Item Requirement", m_dpSpecificItem, 16, 0)->SetHelpText("Specific IPickup or IWeapon placed in the level.");
}


void TInteractiveItem::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1039a140
{
	for (unsigned int i = 0, num = m_dpSpecificItem.Length(); i < num; ++i)
		dList.Add(new TInstRenderDataLink(pThis, m_dpSpecificItem[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
}


void TInteractiveItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1039a2d0
{




	f.XML_ChildValueList("ItemType", dItemType);
	if (f.XML_IsReading())
	{
		for (unsigned int i = 0, num = dItemType.Length(); i < num; ++i)
			m_dItemType.Add(TGO::TypeIdFromString(dItemType.At(i).GetBufPtr()));
	}
	f.XML_ChildValueList("WeaponName", m_dWeaponName);
}










TInteractiveRequiredItem::TInteractiveRequiredItem() : m_bRequiredForAttempt(false), m_bCheckIfReady(false), m_bDestroyAfterSuccessfullAttempt(false), m_bDestroyAfterFailedAttempt(false), m_bRemoveRequirementAfterSuccessfullAttempt(true), m_bRemoveRequirementAfterFailedAttempt(false) // FUNCTION: SHH 0x1039a3c0
{
}

void TInteractiveRequiredItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1039a420
{
	Parent::Prop_Serialize(pScriptDef);
	pScriptDef->Prop_AddBool("Item Required For Attempt", m_bRequiredForAttempt, 0)->SetHelpText("If set the character will not attempt if he does have this item.");
	pScriptDef->Prop_AddBool("Item must be Ready to be Used", m_bCheckIfReady, 0)->SetHelpText("Will check to make sure the item is ready to be used.");
	pScriptDef->Prop_AddBool("Destroy after Successful Attempt", m_bDestroyAfterSuccessfullAttempt, 0)->SetHelpText("If set the item will be destroyed after a Sucessfull attempt.");
	pScriptDef->Prop_AddBool("Destroy after Failed Attempt", m_bDestroyAfterFailedAttempt, 0)->SetHelpText("If set the item will be destroyed after a Failed attempt.");
	pScriptDef->Prop_AddBool("Remove Requirement after Successful Attempt", m_bRemoveRequirementAfterSuccessfullAttempt, 0)->SetHelpText("If the item is destroyed after successful use and you no longer want this requirement set to true and this item will no longer be required.");
	pScriptDef->Prop_AddBool("Remove Requirement after Failed Attempt", m_bRemoveRequirementAfterFailedAttempt, 0)->SetHelpText("If the item is destroyed after failed use and you no longer want this requirment set to true and this item will no longer be required.");
}

void TInteractiveRequiredItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1039a540
{
	Parent::XML_Serialize(f);
	f.XML_Attr("ItemRequiredForAttempt", m_bRequiredForAttempt);
	f.XML_Attr("CheckIfReady", m_bCheckIfReady);
	f.XML_Attr("DestroyAfterSuccessfullAttempt", m_bDestroyAfterSuccessfullAttempt);
	f.XML_Attr("DestroyAfterFailedAttempt", m_bDestroyAfterFailedAttempt);
	f.XML_Attr("RemoveRequirementAfterSucessfullAttempt", m_bRemoveRequirementAfterSuccessfullAttempt);
	f.XML_Attr("RemoveRequirementAfterFailedAttempt", m_bRemoveRequirementAfterFailedAttempt);
}












TInteractiveRequirements::TInteractiveRequirements() : m_idsStateName(TIDStringLiteral("Any")), m_idsAttachmentName(TIDStringLiteral("Any")), m_bAutoEquipNeededItem(true), m_bEquipLastHeldItem(true), m_bPackHeldItem(false), m_bOnlyGiveToPlayer(true), m_bOnlyGiveOnce(true) // FUNCTION: SHH 0x1039a5f0
{
}




























void TInteractiveRequirements::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1039aa90
{
	m_dStateNames.Clear();
	m_dStateNames = pThis->m_dStateNames;
	m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dStateNames.Contains(m_idsStateName))
		m_idsStateName = TIDStringLiteral("Any");

	m_dAttachmentNames.Clear();
	m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	for (unsigned int i = 0, num = pThis->m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		TInteractiveMeshState& state = pThis->m_pType->m_dMeshState[i];
		if (m_idsStateName == TIDStringLiteral("Any") || m_idsStateName == state.m_idsStateName)
		{
			for (unsigned int j = 0, count = state.m_dMeshAttachment.Length(); j < count; ++j)
			{
				TInteractiveAttachment& att = state.m_dMeshAttachment[j];
				for (unsigned int k = 0, count = att.m_dAttachmentName.Length(); k < count; ++k)
				{
					TIDString& name = att.m_dAttachmentName[k];
					if (!m_dAttachmentNames.Contains(name))
						m_dAttachmentNames.Add(name);
				}
			}
		}
	}
	if (!m_dAttachmentNames.Contains(m_idsAttachmentName))
		m_idsAttachmentName = TIDStringLiteral("Any");
	if (m_idsAttachmentName == TIDStringLiteral("Any"))
		return;

	TInteractiveMeshState* pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pThis->m_pProfile, pThis->m_pType, m_idsStateName);
	if (!pState)
		return;
	TInteractiveAttachment* pAtt = TInteractiveMeshManager::GetSingleton()->GetMeshAttachment(pThis->m_pProfile, pState, m_idsAttachmentName);
	if (!pAtt)
		return;

	for (unsigned int i = 0; i < m_requiredInventoryItems.Length(); ++i)
		m_requiredInventoryItems.At(i).SlayEd_QueryDrawInfo(pThis, dList);
	for (unsigned int i = 0; i < m_dSucessItem.Length(); ++i)
		m_dSucessItem.At(i).SlayEd_QueryDrawInfo(pThis, dList);
	for (unsigned int i = 0; i < m_dFailedItem.Length(); ++i)
		m_dFailedItem.At(i).SlayEd_QueryDrawInfo(pThis, dList);
	m_heldItem.SlayEd_QueryDrawInfo(pThis, dList);
}

void TInteractiveRequirements::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1039b1f0
{
	f.XML_Attr("StateName", m_idsStateName);
	f.XML_Attr("AttachmentName", m_idsAttachmentName);
	f.XML_Attr("AutoEquipNeededItem", m_bAutoEquipNeededItem);
	f.XML_Attr("EquipLastHeldItem", m_bEquipLastHeldItem);
	f.XML_Attr("PackHeldItem", m_bPackHeldItem);
	f.XML_Element("RequiredHeldItem", m_heldItem, 0, "id");
	f.XML_ElementList("RequiredIventoryItem", m_requiredInventoryItems, INT_MAX);
	f.XML_Attr("OnlyGiveToPlayer", m_bOnlyGiveToPlayer);
	f.XML_Attr("OnlyGiveOnce", m_bOnlyGiveOnce);
	f.XML_ElementList("SuccessItem", m_dSucessItem, INT_MAX);
	f.XML_ElementList("FailedItem", m_dFailedItem, INT_MAX);
}
TInteractiveTriggerList::TInteractiveTriggerList() : m_pObject(0), m_bUntrigger(false), m_bOnce(true), m_percentage(0.0f), m_bTriggered(false) // FUNCTION: SHH 0x1039b310
{
	m_idsStateName = TIDStringLiteral("Any");
	m_idsAttachmentName = TIDStringLiteral("Any");
}
void TInteractiveTriggerList::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1039b430
{
	pScriptDef->Prop_AddInstPtr("Object", m_pObject, 0)->SetHelpText("Object to trigger or untrigger.");
	pScriptDef->Prop_AddBool("Untrigger", m_bUntrigger, 0);
	pScriptDef->Prop_AddBool("Only Once", m_bOnce, 0);
	pScriptDef->Prop_AddFlt("Percent Complete", m_percentage, 0, 0.0f, 100.0f);
	if (!m_dStateNames.Length())
	{
		m_dStateNames.Add(TIDStringLiteral("Any"));
	}
	if (!m_dAttachmentNames.Length())
	{
		m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	}
	pScriptDef->Prop_AddDataDrpIDStr("Mesh State", m_idsStateName, 0, m_dStateNames)->SetHelpText("Set what Mesh State this should be in to trigger this.");
	pScriptDef->Prop_AddDataDrpIDStr("Attachment", m_idsAttachmentName, 0, m_dAttachmentNames)->SetHelpText("Set what Attachment this should be in to trigger this.");
}





void TInteractiveRequirements::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1039a6f0
{
	if (!m_dStateNames.Length())
		m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dAttachmentNames.Length())
		m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	pScriptDef->Prop_AddDataDrpIDStr("State", m_idsStateName, 0, m_dStateNames)->SetHelpText("Select the State")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddDataDrpIDStr("Attachment", m_idsAttachmentName, 0, m_dAttachmentNames)->SetHelpText("Select the Attachment")->nSlayEdPropType = 2;



	pScriptDef->Prop_AddGrp_("Held Item", m_heldItem, 0, __FILE__, __LINE__)->SetHelpText("Item required to be held.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Pack Held Item", m_bPackHeldItem, 0)->SetHelpText("If True then the character will pack the object currently being held for the attempt");
	pScriptDef->Prop_AddBool("Auto Equip Held Item", m_bAutoEquipNeededItem, 0)->SetHelpText("If True then the character will attempt to equip the object needed to be held");
	pScriptDef->Prop_AddBool("Auto Equip Item Last", m_bEquipLastHeldItem, 0)->SetHelpText("If Set this will re equip the item the player was holding before the interaction");
	pScriptDef->Prop_AddGrpList_("Inventory Items", m_requiredInventoryItems, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Items the characters needs in his inventory.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddGrpList_("Success Items", m_dSucessItem, 0x20, 0, __FILE__, __LINE__)->SetHelpText("The Character will recieve these items on a sucessful attempt.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddGrpList_("Failed Items", m_dFailedItem, 0x20, 0, __FILE__, __LINE__)->SetHelpText("The Character will recieve these items on a failed attempt.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Only Give to Player", m_bOnlyGiveToPlayer, 0)->SetHelpText("If set the interaction will only give the items in the sucess or failed items to the player and no one else.");
	pScriptDef->Prop_AddBool("Only Give Once", m_bOnlyGiveOnce, 0)->SetHelpText("Only Give the Success/Failed items once, if set to False it will give as many times as it is used.");
}











void TInteractiveTriggerList::SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1039b5f0
{
	m_dStateNames.Clear();
	m_dStateNames = pThis->m_dStateNames;
	m_dStateNames.Add(TIDStringLiteral("Any"));
	if (!m_dStateNames.Contains(m_idsStateName))
		m_idsStateName = TIDStringLiteral("Any");

	m_dAttachmentNames.Clear();
	m_dAttachmentNames.Add(TIDStringLiteral("Any"));
	for (unsigned int i = 0, num = pThis->m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		TInteractiveMeshState& state = pThis->m_pType->m_dMeshState[i];
		if (m_idsStateName == TIDStringLiteral("Any") || m_idsStateName == state.m_idsStateName)
		{
			for (unsigned int j = 0, count = state.m_dMeshAttachment.Length(); j < count; ++j)
			{
				TInteractiveAttachment& att = state.m_dMeshAttachment[j];
				for (unsigned int k = 0, count = att.m_dAttachmentName.Length(); k < count; ++k)
				{
					TIDString& name = att.m_dAttachmentName[k];
					if (!m_dAttachmentNames.Contains(name))
						m_dAttachmentNames.Add(name);
				}
			}
		}
	}

	if (m_pObject)
	{
		if (m_bUntrigger)
			dList.Add(new TInstRenderDataLink(pThis, m_pObject, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
		else
			dList.Add(new TInstRenderDataLink(pThis, m_pObject, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	if (!m_dAttachmentNames.Contains(m_idsAttachmentName))
		m_idsAttachmentName = TIDStringLiteral("Any");
	if (m_idsAttachmentName == TIDStringLiteral("Any"))
		return;

	TInteractiveMeshState* pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pThis->m_pProfile, pThis->m_pType, m_idsStateName);
	if (!pState)
		return;
	TInteractiveAttachment* pAtt = TInteractiveMeshManager::GetSingleton()->GetMeshAttachment(pThis->m_pProfile, pState, m_idsAttachmentName); // R36: unused local in retail
	(void)pAtt;
}








bool TInteractiveTriggerList::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1039bf40
{
	if (aArchive.IsReading())
	{

		bool bDontTriggerAgain;
		aArchive << bDontTriggerAgain;
		if (bDontTriggerAgain)
			m_pObject = 0;
	}
	else
	{
		bool bDontTriggerAgain = !m_pObject;
		aArchive << bDontTriggerAgain;
	}
	return aArchive.errorMessage == 0;
}



































IInteractiveMesh::IInteractiveMesh() : m_bShowProxy(true), m_timeSinceLastUsed(0.0f), m_bShouldAlwaysTick(false),
	m_numTimesCanBeUsed(-1), m_bCanPlayerUse(true), m_bCanNPCUse(true), m_bCheckXMLRequirements(true),
	m_bHasRequirements(false), m_bShouldAttempt(true), m_lastHeldItemID(-1), m_heldItemID(-1),
	m_pGroup(0), m_pProfile(0), m_pType(0), m_pState(0), m_pInteractiveMeshBound(0),
	m_pInteractiveAttachment(0), m_pScriptOverride(0), m_pChangeState(0), m_bHasAnim(false),
	m_bForceAllTypeAssetLoad(false), m_bHasBeenUsed(false), m_bIsInSequence(false), m_imsState(IMS_STATE_ACTIVE),
	m_imsStateOnDeactivate(IMS_STATE_ACTIVE), m_pMeshAttachment(0), m_characterID(0), m_pSequence(0),
	m_bTriggerMeshOnly(false), m_bSyncToCharacter(true), m_bLoopIfNotSynced(true), m_bPlayBackward(false),
	m_objectAnimTime(0.0f), m_tweenTicks(0.0f), m_animationTween(0.0f), m_animationSpeed(1.0f),
	m_interruptionMode(1), m_bHasBeenInterrupted(false), m_bSuspendAllTriggers(false) // FUNCTION: SHH 0x1039bff0
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK40 | MANAGERFLAG_UNK80 | MANAGERFLAG_UNK4000 | MANAGERFLAG_UNK80000;
	m_myClass = PHYSICS_CLASS_KEYFRAMED;
	m_timerGroup = TIMERCAT_GAMEPLAY;
	m_bDisallowBlocking = false;
}





IInteractiveMesh::~IInteractiveMesh() // FUNCTION: SHH 0x1039cd30
{
}

void IInteractiveMesh::InitBounds() // FUNCTION: SHH 0x1039d0c0
{
	IMesh::InitBounds();

	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		int numRigidBodies = rigidBodies.Length();
		for (int i = 0; i < numRigidBodies; ++i)
		{
			rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
		}
	}
}












void IInteractiveMesh::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1039d130
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}


void IInteractiveMesh::PreCache() // FUNCTION: SHH 0x1039d150
{
	IMesh::PreCache();

	ResetMesh();

	if (!m_pProfile || !m_pGroup || !m_pType)
		return;

	m_pGroup->ClearFlags();

	m_pGroup->PreCache();

	if (m_bForceAllTypeAssetLoad || m_pGroup->m_bForceLoadAllTypeAssets)
	{
		for (unsigned int i = 0, num = m_pGroup->m_dMeshType.Length(); i < num; ++i)
			m_pGroup->m_dMeshType[i].PreCache(this, true);
	}
	else
	{
		m_pType->PreCache(this, false);
	}

}


bool IInteractiveMesh::Init() // FUNCTION: SHH 0x1039d250
{
	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->UpdateOnce();
	ResetMesh();
	if (!m_pGroup || !m_pProfile || !m_pType || !m_pState)
	{
		Warning(WARNING_Scripting, TString("InteractiveMesh< %s - %i > Completely Failed to Initialize and will be Unavailable.", mesh.m_file.GetFile(REMOVE_EXT), GetID()));
		m_imsState = IMS_STATE_INACTIVE;
		return false;
	}
	if (m_SurfaceMaterialName == "Default" && m_pProfile->m_strDefaultCollisionMaterial != "Default")
		m_SurfaceMaterialName = m_pProfile->m_strDefaultCollisionMaterial;
	if (!IMesh::Init())
		return false;
	m_pProfile->Init(this);
	m_pGroup->ClearFlags();
	if (m_bForceAllTypeAssetLoad || m_pGroup->m_bForceLoadAllTypeAssets)
	{
		if (!m_pGroup->Init(this))
			Warning(WARNING_Scripting, TString("InteractiveMesh< %s - %i > Failed to Fully Force Initialize, may fail to Change Type.", mesh.m_file.GetFile(REMOVE_EXT), GetID()));
	}
	else
	{
		if (!m_pType->Init(this, false))
			Warning(WARNING_Scripting, TString("InteractiveMesh< %s - %i > Failed to Fully Initialize.", mesh.m_file.GetFile(REMOVE_EXT), GetID()));
	}
	CreateBounds();
	m_myClass = PHYSICS_CLASS_KEYFRAMED;
	physics::InitPhysics(this, physics::TObjectParams());
	ActivatePhysics(false);
	StopAllScrollingUVs();
	ResetAllUVs();
	SetupNavMeshOccupier();
	if (m_pNavMeshBlocker)
	{
		m_pNavMeshBlocker->UpdateOnce();
		m_pNavMeshBlocker->Tick(this);
	}
	return true;
}























void IInteractiveMesh::StopAllScrollingUVs() // FUNCTION: SHH 0x1039d680
{
	for (unsigned int i = 0; i < MAX_UV_CHANNELS; ++i)
	{
		m_UVRates[i].x = 0.0f;
		m_UVRates[i].y = 0.0f;
	}
}

void IInteractiveMesh::ResetAllUVs() // FUNCTION: SHH 0x1039d6e0
{
	for (unsigned int i = 0; i < MAX_UV_CHANNELS; ++i)
	{
		m_UVS[i].x = 0.0f;
		m_UVS[i].y = 0.0f;
	}
}

void IInteractiveMesh::SetScrollingUV(float x, float y, int channel) // FUNCTION: SHH 0x1039d740
{
	if (channel < MAX_UV_CHANNELS)
	{
		m_UVS[channel].x = x;
		m_UVS[channel].y = y;
	}
}

void IInteractiveMesh::SetScrollingUVRate(float xRate, float yRate, int channel) // FUNCTION: SHH 0x1039d780
{
	if (channel < MAX_UV_CHANNELS)
	{
		m_UVRates[channel].x = xRate;
		m_UVRates[channel].y = yRate;
	}
}

#include "IMovingProp.h"
void IInteractiveMesh::InitInLevel() // FUNCTION: SHH 0x1039d7c0
{
	IObject::InitInLevel();

	for (int i = m_dLinkedMeshMap.Length() - 1; i >= 0; --i)
	{
		if (!m_dLinkedMeshMap[i].m_pIMesh)
		{
			m_dLinkedMeshMap.Remove(i);
			Warning(WARNING_LevelDesign, TString("InteractiveMesh< %s - %i > has a linked meshed that is not linked to an IMesh!!!", mesh.m_file.GetFile(REMOVE_EXT), GetID()));
		}
	}

	if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("FleshWall") && m_idsState == TIDStringLiteral("Done"))
	{
		SetState(TIDStringLiteral("Cut"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("Camocloth") && m_idsState == TIDStringLiteral("Done"))
	{
		m_bSuspendAllTriggers = true;
		SetState(TIDStringLiteral("Cut"), false, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("WeakWallTearDown") && m_idsState == TIDStringLiteral("Done"))
	{
		SetState(TIDStringLiteral("Break"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("AxeWall") && (m_idsState == TIDStringLiteral("Swing2") || m_idsState == TIDStringLiteral("Swing3") || m_idsState == TIDStringLiteral("Done")))
	{
		if (m_idsState == TIDStringLiteral("Swing2"))
		{
			SetState(TIDStringLiteral("Swing1"), true, true);
			m_characterID = TGO::GetPlayer()->GetID();
			m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
			m_bTriggerMeshOnly = true;
			AutomaticStartInteraction(true, true);
			UnsetTriggerList(m_dTriggerOnStartState);
			UnsetTriggerList(m_dTriggerOnEndState);
			UnsetTriggerList(m_dTriggerOnStart);
			UnsetTriggerList(m_dTriggerOnSucessfulStart);
			UnsetTriggerList(m_dTriggerOnFailedStart);
			UnsetTriggerList(m_dTriggerOnFinish);
			UnsetTriggerList(m_dTriggerOnSucessfulFinish);
			UnsetTriggerList(m_dTriggerOnFailedFinish);
			UnsetTriggerList(m_dTriggerOnInterruption);
			UnsetTriggerList(m_dTriggerOnInterruptionFinish);
			UnsetTriggerList(m_dTriggerOnObjectPercentage);
			UnsetTriggerList(m_dTriggerOnCharacterPercentage);
			m_objectAnimTime = m_objectAnimLength * 0.333f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.666f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.999f;
			TickState(0.061f);
		}
		else if (m_idsState == TIDStringLiteral("Swing3"))
		{
			SetState(TIDStringLiteral("Swing2"), true, true);
			m_characterID = TGO::GetPlayer()->GetID();
			m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
			m_bTriggerMeshOnly = true;
			AutomaticStartInteraction(true, true);
			UnsetTriggerList(m_dTriggerOnStartState);
			UnsetTriggerList(m_dTriggerOnEndState);
			UnsetTriggerList(m_dTriggerOnStart);
			UnsetTriggerList(m_dTriggerOnSucessfulStart);
			UnsetTriggerList(m_dTriggerOnFailedStart);
			UnsetTriggerList(m_dTriggerOnFinish);
			UnsetTriggerList(m_dTriggerOnSucessfulFinish);
			UnsetTriggerList(m_dTriggerOnFailedFinish);
			UnsetTriggerList(m_dTriggerOnInterruption);
			UnsetTriggerList(m_dTriggerOnInterruptionFinish);
			UnsetTriggerList(m_dTriggerOnObjectPercentage);
			UnsetTriggerList(m_dTriggerOnCharacterPercentage);
			m_objectAnimTime = m_objectAnimLength * 0.333f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.666f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.999f;
			TickState(0.061f);
		}
		if (m_idsState == TIDStringLiteral("Done"))
		{
			SetState(TIDStringLiteral("Swing3"), true, true);
			m_characterID = TGO::GetPlayer()->GetID();
			m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
			m_bTriggerMeshOnly = true;
			AutomaticStartInteraction(true, true);
			UnsetTriggerList(m_dTriggerOnStartState);
			UnsetTriggerList(m_dTriggerOnEndState);
			UnsetTriggerList(m_dTriggerOnStart);
			UnsetTriggerList(m_dTriggerOnSucessfulStart);
			UnsetTriggerList(m_dTriggerOnFailedStart);
			UnsetTriggerList(m_dTriggerOnFinish);
			UnsetTriggerList(m_dTriggerOnSucessfulFinish);
			UnsetTriggerList(m_dTriggerOnFailedFinish);
			UnsetTriggerList(m_dTriggerOnInterruption);
			UnsetTriggerList(m_dTriggerOnInterruptionFinish);
			UnsetTriggerList(m_dTriggerOnObjectPercentage);
			UnsetTriggerList(m_dTriggerOnCharacterPercentage);
			m_objectAnimTime = m_objectAnimLength * 0.333f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.666f;
			TickState(0.061f);
			m_objectAnimTime = m_objectAnimLength * 0.999f;
			TickState(0.061f);
		}
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("PushObject") && m_idsState == TIDStringLiteral("Done"))
	{
		SetState(TIDStringLiteral("Ready"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		if (IsProfile(TIDStringLiteral("NormalPush")))
			m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		else if (IsProfile(TIDStringLiteral("Bookcase")))
			m_automaticStartAttachment = TIDStringLiteral("BookCasePushAttachment");
		else if (IsProfile(TIDStringLiteral("MetalCagePush")))
			m_automaticStartAttachment = TIDStringLiteral("metalCagePushAttachment");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("PushBookCase") && m_idsState == TIDStringLiteral("Done"))
	{
		SetState(TIDStringLiteral("Ready"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("BookCasePushAttachment");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("ElectricLeverPull") && m_idsState == TIDStringLiteral("Done"))
	{
		SetState(TIDStringLiteral("Ready"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("NormalBookCase") && m_idsState == TIDStringLiteral("Done"))
	{
		IMovingProp* pShitButton = rtti_cast<IMovingProp>(TGO::GetObject(0x3509, false));
		if (pShitButton)
			pShitButton->Ghost();
		SetState(TIDStringLiteral("Ready"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else if (m_bHasBeenUsed && (m_pType->m_idsTypeName == TIDStringLiteral("TwoWayDoor") || m_pType->m_idsTypeName == TIDStringLiteral("TwoWayDoorPush") || m_pType->m_idsTypeName == TIDStringLiteral("OneWayDoorLeft") || m_pType->m_idsTypeName == TIDStringLiteral("OneWayDoorRight")) && (m_idsState == TIDStringLiteral("OpenRight") || m_idsState == TIDStringLiteral("OpenLeft")))
	{
		if (m_imsState != IMS_STATE_ACTIVE || m_imsState != IMS_STATE_INACTIVE) // R36: always true
			m_imsState = IMS_STATE_ACTIVE;
		SetState(TIDStringLiteral("Closed"), true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
	}
	else if (m_bHasBeenUsed && m_pType->m_idsTypeName == TIDStringLiteral("GurneyStruggle"))
	{
		SetState(TIDStringLiteral("Reload"), true, true);
		m_characterID = TGO::GetPlayer()->GetID();
		m_automaticStartAttachment = TIDStringLiteral("attachmentPoint1");
		m_bTriggerMeshOnly = true;
		AutomaticStartInteraction(true, true);
		UnsetTriggerList(m_dTriggerOnStartState);
		UnsetTriggerList(m_dTriggerOnEndState);
		UnsetTriggerList(m_dTriggerOnStart);
		UnsetTriggerList(m_dTriggerOnSucessfulStart);
		UnsetTriggerList(m_dTriggerOnFailedStart);
		UnsetTriggerList(m_dTriggerOnFinish);
		UnsetTriggerList(m_dTriggerOnSucessfulFinish);
		UnsetTriggerList(m_dTriggerOnFailedFinish);
		UnsetTriggerList(m_dTriggerOnInterruption);
		UnsetTriggerList(m_dTriggerOnInterruptionFinish);
		UnsetTriggerList(m_dTriggerOnObjectPercentage);
		UnsetTriggerList(m_dTriggerOnCharacterPercentage);
		m_objectAnimTime = m_objectAnimLength * 0.333f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.666f;
		TickState(0.061f);
		m_objectAnimTime = m_objectAnimLength * 0.999f;
		TickState(0.061f);
	}
	else
	{
		SetState(m_idsState, false, false);
		if (m_pState->m_dMeshAttachment.Length() && m_pState->m_dMeshAttachment[0].m_AnimationHandle.IsPtrValid())
		{
			m_pMesh->TweenToAnimation(0, m_pState->m_dMeshAttachment[0].m_AnimationHandle, 0.0f, 0.0f, 0.0f, -1.0f, true, 1.0f);
			m_pMesh->UpdateSlotAnimTime(0, 0.0f, false, 1.0f, 0.061f);
		}
	}

	if (m_dLinkedMeshMap.Length())
		SnapLinkedMeshes(false);

	UpdateNavmeshState(true);
}

















































































TMeshAttachmentInfo::TAttachment* GetAtt(TMeshAttachmentInfo* info, TIDString& name) // FUNCTION: SHH 0x103a1d60
{
	if (!info)
		return 0;

	for (unsigned int i = 0, num = info->m_attachmentPoints.Length(); i < num; ++i)
	{
		TMeshAttachmentInfo::TAttachment& att = info->m_attachmentPoints.At(i);
		if (att.m_name == name)
			return &att;
	}

	return 0;
}

bool IInteractiveMesh::OffsetMatrixFromMount(TInteractiveMeshMount* pMeshMount, TMatrix4& mountTM) // FUNCTION: SHH 0x103a1dd0
{
	TMatrix4 matRes;
	if (pMeshMount->m_offset != TMatrix4::IDENTITY)
	{
		Matrix4Mul(&matRes, &pMeshMount->m_offset, &mountTM);
		mountTM = matRes;
		return true;
	}
	return false;
}



bool IInteractiveMesh::GetMount(const TIDString& MountName, TMatrix4& mat) // FUNCTION: SHH 0x103a1e30
{
	TInteractiveMeshMount* pMount = TInteractiveMeshManager::GetSingleton()->GetMeshMount(m_pProfile, m_pGroup, MountName);
	if (pMount)
	{
		if (!pMount->m_idsParentName.IsEmpty())
		{
			void* pSkel = m_pMesh->GetSkelInst();
			if (pSkel)
			{
				int boneIdx = TAnimationAPI::Skel_GetBoneIndex(pSkel, pMount->m_idsParentName);
				if (boneIdx != -1)
				{
					TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pSkel, boneIdx, mat);
					OffsetMatrixFromMount(pMount, mat);
					return true;
				}
			}
			TGMAttachment* pAtt = Attachment_Get(pMount->m_idsParentName, false);
			if (pAtt)
			{
				mat = pAtt->GetWorld();
				OffsetMatrixFromMount(pMount, mat);
				return true;
			}
			if (!m_pGroup->m_strProxyMeshName.IsEmpty())
			{
				TMeshAttachmentInfo::TAttachment* pProxyAtt = GetAtt(&m_pGroup->m_proxyAttachments, pMount->m_idsParentName);
				if (pProxyAtt)
				{
					pAtt = Attachment_Get(pMount->m_idsParentName, true);
					pAtt->SetOffsetPosition(pProxyAtt->m_translation);
					pAtt->SetOffsetRotation(pProxyAtt->m_rotation);
					mat = pAtt->GetWorld();
					OffsetMatrixFromMount(pMount, mat);
					return true;
				}
			}
			ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_characterID, false));
			if (pChar)
			{
				void* pCharSkel = pChar->m_pMesh->GetSkelInst();
				if (pCharSkel)
				{
					int boneIdx = TAnimationAPI::Skel_GetBoneIndex(pCharSkel, pMount->m_idsParentName);
					if (boneIdx != -1)
					{
						TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharSkel, boneIdx, mat);
						OffsetMatrixFromMount(pMount, mat);
						return true;
					}
				}
			}
			// Original quirk (R36): dereferences pChar outside the null check above.
			TGMAttachment* pCharAtt = pChar->Attachment_Get(pMount->m_idsParentName, false);
			if (pCharAtt)
			{
				mat = pCharAtt->GetWorld();
				OffsetMatrixFromMount(pMount, mat);
				return true;
			}
		}
		mat = Mtx_GetWorld();
		OffsetMatrixFromMount(pMount, mat);
		return true;
	}
	mat = Mtx_GetWorld();
	return false;
}










void IInteractiveMesh::SnapLinkedMeshes(bool bJustContinous) // FUNCTION: SHH 0x103a22b0
{
	for (unsigned int i = 0, num = m_pState->m_dSnapLinkedMesh.Length(); i < num; ++i)
	{
		if (!bJustContinous || m_pState->m_dSnapLinkedMesh[i].m_bContinuousSnap)
		{
			for (unsigned int j = 0, numj = m_dLinkedMeshMap.Length(); j < numj; ++j)
			{
				if (m_pState->m_dSnapLinkedMesh[i].m_idsMountName == m_dLinkedMeshMap[j].m_idsMountName)
				{
					TMatrix4 mat;
					if (GetMount(m_dLinkedMeshMap[j].m_idsMountName, mat))
					{
						m_dLinkedMeshMap[j].m_pIMesh->Mtx_SetWorld(mat, true);
						m_dLinkedMeshMap[j].m_bNeedsTick = true;
					}
				}
			}
		}
	}
}


void IInteractiveMesh::ActivatePhysics(bool bEnable) // FUNCTION: SHH 0x103a24c0
{
	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();

		int numRigidBodies = rigidBodies.Length();

		for (int i = 0; i < numRigidBodies; ++i)
		{
			if (bEnable)
			{
				rigidBodies[i]->Disable();
				rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Dynamic);
				rigidBodies[i]->Enable();
			}
			else
			{
				rigidBodies[i]->Disable();
				rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
				rigidBodies[i]->Enable();
			}
		}
	}
}












void IInteractiveMesh::SlayEd_Init() // FUNCTION: SHH 0x103a25f0
{
	Parent::SlayEd_Init();
	ResetMesh();
	if (!m_pProfile || !m_pGroup || !m_pType || !m_pState)
		return;
	CreateSlayEdBounds();
}








void IInteractiveMesh::CreateSlayEdBounds() // FUNCTION: SHH 0x103a2650
{
	for (unsigned int i = 0, numi = m_dStateBounds.Length(); i < numi; ++i)
		m_dStateBounds[i].m_dBound.Reset();
	m_dStateBounds.Reset();

	TMeshAttachmentInfo* pProxyInfo = 0;
	TMeshAttachmentInfo* pMeshInfo = 0;
	if (IEngine()->Res()->QueryResourceExists(mesh.m_file, RESOURCETYPE_GAT))
		pMeshInfo = (TMeshAttachmentInfo*)IEngine()->Res()->Lock(mesh.m_file, RESOURCETYPE_GAT, RESOURCEFLAG_SILENT);

	if (!m_pGroup->m_strProxyMeshName.IsEmpty())
	{
		TFileName proxyFile(m_pGroup->m_strProxyMeshName);
		if (!StrICmp(mesh.m_file.GetFile(REMOVE_EXT), proxyFile.GetFile(REMOVE_EXT)))
			pProxyInfo = pMeshInfo;
		else if (IEngine()->Res()->QueryResourceExists(proxyFile, RESOURCETYPE_GAT))
			pProxyInfo = (TMeshAttachmentInfo*)IEngine()->Res()->Lock(proxyFile, RESOURCETYPE_GAT, RESOURCEFLAG_SILENT);
	}

	for (unsigned int i = 0, numi = m_pType->m_dMeshState.Length(); i < numi; ++i)
	{
		TInteractiveMeshState& state = m_pType->m_dMeshState[i];
		if (!IsProfile(state.m_dProfileName))
			continue;

		TInteractiveStateBounds& stateBounds = m_dStateBounds.AddAndGet(TInteractiveStateBounds());
		stateBounds.m_idsStateName = state.m_idsStateName;
		for (unsigned int j = 0, numj = state.m_dMeshAttachment.Length(); j < numj; ++j)
		{
			TInteractiveAttachment& att = state.m_dMeshAttachment[j];
			if (!IsProfile(att.m_dProfileName))
				continue;

			for (unsigned int k = 0, numk = att.m_dAttachmentName.Length(); k < numk; ++k)
			{
				TIDString& attName = att.m_dAttachmentName[k];
				TInteractiveMeshBound& bound = stateBounds.m_dBound.AddAndGet(TInteractiveMeshBound());
				TMeshAttachmentInfo::TAttachment defaultAtt;
				TMeshAttachmentInfo::TAttachment* pAtt = 0;
				if (pMeshInfo)
				{
					pAtt = GetAtt(pMeshInfo, attName);
					if (pAtt)
						bound.SlayEdInit(&att, pAtt, this, state.m_idsStateName, attName);
					else if (pProxyInfo)
					{
						pAtt = GetAtt(pMeshInfo, attName); // R36: original tests pProxyInfo but queries pMeshInfo
						if (pAtt)
							bound.SlayEdInit(&att, pAtt, this, state.m_idsStateName, attName);
						else
							bound.SlayEdInit(&att, &defaultAtt, this, state.m_idsStateName, attName);
					}
					else
						bound.SlayEdInit(&att, &defaultAtt, this, state.m_idsStateName, attName);
				}
				else if (pProxyInfo)
				{
					pAtt = GetAtt(pProxyInfo, attName);
					if (pAtt)
						bound.SlayEdInit(&att, pAtt, this, state.m_idsStateName, attName);
					else
						bound.SlayEdInit(&att, &defaultAtt, this, state.m_idsStateName, attName);
				}
				else
					bound.SlayEdInit(&att, &defaultAtt, this, state.m_idsStateName, attName);
			}
		}
	}
}




























void IInteractiveMesh::CreateBounds() // STUB: SHH 0x103a2ea0 (3287/3314: VC8 /Ob1 inline-budget flip on implicit TInteractiveStateBounds())
{
	physics::InitPhysics(this, physics::TObjectParams());

	TInteractiveMeshManager* pMan = TInteractiveMeshManager::GetSingleton();
	for (unsigned int i = 0, num = m_dStateBounds.Length(); i < num; ++i)
	{
		for (unsigned int j = 0, numj = m_dStateBounds[i].m_dBound.Length(); j < numj; ++j)
		{
			if (pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnTouchText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnTouchNotEquipedText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnTouchMissingRequirementText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnTouchHasRequirementText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnSuccessText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnFailedText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnFailedMissingRequirementText ||
				pMan->m_pIndexText == &m_dStateBounds[i].m_dBound[j].m_indexOnFailedNotEquipedText)
				pMan->UntriggerText(true);

			if (m_dStateBounds[i].m_dBound[j].m_pPhantom)
			{
				physics::collision::DeletePhysicsEntity(m_dStateBounds[i].m_dBound[j].m_pPhantom);
				m_dStateBounds[i].m_dBound[j].m_pPhantom = 0;
			}
			if (m_dStateBounds[i].m_dBound[j].m_pRigid)
			{
				physics::collision::DeletePhysicsEntity(m_dStateBounds[i].m_dBound[j].m_pRigid);
				m_dStateBounds[i].m_dBound[j].m_pRigid = 0;
			}
		}
		m_dStateBounds[i].m_dBound.Reset();
	}
	m_dStateBounds.Reset();

	TMeshAttachmentInfo* pAttachmentInfo = 0;
	if (!m_pGroup->m_strProxyMeshName.IsEmpty())
	{
		if (m_pGroup->m_proxyAttachments.m_attachmentPoints.IsEmpty())
		{
			TFileName GatFile(m_pGroup->m_strProxyMeshName);
			GatFile.SetExt("gat");
			TXMLDataLoader::XML_Deserialize("MeshAttachmentInfo", m_pGroup->m_proxyAttachments, GatFile, true);
		}
		pAttachmentInfo = &m_pGroup->m_proxyAttachments;
	}

	for (unsigned int i = 0, numi = m_pType->m_dMeshState.Length(); i < numi; ++i)
	{
		TInteractiveMeshState& state = m_pType->m_dMeshState[i];
		if (!IsProfile(state.m_dProfileName))
			continue;

		TInteractiveStateBounds& stateBound = m_dStateBounds.AddAndGet(TInteractiveStateBounds());
		stateBound.m_idsStateName = state.m_idsStateName;
		for (unsigned int j = 0, numj = state.m_dMeshAttachment.Length(); j < numj; ++j)
		{
			TInteractiveAttachment& att = state.m_dMeshAttachment[j];
			if (!IsProfile(att.m_dProfileName))
				continue;

			for (unsigned int k = 0, numk = att.m_dAttachmentName.Length(); k < numk; ++k)
			{
				TIDString& attName = att.m_dAttachmentName[k];
				TInteractiveMeshBound& bound = stateBound.m_dBound.AddAndGet(TInteractiveMeshBound());
				TMeshAttachmentInfo::TAttachment* pProxyAtt = GetAtt(pAttachmentInfo, attName);
				TGMAttachment* pMeshAtt = Attachment_Get(attName, false);
				if (!pMeshAtt)
				{
					pMeshAtt = Attachment_Add(attName, Mtx_GetWorld());
					if (!pProxyAtt)
					{
						Warning(WARNING_Scripting, TString("IInteractiveMesh Failed to find attachments for %s.", mesh.m_file.GetFile(REMOVE_EXT)));
						pMeshAtt->SetOffsetPosition(TVector::ZERO);
						TQuat q;
						q.Identity();
						pMeshAtt->SetOffsetRotation(q);
					}
					else
					{
						pMeshAtt->SetOffsetPosition(pProxyAtt->m_translation);
						pMeshAtt->SetOffsetRotation(pProxyAtt->m_rotation);
					}
				}
				bound.Init(&att, pMeshAtt, this, state.m_idsStateName, attName);
			}
		}
	}
}


bool IInteractiveMesh::IsProfile(TIDString ProfileName) // FUNCTION: SHH 0x103a3ba0
{
	if (m_pProfile->IsProfile(ProfileName))
		return true;
	else if (m_dProfileName.Contains(ProfileName))
		return true;
	return false;
}


bool IInteractiveMesh::IsProfile(TArray<TIDString>& dProfileName) // FUNCTION: SHH 0x103a3c70
{
	if (m_pProfile->IsProfile(dProfileName))
		return true;
	else
	{
		for (unsigned int i = 0, num = dProfileName.Length(); i < num; ++i)
		{
			if (m_dProfileName.Contains(dProfileName[i]))
				return true;
		}
	}
	return false;
}


bool IInteractiveMesh::CanNPCCurrentlyUseIMS(TAI* pAI) // FUNCTION: SHH 0x103a3d00
{
	if (pAI)
	{
		if (m_pProfile->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()) ||
			m_pGroup->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()) ||
			m_pType->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()) ||
			m_pState->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
			return false;

		if (m_pProfile->m_dAllowCharClasses.Length() && !m_pProfile->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
			return false;
		if (m_pGroup->m_dAllowCharClasses.Length() && !m_pGroup->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
			return false;
		if (m_pType->m_dAllowCharClasses.Length() && !m_pType->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
			return false;
		if (m_pState->m_dAllowCharClasses.Length() && !m_pState->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
			return false;

		return true;
	}
	return false;
}








bool IInteractiveMesh::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x103a3f50
{
	Parent::SerializePersistentData(aArchive);

	m_idsType.Serialize(aArchive);
	m_idsState.Serialize(aArchive);
	aArchive << m_numTimesCanBeUsed;
	aArchive << m_bCanPlayerUse;
	aArchive << m_bCanNPCUse;
	aArchive << m_bHasBeenUsed;
	aArchive << m_imsState;






























	return aArchive.errorMessage == 0;
}
bool IInteractiveMesh::IsPlayerInInteractiveMesh() // FUNCTION: SHH 0x103a4010
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());


	if (!pCharacter)
		return false;
	return pCharacter->m_pInteractiveMesh != 0;
}
void IInteractiveMesh::ResetMesh() // FUNCTION: SHH 0x103a4050
{
	m_dTypeNames.Clear();
	m_dTypeNames.Add(TIDStringLiteral("None"));
	m_dStateNames.Clear();
	m_dStateNames.Add(TIDStringLiteral("None"));
	m_dAttachmentNames.Clear();
	m_dAttachmentNames.Add(TIDStringLiteral("Origin"));
	m_dAvailableProfileNames.Clear();
	m_dAvailableProfileNames.Add(TIDStringLiteral("None"));
	m_pType = NULL;
	m_pState = NULL;
	m_pProfile = NULL;
	m_pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(mesh.m_file.GetFile(REMOVE_EXT)));
	if (!m_pGroup)
		return;
	m_pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(mesh.m_file.GetFile(REMOVE_EXT)));
	if (!m_pProfile)
		return;

	m_dAvailableProfileNames = m_pProfile->m_dSelectableProfile;
	for (int i = m_dProfileName.Length() - 1; i > -1; --i)
	{
		if (!m_dProfileName[i].IsEmpty() && !m_dAvailableProfileNames.Contains(m_dProfileName[i]))
			m_dProfileName.Remove(i);
	}

	for (unsigned int i = 0, num = m_pGroup->m_dMeshMount.Length(); i < num; ++i)
	{
		if (IsProfile(m_pGroup->m_dMeshMount[i].m_dProfileName))
			m_dAttachmentNames.Add(m_pGroup->m_dMeshMount[i].m_idsMountName);
	}

	m_dTypeNames.Clear();
	for (unsigned int i = 0, num = m_pGroup->m_dMeshType.Length(); i < num; ++i)
	{
		if (IsProfile(m_pGroup->m_dMeshType[i].m_dProfileName))
			m_dTypeNames.Add(m_pGroup->m_dMeshType[i].m_idsTypeName);
	}
	if (m_dTypeNames.Length() == 0)
		m_dTypeNames.Add(TIDStringLiteral("None"));

	if (!m_bHasBeenUsed && !m_pGroup->m_idsScriptDebugOverrideType.IsEmpty())
		m_idsType = m_pGroup->m_idsScriptDebugOverrideType;

	m_pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(m_pProfile, m_pGroup, m_idsType);
	if (!m_pType)
	{
		m_idsType = m_pProfile->m_idsDefaultType;
		m_pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(m_pProfile, m_pGroup, m_idsType);
		if (!m_pType)
			return;
	}

	m_dStateNames.Clear();
	for (unsigned int i = 0, num = m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		if (IsProfile(m_pType->m_dMeshState[i].m_dProfileName) && m_pType->m_dMeshState[i].m_bSelectableInEditor)
			m_dStateNames.Add(m_pType->m_dMeshState[i].m_idsStateName);
	}
	if (m_dStateNames.Length() == 0)
		m_dStateNames.Add(TIDStringLiteral("None"));

	if (!m_bHasBeenUsed && !m_pGroup->m_idsScriptDebugOverrideState.IsEmpty())
		m_idsState = m_pGroup->m_idsScriptDebugOverrideState;

	m_pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(m_pProfile, m_pType, m_idsState);
	if (!m_pState)
	{
		m_idsState = m_pProfile->m_idsDefaultState;
		m_pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(m_pProfile, m_pType, m_idsState);
	}
}





















void IInteractiveMesh::DisableStateBounds() // FUNCTION: SHH 0x103a4a40
{
	for (unsigned int stateIndex = 0, numStates = m_dStateBounds.Length(); stateIndex < numStates; ++stateIndex)
	{
		for (unsigned int j = 0, nBounds = m_dStateBounds[stateIndex].m_dBound.Length(); j < nBounds; ++j)
		{
			physics::TPhantom* pPhantom = m_dStateBounds[stateIndex].m_dBound.At(j).m_pPhantom;
			if (pPhantom && pPhantom->IsEnabled())
				pPhantom->Disable();
		}
	}
}

bool IInteractiveMesh::EnableCurrentStateBounds() // FUNCTION: SHH 0x103a4b20
{
	int stateIndex = GetStateBoundIndex(m_idsState);
	if (stateIndex < 0)
		return false;

	for (unsigned int i = 0, num = m_dStateBounds[stateIndex].m_dBound.Length(); i < num; ++i)
	{
		physics::TPhantom* pPhantom = m_dStateBounds[stateIndex].m_dBound.At(i).m_pPhantom;
		if (pPhantom && !pPhantom->IsEnabled())
			pPhantom->Enable();
	}

	return true;
}

int IInteractiveMesh::GetStateBoundIndex(const TIDString& stateName) // FUNCTION: SHH 0x103a4bf0
{
	for (unsigned int i = 0, count = m_dStateBounds.Length(); i < count; ++i)
	{
		if (m_dStateBounds[i].m_idsStateName == stateName)
			return i;
	}
	return -1;
}

void IInteractiveMesh::SetAnimation(TResource<HavokAnimationAPI::THavokAnimData> AnimHandle, bool bPlayBackward, int skip, int lowFrame, int highFrame, float speed, float tween, bool bSyncToCharacter, bool bLoopIfNotSynced) // FUNCTION: SHH 0x103a4c70
{
	m_bHasAnim = false;
	if (AnimHandle.IsPtrValid())
	{
		m_bHasAnim = true;
		m_bSyncToCharacter = bSyncToCharacter;
		m_bLoopIfNotSynced = bLoopIfNotSynced;
		m_bPlayBackward = bPlayBackward;
		m_animationSpeed = speed;
		m_tweenTicks = tween * TTickTime::m_tickTime;
		m_animationTween = m_tweenTicks;
		m_objectAnimLength = TAnimationAPI::Anim_GetLength(AnimHandle);
		float lowTime = 0.0f;
		float highTime = m_objectAnimLength;
		if (lowFrame > 0)
			lowTime = lowFrame * TTickTime::m_tickTime;
		if (highFrame > 0)
			highTime = highFrame * TTickTime::m_tickTime;
		m_objectAnimLength = highTime - lowTime;
		if (m_bPlayBackward)
		{
			m_pMesh->TweenToAnimation(0, AnimHandle, tween, (float)skip, highTime, lowTime, true, 1.0f);
			m_objectAnimTime = m_objectAnimLength;
		}
		else
		{
			m_pMesh->TweenToAnimation(0, AnimHandle, tween, (float)skip, lowTime, highTime, true, 1.0f);
			m_objectAnimTime = 0.0f;
		}
	}
}






void IInteractiveMesh::SetAnimation(TIDString idsAnimName, bool bPlayBackward, int skip, int lowFrame, int highFrame, float speed, float tween, bool bSyncToCharacter, bool bLoopIfNotSynced) // FUNCTION: SHH 0x103a4e80
{
	for (unsigned int i = 0, num = m_pType->m_dMeshAnimation.Length(); i < num; ++i)
	{
		for (unsigned int j = 0, numj = m_pType->m_dMeshAnimation[i].m_dMeshAnimationName.Length(); j < numj; ++j)
		{
			if (m_pType->m_dMeshAnimation[i].m_dMeshAnimationName[j] == idsAnimName)
			{
				SetAnimation(m_pType->m_dMeshAnimation[i].m_dMeshAnimationHandle[j], bPlayBackward, skip, lowFrame, highFrame, speed, tween, bSyncToCharacter, bLoopIfNotSynced);
				i = num;
				j = numj;
			}
		}
	}
}






bool IInteractiveMesh::SetState(const TIDString& stateName, bool bSendTriggers, bool bSurpressSoundsFXChunks) { // STUB: SHH 0x103a5070 (3120/3120, 95.0%: +4B unused TArray::operator[] temp at -0x11c)
	if (!m_pGroup || !m_pType)
		return false;

	DisableStateBounds();

	if (m_dMeshStateSoundState.Length())
	{
		StopStateSounds();
		m_dMeshStateSoundState.Clear();
	}
	if (m_dMeshStateFXState.Length())
	{
		StopStateFX();
		m_dMeshStateFXState.Clear();
	}
	if (m_dMeshStateChunkState.Length())
	{
		StopStateChunks();
		m_dMeshStateChunkState.Clear();
	}


	for (unsigned int i = 0, num = m_pType->m_dMeshState.Length(); i < num; ++i)
	{
		TInteractiveMeshState& state = m_pType->m_dMeshState[i];
		if (state.m_idsStateName == stateName && IsProfile(state.m_dProfileName))
		{

			if (bSendTriggers && !m_idsState.IsEmpty())
			{
				for (unsigned int j = 0, count = m_dTriggerOnEndState.Length(); j < count; ++j)
				{
					TInteractiveTriggerList& trigger = m_dTriggerOnEndState[j];

					if (trigger.m_pObject && (trigger.m_idsStateName == TIDStringLiteral("Any") || trigger.m_idsStateName == m_idsState))
					{

						IInstancePtr<IObject> pObj = trigger.m_pObject;
						if (trigger.m_bOnce)
							trigger.m_pObject = NULL;
						if (!m_bSuspendAllTriggers)
							SendTrigger(pObj, trigger.m_bUntrigger);
					}
				}
			}




			m_pState = &state;

			m_idsState = state.m_idsStateName;


			EnableCurrentStateBounds();

			if (!bSurpressSoundsFXChunks)
			{
				for (unsigned int j = 0, count = state.m_dSound.Length(); j < count; ++j)
				{
					TInteractiveSound& sound = state.m_dSound[j];

					if (IsProfile(sound.m_dProfileName))
					{
						sound.SetPlayingState(m_dMeshStateSoundState, j);
						m_dMeshStateSoundState[m_dMeshStateSoundState.Length() - 1].m_soundAttenuationRange = m_pState->m_soundAttenuationRange;
					}
				}
				if (m_pState->m_dSound.Length())
					CheckMeshStateSounds();


				for (unsigned int j = 0, count = state.m_dFX.Length(); j < count; ++j)
				{
					TInteractiveFX& fx = state.m_dFX[j];
					if (IsProfile(fx.m_dProfileName))
						fx.SetPlayingState(m_dMeshStateFXState, j);
				}
				if (m_dMeshStateFXState.Length())
					CheckMeshStateFX();


				for (unsigned int j = 0, count = state.m_dChunk.Length(); j < count; ++j)
				{
					TInteractiveChunk& chunk = state.m_dChunk[j];
					if (IsProfile(chunk.m_dProfileName))
						chunk.SetPlayingState(m_dMeshStateChunkState, j);
				}
				if (m_dMeshStateChunkState.Length())
					CheckMeshStateChunks();
			}











			SetAnimation(m_pState->m_AnimationHandle, m_pState->m_bPlayBackward, 0, m_pState->m_lowFrame, m_pState->m_highFrame, m_pState->m_animationSpeed, m_pState->m_animationTween, false, true);


			if (bSendTriggers && !m_idsState.IsEmpty())
			{
				for (unsigned int j = 0, count = m_dTriggerOnStartState.Length(); j < count; ++j)
				{
					TInteractiveTriggerList& trigger = m_dTriggerOnStartState[j];

					if (trigger.m_pObject && (trigger.m_idsStateName == TIDStringLiteral("Any") || trigger.m_idsStateName == m_idsState))
					{

						IInstancePtr<IObject> pObj = trigger.m_pObject;
						if (trigger.m_bOnce)
							trigger.m_pObject = NULL;
						if (!m_bSuspendAllTriggers)
							SendTrigger(pObj, trigger.m_bUntrigger);
					}
				}
			}




			UpdateNavmeshState(false);

			return true;
		}
	}

	SetState(m_idsState, true, false);
	return false;
}

void IInteractiveMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x103a5ca0
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	ResetMesh();
	if (!m_pProfile || !m_pGroup || !m_pState || !m_pType)
		return;

	if (m_bShowProxy && !m_pGroup->m_strProxyMeshName.IsEmpty())
	{
		for (int i = 0, num = dList.Length(); i < num; ++i)
		{
			TInstRenderDataMesh* pMesh = rtti_cast<TInstRenderDataMesh>(dList[i]);
			if (pMesh)
			{
				delete pMesh;
				TString strEmpty;
				pMesh = new TInstRenderDataMesh(strEmpty, m_pGroup->m_strProxyMeshName, false, NULL);
				pMesh->subName = TIDStringLiteral(m_pGroup->m_strProxyMeshName.GetBufPtr());
				dList[i] = pMesh;
				i = num;
			}
		}
	}

	for (unsigned int i = 0; i < m_dAttachmentOverrideBound.Length(); ++i)
		m_dAttachmentOverrideBound[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dAttachmentOverrideFeedback.Length(); ++i)
		m_dAttachmentOverrideFeedback[i].SlayEd_QueryDrawInfo(this, dList);

	CreateSlayEdBounds();
	int stateIdx = GetStateBoundIndex(m_idsState);
	if (stateIdx > -1)
	{
		for (unsigned int i = 0, num = m_dStateBounds[stateIdx].m_dBound.Length(); i < num; ++i)
			m_dStateBounds[stateIdx].m_dBound[i].SlayEd_QueryDrawInfo(dList);
	}

	for (unsigned int i = 0; i < m_dLinkedMeshMap.Length(); ++i)
		m_dLinkedMeshMap[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dRequirements.Length(); ++i)
		m_dRequirements[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnStartState.Length(); ++i)
		m_dTriggerOnStartState[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnEndState.Length(); ++i)
		m_dTriggerOnEndState[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnStart.Length(); ++i)
		m_dTriggerOnStart[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnSucessfulStart.Length(); ++i)
		m_dTriggerOnSucessfulStart[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnFailedStart.Length(); ++i)
		m_dTriggerOnFailedStart[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnFinish.Length(); ++i)
		m_dTriggerOnFinish[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnSucessfulFinish.Length(); ++i)
		m_dTriggerOnSucessfulFinish[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnFailedFinish.Length(); ++i)
		m_dTriggerOnFailedFinish[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnInterruption.Length(); ++i)
		m_dTriggerOnInterruption[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnInterruptionFinish.Length(); ++i)
		m_dTriggerOnInterruptionFinish[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnObjectPercentage.Length(); ++i)
		m_dTriggerOnObjectPercentage[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0; i < m_dTriggerOnCharacterPercentage.Length(); ++i)
		m_dTriggerOnCharacterPercentage[i].SlayEd_QueryDrawInfo(this, dList);

	if (m_pNextIMS)
		dList.Add(new TInstRenderDataLink(this, m_pNextIMS, TRGB(0.5f, 0.5f, 0.0f), true, 1.0f, false));
}

























const char* IInteractiveMesh::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x103a6730
{
	return "interactivemesh";
}

int IInteractiveMesh::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x103a6740
{
	if (Mtx_GetWorld() != m_lastWorld)
	{
		m_lastWorld = Mtx_GetWorld();
		return Parent::SlayEd_Tick(fElapsed) | SLAYED_UPDATE_DRAW_INFO;
	}
	return Parent::SlayEd_Tick(fElapsed);
}





void IInteractiveMesh::Trigger() // FUNCTION: SHH 0x103a67b0
{
	Parent::Trigger();
	ICharacter* pChar = rtti_cast<ICharacter>((IObject*)m_pPreviousTrigger);
	if (pChar)
	{
		TVector vCharPos = pChar->Mtx_GetPosition();
		float fBestDist = 1e38f;
		int nBestIndex = -1;
		int nStateIndex = GetStateBoundIndex(m_idsState);
		if (nStateIndex < 0)
			return;
		for (unsigned int i = 0, num = m_dStateBounds[nStateIndex].m_dBound.Length(); i < num; ++i)
		{
			TVector vBoundPos = m_dStateBounds[nStateIndex].m_dBound[i].GetWorld().rl;
			TVector vDiff = vBoundPos - vCharPos;
			float fDist = vDiff.Length();
			if (fDist < fBestDist)
			{
				nBestIndex = i;
				fBestDist = fDist;
			}
		}
		StartInteraction(pChar->GetID(), -1, nStateIndex, nBestIndex, false, false);
	}
}





void IInteractiveMesh::Ghost() // FUNCTION: SHH 0x103a6a40
{
	Parent::Ghost();
	Deactivate();
	UpdateNavmeshState(false);
}

void IInteractiveMesh::UnGhost() // FUNCTION: SHH 0x103a6a70
{
	Parent::UnGhost();
	Activate();
	UpdateNavmeshState(false);
}

bool IInteractiveMesh::LoadHavokObjects() // FUNCTION: SHH 0x103a6aa0
{

	bool bSuccess = true;

	for (unsigned int stateIndex = 0, numStates = m_dStateBounds.Length(); stateIndex < numStates; ++stateIndex)
	{
		for (unsigned int j = 0, nBounds = m_dStateBounds[stateIndex].m_dBound.Length(); j < nBounds; ++j)
			if (!m_dStateBounds[stateIndex].m_dBound[j].LoadHavokObjects())
				bSuccess = false;
	}
	return bSuccess;
}

bool IInteractiveMesh::UnloadHavokObjects() // FUNCTION: SHH 0x103a6b60
{

	bool bSuccess = true;

	for (unsigned int stateIndex = 0, numStates = m_dStateBounds.Length(); stateIndex < numStates; ++stateIndex)
	{
		for (unsigned int j = 0, nBounds = m_dStateBounds[stateIndex].m_dBound.Length(); j < nBounds; ++j)
			if (!m_dStateBounds[stateIndex].m_dBound[j].UnloadHavokObjects())
				bSuccess = false;
	}
	return bSuccess;
}

void IInteractiveMesh::Activate() // FUNCTION: SHH 0x103a6c20
{
	if (m_imsState != IMS_STATE_INACTIVE)
		return;
	m_imsState = m_imsStateOnDeactivate;
	DisableStateBounds();
	EnableCurrentStateBounds();
}






void IInteractiveMesh::Deactivate() // FUNCTION: SHH 0x103a6c60
{
	if (m_imsState == IMS_STATE_INACTIVE)
		return;
	DisableStateBounds();
	StopAllSounds();
	m_imsStateOnDeactivate = m_imsState;
	m_imsState = IMS_STATE_INACTIVE;
}

































































void IInteractiveMesh::ResetState() // FUNCTION: SHH 0x103a75c0
{
	m_imsState = IMS_STATE_ACTIVE;
	m_characterID = 0;
	m_pSequence = 0;
	m_pInteractiveAttachment = 0;
	m_pScriptOverride = 0;
	m_objectAnimTime = 0.0f;
}




































void IInteractiveMesh::Prop_Serialize() // FUNCTION: SHH 0x103a6cb0
{
	IMesh::Prop_Serialize();
	if (!m_dTypeNames.Length())
		m_dTypeNames.Add(TIDStringLiteral("None"));
	if (!m_dStateNames.Length())
		m_dStateNames.Add(TIDStringLiteral("None"));
	if (!m_dAvailableProfileNames.Length())
		m_dAvailableProfileNames.Add(TIDStringLiteral("None"));




	GetClassScriptDef()->Prop_AddDataDrpIDStr("Mesh Type", m_idsType, 0, m_dTypeNames)->SetHelpText("Select the Type of mesh")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddDataDrpIDStr("Mesh State", m_idsState, 0, m_dStateNames)->SetHelpText("Select the start State of mesh")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddDataDrpIDStrList("Selectable Profile", m_dProfileName, 0x10, 0, m_dAvailableProfileNames)->SetHelpText("Add this profile to this IMS")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("ShowProxy", m_bShowProxy, 0)->SetHelpText("Render the Proxy if it has one")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Should Always Tick", m_bShouldAlwaysTick, 0)->SetHelpText("Only set this to true if this IMS MUST tick all the time.");
	GetClassScriptDef()->Prop_AddBool("Force Load All Types", m_bForceAllTypeAssetLoad, 0)->SetHelpText("Turn this to True if you want to switch this IMS's type at runtime. This forces all the assets for every Type of this IMS to be loaded. Only use this if you plan on switching Types with as this this take up memory needlessly if not used.");
	GetClassScriptDef()->Prop_AddBool("Can Player Use", m_bCanPlayerUse, 0)->SetHelpText("Can the player use this object.");
	GetClassScriptDef()->Prop_AddBool("Can NPC Use", m_bCanNPCUse, 0)->SetHelpText("Can an NPC use this object.");
	GetClassScriptDef()->Prop_AddInt("Number of Successful Uses", m_numTimesCanBeUsed, 0, INT_MIN, INT_MAX)->SetHelpText("This how many times this object can be sucessfully used. NOTE: default is -1 which mean infinite.");
	GetClassScriptDef()->Prop_AddGrpList_("Linked Meshes", m_dLinkedMeshMap, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Link meshes that should animate with this object.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Check XML Inventory Requirements", m_bCheckXMLRequirements, 0)->SetHelpText("If True This IMS will check any requirement XML has set by default. If false it will only check the inventory requirement set by the LD.");
	GetClassScriptDef()->Prop_AddGrpList_("Inventory Requirement", m_dRequirements, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Inventory requirements to use this IMS.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Override Attachment", m_dAttachmentOverrideBound, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Overrides the state bounds values to use these values.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Override Feedback", m_dAttachmentOverrideFeedback, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Overrides the state bounds feedback to use these values.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On State Start", m_dTriggerOnStartState, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on start of the specific state.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On State End", m_dTriggerOnEndState, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on the change of the specific state.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Start", m_dTriggerOnStart, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on any start.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Successful Start", m_dTriggerOnSucessfulStart, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent only on sucessfull sequence start")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Failed Start", m_dTriggerOnFailedStart, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent only on failed sequence start")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Finish", m_dTriggerOnFinish, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on any Finish")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Successful Finish", m_dTriggerOnSucessfulFinish, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent only on sucessful sequence finish")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Failed Finish", m_dTriggerOnFailedFinish, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent only on failed sequence finish")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Interruption", m_dTriggerOnInterruption, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on an interuption")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Interruption Finish", m_dTriggerOnInterruptionFinish, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on Interuption finish")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Object Anim Percentage", m_dTriggerOnObjectPercentage, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on object animations percentage")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpList_("Trigger On Character Anim Percentage", m_dTriggerOnCharacterPercentage, 0x20, 0, __FILE__, __LINE__)->SetHelpText("Sent on character animation percentage")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("Chain Next IMS", m_pNextIMS, 0)->SetHelpText("The character using the current IMS will be copied into the IInteractiveMeshTrigger this points to and then it is triggered")->nSlayEdPropType = 2;
}
#include "StdMathLineSeg.h"
bool IInteractiveMesh::ReadyToUse(ICharacter* pChar, bool& bAutoStarting, bool& bAlign, float& HorizontalDist, float& Angle, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailSequence, float FullSpeedDist, float FullSpeedAngle) // STUB: SHH 0x103a7620 // code-exact once the five-argument Matrix4Transform (X360 stdmathmatrix_x360.hpp:199) is an inline in PC/StdMathMatrix_pc.hpp and called at the m_autoNavOffset transform: retail keeps its pVector temp
{
	bHasReq = true;
	bHasFailSequence = false;
	bAutoStarting = false;
	bAlign = false;
	HorizontalDist = 0.0f;
	Angle = 0.0f;
	Controls.uc = false;
	Controls.dc = false;
	Controls.rc = false;
	Controls.lc = false;
	Controls.ctrlX = 0.0f;
	Controls.ctrlZ = 0.0f;
	Controls.ctrlSpeed = 0.0f;
	Controls.ctrlAngle = 0.0f;
	Controls.ctrlCameraX = 0.0f;
	Controls.ctrlCameraY = 0.0f;
	Controls.ctrlCameraSpeed = 0.0f;
	Controls.ctrlCameraAngle = 0.0f;
	Controls.ctrlAveSpeed = 0.0f;

	ICharacter* pPlayer = (ICharacter*)TGO::GetPlayer();

	if (m_imsState == IMS_STATE_INACTIVE)
		return false;

	if (m_imsState != IMS_STATE_ACTIVE)
		return false;

	if (pChar == pPlayer && !m_bCanPlayerUse)
		return false;

	if (pChar != pPlayer && !m_bCanNPCUse)
		return false;

	if (pChar->GetInteractiveMesh())
		return false;

	if (pChar->m_pMesh->IsAHOActive())
		return false;

	if (!pChar->m_dTouching.Length())
		return false;

	if (TInteractiveMeshManager::GetSingleton()->IsCharacterDisabled(pChar->GetID()))
		return false;

	TAI* pAI = pChar->GetAI();
	if (pAI && !CanNPCCurrentlyUseIMS(pAI))
		return false;

	TVector CHarVz = pChar->Mtx_GetWorld().rz;
	float Heading = MATan(CHarVz.x, CHarVz.z);

	for (unsigned int i = 0, numi = pChar->m_dTouching.Length(); i < numi; ++i)
	{
		TOverlapData& Overlap = pChar->m_dTouching.At(i);
		if (Overlap.objectId == id)
		{
			for (unsigned int j = 0, numj = m_dStateBounds.Length(); j < numj; ++j)
			{
				for (unsigned int k = 0, numk = m_dStateBounds[j].m_dBound.Length(); k < numk; ++k)
				{
					TInteractiveMeshBound& bound = m_dStateBounds[j].m_dBound.At(k);
					if (bound.m_pPhantom && bound.m_pPhantom->IsEnabled() && bound.m_pPhantom->GetID() == Overlap.otherBoundIndex)
					{
						if (pAI)
						{
							if (bound.m_pInteractiveAttachment->m_dDisallowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
								continue;

							if (bound.m_pInteractiveAttachment->m_dAllowCharClasses.Length() && !bound.m_pInteractiveAttachment->m_dAllowCharClasses.Contains(pAI->GetAttributes()->Get_CharClass()))
								continue;
						}

						if (pChar == pPlayer && !bound.m_bCanPlayerUse)
							continue;

						if (pChar != pPlayer && !bound.m_bCanNPCUse)
							continue;

						float facing = bound.m_pInteractiveAttachment->m_facingAngle;
						if (bound.m_pMeshAttachment)
						{
							TVector vz = bound.m_pMeshAttachment->GetWorld().rz;
							float TargetHeading = MATan(vz.x, vz.z);
							float RotDiff = Heading - TargetHeading;
							if (RotDiff > 3.14159265f)
								RotDiff -= 6.28318531f;
							else if (RotDiff < -3.14159265f)
								RotDiff += 6.28318531f;
							Angle = MAbs(RotDiff * 57.29578f);

							if (pChar != pPlayer || Angle < facing)
							{
								TMatrix4 targetMatrix;
								TVector vStart;
								TVector vEnd;
								if (bound.m_pInteractiveAttachment->m_idsAlignmentMode == TIDStringLiteral("None"))
								{
									bAlign = false;
									targetMatrix = pChar->Mtx_GetWorld();
								}
								else
								{
									bAlign = true;
									targetMatrix = bound.m_pMeshAttachment->GetWorld();
								}

								if (bound.m_pInteractiveAttachment->m_idsAlignmentMode == TIDStringLiteral("AlignToXLine"))
								{
									float dist;
									if (bound.m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Box"))
										dist = bound.m_pInteractiveAttachment->m_bound.m_box.m_width * 0.5;
									else if (bound.m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Sphere"))
										dist = bound.m_pInteractiveAttachment->m_bound.m_sphere.m_radius * 0.5;
									else
										dist = bound.m_pInteractiveAttachment->m_bound.m_cylinder.m_radius * 0.5;

									vStart = targetMatrix.rl + targetMatrix.rx * dist;
									vEnd = targetMatrix.rl + (-targetMatrix.rx) * dist;
									targetMatrix.rl = ClosestPointOnLineToPosition(vStart, vEnd, pChar->Mtx_GetPosition());
								}
								else if (bound.m_pInteractiveAttachment->m_idsAlignmentMode == TIDStringLiteral("AlignFacingBoundCenter"))
								{
									TVector p(targetMatrix.rl); // R36: copied but never read
									TVector v = pChar->Mtx_GetPosition() - targetMatrix.rl;
									v.Normalize();
									if (bound.m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Sphere"))
										v *= bound.m_pInteractiveAttachment->m_bound.m_sphere.m_radius;
									else
										v *= bound.m_pInteractiveAttachment->m_bound.m_cylinder.m_radius;
									targetMatrix.rl += v;
								}

								if (bound.m_pInteractiveAttachment->m_autoNavOffset.IsNonZero())
								{
									TVector transformed;
									Matrix4TransformList(&transformed, &targetMatrix, &bound.m_pInteractiveAttachment->m_autoNavOffset, 1, sizeof(TVector));
									targetMatrix.rl = transformed;
								}

								TVector dir = targetMatrix.rl - pChar->Mtx_GetPosition();
								dir.y = 0.0f;
								HorizontalDist = dir.Normalize();
								float PosHeading = MATan(dir.x, dir.z);
								float PosDiff = Heading - PosHeading;
								if (PosDiff > 3.14159265f)
									PosDiff -= 6.28318531f;
								else if (PosDiff < -3.14159265f)
									PosDiff += 6.28318531f;

								Controls.ctrlAngle = PosDiff * 57.29578f;
								if (HorizontalDist > FullSpeedDist)
									Controls.ctrlSpeed = 1.0f;
								else
									Controls.ctrlSpeed = HorizontalDist / FullSpeedDist;
								Controls.ctrlX = MSin(PosDiff) * Controls.ctrlSpeed;
								Controls.ctrlZ = MCos(PosDiff) * Controls.ctrlSpeed;

								Controls.ctrlCameraAngle = RotDiff * 57.29578f;
								if (MAbs(Controls.ctrlCameraAngle) > FullSpeedAngle)
									Controls.ctrlCameraSpeed = 1.0f;
								else
									Controls.ctrlCameraSpeed = MAbs(Controls.ctrlCameraAngle) / FullSpeedAngle;
								Controls.ctrlCameraX = MSin(RotDiff) * Controls.ctrlCameraSpeed;

								TInteractiveMeshManager* pMeshMan = TInteractiveMeshManager::GetSingleton();

								if (pChar == TGO::GetPlayer())
								{
									TInteractiveScriptOverride* pScriptOverride = NULL;
									for (unsigned int i = 0, numi = bound.m_pInteractiveAttachment->m_dScriptOverride.Length(); i < numi; ++i)
									{
										TInteractiveScriptOverride& Override = bound.m_pInteractiveAttachment->m_dScriptOverride[i];
										pChar->ExecuteScript(Override.m_idsScriptName, 0.0f, NULL);
										if (pChar->m_bScriptOverride)
										{
											pScriptOverride = &Override;
											pChar->m_bScriptOverride = false;
											i = numi;
										}
									}

									m_dpRequirements.Clear();
									for (unsigned int i = 0, numi = m_dRequirements.Length(); i < numi; ++i)
										m_dpRequirements.Add(&m_dRequirements.At(i));

									if (m_bCheckXMLRequirements)
									{
										if (m_pGroup->m_pRequirements)
											m_dpRequirements.Add(m_pGroup->m_pRequirements);
										if (m_pProfile->m_pRequirements)
											m_dpRequirements.Add(m_pProfile->m_pRequirements);
										if (m_pType->m_pRequirements)
											m_dpRequirements.Add(m_pType->m_pRequirements);
										if (m_pState->m_pRequirements)
											m_dpRequirements.Add(m_pState->m_pRequirements);

										if (pScriptOverride)
										{
											if (pScriptOverride->m_pRequirements)
												m_dpRequirements.Add(pScriptOverride->m_pRequirements);
										}
										else if (bound.m_pInteractiveAttachment->m_pRequirements)
											m_dpRequirements.Add(bound.m_pInteractiveAttachment->m_pRequirements);
									}

									if (m_pScriptOverride)
									{
										if (m_pScriptOverride->m_pFailedSequence)
											bHasFailSequence = true;
									}
									else if (bound.m_pInteractiveAttachment->m_pFailedSequence)
										bHasFailSequence = true;

									int tempCharID = m_characterID;
									m_characterID = pChar->GetID();
									bHasReq = m_bHasRequirements = IsRequirementsSatisfied();
									m_characterID = tempCharID;

									if (!m_bHasRequiredItems && !bound.m_dOnTouchMissingRequirementText.IsEmpty())
									{
										if (bound.m_indexOnTouchMissingRequirementText < 0)
											bound.m_indexOnTouchMissingRequirementText = TGO::RandInt(bound.m_dOnTouchMissingRequirementText.Length());
										pMeshMan->TriggerText(bound.m_dOnTouchMissingRequirementText[bound.m_indexOnTouchMissingRequirementText], &bound.m_indexOnTouchMissingRequirementText, bound.m_delayOnTouchMissingRequirementText, 0.0f);
									}
									else if (!m_bHasHeldRequirement && !bound.m_dOnTouchNotEquipedText.IsEmpty())
									{
										if (bound.m_indexOnTouchNotEquipedText < 0)
											bound.m_indexOnTouchNotEquipedText = TGO::RandInt(bound.m_dOnTouchNotEquipedText.Length());
										pMeshMan->TriggerText(bound.m_dOnTouchNotEquipedText[bound.m_indexOnTouchNotEquipedText], &bound.m_indexOnTouchNotEquipedText, bound.m_delayOnTouchNotEquipedText, 0.0f);
									}
									else if (m_bHasHeldRequirement && m_bHasRequiredItems && !m_dpRequirements.IsEmpty() && !bound.m_dOnTouchHasRequirementText.IsEmpty())
									{
										if (bound.m_indexOnTouchHasRequirementText < 0)
											bound.m_indexOnTouchHasRequirementText = TGO::RandInt(bound.m_dOnTouchHasRequirementText.Length());
										pMeshMan->TriggerText(bound.m_dOnTouchHasRequirementText[bound.m_indexOnTouchHasRequirementText], &bound.m_indexOnTouchHasRequirementText, bound.m_delayOnTouchHasRequirementText, 0.0f);
									}
									else if (!bound.m_dOnTouchText.IsEmpty())
									{
										if (bound.m_indexOnTouchText < 0)
											bound.m_indexOnTouchText = TGO::RandInt(bound.m_dOnTouchText.Length());
										pMeshMan->TriggerText(bound.m_dOnTouchText[bound.m_indexOnTouchText], &bound.m_indexOnTouchText, bound.m_delayOnTouchText, 0.0f);
									}

									if (m_pGroup->m_bAutomaticInteraction || m_pType->m_bAutomaticInteraction || m_pState->m_bAutomaticInteraction || bound.m_bAutomaticInteraction)
										bAutoStarting = true;

									return true;
								}
								else
									return true;
							}
						}
					}
				}
			}
		}
	}

	return false;
}











#include "CharacterInventory.h"

bool IInteractiveMesh::IsRequirementsSatisfied() // STUB: SHH 0x103a9760 // instructions equal; frame 0x450 vs 0x44c: ours reserves an unused slot between the Contains and IsObjectTriggerActivateReady At temps of the required-item specific loop
{
	m_bShouldAttempt = true;
	m_bHasRequiredItems = true;
	m_bHasHeldRequirement = true;
	if (m_dpRequirements.IsEmpty())
		return true;
	if (!m_characterID)
		return false;
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (!pCharacter)
		return false;

	for (int i = m_dpRequirements.Length() - 1; i > -1; --i)
	{
		TInteractiveRequirements& req = *m_dpRequirements[i];
		if ((req.m_idsStateName == TIDStringLiteral("Any") || req.m_idsStateName == m_idsState) &&
			(req.m_idsAttachmentName == TIDStringLiteral("Any") || m_pInteractiveAttachment->m_dAttachmentName.Contains(req.m_idsAttachmentName)))
		{
			TInteractiveRequiredItem& held = req.m_heldItem;
			if (!held.m_dpSpecificItem.IsEmpty() || !held.m_dItemType.IsEmpty() || !held.m_dWeaponName.IsEmpty())
			{
				for (int j = held.m_dpSpecificItem.Length() - 1; j > -1; --j)
				{
					if (!held.m_dpSpecificItem[j])
						held.m_dpSpecificItem.Remove(j);
				}
				for (int j = held.m_dItemType.Length() - 1; j > -1; --j)
				{
					if (TTypeInfoPrim() == held.m_dItemType[j])
						held.m_dItemType.Remove(j);
				}
				for (int j = held.m_dWeaponName.Length() - 1; j > -1; --j)
				{
					if (held.m_dWeaponName[j].IsEmpty())
						held.m_dWeaponName.Remove(j);
				}
				if (!held.m_dpSpecificItem.IsEmpty() || !held.m_dItemType.IsEmpty() || !held.m_dWeaponName.IsEmpty())
					m_bHasHeldRequirement = false;
			}

			for (int j = req.m_requiredInventoryItems.Length() - 1; j > -1; --j)
			{
				TInteractiveRequiredItem& item = req.m_requiredInventoryItems[j];
				if (!item.m_dpSpecificItem.IsEmpty() || !item.m_dItemType.IsEmpty() || !item.m_dWeaponName.IsEmpty())
				{
					for (int k = item.m_dpSpecificItem.Length() - 1; k > -1; --k)
					{
						if (!item.m_dpSpecificItem[k])
							item.m_dpSpecificItem.Remove(k);
					}
					for (int k = item.m_dItemType.Length() - 1; k > -1; --k)
					{
						if (TTypeInfoPrim() == item.m_dItemType[k])
							item.m_dItemType.Remove(k);
					}
					for (int k = item.m_dWeaponName.Length() - 1; k > -1; --k)
					{
						if (item.m_dWeaponName[k].IsEmpty())
							item.m_dWeaponName.Remove(j); // R36: the original removes by the outer index j
					}
					if (!item.m_dpSpecificItem.IsEmpty() || !item.m_dItemType.IsEmpty() || !item.m_dWeaponName.IsEmpty())
						m_bHasRequiredItems = false;
				}
				if (item.m_dpSpecificItem.IsEmpty() && item.m_dItemType.IsEmpty() && item.m_dWeaponName.IsEmpty())
					req.m_requiredInventoryItems.Remove(j);
			}

			if (held.m_dpSpecificItem.IsEmpty() && held.m_dItemType.IsEmpty() && held.m_dWeaponName.IsEmpty() && req.m_requiredInventoryItems.IsEmpty())
				m_dpRequirements.Remove(i);
		}
		else
			m_dpRequirements.Remove(i);
	}

	if (m_bHasHeldRequirement && m_bHasRequiredItems)
		return true;

	for (unsigned int i = 0, numi = m_dpRequirements.Length(); i < numi; ++i)
	{
		TInteractiveRequirements& req = *m_dpRequirements[i];
		if ((req.m_idsStateName == TIDStringLiteral("Any") || req.m_idsStateName == m_idsState) &&
			(req.m_idsAttachmentName == TIDStringLiteral("Any") || m_pInteractiveAttachment->m_dAttachmentName.Contains(req.m_idsAttachmentName)))
		{
			const TArray<IPickup*>& dItems = pCharacter->Inventory()->Items();
			m_heldItemID = -1;
			if (!m_bHasRequiredItems)
			{
				bool bHasAllItems = true;
				for (unsigned int j = 0, numj = req.m_requiredInventoryItems.Length(); j < numj; ++j)
				{
					TInteractiveRequiredItem& item = req.m_requiredInventoryItems[j];
					if (!item.m_dpSpecificItem.IsEmpty())
					{
						for (unsigned int k = 0, numk = item.m_dpSpecificItem.Length(); k < numk; ++k)
						{
							if (dItems.Contains(item.m_dpSpecificItem[k]))
							{
								if (item.m_bCheckIfReady)
								{
									if (item.m_dpSpecificItem[k]->IsObjectTriggerActivateReady())
										continue;
									else
									{
										bHasAllItems = false;
										if (item.m_bRequiredForAttempt)
										{
											m_bShouldAttempt = false;
											return false;
										}
										break;
									}
								}
							}
							else
							{
								if (item.m_bRequiredForAttempt)
								{
									m_bShouldAttempt = false;
									return false;
								}
								else
									bHasAllItems = false;
							}
						}
					}
					else if (!item.m_dItemType.IsEmpty())
					{
						for (unsigned int k = 0, numk = item.m_dItemType.Length(); k < numk; ++k)
						{
							bool bFound = false;
							for (unsigned int m = 0, numm = dItems.Length(); m < numm; ++m)
							{
								if (dItems[m]->IsTypeOf(item.m_dItemType[k]))
								{
									bFound = true;
									if (item.m_bCheckIfReady)
									{
										if (dItems[m]->IsObjectTriggerActivateReady())
											continue;
										else
										{
											bHasAllItems = false;
											if (item.m_bRequiredForAttempt)
											{
												m_bShouldAttempt = false;
												return false;
											}
											break;
										}
									}
								}
							}
							if (!bFound && item.m_bRequiredForAttempt)
							{
								m_bShouldAttempt = false;
								return false;
							}
							else if (!bFound)
								bHasAllItems = false;
						}
					}
					else if (!item.m_dWeaponName.IsEmpty())
					{
						for (unsigned int k = 0, numk = item.m_dWeaponName.Length(); k < numk; ++k)
						{
							bool bFound = false;
							for (unsigned int m = 0, numm = dItems.Length(); m < numm; ++m)
							{
								IWeapon* pWeapon = rtti_cast<IWeapon>(dItems[m]);
								if (pWeapon)
								{
									IWeapon* pUpgrade = rtti_cast<IWeapon>(pWeapon->m_pUpgrade);
									IWeapon* pMatch = NULL;
									if (pWeapon->m_name == item.m_dWeaponName[k])
										pMatch = pWeapon;
									else if (pUpgrade && pUpgrade->m_name == item.m_dWeaponName[k])
										pMatch = pUpgrade;
									if (pMatch)
									{
										bFound = true;
										if (item.m_bCheckIfReady)
										{
											if (pMatch->IsObjectTriggerActivateReady())
												continue;
											else
											{
												bHasAllItems = false;
												if (item.m_bRequiredForAttempt)
												{
													m_bShouldAttempt = false;
													return false;
												}
												break;
											}
										}
									}
								}
							}
							if (!bFound && item.m_bRequiredForAttempt)
							{
								m_bShouldAttempt = false;
								return false;
							}
							else if (!bFound)
								bHasAllItems = false;
						}
					}
				}
				if (bHasAllItems)
					m_bHasRequiredItems = true;
			}
			if (!m_bHasRequiredItems)
				return false;

			IPickup* pHeldItem = pCharacter->Inventory()->HeldItem();
			if (!m_bHasHeldRequirement && pHeldItem)
			{
				if (!req.m_heldItem.m_dpSpecificItem.IsEmpty())
				{
					for (unsigned int k = 0, numk = req.m_heldItem.m_dpSpecificItem.Length(); !m_bHasHeldRequirement && k < numk; ++k)
					{
						if (req.m_heldItem.m_dpSpecificItem[k] == pHeldItem)
						{
							m_heldItemID = pHeldItem->GetPickupID();
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (pHeldItem->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
					}
					if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt && !req.m_bAutoEquipNeededItem)
					{
						m_bShouldAttempt = false;
						return false;
					}
				}
				else if (!req.m_heldItem.m_dItemType.IsEmpty())
				{
					for (unsigned int k = 0, numk = req.m_heldItem.m_dItemType.Length(); !m_bHasHeldRequirement && k < numk; ++k)
					{
						if (pHeldItem->IsTypeOf(req.m_heldItem.m_dItemType[k]))
						{
							m_heldItemID = pHeldItem->GetPickupID();
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (pHeldItem->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
					}
					if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt && !req.m_bAutoEquipNeededItem)
					{
						m_bShouldAttempt = false;
						return false;
					}
				}
				else if (!req.m_heldItem.m_dWeaponName.IsEmpty())
				{
					IWeapon* pWeapon = rtti_cast<IWeapon>(pHeldItem);
					for (unsigned int k = 0, numk = req.m_heldItem.m_dWeaponName.Length(); pWeapon && !m_bHasHeldRequirement && k < numk; ++k)
					{
						IWeapon* pUpgrade = rtti_cast<IWeapon>(pWeapon->m_pUpgrade);
						IWeapon* pMatch = NULL;
						if (pWeapon->m_name == req.m_heldItem.m_dWeaponName[k])
							pMatch = pWeapon;
						else if (pUpgrade && pUpgrade->m_name == req.m_heldItem.m_dWeaponName[k])
							pMatch = pUpgrade;
						if (pMatch)
						{
							m_heldItemID = pWeapon->GetPickupID();
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (pMatch->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
					}
					if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt && !req.m_bAutoEquipNeededItem)
					{
						m_bShouldAttempt = false;
						return false;
					}
				}
			}
			if (m_bHasHeldRequirement && m_bHasRequiredItems)
				return true;

			if (!m_bHasHeldRequirement && req.m_bAutoEquipNeededItem)
			{
				if (!req.m_heldItem.m_dpSpecificItem.IsEmpty())
				{
					for (unsigned int k = 0, numk = req.m_heldItem.m_dpSpecificItem.Length(); !m_bHasHeldRequirement && k < numk; ++k)
					{
						if (dItems.Contains(req.m_heldItem.m_dpSpecificItem[k]))
						{
							m_heldItemID = req.m_heldItem.m_dpSpecificItem[k]->GetPickupID();
							if (pHeldItem)
								m_lastHeldItemID = pHeldItem->GetPickupID();
							else
								m_lastHeldItemID = 0;
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (req.m_heldItem.m_dpSpecificItem[k]->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
					}
					if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt)
					{
						m_bShouldAttempt = false;
						return false;
					}
				}
				else if (!req.m_heldItem.m_dItemType.IsEmpty())
				{
					for (unsigned int k = 0, numk = req.m_heldItem.m_dItemType.Length(); !m_bHasHeldRequirement && k < numk; ++k)
					{
						bool bFound = false;
						IPickup* pPickup = NULL;
						for (unsigned int m = 0, numm = dItems.Length(); !bFound && m < numm; ++i) // R36: the original steps i, not m
						{
							pPickup = dItems[m];
							if (pPickup->IsTypeOf(req.m_heldItem.m_dItemType[k]))
								bFound = true;
						}
						if (bFound)
						{
							m_heldItemID = pPickup->GetPickupID();
							if (pHeldItem)
								m_lastHeldItemID = pHeldItem->GetPickupID();
							else
								m_lastHeldItemID = 0;
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (dItems[i]->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
						if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt)
						{
							m_bShouldAttempt = false;
							return false;
						}
					}
				}
				else if (!req.m_heldItem.m_dWeaponName.IsEmpty())
				{
					for (unsigned int k = 0, numk = req.m_heldItem.m_dWeaponName.Length(); !m_bHasHeldRequirement && k < numk; ++k)
					{
						bool bFound = false;
						IWeapon* pMatch = NULL;
						for (unsigned int m = 0, numm = dItems.Length(); !bFound && m < numm; ++m)
						{
							IWeapon* pWeapon = rtti_cast<IWeapon>(dItems[m]);
							if (pWeapon)
							{
								IWeapon* pUpgrade = rtti_cast<IWeapon>(pWeapon->m_pUpgrade);
								if (pWeapon->m_name == req.m_heldItem.m_dWeaponName[k])
									pMatch = pWeapon;
								else if (pUpgrade && pUpgrade->m_name == req.m_heldItem.m_dWeaponName[k])
									pMatch = pUpgrade;
								if (pMatch)
									bFound = true;
							}
						}
						if (bFound)
						{
							m_heldItemID = pMatch->GetPickupID();
							if (pHeldItem)
								m_lastHeldItemID = pHeldItem->GetPickupID();
							else
								m_lastHeldItemID = 0;
							if (req.m_heldItem.m_bCheckIfReady)
							{
								if (pMatch->IsObjectTriggerActivateReady())
									m_bHasHeldRequirement = true;
							}
							else
								m_bHasHeldRequirement = true;
						}
						if (!m_bHasHeldRequirement && req.m_heldItem.m_bRequiredForAttempt)
						{
							m_bShouldAttempt = false;
							return false;
						}
					}
				}
			}
		}
	}

	if (m_bHasHeldRequirement && m_bHasRequiredItems)
		return true;
	return false;
}





void IInteractiveMesh::UnsetTriggerList(TArray<TInteractiveTriggerList>& dList) // FUNCTION: SHH 0x103aba00
{
	for (unsigned int i = 0, nLength = dList.Length(); i < nLength; ++i)
		dList.At(i).m_bTriggered = true;
}

void IInteractiveMesh::ResetTriggerList(TArray<TInteractiveTriggerList>& dList) // FUNCTION: SHH 0x103aba50
{
	for (unsigned int i = 0, nLength = dList.Length(); i < nLength; ++i)
		dList.At(i).m_bTriggered = false;
}

void IInteractiveMesh::ActivateTriggerList(TArray<TInteractiveTriggerList>& dList, float percentage) // FUNCTION: SHH 0x103abaa0
{
	for (unsigned int i = 0, num = dList.Length(); i < num; ++i)
	{
		TInteractiveTriggerList& entry = dList[i];
		if (entry.m_pObject && !entry.m_bTriggered && entry.m_percentage <= percentage &&
			(entry.m_idsStateName == TIDStringLiteral("Any") || entry.m_idsStateName == m_idsState) &&
			(entry.m_idsAttachmentName == TIDStringLiteral("Any") || entry.m_idsAttachmentName == m_pMeshAttachment->GetName()))
		{
			IInstancePtr<IObject> pObj = entry.m_pObject;
			if (entry.m_bOnce)
				entry.m_pObject = 0;
			entry.m_bTriggered = true;
			if (!m_bSuspendAllTriggers)
				SendTrigger(pObj, entry.m_bUntrigger);
		}
	}
}


bool IInteractiveMesh::AutomaticStartInteraction(bool bSurpressStartInteractionTriggers, bool bSurpressSoundsFXChunks) // FUNCTION: SHH 0x103abf50
{
	if (m_characterID == 0)
		return false;

	int stateIndex = GetStateBoundIndex(m_idsState);
	if (stateIndex < 0)
		return false;

	for (unsigned int i = 0, count = m_dStateBounds[stateIndex].m_dBound.Length(); i < count; ++i)
	{
		for (unsigned int j = 0, numj = m_dStateBounds[stateIndex].m_dBound[i].m_pInteractiveAttachment->m_dAttachmentName.Length(); j < numj; ++j)
		{
			if (m_dStateBounds[stateIndex].m_dBound[i].m_pInteractiveAttachment->m_dAttachmentName[j] == m_automaticStartAttachment)
			{
				m_imsState = IMS_STATE_ACTIVE;
				return StartInteraction(m_characterID, -1, stateIndex, i, bSurpressStartInteractionTriggers, bSurpressSoundsFXChunks);
			}
		}
	}
	return false;
}






















void IInteractiveMesh::SetInteraction(ICharacter* pCharacter, TIDString& CharacterSequence, float tween, float skip, float animationTime, float animationSpeed, float animationTween, TResource<HavokAnimationAPI::THavokAnimData> AnimHandle, bool PlayBackward, int objectSkip, int lowFrame, int highFrame, bool SyncToCharacter, bool LoopIfNotSynced, TArray<TInteractiveSound>& dAttachmentSounds, TArray<TInteractiveFX>& dAttachmentFX, TArray<TInteractiveChunk>& dAttachmentChunks, TArray<TInteractiveLinkedMesh>& dLinkedMeshList, bool bDisableFootIK, bool bDisableAllIK, bool bSurpressSoundsFXChunks) // FUNCTION: SHH 0x103ac0e0
{
	if (!m_bTriggerMeshOnly)
	{
		pCharacter->Event_IMSBegin(this);
		if (m_heldItemID != -1)
			pCharacter->Event_IMSEquip();

		m_pSequence = pCharacter->FindSequence(CharacterSequence);
		if (m_pSequence)
			pCharacter->TriggerToSequence(m_pSequence, tween * TTickTime::m_tickTime, (unsigned int)skip, false, animationTime);

		if (bDisableAllIK)
			pCharacter->EnableAllIK(false);
		else if (bDisableFootIK)
			pCharacter->EnableFootIK(false);
	}
	else
		m_pSequence = NULL;

	SetAnimation(AnimHandle, PlayBackward, objectSkip, lowFrame, highFrame, animationSpeed, animationTween, SyncToCharacter, LoopIfNotSynced);

	m_dAttachmentSoundState.Clear();
	m_dAttachmentFXState.Clear();
	m_dAttachmentChunkState.Clear();

	if (!bSurpressSoundsFXChunks)
	{
		for (unsigned int i = 0, num = dAttachmentSounds.Length(); i < num; ++i)
		{
			TInteractiveSound& sound = dAttachmentSounds[i];
			if (IsProfile(sound.m_dProfileName))
				sound.SetPlayingState(m_dAttachmentSoundState, i);
		}
		if (m_dAttachmentSoundState.Length())
			CheckAttachmentSounds(0.0f, 0.0f);

		for (unsigned int i = 0, num = dAttachmentFX.Length(); i < num; ++i)
		{
			TInteractiveFX& fx = dAttachmentFX[i];
			if (IsProfile(fx.m_dProfileName))
				fx.SetPlayingState(m_dAttachmentFXState, i);
		}
		if (m_dAttachmentFXState.Length())
			CheckAttachmentFX(0.0f, 0.0f);

		for (unsigned int i = 0, num = dAttachmentChunks.Length(); i < num; ++i)
		{
			TInteractiveChunk& chunk = dAttachmentChunks[i];
			if (IsProfile(chunk.m_dProfileName))
				chunk.SetPlayingState(m_dAttachmentChunkState, i);
		}
		if (m_dAttachmentChunkState.Length())
			CheckAttachmentChunks(0.0f, 0.0f);
	}

	CheckAttachmentModifyMesh(0.0f, 0.0f);

	m_ddLinkedMeshSoundState.Clear();
	m_ddLinkedMeshFXState.Clear();
	m_ddLinkedMeshChunkState.Clear();

	TArray<TIDString> dDone;
	for (unsigned int i = 0, num = dLinkedMeshList.Length(); i < num; ++i)
	{
		TInteractiveLinkedMesh& linked = dLinkedMeshList[i];
		for (unsigned int j = 0, count = m_dLinkedMeshMap.Length(); j < count; ++j)
		{
			TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[j];
			if (linked.m_idsMountName == entry.m_idsMountName)
			{
				if (!dDone.Contains(entry.m_idsMountName))
				{
					dDone.Add(entry.m_idsMountName);
					if (!bSurpressSoundsFXChunks)
					{
						TArray<TInteractivePlayState>& dSoundPlayStates = m_ddLinkedMeshSoundState.AddAndGet(TArray<TInteractivePlayState>());
						for (unsigned int k = 0, count = linked.m_dSound.Length(); k < count; ++k)
						{
							TInteractiveSound& sound = linked.m_dSound[k];
							if (IsProfile(sound.m_dProfileName))
								linked.m_dSound[k].SetPlayingState(dSoundPlayStates, k);
						}

						TArray<TInteractivePlayState>& dFXPlayStates = m_ddLinkedMeshFXState.AddAndGet(TArray<TInteractivePlayState>());
						for (unsigned int k = 0, count = linked.m_dFX.Length(); k < count; ++k)
						{
							TInteractiveFX& fx = linked.m_dFX[k];
							if (IsProfile(fx.m_dProfileName))
								fx.SetPlayingState(dFXPlayStates, k);
						}

						TArray<TInteractivePlayState>& dChunkPlayStates = m_ddLinkedMeshChunkState.AddAndGet(TArray<TInteractivePlayState>());
						for (unsigned int k = 0, count = linked.m_dChunk.Length(); k < count; ++k)
						{
							TInteractiveChunk& chunk = linked.m_dChunk[k];
							if (IsProfile(chunk.m_dProfileName))
								chunk.SetPlayingState(dChunkPlayStates, k);
						}
					}

					m_dInternalLinkedMesh.Add(linked.ToInternalLinkedMesh(entry.m_pIMesh));
				}
				j = count;
			}
		}
	}

	if (m_dLinkedMeshMap.Length())
		SnapLinkedMeshes(false);

	if (!bSurpressSoundsFXChunks)
	{
		if (m_ddLinkedMeshSoundState.Length())
			CheckLinkedMeshSounds(0.0f, 0.0f);
		if (m_ddLinkedMeshFXState.Length())
			CheckLinkedMeshFX(0.0f, 0.0f);
		if (m_ddLinkedMeshChunkState.Length())
			CheckLinkedMeshChunks(0.0f, 0.0f);
	}
	CheckLinkedMeshModifyMesh(0.0f, 0.0f);
}


























void IInteractiveMesh::SetNullInteraction(ICharacter* pCharacter) // FUNCTION: SHH 0x103acb00
{

	m_pSequence = 0;


	m_dAttachmentSoundState.Clear();


	m_dAttachmentFXState.Clear();


	m_dAttachmentChunkState.Clear();


	m_ddLinkedMeshSoundState.Clear();
	m_ddLinkedMeshFXState.Clear();
	m_ddLinkedMeshChunkState.Clear();
}


bool IInteractiveMesh::StartInteraction(int CharacterID, int boundRepId, int StateIndex, int BoundIndex, bool bSurpressStartInteractionTriggers, bool bSurpressSoundsFXChunks) // FUNCTION: SHH 0x103acb90
{
	if (CharacterID == 0)
		return false;
	if (boundRepId > -1 && m_imsState != IMS_STATE_ACTIVE)
		return false;

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_bHasAnim = false;
	m_characterID = 0;
	m_pMeshAttachment = NULL;
	m_pInteractiveAttachment = NULL;
	for (unsigned int i = 0, count = m_dStateBounds.Length(); i < count; ++i)
	{
		for (unsigned int j = 0, numj = m_dStateBounds[i].m_dBound.Length(); j < numj; ++j)
		{
			if (boundRepId < 0 || (m_dStateBounds[i].m_dBound[j].m_pPhantom && m_dStateBounds[i].m_dBound[j].m_pPhantom->IsEnabled() && m_dStateBounds[i].m_dBound[j].m_pPhantom->GetID() == boundRepId))
			{
				if (boundRepId < 0)
				{
					if (StateIndex < 0 || BoundIndex < 0 || StateIndex > m_dStateBounds.Length() || BoundIndex > m_dStateBounds[StateIndex].m_dBound.Length())
						return false;
					i = StateIndex;
					j = BoundIndex;
				}
				m_characterID = CharacterID;
				m_pInteractiveMeshBound = &m_dStateBounds[i].m_dBound[j];
				m_pMeshAttachment = m_dStateBounds[i].m_dBound[j].m_pMeshAttachment;
				m_pInteractiveAttachment = m_dStateBounds[i].m_dBound[j].m_pInteractiveAttachment;
				i = count;
				j = numj;
			}
		}
	}

	if (!m_characterID || !m_pInteractiveAttachment || !m_pMeshAttachment)
	{
		ResetState();
		return false;
	}

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_characterID, false));
	if (!pCharacter)
	{
		ResetState();
		return false;
	}

	if (pCharacter == TGO::GetPlayer())
		TInteractiveMeshManager::GetSingleton()->UntriggerText(false);

	m_bHasBeenInterrupted = false;
	m_pScriptOverride = NULL;
	for (unsigned int i = 0, num = m_pInteractiveAttachment->m_dScriptOverride.Length(); i < num; ++i)
	{
		TInteractiveScriptOverride& scriptOverride = m_pInteractiveAttachment->m_dScriptOverride[i];
		pCharacter->ExecuteScript(scriptOverride.m_idsScriptName, 0.0f, NULL);
		if (pCharacter->m_bScriptOverride)
		{
			m_pScriptOverride = &scriptOverride;
			pCharacter->m_bScriptOverride = false;
			i = num;
		}
	}

	if (!m_bTriggerMeshOnly)
	{
		m_dpRequirements.Clear();
		for (unsigned int i = 0, num = m_dRequirements.Length(); i < num; ++i)
			m_dpRequirements.Add(&m_dRequirements[i]);
		if (m_bCheckXMLRequirements)
		{
			if (m_pGroup->m_pRequirements)
				m_dpRequirements.Add(m_pGroup->m_pRequirements);
			if (m_pProfile->m_pRequirements)
				m_dpRequirements.Add(m_pProfile->m_pRequirements);
			if (m_pType->m_pRequirements)
				m_dpRequirements.Add(m_pType->m_pRequirements);
			if (m_pState->m_pRequirements)
				m_dpRequirements.Add(m_pState->m_pRequirements);
			if (m_pScriptOverride)
			{
				if (m_pScriptOverride->m_pRequirements)
					m_dpRequirements.Add(m_pScriptOverride->m_pRequirements);
			}
			else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pRequirements)
				m_dpRequirements.Add(m_pInteractiveAttachment->m_pRequirements);
		}
		m_bHasRequirements = IsRequirementsSatisfied();
		if (!m_bShouldAttempt)
			return false;
	}
	else
		m_bHasRequirements = true;

	DisableStateBounds();
	StopAllSounds();
	ResetTriggerList(m_dTriggerOnStartState);
	ResetTriggerList(m_dTriggerOnEndState);
	ResetTriggerList(m_dTriggerOnStart);
	ResetTriggerList(m_dTriggerOnSucessfulStart);
	ResetTriggerList(m_dTriggerOnFailedStart);
	ResetTriggerList(m_dTriggerOnFinish);
	ResetTriggerList(m_dTriggerOnSucessfulFinish);
	ResetTriggerList(m_dTriggerOnFailedFinish);
	ResetTriggerList(m_dTriggerOnInterruption);
	ResetTriggerList(m_dTriggerOnInterruptionFinish);
	ResetTriggerList(m_dTriggerOnObjectPercentage);
	ResetTriggerList(m_dTriggerOnCharacterPercentage);
	if (!bSurpressStartInteractionTriggers && m_dTriggerOnStart.Length())
		ActivateTriggerList(m_dTriggerOnStart, 100.0f);

	unsigned int numLinkedMeshes = m_dLinkedMeshMap.Length(); // R36: never read; /Od keeps the store
	m_dInternalLinkedMesh.Clear();

	unsigned int numAHOInterpFrames = 12;
	bool bNullInteraction = false;
	if (m_bHasRequirements)
	{
		if (!bSurpressStartInteractionTriggers && m_dTriggerOnSucessfulStart.Length())
			ActivateTriggerList(m_dTriggerOnSucessfulStart, 100.0f);
		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_idsCharacterSequence.IsEmpty())
				m_bTriggerMeshOnly = true;
			numAHOInterpFrames = m_pScriptOverride->m_numAHOInterpFrames;
			SetInteraction(pCharacter, m_pScriptOverride->m_idsCharacterSequence, m_pScriptOverride->m_tween, (float)m_pScriptOverride->m_skip, m_pScriptOverride->m_animationTime, m_pScriptOverride->m_animationSpeed, m_pScriptOverride->m_animationTween, m_pScriptOverride->m_AnimationHandle, m_pScriptOverride->m_bPlayBackward, m_pScriptOverride->m_objectSkip, m_pScriptOverride->m_lowFrame, m_pScriptOverride->m_highFrame, m_pScriptOverride->m_bSyncAnimToCharacter, m_pScriptOverride->m_bLoopIfNotSyncedToCharacter, m_pScriptOverride->m_dSound, m_pScriptOverride->m_dFX, m_pScriptOverride->m_dChunk, m_pScriptOverride->m_dLinkedMesh, m_pScriptOverride->m_bDisableFootIK, m_pScriptOverride->m_bDisableAllIK, bSurpressSoundsFXChunks);
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_idsCharacterSequence.IsEmpty())
				m_bTriggerMeshOnly = true;
			numAHOInterpFrames = m_pInteractiveAttachment->m_numAHOInterpFrames;
			SetInteraction(pCharacter, m_pInteractiveAttachment->m_idsCharacterSequence, m_pInteractiveAttachment->m_tween, (float)m_pInteractiveAttachment->m_skip, m_pInteractiveAttachment->m_animationTime, m_pInteractiveAttachment->m_animationSpeed, m_pInteractiveAttachment->m_animationTween, m_pInteractiveAttachment->m_AnimationHandle, m_pInteractiveAttachment->m_bPlayBackward, m_pInteractiveAttachment->m_objectSkip, m_pInteractiveAttachment->m_lowFrame, m_pInteractiveAttachment->m_highFrame, m_pInteractiveAttachment->m_bSyncAnimToCharacter, m_pInteractiveAttachment->m_bLoopIfNotSyncedToCharacter, m_pInteractiveAttachment->m_dSound, m_pInteractiveAttachment->m_dFX, m_pInteractiveAttachment->m_dChunk, m_pInteractiveAttachment->m_dLinkedMesh, m_pInteractiveAttachment->m_bDisableFootIK, m_pInteractiveAttachment->m_bDisableAllIK, bSurpressSoundsFXChunks);
		}
	}
	else
	{
		if (!bSurpressStartInteractionTriggers && m_dTriggerOnFailedStart.Length())
			ActivateTriggerList(m_dTriggerOnFailedStart, 100.0f);
		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_pFailedSequence)
			{
				if (m_pScriptOverride->m_pFailedSequence->m_idsCharacterSequence.IsEmpty())
					m_bTriggerMeshOnly = true;
				numAHOInterpFrames = m_pScriptOverride->m_pFailedSequence->m_numAHOInterpFrames;
				SetInteraction(pCharacter, m_pScriptOverride->m_pFailedSequence->m_idsCharacterSequence, m_pScriptOverride->m_pFailedSequence->m_tween, (float)m_pScriptOverride->m_pFailedSequence->m_skip, m_pScriptOverride->m_pFailedSequence->m_animationTime, m_pScriptOverride->m_pFailedSequence->m_animationSpeed, m_pScriptOverride->m_pFailedSequence->m_animationTween, m_pScriptOverride->m_pFailedSequence->m_AnimationHandle, m_pScriptOverride->m_pFailedSequence->m_bPlayBackward, m_pScriptOverride->m_pFailedSequence->m_objectSkip, m_pScriptOverride->m_pFailedSequence->m_lowFrame, m_pScriptOverride->m_pFailedSequence->m_highFrame, m_pScriptOverride->m_pFailedSequence->m_bSyncAnimToCharacter, m_pScriptOverride->m_pFailedSequence->m_bLoopIfNotSyncedToCharacter, m_pScriptOverride->m_pFailedSequence->m_dSound, m_pScriptOverride->m_pFailedSequence->m_dFX, m_pScriptOverride->m_pFailedSequence->m_dChunk, m_pScriptOverride->m_pFailedSequence->m_dLinkedMesh, m_pScriptOverride->m_pFailedSequence->m_bDisableFootIK, m_pScriptOverride->m_pFailedSequence->m_bDisableAllIK, bSurpressSoundsFXChunks);
			}
			else
			{
				SetNullInteraction(pCharacter);
				bNullInteraction = true;
			}
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_pFailedSequence)
			{
				if (m_pInteractiveAttachment->m_pFailedSequence->m_idsCharacterSequence.IsEmpty())
					m_bTriggerMeshOnly = true;
				numAHOInterpFrames = m_pInteractiveAttachment->m_pFailedSequence->m_numAHOInterpFrames;
				SetInteraction(pCharacter, m_pInteractiveAttachment->m_pFailedSequence->m_idsCharacterSequence, m_pInteractiveAttachment->m_pFailedSequence->m_tween, (float)m_pInteractiveAttachment->m_pFailedSequence->m_skip, m_pInteractiveAttachment->m_pFailedSequence->m_animationTime, m_pInteractiveAttachment->m_pFailedSequence->m_animationSpeed, m_pInteractiveAttachment->m_pFailedSequence->m_animationTween, m_pInteractiveAttachment->m_pFailedSequence->m_AnimationHandle, m_pInteractiveAttachment->m_pFailedSequence->m_bPlayBackward, m_pInteractiveAttachment->m_pFailedSequence->m_objectSkip, m_pInteractiveAttachment->m_pFailedSequence->m_lowFrame, m_pInteractiveAttachment->m_pFailedSequence->m_highFrame, m_pInteractiveAttachment->m_pFailedSequence->m_bSyncAnimToCharacter, m_pInteractiveAttachment->m_pFailedSequence->m_bLoopIfNotSyncedToCharacter, m_pInteractiveAttachment->m_pFailedSequence->m_dSound, m_pInteractiveAttachment->m_pFailedSequence->m_dFX, m_pInteractiveAttachment->m_pFailedSequence->m_dChunk, m_pInteractiveAttachment->m_pFailedSequence->m_dLinkedMesh, m_pInteractiveAttachment->m_pFailedSequence->m_bDisableFootIK, m_pInteractiveAttachment->m_pFailedSequence->m_bDisableAllIK, bSurpressSoundsFXChunks);
			}
			else
			{
				SetNullInteraction(pCharacter);
				bNullInteraction = true;
			}
		}
	}

	if (!m_bTriggerMeshOnly && !bNullInteraction)
	{
		pCharacter->SetRigidBodiesKeyframed(true);
		CalculateAlignmentMatrix(m_pInteractiveMeshBound->m_idsAlignmentMode);
		if (m_pInteractiveAttachment->m_idsAlignmentMode != TIDStringLiteral("None"))
		{
			pCharacter->m_pMesh->StartPositioningUsingAHO(pCharacter->Mtx_GetWorld(), m_targetMatrix, numAHOInterpFrames, false);
			if (numAHOInterpFrames == 0)
			{
				TGMAnimMeshAHO* pAHO = rtti_cast<TGMAnimMeshAHO>(pCharacter->m_pMesh);
				if (pAHO)
				{
					TMatrix4 CharTM_NoAnim;
					pAHO->GetCharInAHOSpace(CharTM_NoAnim);
					TMatrix4 CharTM = CharTM_NoAnim * m_targetMatrix;
					pCharacter->Mtx_SetWorldNoInterp(CharTM, true);
				}
			}
		}
		else if (pCharacter->m_pMesh->IsAHOActive())
			pCharacter->m_pMesh->StopPositioningUsingAHO();
	}

	m_imsState = IMS_STATE_INTERACTING;
	m_bHasBeenUsed = true;
	TickState(0.0f);
	return true;
}





























































































































































#include "PC/StdMathMatrix_pc.hpp"
#include "StdMathLineSeg.h"
void IInteractiveMesh::CalculateAlignmentMatrix(TIDString& AlignmentMode) // FUNCTION: SHH 0x103ae3e0
{
	ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_characterID, false));
	if (!pCharacter)
		return;

	if (AlignmentMode == TIDStringLiteral("None"))
		return;
	else
		m_targetMatrix = m_pMeshAttachment->GetWorld();

	TVector vStart;
	TVector vEnd;

	if (AlignmentMode == TIDStringLiteral("AlignToXLine"))
	{
		float dist;
		if (m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Box"))
			dist = m_pInteractiveAttachment->m_bound.m_box.m_width * 0.5;
		else if (m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Sphere"))
			dist = m_pInteractiveAttachment->m_bound.m_sphere.m_radius * 0.5;
		else
			dist = m_pInteractiveAttachment->m_bound.m_cylinder.m_radius * 0.5;

		vStart = m_targetMatrix.rl + m_targetMatrix.rx * dist;
		vEnd = m_targetMatrix.rl + (-m_targetMatrix.rx) * dist;
		m_targetMatrix.rl = ClosestPointOnLineToPosition(vStart, vEnd, pCharacter->Mtx_GetPosition());
	}
	else if (AlignmentMode == TIDStringLiteral("AlignFacingBoundCenter"))
	{
		TVector p(m_targetMatrix.rl);
		TVector v = pCharacter->Mtx_GetPosition() - m_targetMatrix.rl;
		v.Normalize();
		if (m_pInteractiveAttachment->m_bound.m_idsType == TIDStringLiteral("Sphere"))
			v *= m_pInteractiveAttachment->m_bound.m_sphere.m_radius * 0.5;
		else
			v *= m_pInteractiveAttachment->m_bound.m_cylinder.m_radius * 0.5;

		m_targetMatrix.rl += v;
		m_targetMatrix.rz = p - pCharacter->Mtx_GetPosition();
		m_targetMatrix.rz.Normalize();
		m_targetMatrix.rx = m_targetMatrix.ry % m_targetMatrix.rz;
	}

	m_targetMatrix.Normalize();
}
bool IInteractiveMesh::TickLinkedMeshes(float elapsed) // FUNCTION: SHH 0x103af1e0
{
	bool finished = true;
	float objectFrame = m_objectAnimTime * (float)TTickTime::m_tps; // R36: unused local kept by /Od
	TArray<TIDString> dDone;

	for (unsigned int i = 0, numi = m_dLinkedMeshMap.Length(); i < numi; ++i)
	{
		TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[i];
		for (unsigned int j = 0, numj = m_dInternalLinkedMesh.Length(); j < numj; ++j)
		{
			TInternalLinkedMesh& mesh = m_dInternalLinkedMesh[j];
			if (entry.m_idsMountName == mesh.m_idsMountName)
			{
				if (!dDone.Contains(mesh.m_idsMountName))
				{
					dDone.Add(mesh.m_idsMountName);
					if (mesh.m_AnimationHandle.IsPtrValid())
					{
						float lastFrame = mesh.m_currentAnimTime * (float)TTickTime::m_tps;
						if (m_imsState == IMS_STATE_ATTEMPT_INTERRUPTED)
						{
							if (mesh.m_bPlayBackward)
							{
								mesh.m_currentAnimTime += elapsed * mesh.m_animationSpeed;
								if (mesh.m_currentAnimTime > mesh.m_totalAnimTime)
								{
									mesh.m_bPlayAfterFinished = false;
									mesh.m_currentAnimTime = mesh.m_totalAnimTime;
								}
								else
									finished = false;
							}
							else
							{
								mesh.m_currentAnimTime -= elapsed * mesh.m_animationSpeed;
								if (mesh.m_currentAnimTime < 0.0)
								{
									mesh.m_bPlayAfterFinished = false;
									mesh.m_currentAnimTime = 0.0f;
								}
								else
									finished = false;
							}
						}
						else
						{
							if (mesh.m_bPlayBackward)
							{
								mesh.m_currentAnimTime -= elapsed * mesh.m_animationSpeed;
								if (mesh.m_currentAnimTime < 0.0)
								{
									mesh.m_bPlayAfterFinished = false;
									mesh.m_currentAnimTime = 0.0f;
								}
								else
									finished = false;
							}
							else
							{
								mesh.m_currentAnimTime += elapsed * mesh.m_animationSpeed;
								if (mesh.m_currentAnimTime > mesh.m_totalAnimTime)
								{
									mesh.m_bPlayAfterFinished = false;
									mesh.m_currentAnimTime = mesh.m_totalAnimTime;
								}
								else
									finished = false;
							}
						}

						float thisFrame = mesh.m_currentAnimTime * (float)TTickTime::m_tps;
						CheckLinkedMeshSounds(lastFrame, thisFrame);
						CheckLinkedMeshFX(lastFrame, thisFrame);
						CheckLinkedMeshChunks(lastFrame, thisFrame);
						CheckLinkedMeshModifyMesh(lastFrame, thisFrame);

						float animTime = MClamp(mesh.m_currentAnimTime, 0.0001f, mesh.m_totalAnimTime - 0.0001f);
						UpdateObjectAnimation(entry.m_pIMesh, animTime, mesh.m_animationTween, mesh.m_tweenTicks, elapsed);
						entry.m_bNeedsTick = true;
					}
				}
				j = numj;
			}
		}
	}

	return finished;
}




void IInteractiveMesh::CheckChangeStates(float elapsed) // FUNCTION: SHH 0x103af740
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	m_timeSinceLastUsed += elapsed;
	bool bChange = false;
	for (unsigned int i = 0, numi = m_pState->m_dChangeState.Length(); i < numi; ++i)
	{
		TInteractiveChangeState& changeState = m_pState->m_dChangeState[i];
		if (changeState.m_idsChangeStateMode == TIDStringLiteral("Time"))
		{
			if (m_timeSinceLastUsed > changeState.m_time)
				bChange = true;
		}
		if (changeState.m_idsChangeStateMode == TIDStringLiteral("DistanceToPlayer"))
		{
			TVector player = TGO::GetPlayer()->Mtx_GetPosition();
			TVector object = Mtx_GetPosition();
			if (changeState.m_distance * changeState.m_distance < (player - object).LengthSquared())
				bChange = true;
		}
		if (pCharacter)
		{
			if (changeState.m_idsChangeStateMode == TIDStringLiteral("Distance"))
			{
				TVector object = Mtx_GetPosition();
				TArray<IObject*> dList;
				TGO::List_GetNearObject(dList, TProximity(object, changeState.m_distance), ICharacter::GetClassScriptDef(), true, -1, false);
				if (dList.IsEmpty())
					bChange = true;
			}
			else if (changeState.m_idsChangeStateMode == TIDStringLiteral("Script"))
			{
				pCharacter->ExecuteScript(changeState.m_idsScriptName, 0.0f, 0);
				if (pCharacter->m_bScriptOverride)
				{
					pCharacter->m_bScriptOverride = false;
					bChange = true;
				}
			}
		}

		if (bChange)
		{
			m_pChangeState = &changeState;
			SetAnimation(changeState.m_AnimationHandle, changeState.m_bPlayBackward, changeState.m_objectSkip, changeState.m_lowFrame, changeState.m_highFrame, changeState.m_animationSpeed, changeState.m_animationTween, false, true);

			if (m_dAttachmentSoundState.Length())
			{
				StopAttachmentSounds();
				m_dAttachmentSoundState.Clear();
			}
			if (m_dAttachmentFXState.Length())
			{
				StopAttachmentFX();
				m_dAttachmentFXState.Clear();
			}
			if (m_dChangeStateSoundState.Length())
			{
				StopChangeStateSounds();
				m_dChangeStateSoundState.Clear();
			}
			if (m_dChangeStateFXState.Length())
			{
				StopChangeStateFX();
				m_dChangeStateFXState.Clear();
			}

			if (m_pChangeState->m_dSound.Length())
			{
				for (unsigned int i = 0, num = m_pChangeState->m_dSound.Length(); i < num; ++i)
				{
					if (IsProfile(m_pChangeState->m_dSound[i].m_dProfileName))
						m_pChangeState->m_dSound[i].SetPlayingState(m_dChangeStateSoundState, i);
				}
				CheckChangeStateSounds(0.0f, 0.0f);
			}
			if (m_pChangeState->m_dFX.Length())
			{
				for (unsigned int i = 0, num = m_pChangeState->m_dFX.Length(); i < num; ++i)
				{
					if (IsProfile(m_pChangeState->m_dFX[i].m_dProfileName))
						m_pChangeState->m_dFX[i].SetPlayingState(m_dChangeStateFXState, i);
				}
				CheckChangeStateFX(0.0f, 0.0f);
			}
			if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
				CheckChangeStateModifyMesh(0.0f, 0.0f);

			if (m_ddLinkedMeshSoundState.Length())
			{
				StopLinkedMeshSounds();
				m_ddLinkedMeshSoundState.Clear();
			}
			if (m_ddLinkedMeshFXState.Length())
			{
				StopLinkedMeshFX();
				m_ddLinkedMeshFXState.Clear();
			}

			TArray<TInteractiveLinkedMesh>& dLinkedMeshList = changeState.m_dLinkedMesh;
			TArray<TIDString> dDone;
			for (unsigned int i = 0, num = dLinkedMeshList.Length(); i < num; ++i)
			{
				TInteractiveLinkedMesh& linked = dLinkedMeshList[i];
				for (unsigned int j = 0, count = m_dLinkedMeshMap.Length(); j < count; ++j)
				{
					TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[j];
					if (linked.m_idsMountName == entry.m_idsMountName)
					{
						if (!dDone.Contains(entry.m_idsMountName))
						{
							dDone.Add(entry.m_idsMountName);

							TArray<TInteractivePlayState>& dSoundPlayStates = m_ddLinkedMeshSoundState.AddAndGet(TArray<TInteractivePlayState>());
							for (unsigned int k = 0, count = linked.m_dSound.Length(); k < count; ++k)
							{
								TInteractiveSound& sound = linked.m_dSound[k];
								if (IsProfile(sound.m_dProfileName))
									sound.SetPlayingState(dSoundPlayStates, k);
							}

							TArray<TInteractivePlayState>& dFXPlayStates = m_ddLinkedMeshFXState.AddAndGet(TArray<TInteractivePlayState>());
							for (unsigned int k = 0, count = linked.m_dFX.Length(); k < count; ++k)
							{
								TInteractiveFX& fx = linked.m_dFX[k];
								if (IsProfile(fx.m_dProfileName))
									fx.SetPlayingState(dFXPlayStates, k);
							}

							TArray<TInteractivePlayState>& dChunkPlayStates = m_ddLinkedMeshChunkState.AddAndGet(TArray<TInteractivePlayState>());
							for (unsigned int k = 0, count = linked.m_dChunk.Length(); k < count; ++k)
							{
								TInteractiveChunk& chunk = linked.m_dChunk[k];
								if (IsProfile(chunk.m_dProfileName))
									chunk.SetPlayingState(dChunkPlayStates, k);
							}

							m_dInternalLinkedMesh.Add(linked.ToInternalLinkedMesh(entry.m_pIMesh));
						}
						j = count;
					}
				}
			}

			if (m_dLinkedMeshMap.Length())
				SnapLinkedMeshes(false);
			if (m_ddLinkedMeshSoundState.Length())
				CheckLinkedMeshSounds(0.0f, 0.0f);
			if (m_ddLinkedMeshFXState.Length())
				CheckLinkedMeshFX(0.0f, 0.0f);
			if (m_ddLinkedMeshChunkState.Length())
				CheckLinkedMeshChunks(0.0f, 0.0f);
			if (m_dInternalLinkedMesh.Length())
				CheckLinkedMeshModifyMesh(0.0f, 0.0f);

			m_imsState = IMS_STATE_CHANGESTATE;
			TickState(0.0f);
			return;
		}
	}
}





























void IInteractiveMesh::SyncLinkedMeshes(float elapsed) // FUNCTION: SHH 0x103b0c40
{
	if (m_dLinkedMeshMap.Length() && m_dInternalLinkedMesh.Length())
	{
		float fObjPercent = 1.0f;
		float fCharPercent = 1.0f;
		if (m_bHasAnim && m_objectAnimLength > 0.0f)
			fObjPercent = m_objectAnimTime / m_objectAnimLength;

		if (m_bIsInSequence)
		{
			ICharacter* pChar = (ICharacter*)TGO::GetObject(m_characterID, false);
			if (pChar)
			{
				float time;
				pChar->pState->GetSequenceTime(time);
				float length;
				pChar->pState->GetSequenceLength(length);
				if (length > 0.0f)
					fCharPercent = time / length;
			}
		}

		TArray<TIDString> dDone;
		for (unsigned int i = 0, num = m_dInternalLinkedMesh.Length(); i < num; ++i)
		{
			TInternalLinkedMesh& linked = m_dInternalLinkedMesh[i];
			for (unsigned int j = 0, count = m_dLinkedMeshMap.Length(); j < count; ++j)
			{
				TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[j];
				if (linked.m_idsMountName == entry.m_idsMountName)
				{
					if (!linked.m_bPlayAfterFinished && !dDone.Contains(linked.m_idsMountName))
					{
						dDone.Add(linked.m_idsMountName);
						float lastFrame = linked.m_currentAnimTime * (float)TTickTime::m_tps;
						if (linked.m_AnimationHandle.IsPtrValid())
						{
							float lastTime = linked.m_currentAnimTime;
							if (m_bIsInSequence && linked.m_bSyncAnimToCharacter)
							{
								if (linked.m_bPlayBackward)
									linked.m_currentAnimTime = (1.0f - fCharPercent) * linked.m_totalAnimTime;
								else
									linked.m_currentAnimTime = fCharPercent * linked.m_totalAnimTime;
							}
							else if (linked.m_bSyncAnimToCharacter)
							{
								if (m_imsState == 3)
								{
									if (linked.m_bPlayBackward)
									{
										linked.m_currentAnimTime += elapsed * linked.m_animationSpeed;
										if (linked.m_currentAnimTime > linked.m_totalAnimTime)
										{
											linked.m_bPlayAfterFinished = false;
											linked.m_currentAnimTime = linked.m_totalAnimTime;
											m_imsState = 6;
										}
									}
									else
									{
										linked.m_currentAnimTime -= elapsed * linked.m_animationSpeed;
										if (linked.m_currentAnimTime < 0.0f)
										{
											linked.m_bPlayAfterFinished = false;
											linked.m_currentAnimTime = 0.0f;
											m_imsState = 6;
										}
									}
								}
								else
								{
									if (linked.m_bPlayBackward)
									{
										linked.m_currentAnimTime -= elapsed * linked.m_animationSpeed;
										if (linked.m_currentAnimTime < 0.0f)
										{
											linked.m_bPlayAfterFinished = false;
											linked.m_currentAnimTime = 0.0f;
											m_imsState = 6;
										}
									}
									else
									{
										linked.m_currentAnimTime += elapsed * linked.m_animationSpeed;
										if (linked.m_currentAnimTime > linked.m_totalAnimTime)
										{
											linked.m_bPlayAfterFinished = false;
											linked.m_currentAnimTime = linked.m_totalAnimTime;
											m_imsState = 6;
										}
									}
								}
							}
							else
							{
								if (linked.m_bPlayBackward)
								{
									if (m_bPlayBackward)
										linked.m_currentAnimTime = fObjPercent * linked.m_totalAnimTime;
									else
										linked.m_currentAnimTime = (1.0f - fObjPercent) * linked.m_totalAnimTime;
								}
								else
								{
									if (m_bPlayBackward)
										linked.m_currentAnimTime = (1.0f - fObjPercent) * linked.m_totalAnimTime;
									else
										linked.m_currentAnimTime = fObjPercent * linked.m_totalAnimTime;
								}
							}

							float thisFrame = linked.m_currentAnimTime * (float)TTickTime::m_tps;
							if (m_bPlayBackward)
							{
								float animLengthFrames = m_objectAnimLength * (float)TTickTime::m_tps;
								float fPrevFrame = animLengthFrames - lastFrame;
								float fThisFrame = animLengthFrames - thisFrame;
								if (m_ddLinkedMeshSoundState.Length())
									CheckLinkedMeshSounds(fPrevFrame, fThisFrame);
								if (m_ddLinkedMeshFXState.Length())
									CheckLinkedMeshFX(fPrevFrame, fThisFrame);
								if (m_ddLinkedMeshChunkState.Length())
									CheckLinkedMeshChunks(fPrevFrame, fThisFrame);
								if (m_dInternalLinkedMesh.Length())
									CheckLinkedMeshModifyMesh(fPrevFrame, fThisFrame);
							}
							else
							{
								if (m_ddLinkedMeshSoundState.Length())
									CheckLinkedMeshSounds(lastFrame, thisFrame);
								if (m_ddLinkedMeshFXState.Length())
									CheckLinkedMeshFX(lastFrame, thisFrame);
								if (m_ddLinkedMeshChunkState.Length())
									CheckLinkedMeshChunks(lastFrame, thisFrame);
								if (m_dInternalLinkedMesh.Length())
									CheckLinkedMeshModifyMesh(lastFrame, thisFrame);
							}

							if (lastTime != linked.m_currentAnimTime || linked.m_animationTween != 0.0f)
							{
								float animTime = MClamp(linked.m_currentAnimTime, 0.0001f, linked.m_totalAnimTime - 0.0001f);
								UpdateObjectAnimation(entry.m_pIMesh, animTime, linked.m_animationTween, linked.m_tweenTicks, elapsed);
								entry.m_bNeedsTick = true;
							}
						}
					}
					j = count;
				}
			}
		}
	}
}























void IInteractiveMesh::InterruptionChangeState(float elapsed) // FUNCTION: SHH 0x103b1620
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (!pCharacter)
	{
		Interrupt();
		return;
	}

	m_bIsInSequence = false;
	if (m_pSequence)
		m_bIsInSequence = pCharacter->IsInSequence(m_pSequence->GetIdsName());
	if (!pCharacter->GetInteractiveMesh())
		m_bIsInSequence = false;

	float time;
	pCharacter->pState->GetSequenceTime(time);
	float SequenceLength;
	pCharacter->pState->GetSequenceLength(SequenceLength);
	bool bSequenceFinished = true;
	if (time < SequenceLength)
		bSequenceFinished = false;
	if (bSequenceFinished && m_pChangeState && m_bHasRequirements && m_pChangeState->m_bDoneOnAnimEnd)
		m_bIsInSequence = false;

	float curAnimTime = m_objectAnimTime;
	if (m_bIsInSequence)
	{
		if (m_bSyncToCharacter)
		{
			if (m_bPlayBackward)
				m_objectAnimTime = m_objectAnimLength - time;
			else
				m_objectAnimTime = time;
		}
		else
		{
			if (m_bPlayBackward)
				m_objectAnimTime -= elapsed * m_animationSpeed;
			else
				m_objectAnimTime += elapsed * m_animationSpeed;
		}
	}
	else
	{
		for (unsigned int i = 0, numi = m_pState->m_dChangeState.Length(); i < numi; ++i)
		{
			TInteractiveChangeState& changeState = m_pState->m_dChangeState[i];
			if (changeState.m_idsChangeStateMode == TIDStringLiteral("Interruption"))
			{
				for (unsigned int j = 0, numj = changeState.m_dSequenceName.Length(); j < numj; ++j)
				{
					if (pCharacter->IsInSequence(changeState.m_dSequenceName[j]))
					{
						m_pSequence = pCharacter->FindSequence(changeState.m_dSequenceName[j]);
						m_pChangeState = &changeState;
						SetAnimation(changeState.m_AnimationHandle, changeState.m_bPlayBackward, changeState.m_objectSkip, changeState.m_lowFrame, changeState.m_highFrame, changeState.m_animationSpeed, changeState.m_animationTween, false, false);

						if (m_dAttachmentSoundState.Length())
						{
							StopAttachmentSounds();
							m_dAttachmentSoundState.Clear();
						}
						if (m_dChangeStateSoundState.Length())
						{
							StopChangeStateSounds();
							m_dChangeStateSoundState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dSound.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dSound[i].m_dProfileName))
								m_pChangeState->m_dSound[i].SetPlayingState(m_dChangeStateSoundState, i);
						}
						if (m_dChangeStateSoundState.Length())
							CheckChangeStateSounds(0.0f, 0.0f);

						if (m_dAttachmentFXState.Length())
						{
							StopAttachmentFX();
							m_dAttachmentFXState.Clear();
						}
						if (m_dChangeStateFXState.Length())
						{
							StopChangeStateFX();
							m_dChangeStateFXState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dFX.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dFX[i].m_dProfileName))
								m_pChangeState->m_dFX[i].SetPlayingState(m_dChangeStateFXState, i);
						}
						if (m_dChangeStateFXState.Length())
							CheckChangeStateFX(0.0f, 0.0f);

						if (m_dAttachmentChunkState.Length())
						{
							StopAttachmentChunks();
							m_dAttachmentChunkState.Clear();
						}
						if (m_dChangeStateChunkState.Length())
						{
							StopChangeStateChunks();
							m_dChangeStateChunkState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dChunk.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dChunk[i].m_dProfileName))
								m_pChangeState->m_dChunk[i].SetPlayingState(m_dChangeStateChunkState, i);
						}
						if (m_dChangeStateChunkState.Length())
							CheckChangeStateChunks(0.0f, 0.0f);

						if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
							CheckChangeStateModifyMesh(0.0f, 0.0f);

						if (m_ddLinkedMeshSoundState.Length())
						{
							StopLinkedMeshSounds();
							m_ddLinkedMeshSoundState.Clear();
						}
						if (m_ddLinkedMeshFXState.Length())
						{
							StopLinkedMeshFX();
							m_ddLinkedMeshFXState.Clear();
						}
						if (m_ddLinkedMeshChunkState.Length())
						{
							StopLinkedMeshChunks();
							m_ddLinkedMeshChunkState.Clear();
						}

						TArray<TInteractiveLinkedMesh>& dLinkedMeshList = changeState.m_dLinkedMesh;
						TArray<TIDString> dDone;
						for (unsigned int i = 0, num = dLinkedMeshList.Length(); i < num; ++i)
						{
							TInteractiveLinkedMesh& linked = dLinkedMeshList[i];
							for (unsigned int j = 0, count = m_dLinkedMeshMap.Length(); j < count; ++j)
							{
								TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[j];
								if (linked.m_idsMountName == entry.m_idsMountName)
								{
									if (!dDone.Contains(entry.m_idsMountName))
									{
										dDone.Add(entry.m_idsMountName);

										TArray<TInteractivePlayState>& dSoundPlayStates = m_ddLinkedMeshSoundState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dSound.Length(); k < count; ++k)
										{
											TInteractiveSound& sound = linked.m_dSound[k];
											if (IsProfile(sound.m_dProfileName))
												sound.SetPlayingState(dSoundPlayStates, k);
										}

										TArray<TInteractivePlayState>& dFXPlayStates = m_ddLinkedMeshFXState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dFX.Length(); k < count; ++k)
										{
											TInteractiveFX& fx = linked.m_dFX[k];
											if (IsProfile(fx.m_dProfileName))
												fx.SetPlayingState(dFXPlayStates, k);
										}

										TArray<TInteractivePlayState>& dChunkPlayStates = m_ddLinkedMeshChunkState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dChunk.Length(); k < count; ++k)
										{
											TInteractiveChunk& chunk = linked.m_dChunk[k];
											if (IsProfile(chunk.m_dProfileName))
												chunk.SetPlayingState(dChunkPlayStates, k);
										}

										m_dInternalLinkedMesh.Add(linked.ToInternalLinkedMesh(entry.m_pIMesh));
									}
									j = count;
								}
							}
						}

						if (m_dLinkedMeshMap.Length())
							SnapLinkedMeshes(false);
						if (m_ddLinkedMeshSoundState.Length())
							CheckLinkedMeshSounds(0.0f, 0.0f);
						if (m_ddLinkedMeshFXState.Length())
							CheckLinkedMeshFX(0.0f, 0.0f);
						if (m_ddLinkedMeshChunkState.Length())
							CheckLinkedMeshChunks(0.0f, 0.0f);
						if (m_dInternalLinkedMesh.Length())
							CheckLinkedMeshModifyMesh(0.0f, 0.0f);

						m_imsState = IMS_STATE_INTERRUPTION_CHANGESTATE;
						TickState(0.0f);
						return;
					}
				}
			}
		}

		if (m_bPlayBackward)
			m_objectAnimTime -= elapsed * m_animationSpeed;
		else
			m_objectAnimTime += elapsed * m_animationSpeed;
	}

	bool bDone = true;
	if (m_bHasAnim)
	{
		float startFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			if (m_objectAnimTime <= 0.0f)
				m_objectAnimTime = 0.0f;
			else
				bDone = false;
		}
		else
		{
			if (m_objectAnimTime >= m_objectAnimLength)
				m_objectAnimTime = m_objectAnimLength;
			else
				bDone = false;
		}
		float endFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			float totalFrames = m_objectAnimLength * (float)TTickTime::m_tps;
			if (m_dChangeStateSoundState.Length())
				CheckChangeStateSounds(totalFrames - startFrame, totalFrames - endFrame);
			if (m_dChangeStateFXState.Length())
				CheckChangeStateFX(totalFrames - startFrame, totalFrames - endFrame);
			if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
				CheckChangeStateModifyMesh(totalFrames - startFrame, totalFrames - endFrame);
		}
		else
		{
			if (m_dChangeStateSoundState.Length())
				CheckChangeStateSounds(startFrame, endFrame);
			if (m_dChangeStateFXState.Length())
				CheckChangeStateFX(startFrame, endFrame);
			if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
				CheckChangeStateModifyMesh(startFrame, endFrame);
		}
		if (curAnimTime != m_objectAnimTime || m_animationTween != 0.0f)
		{
			float clampedTime = MClamp(m_objectAnimTime, 0.0001f, m_objectAnimLength - 0.0001f);
			UpdateObjectAnimation(this, clampedTime, m_animationTween, m_tweenTicks, elapsed);
		}
		if (m_dLinkedMeshMap.Length() && m_dInternalLinkedMesh.Length())
			SyncLinkedMeshes(elapsed);
	}
	if (bDone && !m_bIsInSequence)
	{
		m_bHasAnim = false;
		m_imsState = IMS_STATE_CHANGESTATE_SUCESSS;
		TickState(0.0f);
	}
}

















































void IInteractiveMesh::ChangeState(float elapsed) // FUNCTION: SHH 0x103b2c80
{
	bool bDone = true;
	if (m_bHasAnim)
	{
		float animTime = m_objectAnimTime;
		float startFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			m_objectAnimTime -= elapsed * m_animationSpeed;
			if (m_objectAnimTime <= 0.0f)
				m_objectAnimTime = 0.0f;
			else
				bDone = false;
		}
		else
		{
			m_objectAnimTime += elapsed * m_animationSpeed;
			if (m_objectAnimTime >= m_objectAnimLength)
				m_objectAnimTime = m_objectAnimLength;
			else
				bDone = false;
		}
		float endFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			float totalFrames = m_objectAnimLength * (float)TTickTime::m_tps;
			if (m_dChangeStateSoundState.Length())
				CheckChangeStateSounds(totalFrames - startFrame, totalFrames - endFrame);
			if (m_dChangeStateFXState.Length())
				CheckChangeStateFX(totalFrames - startFrame, totalFrames - endFrame);
			if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
				CheckChangeStateModifyMesh(totalFrames - startFrame, totalFrames - endFrame);
		}
		else
		{
			if (m_dChangeStateSoundState.Length())
				CheckChangeStateSounds(startFrame, endFrame);
			if (m_dChangeStateFXState.Length())
				CheckChangeStateFX(startFrame, endFrame);
			if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
				CheckChangeStateModifyMesh(startFrame, endFrame);
		}
		if (animTime != m_objectAnimTime || m_animationTween != 0.0f)
		{
			float clampedTime = MClamp(m_objectAnimTime, 0.0001f, m_objectAnimLength - 0.0001f);
			UpdateObjectAnimation(this, clampedTime, m_animationTween, m_tweenTicks, elapsed);
		}
		if (m_dLinkedMeshMap.Length() && m_dInternalLinkedMesh.Length())
			SyncLinkedMeshes(elapsed);
	}
	if (bDone)
	{
		m_imsState = IMS_STATE_CHANGESTATE_SUCESSS;
		m_objectAnimTime = 0.0f;
		TickState(0.0f);
	}
}














void IInteractiveMesh::FinishChangeState() // FUNCTION: SHH 0x103b30f0
{
	m_bTriggerMeshOnly = false;
	m_timeSinceLastUsed = 0.0f;
	if (m_dTriggerOnObjectPercentage.Length())
		ActivateTriggerList(m_dTriggerOnObjectPercentage, 100.0f);
	if (m_dTriggerOnFinish.Length())
		ActivateTriggerList(m_dTriggerOnFinish, 100.0f);
	if (m_dTriggerOnSucessfulFinish.Length())
		ActivateTriggerList(m_dTriggerOnSucessfulFinish, 100.0f);
	if (!m_pChangeState->m_idsTypeOnChange.IsEmpty())
	{
		m_idsType = m_pChangeState->m_idsTypeOnChange;
		m_idsState = m_pChangeState->m_idsStateOnChange;
		ResetMesh();
		CreateBounds();
	}
	SetState(m_pChangeState->m_idsStateOnChange, true, false);
	if (m_dLinkedMeshMap.Length())
		SnapLinkedMeshes(false);
	m_imsState = IMS_STATE_ACTIVE;
	if (m_pChangeState->m_bAutomaticStartNextState)
	{
		m_imsState = IMS_STATE_AUTOMATIC_START;
		m_automaticStartAttachment = m_pChangeState->m_automaticStartAttachment;
	}
	if (m_dChangeStateSoundState.Length())
		CheckChangeStateSounds(m_objectAnimLength * TTickTime::m_tps, 999999.0f);
	if (m_dChangeStateFXState.Length())
		CheckChangeStateFX(m_objectAnimLength * TTickTime::m_tps, 999999.0f);
	if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
		CheckChangeStateModifyMesh(m_objectAnimLength * TTickTime::m_tps, 999999.0f);
	TickState(0.0f);
}












void IInteractiveMesh::Active(float elapsed) // FUNCTION: SHH 0x103b33a0
{
	if (m_bHasAnim)
	{
		float fOldTime = m_objectAnimTime;
		bool bDone = true;
		if (m_pState->m_bPlayBackward)
		{
			m_objectAnimTime -= elapsed * m_animationSpeed;
			if (m_objectAnimTime <= 0.0)
				m_objectAnimTime = 0.0f;
			else
				bDone = false;
		}
		else
		{
			m_objectAnimTime += elapsed * m_animationSpeed;
			if (m_objectAnimTime >= m_objectAnimLength)
				m_objectAnimTime = m_objectAnimLength;
			else
				bDone = false;
		}
		if (fOldTime != m_objectAnimTime || m_animationTween != 0.0)
		{
			float fTime = MClamp(m_objectAnimTime, 0.0001f, m_objectAnimLength - 0.0001f);
			UpdateObjectAnimation(this, fTime, m_animationTween, m_tweenTicks, elapsed);
		}
		if (bDone)
		{
			SetAnimation(m_pState->m_AnimationHandle, m_pState->m_bPlayBackward, 0, m_pState->m_lowFrame, m_pState->m_highFrame, m_pState->m_animationSpeed, m_pState->m_animationTween, false, true);
		}
	}
}














void IInteractiveMesh::Tick(const TGTickParams& params) // STUB: SHH 0x103b3630 // Retail adds the UV rate through TVector2::operator+=(const TVector2&) (stdmathvector.h:74, absent here); with it, the frame is still 4 bytes short.
{
	if (!m_pMesh->m_pModel.IsResourceValid())
		return;
	if (m_dMeshStateSoundState.Length() && m_imsState != IMS_STATE_INACTIVE)
		CheckMeshStateSounds();
	if (m_dMeshStateFXState.Length() && m_imsState != IMS_STATE_INACTIVE)
		CheckMeshStateFX();
	if (m_dMeshStateChunkState.Length() && m_imsState != IMS_STATE_INACTIVE)
		CheckMeshStateChunks();
	TickState(params.elapsed);
	if (!IStandard->base.pIF->pDynamicParams->interactiveMesh &&
		m_imsState == IMS_STATE_ACTIVE &&
		!m_bHasAnim &&
		!m_dTouching.Length() &&
		!m_bShouldAlwaysTick &&
		!m_pType->m_bShouldAlwaysTick &&
		!m_pState->m_bShouldAlwaysTick &&
		!m_pState->m_dChangeState.Length() &&
		!m_dMeshStateSoundState.Length() &&
		!m_dMeshStateFXState.Length() &&
		!m_dMeshStateChunkState.Length())
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
	IMesh::Tick(params);
	if (m_dLinkedMeshMap.Length())
	{
		SnapLinkedMeshes(true);
		for (unsigned int i = 0, num = m_dLinkedMeshMap.Length(); i < num; ++i)
		{
			TLinkedMeshMapEntry& entry = m_dLinkedMeshMap.At(i);
			if (entry.m_bNeedsTick)
			{
				entry.m_bNeedsTick = false;
				if (!(entry.m_pIMesh->managerFlags & MANAGERFLAG_UNK8))
					entry.m_pIMesh->Tick(params);
			}
		}
	}
	if (params.elapsed != 0.0f)
	{
		for (unsigned int i = 0; i < MAX_UV_CHANNELS; ++i)
		{
			TVector2 delta = m_UVRates[i] * params.elapsed; m_UVS[i].x += delta.x; m_UVS[i].y += delta.y;
			if (m_UVS[i].x != 0.0f || m_UVS[i].y != 0.0f)
				m_pMesh->m_pModel->VisualHint_UVMod(m_UVS[i], i, TResource<TRndMaterial>::Null);
		}
	}
}

















#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
void IInteractiveMesh::RenderSetup(const TGTickParams& params) // STUB: SHH 0x103b3ae0 // code-exact once TRGBA::operator!= (stdcolor.h:232) is inline in StdColor.h and the five-argument Matrix4Transform (X360 stdmathmatrix_x360.hpp:199) is an inline in PC/StdMathMatrix_pc.hpp and called at the m_autoNavOffset transform
{
	static bool firstframebug = true;
	if (firstframebug)
	{
		IStandard->base.pIF->pDynamicParams->interactiveMesh = false;
		firstframebug = false;
	}

	if (IStandard->base.pIF->pDynamicParams->interactiveMesh)
	{
		TRGBA ErrorColor(1.0f, 1.0f, 0.0f, 0.0f);
		TRGBA WaitingColor(1.0f, 1.0f, 1.0f, 0.0f);
		TRGBA DoneColor(1.0f, 0.0f, 1.0f, 0.0f);

		static float pulse = 0.0f;
		pulse += params.elapsed * 2.0;
		if (pulse > 3.0)
			pulse = 0.0f;

		TMatrix4 pos(Mtx_GetWorld());
		TRnd3DPrim::Matrix(pos, 25.0f, 0.1f);
		TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_idsType.ToCharPtr(), pos.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
		pos.rl.y -= 3.0;
		TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_idsState.ToCharPtr(), pos.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
		for (unsigned int i = 0; i < m_pProfile->m_dProfileName.Length(); ++i)
		{
			pos.rl.y -= 3.0;
			TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_pProfile->m_dProfileName[i].ToCharPtr(), pos.rl, DoneColor);
		}
		for (unsigned int i = 0; i < m_dProfileName.Length(); ++i)
		{
			pos.rl.y -= 3.0;
			TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_dProfileName[i].ToCharPtr(), pos.rl, WaitingColor);
		}

		int stateIndex = GetStateBoundIndex(m_idsState);
		if (stateIndex > -1)
		{
			for (unsigned int j = 0, numj = m_dStateBounds[stateIndex].m_dBound.Length(); j < numj; ++j)
			{
				if (m_dStateBounds[stateIndex].m_dBound[j].m_pMeshAttachment)
				{
					TMatrix4 attTag = m_dStateBounds[stateIndex].m_dBound[j].m_pMeshAttachment->GetWorld();
					TRnd3DPrim::Matrix(attTag, 15.0f, 0.5f);
					TMatrix4 mat(attTag);
					mat.rl.y += 10.0;
					TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_dStateBounds[stateIndex].m_dBound[j].m_idsAttachmentName.ToCharPtr(), mat.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
					if (m_dStateBounds[stateIndex].m_dBound[j].m_pInteractiveAttachment && m_dStateBounds[stateIndex].m_dBound[j].m_pInteractiveAttachment->m_autoNavOffset.IsNonZero())
					{
						TVector transformed;
						Matrix4TransformList(&transformed, &attTag, &m_dStateBounds[stateIndex].m_dBound[j].m_pInteractiveAttachment->m_autoNavOffset, 1, sizeof(TVector));
						attTag.rl = transformed;
						TRnd3DPrim::Matrix(attTag, 20.0f, 0.2f);
						attTag.rl.y += 13.0;
						TRndFont::DebugText3D(TRndCamera::GetCurrent(), "AutoNav", attTag.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
					}
				}
			}
		}

		ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
		if (pCharacter && pCharacter->m_pMesh->IsAHOActive())
		{
			TMatrix4 matAHOTarget;
			TMatrix4 matAHO;
			pCharacter->m_pMesh->GetAHOTargetWorldMtx(matAHOTarget);
			pCharacter->m_pMesh->GetAHOWorldMtx(matAHO);
			TRnd3DPrim::Matrix(matAHOTarget, 10.0f, 1.0f);
			TRnd3DPrim::Matrix(matAHO, 6.0f, 3.0f);
			matAHO.rl.y += 10.0;
			matAHOTarget.rl.y += 6.0;
			if (pCharacter->m_pMesh->IsAHOTweenAtFinalTM())
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), "AHOAligned", matAHO.rl, TRGBA(1.0f, 0.0f, 1.0f, 0.0f));
			else
			{
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), "AHO", matAHO.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), "AHOTarget", matAHOTarget.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
			}
		}

		switch (m_imsState)
		{
		case IMS_STATE_ACTIVE:
			for (unsigned int i = 0, numi = m_dMeshStateSoundState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dMeshStateSoundState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveSound& iSound = m_pState->m_dSound[index];
				TMatrix4 mat;
				TMatrix4 mRes;
				TRGBA color;
				float height;
				float radius;
				int radial;
				TMatrix4 correction;
				correction = MMatrixFromAxisAng(-1.5707964f, TVector::NEG_UNITX);
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					correction.rl.z = 8.0f;
					color = ErrorColor;
					height = 8.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					correction.rl.z = 10.0f;
					color = WaitingColor;
					height = 10.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					correction.rl.z = pulse + 10.0;
					color = DoneColor;
					radius = pulse + 5.0;
					height = pulse + 10.0;
					radial = (int)pulse + 5;
				}
				if (!GetMount(iSound.m_idsMountName, mat) && !iSound.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				Matrix4Mul(&mRes, &correction, &mat);
				TRnd3DPrim::Cone(mRes, radius, height, color, 1, radial, true, false, -1);
				mat.rl.y += i * 3.0 + 8.0;
				TString output("Sound:%s Frame:%d Mount:%s Rand:%f Profile:", iSound.m_strSoundCueName.GetBufPtr(), iSound.m_frame, iSound.m_idsMountName.ToCharPtr(), iSound.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, numi = m_dMeshStateFXState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dMeshStateFXState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveFX& iFX = m_pState->m_dFX[index];
				TMatrix4 mat;
				TRGBA color;
				if (playState.m_state == IMS_PLAY_ERROR)
					color = ErrorColor;
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
					color = WaitingColor;
				else if (playState.m_state == IMS_PLAY_PLAYED)
					color = DoneColor;
				if (!GetMount(iFX.m_idsMountName, mat) && !iFX.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, pulse + 3.0, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 3.0;
				TString output("FX:%s Frame:%d Mount:%s Rand:%f Profile:", iFX.m_idsFXName.ToCharPtr(), iFX.m_frame, iFX.m_idsMountName.ToCharPtr(), iFX.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, numi = m_dMeshStateChunkState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dMeshStateChunkState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveChunk& iChunk = m_pState->m_dChunk[index];
				TMatrix4 mat;
				TRGBA color;
				float length;
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					length = 3.0f;
					color = ErrorColor;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					length = 3.0f;
					color = WaitingColor;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					length = pulse + 3.0;
					color = DoneColor;
				}
				if (!GetMount(iChunk.m_idsMountName, mat) && !iChunk.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, length, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 6.0;
				TString output("Chunk:%s Frame:%d Mount:%s Rand:%f Profile:", iChunk.m_chunkDef.m_template.m_meshSpec.m_file.GetFile(REMOVE_EXT), iChunk.m_frame, iChunk.m_idsMountName.ToCharPtr(), iChunk.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			break;
		case IMS_STATE_INTERACTING:
			for (unsigned int i = 0, num = m_dAttachmentSoundState.Length(); i < num; ++i)
			{
				TInteractivePlayState& playState = m_dAttachmentSoundState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveSound* pISound = NULL;
				if (m_bHasRequirements)
				{
					if (m_pScriptOverride)
						pISound = &m_pScriptOverride->m_dSound[index];
					else if (m_pInteractiveAttachment)
						pISound = &m_pInteractiveAttachment->m_dSound[index];
				}
				else
				{
					if (m_pScriptOverride)
					{
						if (m_pScriptOverride->m_pFailedSequence)
							pISound = &m_pScriptOverride->m_pFailedSequence->m_dSound[index];
					}
					else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pFailedSequence)
						pISound = &m_pInteractiveAttachment->m_pFailedSequence->m_dSound[index];
				}
				TMatrix4 mat;
				TMatrix4 mRes;
				TRGBA color;
				float height;
				float radius;
				int radial;
				TMatrix4 correction;
				correction = MMatrixFromAxisAng(-1.5707964f, TVector::NEG_UNITX);
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					correction.rl.z = 8.0f;
					color = ErrorColor;
					height = 8.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					correction.rl.z = 10.0f;
					color = WaitingColor;
					height = 10.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					correction.rl.z = pulse + 10.0;
					color = DoneColor;
					radius = pulse + 5.0;
					height = pulse + 10.0;
					radial = (int)pulse + 5;
				}
				if (!GetMount(pISound->m_idsMountName, mat) && !pISound->m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				Matrix4Mul(&mRes, &correction, &mat);
				TRnd3DPrim::Cone(mRes, radius, height, color, 1, radial, true, false, -1);
				mat.rl.y += i * 3.0 + 10.0;
				TString output("Sound:%s Frame:%d Mount:%s Rand:%f Profile:", pISound->m_strSoundCueName.GetBufPtr(), pISound->m_frame, pISound->m_idsMountName.ToCharPtr(), pISound->m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, num = m_dAttachmentFXState.Length(); i < num; ++i)
			{
				TInteractivePlayState& playState = m_dAttachmentFXState[i];
				TInteractiveFX* piFX = NULL;
				int index = playState.m_index;
				if (index < 0)
					continue;
				if (m_bHasRequirements)
				{
					if (m_pScriptOverride)
						piFX = &m_pScriptOverride->m_dFX[index];
					else if (m_pInteractiveAttachment)
						piFX = &m_pInteractiveAttachment->m_dFX[index];
				}
				else
				{
					if (m_pScriptOverride)
					{
						if (m_pScriptOverride->m_pFailedSequence)
							piFX = &m_pScriptOverride->m_pFailedSequence->m_dFX[index];
					}
					else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pFailedSequence)
						piFX = &m_pInteractiveAttachment->m_pFailedSequence->m_dFX[index];
				}
				TMatrix4 mat;
				TRGBA color;
				if (playState.m_state == IMS_PLAY_ERROR)
					color = ErrorColor;
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
					color = WaitingColor;
				else if (playState.m_state == IMS_PLAY_PLAYED)
					color = DoneColor;
				if (!GetMount(piFX->m_idsMountName, mat) && !piFX->m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, pulse + 3.0, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 3.0;
				TString output("FX:%s Frame:%d Mount:%s Rand:%f Profile:", piFX->m_idsFXName.ToCharPtr(), piFX->m_frame, piFX->m_idsMountName.ToCharPtr(), piFX->m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, num = m_dAttachmentChunkState.Length(); i < num; ++i)
			{
				TInteractivePlayState& playState = m_dAttachmentChunkState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveChunk* piChunk = NULL;
				if (m_bHasRequirements)
				{
					if (m_pScriptOverride)
						piChunk = &m_pScriptOverride->m_dChunk[index];
					else if (m_pInteractiveAttachment)
						piChunk = &m_pInteractiveAttachment->m_dChunk[index];
				}
				else
				{
					if (m_pScriptOverride)
					{
						if (m_pScriptOverride->m_pFailedSequence)
							piChunk = &m_pScriptOverride->m_pFailedSequence->m_dChunk[index];
					}
					else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pFailedSequence)
						piChunk = &m_pInteractiveAttachment->m_pFailedSequence->m_dChunk[index];
				}
				TMatrix4 mat;
				TRGBA color;
				float length;
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					length = 3.0f;
					color = ErrorColor;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					length = 3.0f;
					color = WaitingColor;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					length = pulse + 3.0;
					color = DoneColor;
				}
				if (!GetMount(piChunk->m_idsMountName, mat) && !piChunk->m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, length, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 6.0;
				TString output("Chunk:%s Frame:%d Mount:%s Rand:%f Profile:", piChunk->m_chunkDef.m_template.m_meshSpec.m_file.GetFile(REMOVE_EXT), piChunk->m_frame, piChunk->m_idsMountName.ToCharPtr(), piChunk->m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, numi = m_ddLinkedMeshSoundState.Length(); i < numi; ++i)
			{
				TLinkedMeshMapEntry& lmm = m_dLinkedMeshMap[i];
				TInternalLinkedMesh& ilm = m_dInternalLinkedMesh[i];
				for (unsigned int j = 0, numj = m_ddLinkedMeshSoundState[i].Length(); j < numj; ++j)
				{
					TInteractivePlayState& playState = m_ddLinkedMeshSoundState[i][j];
					int index = playState.m_index;
					if (index < 0)
						continue;
					TInteractiveSound& iSound = ilm.m_pLinkedMesh->m_dSound[index];
					TMatrix4 mat;
					TMatrix4 mRes;
					TRGBA color;
					float height;
					float radius;
					int radial;
					TMatrix4 correction;
					correction = MMatrixFromAxisAng(-1.5707964f, TVector::NEG_UNITX);
					if (playState.m_state == IMS_PLAY_ERROR)
					{
						correction.rl.z = 8.0f;
						color = ErrorColor;
						height = 8.0f;
						radius = 5.0f;
						radial = 5;
					}
					else if (playState.m_state == IMS_PLAY_NOTPLAYED)
					{
						correction.rl.z = 10.0f;
						color = WaitingColor;
						height = 10.0f;
						radius = 5.0f;
						radial = 5;
					}
					else if (playState.m_state == IMS_PLAY_PLAYED)
					{
						correction.rl.z = pulse + 10.0;
						color = DoneColor;
						radius = pulse + 5.0;
						height = pulse + 10.0;
						radial = (int)pulse + 5;
					}
					if (!GetMount(iSound.m_idsMountName, mat) && !iSound.m_idsMountName.IsEmpty() && color != ErrorColor)
						color.b += 0.8f;
					Matrix4Mul(&mRes, &correction, &mat);
					TRnd3DPrim::Cone(mRes, radius, height, color, 1, radial, true, false, -1);
					mat.rl.y += i * 3.0 + 6.0;
					TString output("Sound:%s Frame:%d Mount:%s Rand:%f Profile:", iSound.m_strSoundCueName.GetBufPtr(), iSound.m_frame, iSound.m_idsMountName.ToCharPtr(), iSound.m_randomness * 100.0);
					for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
						output += TString("%s ", m_dProfileName[j].ToCharPtr());
					TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
				}
			}
			for (unsigned int i = 0, numi = m_ddLinkedMeshFXState.Length(); i < numi; ++i)
			{
				TLinkedMeshMapEntry& ilm = m_dLinkedMeshMap[i];
				for (unsigned int j = 0, numj = m_ddLinkedMeshFXState[i].Length(); j < numj; ++j)
				{
					TInteractivePlayState& playState = m_ddLinkedMeshFXState[i][j];
					int index = playState.m_index;
					if (index < 0)
						continue;
					TInteractiveFX& iFX = m_dInternalLinkedMesh[i].m_pLinkedMesh->m_dFX[index];
					TMatrix4 mat;
					TRGBA color;
					if (playState.m_state == IMS_PLAY_ERROR)
						color = ErrorColor;
					else if (playState.m_state == IMS_PLAY_NOTPLAYED)
						color = WaitingColor;
					else if (playState.m_state == IMS_PLAY_PLAYED)
						color = DoneColor;
					if (!GetMount(iFX.m_idsMountName, mat) && !iFX.m_idsMountName.IsEmpty() && color != ErrorColor)
						color.b += 0.8f;
					TRnd3DPrim::Arrow(mat, pulse + 3.0, 2.0f, color, false, -1, TVector::UNITY);
					mat.rl.y += i * 3.0 + 3.0;
					TString output("FX:%s Frame:%d Mount:%s Rand:%f Profile:", iFX.m_idsFXName.ToCharPtr(), iFX.m_frame, iFX.m_idsMountName.ToCharPtr(), iFX.m_randomness * 100.0);
					for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
						output += TString("%s ", m_dProfileName[j].ToCharPtr());
					TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
				}
			}
			for (unsigned int i = 0, numi = m_ddLinkedMeshChunkState.Length(); i < numi; ++i)
			{
				for (unsigned int j = 0, numj = m_ddLinkedMeshChunkState[i].Length(); j < numj; ++j)
				{
					TInteractivePlayState& playState = m_ddLinkedMeshChunkState[i][j];
					int index = playState.m_index;
					if (index < 0)
						continue;
					TInteractiveChunk& iChunk = m_dInternalLinkedMesh[i].m_pLinkedMesh->m_dChunk[index];
					TMatrix4 mat;
					TRGBA color;
					float length;
					if (playState.m_state == IMS_PLAY_ERROR)
					{
						length = 3.0f;
						color = ErrorColor;
					}
					else if (playState.m_state == IMS_PLAY_NOTPLAYED)
					{
						length = 3.0f;
						color = WaitingColor;
					}
					else if (playState.m_state == IMS_PLAY_PLAYED)
					{
						length = pulse + 3.0;
						color = DoneColor;
					}
					if (!GetMount(iChunk.m_idsMountName, mat) && !iChunk.m_idsMountName.IsEmpty() && color != ErrorColor)
						color.b += 0.8f;
					TRnd3DPrim::Arrow(mat, length, 2.0f, color, false, -1, TVector::UNITY);
					mat.rl.y += i * 3.0 + 6.0;
					TString output("Chunk:%s Frame:%d Mount:%s Rand:%f Profile:", iChunk.m_chunkDef.m_template.m_meshSpec.m_file.GetFile(REMOVE_EXT), iChunk.m_frame, iChunk.m_idsMountName.ToCharPtr(), iChunk.m_randomness * 100.0);
					for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
						output += TString("%s ", m_dProfileName[j].ToCharPtr());
					TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
				}
			}
			break;
		case IMS_STATE_CHANGESTATE:
			for (unsigned int i = 0, numi = m_dChangeStateSoundState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dChangeStateSoundState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveSound& iSound = m_pChangeState->m_dSound[index];
				TMatrix4 mat;
				TMatrix4 mRes;
				TRGBA color;
				float height;
				float radius;
				int radial;
				TMatrix4 correction;
				correction = MMatrixFromAxisAng(-1.5707964f, TVector::NEG_UNITX);
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					correction.rl.z = 8.0f;
					color = ErrorColor;
					height = 8.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					correction.rl.z = 10.0f;
					color = WaitingColor;
					height = 10.0f;
					radius = 5.0f;
					radial = 5;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					correction.rl.z = pulse + 10.0;
					color = DoneColor;
					radius = pulse + 5.0;
					height = pulse + 10.0;
					radial = (int)pulse + 5;
				}
				if (!GetMount(iSound.m_idsMountName, mat) && !iSound.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				Matrix4Mul(&mRes, &correction, &mat);
				TRnd3DPrim::Cone(mRes, radius, height, color, 1, radial, true, false, -1);
				mat.rl.y += i * 3.0 + 8.0;
				TString output("Sound:%s Frame:%d Mount:%s Rand:%f Profile:", iSound.m_strSoundCueName.GetBufPtr(), iSound.m_frame, iSound.m_idsMountName.ToCharPtr(), iSound.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, numi = m_dChangeStateFXState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dChangeStateFXState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveFX& iFX = m_pChangeState->m_dFX[index];
				TMatrix4 mat;
				TRGBA color;
				if (playState.m_state == IMS_PLAY_ERROR)
					color = ErrorColor;
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
					color = WaitingColor;
				else if (playState.m_state == IMS_PLAY_PLAYED)
					color = DoneColor;
				if (!GetMount(iFX.m_idsMountName, mat) && !iFX.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, pulse + 3.0, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 3.0;
				TString output("FX:%s Frame:%d Mount:%s Rand:%f Profile:", iFX.m_idsFXName.ToCharPtr(), iFX.m_frame, iFX.m_idsMountName.ToCharPtr(), iFX.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			for (unsigned int i = 0, numi = m_dChangeStateChunkState.Length(); i < numi; ++i)
			{
				TInteractivePlayState& playState = m_dChangeStateChunkState[i];
				int index = playState.m_index;
				if (index < 0)
					continue;
				TInteractiveChunk& iChunk = m_pChangeState->m_dChunk[index];
				TMatrix4 mat;
				TRGBA color;
				float length;
				if (playState.m_state == IMS_PLAY_ERROR)
				{
					length = 3.0f;
					color = ErrorColor;
				}
				else if (playState.m_state == IMS_PLAY_NOTPLAYED)
				{
					length = 3.0f;
					color = WaitingColor;
				}
				else if (playState.m_state == IMS_PLAY_PLAYED)
				{
					length = pulse + 3.0;
					color = DoneColor;
				}
				if (!GetMount(iChunk.m_idsMountName, mat) && !iChunk.m_idsMountName.IsEmpty() && color != ErrorColor)
					color.b += 0.8f;
				TRnd3DPrim::Arrow(mat, length, 2.0f, color, false, -1, TVector::UNITY);
				mat.rl.y += i * 3.0 + 6.0;
				TString output("Chunk:%s Frame:%d Mount:%s Rand:%f Profile:", iChunk.m_chunkDef.m_template.m_meshSpec.m_file.GetFile(REMOVE_EXT), iChunk.m_frame, iChunk.m_idsMountName.ToCharPtr(), iChunk.m_randomness * 100.0);
				for (unsigned int j = 0; j < m_dProfileName.Length(); ++j)
					output += TString("%s ", m_dProfileName[j].ToCharPtr());
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), output.GetBufPtr(), mat.rl, color);
			}
			break;
		}
	}
}























































































void IInteractiveMesh::TickState(float elapsed) // FUNCTION: SHH 0x103b8f70
{
	switch (m_imsState)
	{
	case IMS_STATE_ACTIVE:
		if (m_bHasAnim)
			Active(elapsed);
		if (m_imsState == IMS_STATE_ACTIVE)
			CheckChangeStates(elapsed);
		break;
	case IMS_STATE_AUTOMATIC_START:
		AutomaticStartInteraction(false, false);
		if (m_imsState == IMS_STATE_AUTOMATIC_START && m_pState->m_dChangeState.Length() != 0)
			CheckChangeStates(elapsed);
		break;
	case IMS_STATE_INTERACTING:
		Interaction(elapsed);
		break;
	case IMS_STATE_INTERRUPTING:
		Interruption(elapsed);
		break;
	case IMS_STATE_ATTEMPT_SUCCESS:
		if (TickLinkedMeshes(elapsed))
			FinishSuccess();
		break;
	case IMS_STATE_ATTEMPT_FAILED:
		if (TickLinkedMeshes(elapsed))
			FinishFailed();
		break;
	case IMS_STATE_ATTEMPT_INTERRUPTED:
		if (m_interruptionMode == 1 || m_interruptionMode == 0)
		{
			if (TickLinkedMeshes(elapsed))
				FinishInterrupted();
		}
		break;
	case IMS_STATE_CHANGESTATE_SUCESSS:
		if (TickLinkedMeshes(elapsed))
			FinishChangeState();
		break;
	case IMS_STATE_CHANGESTATE:
		ChangeState(elapsed);
		break;
	case IMS_STATE_INTERRUPTION_CHANGESTATE:
		InterruptionChangeState(elapsed);
		break;
	}
}









void IInteractiveMesh::Interrupt(int mode) // FUNCTION: SHH 0x103b9140
{
	SetInterruptionMode(mode);
	Interrupt();
}
void IInteractiveMesh::Interrupt() // FUNCTION: SHH 0x103b9170
{

	if (m_imsState == IMS_STATE_INTERRUPTING || m_imsState == IMS_STATE_ATTEMPT_INTERRUPTED)
		return;

	m_bHasBeenInterrupted = true;
	m_imsState = IMS_STATE_INTERRUPTING;
	m_bIsInSequence = false;

	ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_characterID, false));
	if (pCharacter)
	{
		if (pCharacter->m_pMesh->IsAHOActive())
			pCharacter->m_pMesh->StopPositioningUsingAHO();
		pCharacter->Event_IMSInterrupt();
	}

	if (m_dTriggerOnInterruption.Length())
		ActivateTriggerList(m_dTriggerOnInterruption, 100.0f);

	TickState(0.0f);
}




void IInteractiveMesh::SetInterruptionMode(int mode) // FUNCTION: SHH 0x103b9250
{
	m_interruptionMode = mode;
}

void IInteractiveMesh::NotifyCharacterTrans(const char* SequenceName) // FUNCTION: SHH 0x103b9270
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_characterID, false));
	if (!pCharacter)
		return;

	scripting::TSequence* pSequence = pCharacter->FindSequence(SequenceName);
	if (!pSequence)
		return;

	m_pSequence = pSequence;
}

void IInteractiveMesh::Finish() // FUNCTION: SHH 0x103b92d0
{
	m_pSequence = 0;
}

void IInteractiveMesh::StopStateSounds() // FUNCTION: SHH 0x103b92f0
{
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, numi = m_dMeshStateSoundState.Length(); i < numi; ++i)
		pSoundAPI->StopSound(m_dMeshStateSoundState[i].m_hSound, 0);
}

void IInteractiveMesh::StopChangeStateSounds() // FUNCTION: SHH 0x103b9360
{
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, numi = m_dChangeStateSoundState.Length(); i < numi; ++i)
		pSoundAPI->StopSound(m_dChangeStateSoundState[i].m_hSound, 0);
}

void IInteractiveMesh::CheckMeshStateSounds() // FUNCTION: SHH 0x103b93d0
{
	if (!m_pState->m_bContinueStateSoundsDuringInteraction && m_imsState != IMS_STATE_ACTIVE)
		return;
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, num = m_dMeshStateSoundState.Length(); i < num; ++i)
	{
		TInteractivePlayState& playState = m_dMeshStateSoundState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveSound& iSound = m_pState->m_dSound[index];
		TMatrix4 pos;
		GetMount(iSound.m_idsMountName, pos);
		TVector PlayerPos = TGO::GetPlayer()->Mtx_GetPosition();
		TVector diff = PlayerPos - pos.rl;
		float LenSq = diff.LengthSquared();
		if (playState.m_state == IMS_PLAY_ERROR)
		{ // R36: empty branch in the original (X360 _d lines 9620-9621 hold no code): a sound that failed stays failed
		}
		else if (LenSq > playState.m_soundAttenuationRange + playState.m_soundAttenuationRange * 0.1f)
		{
			if (playState.m_state == IMS_PLAY_PLAYED)
				pSoundAPI->StopSound(playState.m_hSound, 0);
			playState.m_state = IMS_PLAY_NOTPLAYED;
		}
		else if (LenSq < playState.m_soundAttenuationRange - playState.m_soundAttenuationRange * 0.1f)
		{
			if (playState.m_state == IMS_PLAY_NOTPLAYED)
			{
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > iSound.m_randomness)
				{ // R36: empty branch in the original (X360 _d lines 9633-9634 hold no code): the random roll skips this sound
				}
				else if (!iSound.m_idsMountName.IsEmpty())
				{
					TMatrix4 mat;
					GetMount(iSound.m_idsMountName, mat);
					if (!pSoundAPI->Play(playState.m_hSound, TString(), iSound.m_strSoundCueName, &mat))
						playState.m_state = IMS_PLAY_ERROR;
				}
				else
				{
					if (!pSoundAPI->Play(playState.m_hSound, TString(), iSound.m_strSoundCueName, 0, true))
						playState.m_state = IMS_PLAY_ERROR;
				}
			}
		}
	}
}



void IInteractiveMesh::StopAttachmentSounds() // FUNCTION: SHH 0x103b9840
{
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, numi = m_dAttachmentSoundState.Length(); i < numi; ++i)
		pSoundAPI->StopSound(m_dAttachmentSoundState[i].m_hSound, 0);
}
void IInteractiveMesh::CheckChangeStateSounds(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103b98b0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();

	for (unsigned int i = 0, numi = m_dChangeStateSoundState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dChangeStateSoundState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveSound& soundData = m_pChangeState->m_dSound[index];

		if (soundData.m_frame >= LowFrame && soundData.m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > soundData.m_randomness)
					break;

				if (!soundData.m_idsMountName.IsEmpty())
				{
					TMatrix4 mat;
					GetMount(soundData.m_idsMountName, mat);
					if (!pSoundAPI->Play(playState.m_hSound, TString(), soundData.m_strSoundCueName, &mat))
						playState.m_state = IMS_PLAY_ERROR;
				}
				else
				{
					if (!pSoundAPI->Play(playState.m_hSound, TString(), soundData.m_strSoundCueName, 0, true))
						playState.m_state = IMS_PLAY_ERROR;
				}
				break;
			}
		}
	}
}

void IInteractiveMesh::CheckChangeStateModifyMesh(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103b9c00
{
	if (!m_pChangeState)
		return;

	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	ModfiyMeshParts(this, m_pChangeState->m_dMeshModify, LowFrame, HighFrame);
}


void IInteractiveMesh::StopLinkedMeshSounds() // FUNCTION: SHH 0x103b9cb0
{
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, num = m_ddLinkedMeshSoundState.Length(); i < num; ++i)
	{
		for (unsigned int j = 0, count = m_ddLinkedMeshSoundState[i].Length(); j < count; ++j)
			pSoundAPI->StopSound(m_ddLinkedMeshSoundState[i][j].m_hSound, 0);
	}
}

void IInteractiveMesh::StopAllSounds() // FUNCTION: SHH 0x103b9d70
{
	StopAttachmentSounds();
	StopLinkedMeshSounds();
	StopChangeStateSounds();
	StopStateSounds();
}

void IInteractiveMesh::CheckLinkedMeshSounds(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103b9da0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, numi = m_ddLinkedMeshSoundState.Length(); i < numi; ++i)
	{
		TLinkedMeshMapEntry& mapEntry = m_dLinkedMeshMap.At(i);
		TInternalLinkedMesh& internalMesh = m_dInternalLinkedMesh.At(i);
		for (unsigned int j = 0, numj = m_ddLinkedMeshSoundState.At(i).Length(); j < numj; ++j)
		{
			TInteractivePlayState& playState = m_ddLinkedMeshSoundState.At(i)[j];
			int index = playState.m_index;
			if (index < 0)
				continue;
			TInteractiveSound& soundData = internalMesh.m_pLinkedMesh->m_dSound[index];
			if (soundData.m_frame >= LowFrame && soundData.m_frame <= HighFrame)
			{
				switch (playState.m_state)
				{
				case IMS_PLAY_NOTPLAYED:
					playState.m_state = IMS_PLAY_PLAYED;
					if (TGO::Rand(1.0f) > soundData.m_randomness)
						break;
					if (!soundData.m_idsMountName.IsEmpty())
					{
						TMatrix4 mat;
						GetMount(soundData.m_idsMountName, mat);
						if (!pSoundAPI->Play(playState.m_hSound, TString(), soundData.m_strSoundCueName, &mat))
							playState.m_state = IMS_PLAY_ERROR;
					}
					else
					{
						if (!pSoundAPI->Play(playState.m_hSound, TString(), soundData.m_strSoundCueName, 0, true))
							playState.m_state = IMS_PLAY_ERROR;
					}
					break;
				}
			}
		}
	}
}




void IInteractiveMesh::CheckLinkedMeshModifyMesh(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103ba1c0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	for (unsigned int i = 0; i < m_dInternalLinkedMesh.Length(); ++i)
		ModfiyMeshParts(this, m_dInternalLinkedMesh.At(i).m_dMeshModify, LowFrame, HighFrame);
}


void IInteractiveMesh::CheckAttachmentSounds(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103ba290
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	for (unsigned int i = 0, numi = m_dAttachmentSoundState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dAttachmentSoundState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveSound* pSoundData = 0;
		if (m_bHasRequirements)
		{
			if (m_pScriptOverride)
				pSoundData = &m_pScriptOverride->m_dSound[index];
			else if (m_pInteractiveAttachment)
				pSoundData = &m_pInteractiveAttachment->m_dSound[index];
		}
		else
		{
			if (m_pScriptOverride)
			{
				if (m_pScriptOverride->m_pFailedSequence)
					pSoundData = &m_pScriptOverride->m_pFailedSequence->m_dSound[index];
			}
			else if (m_pInteractiveAttachment)
			{
				if (m_pInteractiveAttachment->m_pFailedSequence)
					pSoundData = &m_pInteractiveAttachment->m_pFailedSequence->m_dSound[index];
			}
		}
		if (pSoundData->m_frame >= LowFrame && pSoundData->m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > pSoundData->m_randomness)
					break;
				if (!pSoundData->m_idsMountName.IsEmpty())
				{
					TMatrix4 mat;
					GetMount(pSoundData->m_idsMountName, mat);
					if (!pSoundAPI->Play(playState.m_hSound, TString(), pSoundData->m_strSoundCueName, &mat))
						playState.m_state = IMS_PLAY_ERROR;
				}
				else
				{
					if (!pSoundAPI->Play(playState.m_hSound, TString(), pSoundData->m_strSoundCueName, 0, true))
						playState.m_state = IMS_PLAY_ERROR;
				}
				break;
			}
		}
	}
}





void IInteractiveMesh::StopStateFX() // FUNCTION: SHH 0x103ba750
{
	for (unsigned int i = 0, numi = m_dMeshStateFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dMeshStateFXState.At(i);
		if (playState.m_pFX)
			playState.m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	}
}

void IInteractiveMesh::StopChangeStateFX() // FUNCTION: SHH 0x103ba7e0
{
	for (unsigned int i = 0, numi = m_dChangeStateFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dChangeStateFXState.At(i);
		if (playState.m_pFX)
			playState.m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	}
}
void IInteractiveMesh::CheckMeshStateFX() // FUNCTION: SHH 0x103ba870
{
	if (!m_pState->m_bContinueStateFXDuringInteraction && m_imsState != IMS_STATE_ACTIVE)
		return;

	for (unsigned int i = 0, numi = m_dMeshStateFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dMeshStateFXState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveFX& fxInfo = m_pState->m_dFX[index];

		if (!playState.m_pFX)
		{
			playState.m_pFX = IFXHandleManager::SpawnTransientEffect(fxInfo.m_idsFXName);
			if (playState.m_pFX)
			{
				TMatrix4 pos;
				GetMount(fxInfo.m_idsMountName, pos);
				playState.m_pFX->SetPosition(pos);
				playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
			}
		}
		else if (!playState.m_pFX->IsActive())
			playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
		if (playState.m_pFX && playState.m_pFX->IsActive())
		{
			TMatrix4 pos;
			GetMount(fxInfo.m_idsMountName, pos);
			playState.m_pFX->SetPosition(pos);
		}
	}
}




void IInteractiveMesh::StopAttachmentFX() // FUNCTION: SHH 0x103baab0
{
	for (unsigned int i = 0, numi = m_dAttachmentFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dAttachmentFXState.At(i);
		if (playState.m_pFX)
			playState.m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	}
}
void IInteractiveMesh::CheckChangeStateFX(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bab40
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	for (unsigned int i = 0, numi = m_dChangeStateFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dChangeStateFXState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveFX& fxInfo = m_pChangeState->m_dFX[index];

		if (fxInfo.m_frame >= LowFrame && fxInfo.m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > fxInfo.m_randomness)
					break;
			case IMS_PLAY_INFINITE:
				if (!playState.m_pFX)
				{
					playState.m_pFX = IFXHandleManager::SpawnTransientEffect(fxInfo.m_idsFXName);
					if (playState.m_pFX)
					{
						TMatrix4 pos;
						GetMount(fxInfo.m_idsMountName, pos);
						playState.m_pFX->SetPosition(pos);
						playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
					}
				}
				else if (!playState.m_pFX->IsActive())
					playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
				break;
			}
		}
		if (playState.m_pFX && playState.m_pFX->IsActive())
		{
			TMatrix4 pos;
			GetMount(fxInfo.m_idsMountName, pos);
			playState.m_pFX->SetPosition(pos);
		}
	}
}


void IInteractiveMesh::StopLinkedMeshFX() // FUNCTION: SHH 0x103bae70
{
	for (unsigned int i = 0, numi = m_ddLinkedMeshFXState.Length(); i < numi; ++i)
	{
		for (unsigned int j = 0, numj = m_ddLinkedMeshFXState[i].Length(); j < numj; ++j)
		{
			TInteractivePlayState& playState = m_ddLinkedMeshFXState[i].At(j);
			if (playState.m_pFX)
				playState.m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		}
	}
}


void IInteractiveMesh::StopAllFX() // FUNCTION: SHH 0x103baf60
{
	if (m_dAttachmentFXState.Length())
		StopAttachmentFX();
	if (m_ddLinkedMeshFXState.Length())
		StopLinkedMeshFX();
	if (m_dChangeStateFXState.Length())
		StopChangeStateFX();
	if (m_dMeshStateFXState.Length())
		StopStateFX();
}
void IInteractiveMesh::CheckLinkedMeshFX(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bafe0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);
	for (unsigned int i = 0, numi = m_ddLinkedMeshFXState.Length(); i < numi; ++i)
	{
		TLinkedMeshMapEntry& ilm = m_dLinkedMeshMap[i];
		for (unsigned int j = 0, numj = m_ddLinkedMeshFXState[i].Length(); j < numj; ++j)
		{
			TInteractivePlayState& playState = m_ddLinkedMeshFXState[i][j];
			int index = playState.m_index;
			if (index < 0)
				continue;
			TInteractiveFX& iFX = m_dInternalLinkedMesh[i].m_pLinkedMesh->m_dFX[index];
			if (iFX.m_frame >= LowFrame && iFX.m_frame <= HighFrame)
			{
				switch (playState.m_state)
				{
				case IMS_PLAY_NOTPLAYED:
					playState.m_state = IMS_PLAY_PLAYED;
					if (TGO::Rand(1.0f) > iFX.m_randomness)
						break;
				case IMS_PLAY_INFINITE:
					if (!playState.m_pFX)
					{
						playState.m_pFX = IFXHandleManager::SpawnTransientEffect(iFX.m_idsFXName);
						if (playState.m_pFX)
						{
							if (iFX.m_idsMountName.IsEmpty())
								playState.m_pFX->SetPosition(ilm.m_pIMesh->Mtx_GetWorld());
							else
							{
								TMatrix4 pos;
								GetMount(iFX.m_idsMountName, pos);
								playState.m_pFX->SetPosition(pos);
							}
							playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
						}
					}
					else if (!playState.m_pFX->IsActive())
						playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
					break;
				}
			}
			if (playState.m_pFX)
			{
				if (iFX.m_idsMountName.IsEmpty())
					playState.m_pFX->SetPosition(ilm.m_pIMesh->Mtx_GetWorld());
				else
				{
					TMatrix4 pos;
					GetMount(iFX.m_idsMountName, pos);
					playState.m_pFX->SetPosition(pos);
				}
			}
		}
	}
}








void IInteractiveMesh::CheckAttachmentFX(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bb4c0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	for (unsigned int i = 0, numi = m_dAttachmentFXState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dAttachmentFXState.At(i);
		TInteractiveFX* pFxInfo = 0;
		int index = playState.m_index;
		if (index < 0)
			continue;

		if (m_bHasRequirements)
		{
			if (m_pScriptOverride)
				pFxInfo = &m_pScriptOverride->m_dFX[index];
			else if (m_pInteractiveAttachment)
				pFxInfo = &m_pInteractiveAttachment->m_dFX[index];
		}
		else
		{
			if (m_pScriptOverride)
			{
				if (m_pScriptOverride->m_pFailedSequence)
					pFxInfo = &m_pScriptOverride->m_pFailedSequence->m_dFX[index];
			}
			else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pFailedSequence)
				pFxInfo = &m_pInteractiveAttachment->m_pFailedSequence->m_dFX[index];
		}

		if (pFxInfo->m_frame >= LowFrame && pFxInfo->m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > pFxInfo->m_randomness)
					break;
			case IMS_PLAY_INFINITE:
				if (!playState.m_pFX)
				{
					playState.m_pFX = IFXHandleManager::SpawnTransientEffect(pFxInfo->m_idsFXName);
					if (playState.m_pFX)
					{
						TMatrix4 pos;
						GetMount(pFxInfo->m_idsMountName, pos);
						playState.m_pFX->SetPosition(pos);
						playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
					}
				}
				else if (!playState.m_pFX->IsActive())
					playState.m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
				break;
			}
		}
		if (playState.m_pFX && playState.m_pFX->IsActive())
		{
			TMatrix4 pos;
			GetMount(pFxInfo->m_idsMountName, pos);
			playState.m_pFX->SetPosition(pos);
		}
	}
}





#include "Chunk.h"

void IInteractiveMesh::StopStateChunks() // FUNCTION: SHH 0x103bb930
{
	for (unsigned int i = 0, numChunks = m_dMeshStateChunkState.Length(); i < numChunks; ++i)
	{
		TInteractivePlayState& state = m_dMeshStateChunkState.At(i);
		if (state.m_pChunk)
		{
			state.m_pChunk->Kill();
			state.m_pChunk = 0;
		}
	}
}

void IInteractiveMesh::StopChangeStateChunks() // FUNCTION: SHH 0x103bb9c0
{
	for (unsigned int i = 0, numChunks = m_dChangeStateChunkState.Length(); i < numChunks; ++i)
	{
		TInteractivePlayState& state = m_dChangeStateChunkState.At(i);
		if (state.m_pChunk)
		{
			state.m_pChunk->Kill();
			state.m_pChunk = 0;
		}
	}
}
#include "IWoundManager.h"
void IInteractiveMesh::SetupChunk(TInteractivePlayState& ChunkState) // FUNCTION: SHH 0x103bba50
{
	TInteractiveChunk* pChunkTemplate = ChunkState.m_pChunkTemplate;
	for (unsigned int i = 0, numi = pChunkTemplate->m_chunkDef.m_template.GetNumMeshes(); i < numi; ++i)
	{
		int meshIndex = pChunkTemplate->m_meshIndex;
		if (pChunkTemplate->m_idsChunkType == TIDStringLiteral("RandomSubMeshIndex"))
		{
			if (meshIndex)
				meshIndex = TGO::RandInt(meshIndex);
			else
				meshIndex = TGO::RandInt(numi);
			i = numi;
		}
		else if (pChunkTemplate->m_idsChunkType == TIDStringLiteral("AllSubMeshs"))
		{
			meshIndex = i;
		}
		else if (pChunkTemplate->m_idsChunkType == TIDStringLiteral("SpecificSubMeshIndex"))
		{
			i = numi;
		}

		TMatrix4 mat;
		GetMount(pChunkTemplate->m_idsMountName, mat);
		mat.rl.Zero();
		TVector LinearVelocity;
		Matrix3TransformList(&LinearVelocity, mat.Get_Matrix3(), &pChunkTemplate->m_linearVelocity, 1, sizeof(TVector));
		if (pChunkTemplate->m_randomVelocityHorizontal != 0.0 || pChunkTemplate->m_randomVelocityHorizontalDeviation != 0.0 || pChunkTemplate->m_randomVelocityVerticalBias != 0.0)
		{
			TVector randVel;
			randVel.x = 1.0f - TGO::Rand(2.0f);
			randVel.z = 1.0f - TGO::Rand(2.0f);
			randVel.y = TGO::Rand(pChunkTemplate->m_randomVelocityVerticalBias);
			randVel.Normalize();
			float speed = pChunkTemplate->m_randomVelocityHorizontal + (pChunkTemplate->m_randomVelocityHorizontalDeviation - TGO::Rand(pChunkTemplate->m_randomVelocityHorizontalDeviation) * 2.0f);
			randVel.x *= speed;
			randVel.y *= speed;
			randVel.z *= speed;
			LinearVelocity.x += randVel.x;
			LinearVelocity.y += randVel.y;
			LinearVelocity.z += randVel.z;
		}

		ChunkSystem::TSpawningChunk chunk = ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnBegin();
		ChunkSystem::TChunk* pChunk = chunk.Inst();
		pChunkTemplate->m_chunkDef.m_template.SetupChunk(pChunk, meshIndex, 0);
		pChunk->m_props = pChunkTemplate->m_chunkDef.m_physicsProps;
		pChunk->m_commonProps = &pChunkTemplate->m_chunkDef.m_sharedPhysicsProps;
		pChunk->m_owner = (IObject*)IWoundManager::GetSingleton();
		pChunk->EnableTimer(true);
		pChunk->m_position = mat.rl;
		pChunk->m_orientation.Set(mat);
		pChunk->m_velocity += LinearVelocity;
		ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnEnd(chunk);
	}
}

void IInteractiveMesh::CheckMeshStateChunks() // FUNCTION: SHH 0x103bc1c0
{
	if (!m_pState->m_bContinueStateChunksDuringInteraction && m_imsState != IMS_STATE_ACTIVE)
		return;

	for (unsigned int i = 0, numi = m_dMeshStateChunkState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dMeshStateChunkState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;

		if (!playState.m_pChunk)
		{
			SetupChunk(playState);
		}
		else if (!playState.m_pChunk->IsExpired())
		{
			playState.m_pChunk->Kill();
			playState.m_pChunk = 0;
			SetupChunk(playState);
		}
	}
}



void IInteractiveMesh::StopAttachmentChunks() // FUNCTION: SHH 0x103bc2d0
{
	for (unsigned int i = 0, numChunks = m_dAttachmentChunkState.Length(); i < numChunks; ++i)
	{
		TInteractivePlayState& state = m_dAttachmentChunkState.At(i);
		if (state.m_pChunk)
		{
			state.m_pChunk->Kill();
			state.m_pChunk = 0;
		}
	}
}
void IInteractiveMesh::CheckChangeStateChunks(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bc360
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);
	for (unsigned int i = 0, numi = m_dChangeStateChunkState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dChangeStateChunkState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;
		TInteractiveChunk& chunkData = m_pChangeState->m_dChunk[index];
		if (chunkData.m_frame >= LowFrame && chunkData.m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;

				if (TGO::Rand(1.0f) > chunkData.m_randomness)
					break;

			case IMS_PLAY_INFINITE:

				if (!playState.m_pChunk)

					SetupChunk(playState);
				else if (!playState.m_pChunk->IsExpired())
				{
					playState.m_pChunk->Kill();
					playState.m_pChunk = 0;
					SetupChunk(playState);
				}
				break;
			}
		}
	}
}

void IInteractiveMesh::StopLinkedMeshChunks() // FUNCTION: SHH 0x103bc540
{
	for (unsigned int i = 0, numi = m_ddLinkedMeshChunkState.Length(); i < numi; ++i)
	{
		for (unsigned int j = 0, numj = m_ddLinkedMeshChunkState[i].Length(); j < numj; ++j)
		{
			TInteractivePlayState& state = m_ddLinkedMeshChunkState[i].At(j);
			if (state.m_pChunk)
			{
				state.m_pChunk->Kill();
				state.m_pChunk = 0;
			}
		}
	}
}


void IInteractiveMesh::StopAllChunks() // FUNCTION: SHH 0x103bc630
{
	if (m_dAttachmentChunkState.Length())
		StopAttachmentChunks();
	if (m_ddLinkedMeshChunkState.Length())
		StopLinkedMeshChunks();
	if (m_dChangeStateChunkState.Length())
		StopChangeStateChunks();
	if (m_dMeshStateChunkState.Length())
		StopStateChunks();
}
void IInteractiveMesh::CheckLinkedMeshChunks(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bc6b0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	for (unsigned int i = 0, numi = m_ddLinkedMeshChunkState.Length(); i < numi; ++i)
	{
		for (unsigned int j = 0, numj = m_ddLinkedMeshChunkState[i].Length(); j < numj; ++j)
		{
			TInteractivePlayState& playState = m_ddLinkedMeshChunkState[i].At(j);
			int index = playState.m_index;
			if (index < 0)
				continue;
			TInteractiveChunk& chunkData = m_dInternalLinkedMesh[i].m_pLinkedMesh->m_dChunk[index];
			if (chunkData.m_frame >= LowFrame && chunkData.m_frame <= HighFrame)
			{
				switch (playState.m_state)
				{
				case IMS_PLAY_NOTPLAYED:
					playState.m_state = IMS_PLAY_PLAYED;
					if (TGO::Rand(1.0f) > chunkData.m_randomness)
						break;
				case IMS_PLAY_INFINITE:
					if (!playState.m_pChunk)
						SetupChunk(playState);
					else if (!playState.m_pChunk->IsExpired())
					{
						playState.m_pChunk->Kill();
						playState.m_pChunk = 0;
						SetupChunk(playState);
					}
					break;
				}
			}
		}
	}
}




void IInteractiveMesh::CheckAttachmentChunks(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bc900
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	for (unsigned int i = 0, numi = m_dAttachmentChunkState.Length(); i < numi; ++i)
	{
		TInteractivePlayState& playState = m_dAttachmentChunkState.At(i);
		int index = playState.m_index;
		if (index < 0)
			continue;

		TInteractiveChunk* pChunkData = 0;
		if (m_bHasRequirements)
		{
			if (m_pScriptOverride)
				pChunkData = &m_pScriptOverride->m_dChunk[index];
			else if (m_pInteractiveAttachment)
				pChunkData = &m_pInteractiveAttachment->m_dChunk[index];
		}
		else
		{
			if (m_pScriptOverride)
			{
				if (m_pScriptOverride->m_pFailedSequence)
					pChunkData = &m_pScriptOverride->m_pFailedSequence->m_dChunk[index];
			}
			else if (m_pInteractiveAttachment && m_pInteractiveAttachment->m_pFailedSequence)
				pChunkData = &m_pInteractiveAttachment->m_pFailedSequence->m_dChunk[index];
		}

		if (pChunkData->m_frame >= LowFrame && pChunkData->m_frame <= HighFrame)
		{
			switch (playState.m_state)
			{
			case IMS_PLAY_NOTPLAYED:
				playState.m_state = IMS_PLAY_PLAYED;
				if (TGO::Rand(1.0f) > pChunkData->m_randomness)
					break;
			case IMS_PLAY_INFINITE:
				if (!playState.m_pChunk)
					SetupChunk(playState);
				else if (!playState.m_pChunk->IsExpired())
				{
					playState.m_pChunk->Kill();
					playState.m_pChunk = 0;
					SetupChunk(playState);
				}
				break;
			}
		}
	}
}






void IInteractiveMesh::CheckAttachmentModifyMesh(float BeginingFrame, float Endframe) // FUNCTION: SHH 0x103bcbc0
{
	float LowFrame = min(BeginingFrame, Endframe);
	float HighFrame = max(BeginingFrame, Endframe);

	if (m_bHasRequirements)
	{
		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_dMeshModify.Length())
				ModfiyMeshParts(this, m_pScriptOverride->m_dMeshModify, LowFrame, HighFrame);
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_dMeshModify.Length())
				ModfiyMeshParts(this, m_pInteractiveAttachment->m_dMeshModify, LowFrame, HighFrame);
		}
	}
	else
	{
		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_pFailedSequence && m_pScriptOverride->m_pFailedSequence->m_dMeshModify.Length())
				ModfiyMeshParts(this, m_pScriptOverride->m_pFailedSequence->m_dMeshModify, LowFrame, HighFrame);
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_pFailedSequence && m_pInteractiveAttachment->m_pFailedSequence->m_dMeshModify.Length())
				ModfiyMeshParts(this, m_pInteractiveAttachment->m_pFailedSequence->m_dMeshModify, LowFrame, HighFrame);
		}
	}
}

void IInteractiveMesh::Interaction(float elapsed) // FUNCTION: SHH 0x103bcdc0
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (!pCharacter)
	{
		Interrupt();
		return;
	}

	m_bIsInSequence = false;
	if (m_pSequence && pCharacter->GetInteractiveMesh() == this)
		m_bIsInSequence = pCharacter->IsInSequence(m_pSequence->GetIdsName());

	float seqTime;
	pCharacter->pState->GetSequenceTime(seqTime);
	float SequenceLength;
	pCharacter->pState->GetSequenceLength(SequenceLength);
	bool bSequenceFinished = true;
	if (seqTime < SequenceLength)
		bSequenceFinished = false;
	if (bSequenceFinished)
	{
		if (m_pScriptOverride)
		{
			if (m_bHasRequirements)
			{
				if (m_pScriptOverride->m_bDoneOnAnimEnd)
					m_bIsInSequence = false;
			}
			else if (m_pScriptOverride->m_pFailedSequence && m_pScriptOverride->m_pFailedSequence->m_bDoneOnAnimEnd)
				m_bIsInSequence = false;
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_bHasRequirements)
			{
				if (m_pInteractiveAttachment->m_bDoneOnAnimEnd)
					m_bIsInSequence = false;
			}
			else if (m_pInteractiveAttachment->m_pFailedSequence && m_pInteractiveAttachment->m_pFailedSequence->m_bDoneOnAnimEnd)
				m_bIsInSequence = false;
		}
	}
	if (!pCharacter->GetInteractiveMesh() || m_bTriggerMeshOnly)
		m_bIsInSequence = false;
	if (!m_bIsInSequence && m_dTriggerOnCharacterPercentage.Length())
		ActivateTriggerList(m_dTriggerOnCharacterPercentage, 100.0f);

	float curAnimTime = m_objectAnimTime;
	float lastFrame = m_objectAnimTime * (float)TTickTime::m_tps;
	if (m_bIsInSequence)
	{
		if (m_bSyncToCharacter)
		{
			if (m_bPlayBackward)
				m_objectAnimTime = m_objectAnimLength - seqTime;
			else
				m_objectAnimTime = seqTime;
		}
		else
		{
			if (m_bPlayBackward)
				m_objectAnimTime -= elapsed * m_animationSpeed;
			else
				m_objectAnimTime += elapsed * m_animationSpeed;
		}

		TResource<HavokAnimationAPI::THavokAnimData> hAnim = pCharacter->m_pMesh->GetAnimation(0);
		if (hAnim.IsPtrValid())
		{
			float animLength = TAnimationAPI::Anim_GetLength(hAnim);
			if (m_dTriggerOnCharacterPercentage.Length())
				ActivateTriggerList(m_dTriggerOnCharacterPercentage, seqTime / animLength * 100.0f);
		}
	}
	else
	{
		for (unsigned int i = 0, numi = m_pState->m_dChangeState.Length(); i < numi; ++i)
		{
			TInteractiveChangeState& changeState = m_pState->m_dChangeState[i];
			if (changeState.m_idsChangeStateMode == TIDStringLiteral("Interruption"))
			{
				for (unsigned int j = 0, numj = changeState.m_dSequenceName.Length(); j < numj; ++j)
				{
					if (pCharacter->IsInSequence(changeState.m_dSequenceName[j]))
					{
						m_pSequence = pCharacter->FindSequence(changeState.m_dSequenceName[j]);
						m_pChangeState = &changeState;
						SetAnimation(changeState.m_AnimationHandle, changeState.m_bPlayBackward, changeState.m_objectSkip, changeState.m_lowFrame, changeState.m_highFrame, changeState.m_animationSpeed, changeState.m_animationTween, false, false);

						if (m_dAttachmentSoundState.Length())
						{
							StopAttachmentSounds();
							m_dAttachmentSoundState.Clear();
						}
						if (m_dChangeStateSoundState.Length())
						{
							StopChangeStateSounds();
							m_dChangeStateSoundState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dSound.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dSound[i].m_dProfileName))
								m_pChangeState->m_dSound[i].SetPlayingState(m_dChangeStateSoundState, i);
						}
						if (m_dChangeStateSoundState.Length())
							CheckChangeStateSounds(0.0f, 0.0f);

						if (m_dAttachmentFXState.Length())
						{
							StopAttachmentFX();
							m_dAttachmentFXState.Clear();
						}
						if (m_dChangeStateFXState.Length())
						{
							StopChangeStateFX();
							m_dChangeStateFXState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dFX.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dFX[i].m_dProfileName))
								m_pChangeState->m_dFX[i].SetPlayingState(m_dChangeStateFXState, i);
						}
						if (m_dChangeStateFXState.Length())
							CheckChangeStateFX(0.0f, 0.0f);

						if (m_dAttachmentChunkState.Length())
						{
							StopAttachmentChunks();
							m_dAttachmentChunkState.Clear();
						}
						if (m_dChangeStateChunkState.Length())
						{
							StopChangeStateChunks();
							m_dChangeStateChunkState.Clear();
						}
						for (unsigned int i = 0, num = m_pChangeState->m_dChunk.Length(); i < num; ++i)
						{
							if (IsProfile(m_pChangeState->m_dChunk[i].m_dProfileName))
								m_pChangeState->m_dChunk[i].SetPlayingState(m_dChangeStateChunkState, i);
						}
						if (m_dChangeStateChunkState.Length())
							CheckChangeStateChunks(0.0f, 0.0f);

						if (m_pChangeState && m_pChangeState->m_dMeshModify.Length())
							CheckChangeStateModifyMesh(0.0f, 0.0f);

						if (m_ddLinkedMeshSoundState.Length())
						{
							StopLinkedMeshSounds();
							m_ddLinkedMeshSoundState.Clear();
						}
						if (m_ddLinkedMeshFXState.Length())
						{
							StopLinkedMeshFX();
							m_ddLinkedMeshFXState.Clear();
						}
						if (m_ddLinkedMeshChunkState.Length())
						{
							StopLinkedMeshChunks();
							m_ddLinkedMeshChunkState.Clear();
						}

						TArray<TInteractiveLinkedMesh>& dLinkedMeshList = changeState.m_dLinkedMesh;
						TArray<TIDString> dDone;
						for (unsigned int i = 0, num = dLinkedMeshList.Length(); i < num; ++i)
						{
							TInteractiveLinkedMesh& linked = dLinkedMeshList[i];
							for (unsigned int j = 0, count = m_dLinkedMeshMap.Length(); j < count; ++j)
							{
								TLinkedMeshMapEntry& entry = m_dLinkedMeshMap[j];
								if (linked.m_idsMountName == entry.m_idsMountName)
								{
									if (!dDone.Contains(entry.m_idsMountName))
									{
										dDone.Add(entry.m_idsMountName);

										TArray<TInteractivePlayState>& dSoundPlayStates = m_ddLinkedMeshSoundState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dSound.Length(); k < count; ++k)
										{
											TInteractiveSound& sound = linked.m_dSound[k];
											if (IsProfile(sound.m_dProfileName))
												sound.SetPlayingState(dSoundPlayStates, k);
										}

										TArray<TInteractivePlayState>& dFXPlayStates = m_ddLinkedMeshFXState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dFX.Length(); k < count; ++k)
										{
											TInteractiveFX& fx = linked.m_dFX[k];
											if (IsProfile(fx.m_dProfileName))
												fx.SetPlayingState(dFXPlayStates, k);
										}

										TArray<TInteractivePlayState>& dChunkPlayStates = m_ddLinkedMeshChunkState.AddAndGet(TArray<TInteractivePlayState>());
										for (unsigned int k = 0, count = linked.m_dChunk.Length(); k < count; ++k)
										{
											TInteractiveChunk& chunk = linked.m_dChunk[k];
											if (IsProfile(chunk.m_dProfileName))
												chunk.SetPlayingState(dChunkPlayStates, k);
										}

										m_dInternalLinkedMesh.Add(linked.ToInternalLinkedMesh(entry.m_pIMesh));
									}
									j = count;
								}
							}
						}

						if (m_dLinkedMeshMap.Length())
							SnapLinkedMeshes(false);
						if (m_ddLinkedMeshSoundState.Length())
							CheckLinkedMeshSounds(0.0f, 0.0f);
						if (m_ddLinkedMeshFXState.Length())
							CheckLinkedMeshFX(0.0f, 0.0f);
						if (m_ddLinkedMeshChunkState.Length())
							CheckLinkedMeshChunks(0.0f, 0.0f);
						if (m_dInternalLinkedMesh.Length())
							CheckLinkedMeshModifyMesh(0.0f, 0.0f);

						m_imsState = IMS_STATE_INTERRUPTION_CHANGESTATE;
						TickState(0.0f);
						return;
					}
				}
			}
		}

		if (m_bPlayBackward)
			m_objectAnimTime -= elapsed * m_animationSpeed;
		else
			m_objectAnimTime += elapsed * m_animationSpeed;
	}

	bool bDone = true;
	if (m_bHasAnim)
	{
		if (m_bPlayBackward)
		{
			if (m_objectAnimTime <= 0.0f)
			{
				if (m_bLoopIfNotSynced && !m_bSyncToCharacter)
				{
					while (m_objectAnimTime < 0.0f)
						m_objectAnimTime += m_objectAnimLength;
				}
				else
					m_objectAnimTime = 0.0001f;
			}
			else if (m_bLoopIfNotSynced && !m_bSyncToCharacter)
			{ // R36: empty branch in the original (a looping animation keeps bDone)
			}
			else
				bDone = false;
			if (m_dTriggerOnObjectPercentage.Length())
				ActivateTriggerList(m_dTriggerOnObjectPercentage, (m_objectAnimLength - m_objectAnimTime) / m_objectAnimLength);
		}
		else
		{
			if (m_objectAnimTime > m_objectAnimLength)
			{
				if (m_bLoopIfNotSynced && !m_bSyncToCharacter)
				{
					while (m_objectAnimTime >= m_objectAnimLength)
						m_objectAnimTime -= m_objectAnimLength;
				}
				else
					m_objectAnimTime = m_objectAnimLength - 0.0001f;
			}
			else if (m_bLoopIfNotSynced && !m_bSyncToCharacter)
			{ // R36: empty branch in the original (a looping animation keeps bDone)
			}
			else
				bDone = false;
			if (m_dTriggerOnObjectPercentage.Length())
				ActivateTriggerList(m_dTriggerOnObjectPercentage, m_objectAnimTime / m_objectAnimLength);
		}

		float endFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			float totalFrames = m_objectAnimLength * (float)TTickTime::m_tps;
			float fromFrame = totalFrames - lastFrame;
			float toFrame = totalFrames - endFrame;
			if (m_dAttachmentSoundState.Length())
				CheckAttachmentSounds(fromFrame, toFrame);
			if (m_dAttachmentFXState.Length())
				CheckAttachmentFX(fromFrame, toFrame);
			if (m_dAttachmentChunkState.Length())
				CheckAttachmentChunks(fromFrame, toFrame);
			CheckAttachmentModifyMesh(fromFrame, toFrame);
		}
		else
		{
			if (m_dAttachmentSoundState.Length())
				CheckAttachmentSounds(lastFrame, endFrame);
			if (m_dAttachmentFXState.Length())
				CheckAttachmentFX(lastFrame, endFrame);
			if (m_dAttachmentChunkState.Length())
				CheckAttachmentChunks(lastFrame, endFrame);
			CheckAttachmentModifyMesh(lastFrame, endFrame);
		}
		if (curAnimTime != m_objectAnimTime || m_animationTween != 0.0f)
		{
			float clampedTime = MClamp(m_objectAnimTime, 0.0001f, m_objectAnimLength - 0.0001f);
			UpdateObjectAnimation(this, clampedTime, m_animationTween, m_tweenTicks, elapsed);
		}
	}
	else
	{
		float fromFrame = (seqTime - elapsed) * (float)TTickTime::m_tps;
		float toFrame = seqTime * (float)TTickTime::m_tps;
		if (m_dAttachmentSoundState.Length())
			CheckAttachmentSounds(fromFrame, toFrame);
		if (m_dAttachmentFXState.Length())
			CheckAttachmentFX(fromFrame, toFrame);
		if (m_dAttachmentChunkState.Length())
			CheckAttachmentChunks(fromFrame, toFrame);
		CheckAttachmentModifyMesh(fromFrame, toFrame);
	}

	if (bDone && !m_bIsInSequence)
	{
		m_bHasAnim = false;
		if (m_bHasRequirements)
			m_imsState = IMS_STATE_ATTEMPT_SUCCESS;
		else
			m_imsState = IMS_STATE_ATTEMPT_FAILED;
		if (m_dLinkedMeshMap.Length())
			TickLinkedMeshes(elapsed);
		TickState(0.0f);
	}
	else if (m_dLinkedMeshMap.Length() && m_dInternalLinkedMesh.Length())
		SyncLinkedMeshes(elapsed);
}

































































void IInteractiveMesh::Interruption(float elapsed) // FUNCTION: SHH 0x103be9b0
{
	bool bDone = true;
	if (m_bHasAnim)
	{
		float lastTime = m_objectAnimTime;
		float lastFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		switch (m_interruptionMode)
		{
		case 0:
			if (m_bPlayBackward)
			{
				m_objectAnimTime += elapsed * m_animationSpeed;
				if (m_objectAnimTime >= m_objectAnimLength)
					m_objectAnimTime = m_objectAnimLength;
				else
					bDone = false;
			}
			else
			{
				m_objectAnimTime -= elapsed * m_animationSpeed;
				if (m_objectAnimTime <= 0.0f)
					m_objectAnimTime = 0.0f;
				else
					bDone = false;
			}
			break;
		case 1:
			if (m_bPlayBackward)
			{
				m_objectAnimTime -= elapsed * m_animationSpeed;
				if (m_objectAnimTime <= 0.0f)
					m_objectAnimTime = 0.0f;
				else
					bDone = false;
			}
			else
			{
				m_objectAnimTime += elapsed * m_animationSpeed;
				if (m_objectAnimTime >= m_objectAnimLength)
					m_objectAnimTime = m_objectAnimLength;
				else
					bDone = false;
			}
			break;
		}
		float thisFrame = m_objectAnimTime * (float)TTickTime::m_tps;
		if (m_bPlayBackward)
		{
			float totalframes = m_objectAnimLength * (float)TTickTime::m_tps;
			float start = totalframes - lastFrame;
			float end = totalframes - thisFrame;
			if (m_dAttachmentSoundState.Length())
				CheckAttachmentSounds(start, end);
			if (m_dAttachmentFXState.Length())
				CheckAttachmentFX(start, end);
			if (m_dAttachmentChunkState.Length())
				CheckAttachmentChunks(start, end);
			CheckAttachmentModifyMesh(start, end);
		}
		else
		{
			if (m_dAttachmentSoundState.Length())
				CheckAttachmentSounds(lastFrame, thisFrame);
			if (m_dAttachmentFXState.Length())
				CheckAttachmentFX(lastFrame, thisFrame);
			if (m_dAttachmentChunkState.Length())
				CheckAttachmentChunks(lastFrame, thisFrame);
			CheckAttachmentModifyMesh(lastFrame, thisFrame);
		}
		if (lastTime != m_objectAnimTime || m_animationTween != 0.0f)
		{
			float animTime = MClamp(m_objectAnimTime, 0.0001f, m_objectAnimLength - 0.0001f);
			UpdateObjectAnimation(this, animTime, m_animationTween, m_tweenTicks, elapsed);
		}
		if (m_dLinkedMeshMap.Length() && m_dInternalLinkedMesh.Length())
			SyncLinkedMeshes(elapsed);
	}
	if (bDone)
	{
		m_bHasAnim = false;
		m_imsState = IMS_STATE_ATTEMPT_INTERRUPTED;
		TickState(0.0f);
	}
}












void IInteractiveMesh::FinishSuccess() // FUNCTION: SHH 0x103beee0
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (pCharacter == TGO::GetPlayer())
	{
		TInteractiveMeshManager* pMeshMan = TInteractiveMeshManager::GetSingleton();
		if (!m_pInteractiveMeshBound->m_dOnSuccessText.IsEmpty())
		{
			m_pInteractiveMeshBound->m_indexOnSuccessText = TGO::RandInt(m_pInteractiveMeshBound->m_dOnSuccessText.Length());
			pMeshMan->TriggerText(m_pInteractiveMeshBound->m_dOnSuccessText[m_pInteractiveMeshBound->m_indexOnSuccessText], &m_pInteractiveMeshBound->m_indexOnSuccessText, 0.0f, m_pInteractiveMeshBound->m_onSuccessTextTime);
		}
	}
	m_bTriggerMeshOnly = false;
	m_timeSinceLastUsed = 0.0f;
	if (m_dTriggerOnObjectPercentage.Length())
		ActivateTriggerList(m_dTriggerOnObjectPercentage, 100.0f);
	if (m_dTriggerOnCharacterPercentage.Length())
		ActivateTriggerList(m_dTriggerOnCharacterPercentage, 100.0f);
	if (m_dTriggerOnFinish.Length())
		ActivateTriggerList(m_dTriggerOnFinish, 100.0f);
	if (m_dTriggerOnSucessfulFinish.Length())
		ActivateTriggerList(m_dTriggerOnSucessfulFinish, 100.0f);
	--m_numTimesCanBeUsed;
	if (m_numTimesCanBeUsed == 0)
		m_imsState = IMS_STATE_INACTIVE;
	else
		m_imsState = IMS_STATE_ACTIVE;
	if (m_pScriptOverride)
	{
		if (!m_pScriptOverride->m_idsTypeOnSucess.IsEmpty())
		{
			m_idsType = m_pScriptOverride->m_idsTypeOnSucess;
			m_idsState = m_pScriptOverride->m_idsStateOnSucess;
			ResetMesh();
			CreateBounds();
		}
		SetState(m_pScriptOverride->m_idsStateOnSucess, true, false);
	}
	else if (m_pInteractiveAttachment)
	{
		if (!m_pInteractiveAttachment->m_idsTypeOnSucess.IsEmpty())
		{
			m_idsType = m_pInteractiveAttachment->m_idsTypeOnSucess;
			m_idsState = m_pInteractiveAttachment->m_idsStateOnSucess;
			ResetMesh();
			CreateBounds();
		}
		SetState(m_pInteractiveAttachment->m_idsStateOnSucess, true, false);
	}
	if (m_dLinkedMeshMap.Length())
		SnapLinkedMeshes(false);
	if (pCharacter)
	{
		pCharacter->SetRigidBodiesKeyframed(false);
		pCharacter->EnableAllIK(true);
		if (!pCharacter->PlayingCinematic())
			pCharacter->EnableFootIK(true);
	}
	if (m_pScriptOverride)
	{
		if (m_pScriptOverride->m_bAutomaticStartNextState)
		{
			m_imsState = IMS_STATE_AUTOMATIC_START;
			m_automaticStartAttachment = m_pScriptOverride->m_automaticStartAttachment;
		}
	}
	else if (m_pInteractiveAttachment->m_bAutomaticStartNextState)
	{
		m_imsState = IMS_STATE_AUTOMATIC_START;
		m_automaticStartAttachment = m_pInteractiveAttachment->m_automaticStartAttachment;
	}
	float start = m_objectAnimLength * (float)TTickTime::m_tps;
	float end = 9999999.0f;
	if (m_dAttachmentSoundState.Length())
		CheckAttachmentSounds(start, end);
	if (m_dAttachmentFXState.Length())
		CheckAttachmentFX(start, end);
	if (m_dAttachmentChunkState.Length())
		CheckAttachmentChunks(start, end);
	CheckAttachmentModifyMesh(start, end);
	TickState(0.0f);
	if (m_pNextIMS)
	{
		m_pNextIMS->m_pChar = pCharacter;
		if (!m_bSuspendAllTriggers)
			SendTrigger(m_pNextIMS, false);
	}
}



























void IInteractiveMesh::HandleRequirements() // FUNCTION: SHH 0x103bf4b0
{
	if (!m_bHasBeenInterrupted)
	{
		if (m_bHasRequirements)
			HandleSuccessRequirements();
		else
			HandleFailedRequirements();
	}
}
void IInteractiveMesh::HandleSuccessRequirements() // STUB: SHH 0x103bf4f0 // Frame 4 bytes larger than retail: an unused slot follows the !m_dWeaponName[k].IsEmpty() temps.
{
	ICharacter* pChar = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (!pChar)
		return;

	for (int i = m_dpRequirements.Length() - 1; i > -1; --i)
	{
		TInteractiveRequirements& req = *m_dpRequirements[i];
		if ((req.m_idsStateName == TIDStringLiteral("Any") || req.m_idsStateName == m_idsState) &&
			(req.m_idsAttachmentName == TIDStringLiteral("Any") || m_pInteractiveAttachment->m_dAttachmentName.Contains(req.m_idsAttachmentName)))
		{
			if ((req.m_bOnlyGiveToPlayer && pChar == TGO::GetPlayer()) || !req.m_bOnlyGiveToPlayer)
			{
				for (unsigned int idx = 0, max = req.m_dSucessItem.Length(); idx < max; ++idx)
				{
					TInteractiveItem& item = req.m_dSucessItem[idx];
					for (unsigned int k = 0, numk = item.m_dpSpecificItem.Length(); k < numk; ++k)
					{
						if (item.m_dpSpecificItem[k])
							pChar->Inventory()->Pack(item.m_dpSpecificItem[k]);
					}
					for (unsigned int k = 0, numk = item.m_dItemType.Length(); k < numk; ++k)
					{
						if (item.m_dItemType[k] != TTypeInfoPrim())
						{
							IPickup* pPickup = (IPickup*)TGO::Object_Spawn(item.m_dItemType[k], 0, m4Identity);
							if (pPickup)
								pChar->Inventory()->Pack(pPickup);
						}
					}
					for (unsigned int k = 0, numk = item.m_dWeaponName.Length(); k < numk; ++k)
					{
						if (!item.m_dWeaponName[k].IsEmpty())
						{
							TWeaponManager* pWeapMan = TWeaponManager::GetInstance();
							if (pWeapMan)
							{
								IWeapon* pWeap = pWeapMan->GetWeaponClone(pWeapMan->GetWeaponID(item.m_dWeaponName[k].GetBufPtr()));
								if (pWeap)
									pChar->Inventory()->Pack((IPickup*)pWeap);
							}
						}
					}
				}
				if (req.m_bOnlyGiveOnce)
					req.m_dSucessItem.Clear();
			}

			if (req.m_heldItem.m_bDestroyAfterSuccessfullAttempt)
			{
				IPickup* pHeld = pChar->Inventory()->HeldItem();
				if (pHeld)
				{
					pChar->Inventory()->QuickPack();
					pChar->Inventory()->PickupDeleted(pHeld);
				}
			}
			if (req.m_heldItem.m_bRemoveRequirementAfterSuccessfullAttempt)
			{
				req.m_heldItem.m_dpSpecificItem.Clear();
				req.m_heldItem.m_dItemType.Clear();
				req.m_heldItem.m_dWeaponName.Clear();
			}

			for (int j = req.m_requiredInventoryItems.Length() - 1; j > -1; --j)
			{
				TInteractiveRequiredItem& item = req.m_requiredInventoryItems[j];
				if (item.m_bDestroyAfterSuccessfullAttempt)
				{
					for (unsigned int k = 0, numk = item.m_dpSpecificItem.Length(); k < numk; ++k)
					{
						if (item.m_dpSpecificItem[k])
							pChar->Inventory()->PickupDeleted(item.m_dpSpecificItem[k]);
					}
					for (unsigned int k = 0, numk = item.m_dItemType.Length(); k < numk; ++k)
					{
						if (item.m_dItemType[j] != TTypeInfoPrim()) // R36: original indexes by outer loop j instead of k
						{
							const TArray<IPickup*>& dItems = pChar->Inventory()->Items();
							for (unsigned int m = 0, numm = dItems.Length(); m < numm; ++m)
							{
								if (dItems[m]->IsTypeOf(item.m_dItemType[k]))
								{
									pChar->Inventory()->PickupDeleted(dItems[m]);
									m = numm;
								}
							}
						}
					}
				}
				if (item.m_bRemoveRequirementAfterSuccessfullAttempt)
					req.m_requiredInventoryItems.Remove(j);
			}
		}

		if (req.m_bEquipLastHeldItem && m_lastHeldItemID != -1)
		{
			m_heldItemID = m_lastHeldItemID;
			pChar->Event_IMSEquip();
		}
	}
}







void IInteractiveMesh::FinishFailed() // FUNCTION: SHH 0x103bff90
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (pCharacter == TGO::GetPlayer())
	{
		TInteractiveMeshManager* pMeshMan = TInteractiveMeshManager::GetSingleton();
		if (!m_bHasRequiredItems && !m_pInteractiveMeshBound->m_dOnFailedMissingRequirementText.IsEmpty())
		{
			if (m_pInteractiveMeshBound->m_indexOnFailedMissingRequirementText < 0)
				m_pInteractiveMeshBound->m_indexOnFailedMissingRequirementText = TGO::RandInt(m_pInteractiveMeshBound->m_dOnFailedMissingRequirementText.Length());
			pMeshMan->TriggerText(m_pInteractiveMeshBound->m_dOnFailedMissingRequirementText[m_pInteractiveMeshBound->m_indexOnFailedMissingRequirementText], &m_pInteractiveMeshBound->m_indexOnFailedMissingRequirementText, 0.0f, m_pInteractiveMeshBound->m_onFailedMissingRequirementTextTime);
		}
		else if (!m_bHasHeldRequirement && !m_pInteractiveMeshBound->m_dOnFailedNotEquipedText.IsEmpty())
		{
			if (m_pInteractiveMeshBound->m_indexOnFailedNotEquipedText < 0)
				m_pInteractiveMeshBound->m_indexOnFailedNotEquipedText = TGO::RandInt(m_pInteractiveMeshBound->m_dOnFailedNotEquipedText.Length());
			pMeshMan->TriggerText(m_pInteractiveMeshBound->m_dOnFailedNotEquipedText[m_pInteractiveMeshBound->m_indexOnFailedNotEquipedText], &m_pInteractiveMeshBound->m_indexOnFailedNotEquipedText, 0.0f, m_pInteractiveMeshBound->m_onFailedNotEquipedTextTime);
		}
		else if (!m_pInteractiveMeshBound->m_dOnFailedText.IsEmpty())
		{
			if (m_pInteractiveMeshBound->m_indexOnFailedText < 0)
				m_pInteractiveMeshBound->m_indexOnFailedText = TGO::RandInt(m_pInteractiveMeshBound->m_dOnFailedText.Length());
			pMeshMan->TriggerText(m_pInteractiveMeshBound->m_dOnFailedText[m_pInteractiveMeshBound->m_indexOnFailedText], &m_pInteractiveMeshBound->m_indexOnFailedText, 0.0f, m_pInteractiveMeshBound->m_onFailedTextTime);
		}
	}
	m_bTriggerMeshOnly = false;
	m_timeSinceLastUsed = 0.0f;
	if (m_dTriggerOnObjectPercentage.Length())
		ActivateTriggerList(m_dTriggerOnObjectPercentage, 100.0f);
	if (m_dTriggerOnCharacterPercentage.Length())
		ActivateTriggerList(m_dTriggerOnCharacterPercentage, 100.0f);
	if (m_dTriggerOnFinish.Length())
		ActivateTriggerList(m_dTriggerOnFinish, 100.0f);
	if (m_dTriggerOnFailedFinish.Length())
		ActivateTriggerList(m_dTriggerOnFailedFinish, 100.0f);
	if (m_pScriptOverride)
	{
		if (m_pScriptOverride->m_pFailedSequence && !m_pScriptOverride->m_pFailedSequence->m_idsTypeOnFail.IsEmpty())
		{
			m_idsType = m_pScriptOverride->m_pFailedSequence->m_idsTypeOnFail;
			m_idsState = m_pScriptOverride->m_pFailedSequence->m_idsStateOnFail;
			ResetMesh();
			CreateBounds();
			SetState(m_pScriptOverride->m_pFailedSequence->m_idsStateOnFail, true, false);
		}
		else
			EnableCurrentStateBounds();
	}
	else if (m_pInteractiveAttachment)
	{
		if (m_pInteractiveAttachment->m_pFailedSequence && !m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnFail.IsEmpty())
		{
			m_idsType = m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnFail;
			m_idsState = m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnFail;
			ResetMesh();
			CreateBounds();
			SetState(m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnFail, true, false);
		}
		else
			EnableCurrentStateBounds();
	}
	if (m_dLinkedMeshMap.Length())
		SnapLinkedMeshes(false);
	m_imsState = IMS_STATE_ACTIVE;
	if (m_pScriptOverride)
	{
		if (m_pScriptOverride->m_pFailedSequence && m_pScriptOverride->m_pFailedSequence->m_bAutomaticStartNextState)
		{
			m_imsState = IMS_STATE_AUTOMATIC_START;
			m_automaticStartAttachment = m_pScriptOverride->m_pFailedSequence->m_automaticStartAttachment;
		}
	}
	else if (m_pInteractiveAttachment->m_pFailedSequence && m_pInteractiveAttachment->m_pFailedSequence->m_bAutomaticStartNextState)
	{
		m_imsState = IMS_STATE_AUTOMATIC_START;
		m_automaticStartAttachment = m_pInteractiveAttachment->m_pFailedSequence->m_automaticStartAttachment;
	}
	float start = m_objectAnimLength * (float)TTickTime::m_tps;
	float end = 9999999.0f;
	if (m_dAttachmentSoundState.Length())
		CheckAttachmentSounds(start, end);
	if (m_dAttachmentFXState.Length())
		CheckAttachmentFX(start, end);
	if (m_dAttachmentChunkState.Length())
		CheckAttachmentChunks(start, end);
	CheckAttachmentModifyMesh(start, end);
	if (pCharacter)
	{
		pCharacter->SetRigidBodiesKeyframed(false);
		pCharacter->EnableAllIK(true);
		pCharacter->EnableFootIK(true);
	}
	TickState(0.0f);
}

































void IInteractiveMesh::HandleFailedRequirements() // STUB: SHH 0x103c0840 // The retail frame is four bytes smaller.
{
	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);
	if (!pCharacter)
		return;

	for (unsigned int i = 0, numi = m_dpRequirements.Length(); i < numi; ++i)
	{
		TInteractiveRequirements& req = *m_dpRequirements[i];
		if ((req.m_idsStateName == TIDStringLiteral("Any") || req.m_idsStateName == m_idsState) &&
			(req.m_idsAttachmentName == TIDStringLiteral("Any") || m_pInteractiveAttachment->m_dAttachmentName.Contains(req.m_idsAttachmentName)))
		{
			if ((req.m_bOnlyGiveToPlayer && pCharacter == TGO::GetPlayer()) || !req.m_bOnlyGiveToPlayer)
			{
				for (unsigned int i = 0, numi = req.m_dFailedItem.Length(); i < numi; ++i) // R36: the original counts failed items but indexes the success list.
				{
					TInteractiveItem& item = req.m_dSucessItem[i];
					for (unsigned int j = 0, numj = item.m_dpSpecificItem.Length(); j < numj; ++j)
					{
						if (item.m_dpSpecificItem[j])
							pCharacter->Inventory()->Pack(item.m_dpSpecificItem[j]);
					}
					for (unsigned int j = 0, numj = item.m_dItemType.Length(); j < numj; ++j)
					{
						if (item.m_dItemType[j] != TTypeInfoPrim())
						{
							IPickup* pPickupNew = (IPickup*)TGO::Object_Spawn(item.m_dItemType[j], 0, m4Identity);
							if (pPickupNew)
								pCharacter->Inventory()->Pack(pPickupNew);
						}
					}
					for (unsigned int j = 0, numj = item.m_dWeaponName.Length(); j < numj; ++j)
					{
						if (!item.m_dWeaponName[j].IsEmpty())
						{
							TWeaponManager* pWeaponManager = TWeaponManager::GetInstance();
							if (pWeaponManager)
							{
								IWeapon* pWeaponNew = pWeaponManager->GetWeaponClone(pWeaponManager->GetWeaponID(item.m_dWeaponName[j].GetBufPtr()));
								if (pWeaponNew)
									pCharacter->Inventory()->Pack((IPickup*)pWeaponNew);
							}
						}
					}
				}
				if (req.m_bOnlyGiveOnce)
					req.m_dFailedItem.Clear();
			}

			if (req.m_heldItem.m_bDestroyAfterFailedAttempt)
			{
				IPickup* pHeldItem = pCharacter->Inventory()->HeldItem();
				if (pHeldItem)
				{
					pCharacter->Inventory()->QuickPack();
					pCharacter->Inventory()->PickupDeleted(pHeldItem);
				}
			}
			if (req.m_heldItem.m_bRemoveRequirementAfterFailedAttempt)
			{
				req.m_heldItem.m_dpSpecificItem.Clear();
				req.m_heldItem.m_dItemType.Clear();
				req.m_heldItem.m_dWeaponName.Clear();
			}

			for (int i = req.m_requiredInventoryItems.Length() - 1; i > -1; --i)
			{
				TInteractiveRequiredItem& item = req.m_requiredInventoryItems[i];
				if (item.m_bDestroyAfterFailedAttempt)
				{
					for (unsigned int j = 0, numj = item.m_dpSpecificItem.Length(); j < numj; ++j)
					{
						if (item.m_dpSpecificItem[j])
							pCharacter->Inventory()->PickupDeleted(item.m_dpSpecificItem[j]);
					}
					for (unsigned int j = 0, numj = item.m_dItemType.Length(); j < numj; ++j)
					{
						if (item.m_dItemType[i] != TTypeInfoPrim()) // R36: original indexes by outer loop i instead of j
						{
							const TArray<IPickup*>& dInventory = pCharacter->Inventory()->Items();
							for (unsigned int k = 0, numk = dInventory.Length(); k < numk; ++k)
							{
								if (dInventory[k]->IsTypeOf(item.m_dItemType[j]))
								{
									pCharacter->Inventory()->PickupDeleted(dInventory[k]);
									k = numk;
								}
							}
						}
					}
				}
				if (item.m_bRemoveRequirementAfterFailedAttempt)
					req.m_requiredInventoryItems.Remove(i);
			}
		}

		if (req.m_bEquipLastHeldItem && m_lastHeldItemID != -1)
		{
			m_heldItemID = m_lastHeldItemID;
			pCharacter->Event_IMSEquip();
		}
	}
}








void IInteractiveMesh::FinishInterrupted() // FUNCTION: SHH 0x103c12f0
{
	m_bTriggerMeshOnly = false;

	ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_characterID, false);

	if (pCharacter)
	{
		pCharacter->SetRigidBodiesKeyframed(false);
		pCharacter->EnableAllIK(true);
		pCharacter->EnableFootIK(true);
	}





	m_timeSinceLastUsed = 0.0f;

	for (unsigned int i = 0, num = m_dpRequirements.Length(); i < num; ++i)
	{
		TInteractiveRequirements* pReq = m_dpRequirements.At(i);

		if ((pReq->m_idsStateName == TIDStringLiteral("Any") || pReq->m_idsStateName == m_idsState) && (pReq->m_idsAttachmentName == TIDStringLiteral("Any") || m_pInteractiveAttachment->m_dAttachmentName.Contains(pReq->m_idsAttachmentName)))
		{

			if (pReq->m_bEquipLastHeldItem && m_lastHeldItemID != -1)
			{
				m_heldItemID = m_lastHeldItemID;
				if (pCharacter)
					pCharacter->Event_IMSEquip();
			}
		}
	}

	if (m_dTriggerOnObjectPercentage.Length())
		ActivateTriggerList(m_dTriggerOnObjectPercentage, 100.0f);
	if (m_dTriggerOnCharacterPercentage.Length())
		ActivateTriggerList(m_dTriggerOnCharacterPercentage, 100.0f);
	if (m_dTriggerOnFinish.Length())
		ActivateTriggerList(m_dTriggerOnFinish, 100.0f);
	if (m_dTriggerOnInterruptionFinish.Length())
		ActivateTriggerList(m_dTriggerOnInterruptionFinish, 100.0f);


	m_imsState = IMS_STATE_ACTIVE;

	if (m_interruptionMode == 1)
	{


		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_bAutomaticStartNextState && !m_pScriptOverride->m_automaticStartAttachment.IsEmpty() && ((m_bHasRequirements && !m_pScriptOverride->m_idsStateOnSucess.IsEmpty()) || (!m_bHasRequirements && m_pScriptOverride->m_pFailedSequence && !m_pScriptOverride->m_pFailedSequence->m_idsStateOnFail.IsEmpty())))
			{
				m_automaticStartAttachment = m_pScriptOverride->m_automaticStartAttachment;
				m_imsState = IMS_STATE_AUTOMATIC_START;
			}
			if (m_bHasRequirements)
			{
				if (!m_pScriptOverride->m_idsTypeOnSucess.IsEmpty())
				{
					m_idsType = m_pScriptOverride->m_idsTypeOnSucess;
					m_idsState = m_pScriptOverride->m_idsStateOnSucess;
					ResetMesh();
					CreateBounds();
				}
				SetState(m_pScriptOverride->m_idsStateOnSucess, true, false);
			}
			else if (m_pScriptOverride->m_pFailedSequence)
			{
				if (!m_pScriptOverride->m_pFailedSequence->m_idsTypeOnFail.IsEmpty())
				{
					m_idsType = m_pScriptOverride->m_pFailedSequence->m_idsTypeOnFail;
					m_idsState = m_pScriptOverride->m_pFailedSequence->m_idsStateOnFail;
					ResetMesh();
					CreateBounds();
				}
				SetState(m_pScriptOverride->m_pFailedSequence->m_idsStateOnFail, true, false);
			}
			else
				EnableCurrentStateBounds();
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_bAutomaticStartNextState && !m_pInteractiveAttachment->m_automaticStartAttachment.IsEmpty() && ((m_bHasRequirements && !m_pInteractiveAttachment->m_idsStateOnSucess.IsEmpty()) || (!m_bHasRequirements && m_pInteractiveAttachment->m_pFailedSequence && !m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnFail.IsEmpty())))
			{
				m_automaticStartAttachment = m_pInteractiveAttachment->m_automaticStartAttachment;
				m_imsState = IMS_STATE_AUTOMATIC_START;
			}
			if (m_bHasRequirements)
			{
				if (!m_pInteractiveAttachment->m_idsTypeOnSucess.IsEmpty())
				{
					m_idsType = m_pInteractiveAttachment->m_idsTypeOnSucess;
					m_idsState = m_pInteractiveAttachment->m_idsStateOnSucess;
					ResetMesh();
					CreateBounds();
				}
				SetState(m_pInteractiveAttachment->m_idsStateOnSucess, true, false);
			}
			else if (m_pInteractiveAttachment->m_pFailedSequence)
			{
				if (!m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnFail.IsEmpty())
				{
					m_idsType = m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnFail;
					m_idsState = m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnFail;
					ResetMesh();
					CreateBounds();
				}
				SetState(m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnFail, true, false);
			}
			else
				EnableCurrentStateBounds();
		}

		float start = m_objectAnimLength * (float)TTickTime::m_tps;
		float end = 999999.0f;
		if (m_dAttachmentSoundState.Length())
			CheckAttachmentSounds(start, end);
		if (m_dAttachmentFXState.Length())
			CheckAttachmentFX(start, end);
		if (m_dAttachmentChunkState.Length())
			CheckAttachmentChunks(start, end);
		CheckAttachmentModifyMesh(start, end);
	}
	else if (m_interruptionMode == 0)
	{
		if (m_dLinkedMeshMap.Length())
			SnapLinkedMeshes(false);

		if (m_pScriptOverride)
		{
			if (m_pScriptOverride->m_bAutomaticStartRewindState && !m_pScriptOverride->m_automaticStartRewindAttachment.IsEmpty() && ((m_bHasRequirements && !m_pScriptOverride->m_idsStateOnRewind.IsEmpty()) || (!m_bHasRequirements && m_pScriptOverride->m_pFailedSequence && !m_pScriptOverride->m_pFailedSequence->m_idsStateOnRewind.IsEmpty())))
			{
				m_automaticStartAttachment = m_pScriptOverride->m_automaticStartRewindAttachment;
				m_imsState = IMS_STATE_AUTOMATIC_START;
			}
			if (m_bHasRequirements)
			{
				if (!m_pScriptOverride->m_idsTypeOnRewind.IsEmpty())
				{
					m_idsType = m_pScriptOverride->m_idsTypeOnRewind;
					m_idsState = m_pScriptOverride->m_idsStateOnRewind;
					ResetMesh();
					CreateBounds();
					SetState(m_pScriptOverride->m_idsStateOnRewind, true, false);
					ResetState();
				}
				else
					SetState(m_pScriptOverride->m_idsStateOnRewind, true, false);
			}
			else if (m_pScriptOverride->m_pFailedSequence)
			{
				if (!m_pScriptOverride->m_pFailedSequence->m_idsTypeOnRewind.IsEmpty())
				{
					m_idsType = m_pScriptOverride->m_pFailedSequence->m_idsTypeOnRewind;
					m_idsState = m_pScriptOverride->m_pFailedSequence->m_idsStateOnRewind;
					ResetMesh();
					CreateBounds();
					SetState(m_pScriptOverride->m_pFailedSequence->m_idsStateOnRewind, true, false);
					ResetState();
				}
				else
					SetState(m_pScriptOverride->m_pFailedSequence->m_idsStateOnRewind, true, false);
			}
			else
				EnableCurrentStateBounds();
		}
		else if (m_pInteractiveAttachment)
		{
			if (m_pInteractiveAttachment->m_bAutomaticStartRewindState && !m_pInteractiveAttachment->m_automaticStartRewindAttachment.IsEmpty() && ((m_bHasRequirements && !m_pInteractiveAttachment->m_idsStateOnRewind.IsEmpty()) || (!m_bHasRequirements && m_pInteractiveAttachment->m_pFailedSequence && !m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnRewind.IsEmpty())))
			{
				m_automaticStartAttachment = m_pInteractiveAttachment->m_automaticStartRewindAttachment;
				m_imsState = IMS_STATE_AUTOMATIC_START;
			}
			if (m_bHasRequirements)
			{
				if (!m_pInteractiveAttachment->m_idsTypeOnRewind.IsEmpty())
				{
					m_idsType = m_pInteractiveAttachment->m_idsTypeOnRewind;
					m_idsState = m_pInteractiveAttachment->m_idsStateOnRewind;
					ResetMesh();
					CreateBounds();
					SetState(m_pInteractiveAttachment->m_idsStateOnRewind, true, false);
					ResetState();
				}
				else
					SetState(m_pInteractiveAttachment->m_idsStateOnRewind, true, false);
			}
			else if (m_pInteractiveAttachment->m_pFailedSequence)
			{
				if (!m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnRewind.IsEmpty())
				{
					m_idsType = m_pInteractiveAttachment->m_pFailedSequence->m_idsTypeOnRewind;
					m_idsState = m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnRewind;
					ResetMesh();
					CreateBounds();
					SetState(m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnRewind, true, false);
					ResetState();
				}
				else
					SetState(m_pInteractiveAttachment->m_pFailedSequence->m_idsStateOnRewind, true, false);
			}
			else
				EnableCurrentStateBounds();
		}
	}

	TickState(0.0f);
}













































#include "GWatchState.h"

bool IInteractiveMesh::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x103c2870
{
	IMesh::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 255);
	int line = 0; // R36: set here and never read.


	if (Disabled())
	{
		text.string = TString("(Disabled/Deleted)");
		dList.Add(text);
	}
	else
	{
		text.string = m_pType->m_idsTypeName.ToCharPtr();

		dList.Add(text);


		switch (m_imsState)
		{
		case IMS_STATE_INACTIVE:
			text.string = "IMS_STATE: INACTIVE"; dList.Add(text);
			break;
		case IMS_STATE_ACTIVE:
			text.string = "IMS_STATE: ACTIVE"; dList.Add(text);
			if (!m_pState->m_idsMeshAnimation.IsEmpty())
			{
				text.string = TString("MESH ANIM: %s", m_pState->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
			}
			break;



		case IMS_STATE_INTERACTING:
			text.string = "IMS_STATE: INTERACTING"; dList.Add(text);
			if (m_pScriptOverride)
			{
				if (m_bHasRequirements)
				{
					if (!m_pScriptOverride->m_idsMeshAnimation.IsEmpty())
					{
						text.string = TString("MESH ANIM: %s", m_pScriptOverride->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
					}
				}
				else if (m_pScriptOverride->m_pFailedSequence)
				{
					if (!m_pScriptOverride->m_pFailedSequence->m_idsMeshAnimation.IsEmpty())
					{
						text.string = TString("MESH ANIM: %s", m_pScriptOverride->m_pFailedSequence->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
					}
				}
			}
			else if (m_pInteractiveAttachment)
			{
				if (m_bHasRequirements)
				{
					if (!m_pInteractiveAttachment->m_idsMeshAnimation.IsEmpty())
					{
						text.string = TString("MESH ANIM: %s", m_pInteractiveAttachment->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
					}
				}
				else if (m_pInteractiveAttachment->m_pFailedSequence)
				{
					if (!m_pInteractiveAttachment->m_pFailedSequence->m_idsMeshAnimation.IsEmpty())
					{
						text.string = TString("MESH ANIM: %s", m_pInteractiveAttachment->m_pFailedSequence->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
					}
				}
			}
			break;
		case IMS_STATE_INTERRUPTING:
			text.string = "IMS_STATE: INTERUPTING"; dList.Add(text);
			break;
		case IMS_STATE_ATTEMPT_FAILED:
			text.string = "IMS_STATE: ATTEMPT FAILED"; dList.Add(text);
			break;
		case IMS_STATE_ATTEMPT_SUCCESS:
			text.string = "IMS_STATE: ATTEMPT SUCCESS"; dList.Add(text);
			break;
		case IMS_STATE_ATTEMPT_INTERRUPTED:
			text.string = "IMS_STATE: ATTEMPT INTERRUPTED"; dList.Add(text);
			break;
		case IMS_STATE_CHANGESTATE:
			text.string = "IMS_STATE: CHANGESTATE"; dList.Add(text);
			if (!m_pChangeState->m_idsMeshAnimation.IsEmpty())
			{
				text.string = TString("MESH ANIM: %s", m_pChangeState->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
			}
			break;
		case IMS_STATE_CHANGESTATE_SUCESSS:
			text.string = "IMS_STATE: CHANGESTATE SUCESSS"; dList.Add(text);
			break;
		case IMS_STATE_INTERRUPTION_CHANGESTATE:
			text.string = "IMS_STATE: INTERRUPTION CHANGE STATE"; dList.Add(text);
			if (!m_pChangeState->m_idsMeshAnimation.IsEmpty())
			{
				text.string = TString("MESH ANIM: %s", m_pChangeState->m_idsMeshAnimation.ToCharPtr()); dList.Add(text);
			}
			break;
		case IMS_STATE_AUTOMATIC_START:
			text.string = "IMS_STATE: AUTOMATIC START"; dList.Add(text);
			text.string = TString("AUTOMATIC START ATTACHMENT: %s", m_automaticStartAttachment.ToCharPtr()); dList.Add(text);
			break;
		default:
			text.string = "IMS_STATE: SOMETHINGS WRONG!!!"; dList.Add(text);
			break;
		}
		if (m_bHasAnim)
		{
			text.string = TString("OBJECT ANIM TIME: %f", m_objectAnimTime); dList.Add(text);
			text.string = TString("OBJECT ANIM LENGTH: %f", m_objectAnimLength); dList.Add(text);
		}
		switch (m_interruptionMode)
		{
		case 0:
			text.string = "INTERRUPTION MODE: REWIND"; dList.Add(text);
			break;
		case 1:
			text.string = "INTERRUPTION MODE: FINISH"; dList.Add(text);
			break;
		case 2:
			text.string = "INTERRUPTION MODE: STOP"; dList.Add(text);
			break;
		default:
			text.string = "INTERRUPTION MODE: SOMETHINGS WRONG!!!"; dList.Add(text);
			break;
		}
		if (m_pState)
		{
			text.string = TString("XML_STATE: %s", m_pState->m_idsStateName.ToCharPtr()); dList.Add(text);
		}
		else
		{
			text.string = "XML_STATE: Undefined"; dList.Add(text);
		}
		if (m_bCanPlayerUse)
		{
			text.string = "PLAYER CAN USE: True"; dList.Add(text);
		}
		else
		{
			text.string = "PLAYER CAN USE: False"; dList.Add(text);
		}
		if (m_bCanNPCUse)
		{
			text.string = "NPC CAN USE: True"; dList.Add(text);
		}
		else
		{
			text.string = "Player NPC Use: False"; dList.Add(text);
		}

		if (m_bHasRequirements)
		{
			text.string = "HAS REQUIREMENTS: True"; dList.Add(text);
		}
		else
		{
			text.string = "HAS REQUIREMENTS: False"; dList.Add(text);
		}


		if (m_dInternalLinkedMesh.Length())
		{
			text.string = "ANIMATING LINKED MESH:"; dList.Add(text);
			for (unsigned int i = 0; i < m_dInternalLinkedMesh.Length(); i++)
			{
				text.string = TString("%d: ANIM TIME: %f ANIM LENGTH: %f PLAY FORWARD: %b PLAY AFTER DONE: %b", i, m_dInternalLinkedMesh[i].m_currentAnimTime, m_dInternalLinkedMesh[i].m_totalAnimTime, m_dInternalLinkedMesh[i].m_bPlayBackward, m_dInternalLinkedMesh[i].m_bPlayAfterFinished); dList.Add(text);
			}
		}
	}


	return true;
}


const TInteractiveMeshNPCSettings& IInteractiveMesh::GetNPCSettings() const // FUNCTION: SHH 0x103c3530
{
	return m_pType->m_NPCSettings;
}

void IInteractiveMesh::UpdateNavmeshState(bool bFirstInit) // FUNCTION: SHH 0x103c3550
{
	if (!TNavMesh::GetSingleton())
		return;
	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->UnBlockNavMesh(this);
	if (Ghosted())
		return;
	if (m_pNavMeshBlocker)
	{
		if (m_pState && m_pState->m_bBlockNavmesh)
		{
			m_pNavMeshBlocker->UpdateCurrentFace(this);
			m_pNavMeshBlocker->BlockNavMesh(this);
		}
		if (m_characterID)
		{
			ICharacter* pChar = (ICharacter*)TGO::GetObject(m_characterID, false);
			if (pChar && pChar->AI())
				pChar->GetAI()->GetBrain()->Set_InvalidatePath(true);
		}
	}
	if (bFirstInit && GetNPCSettings().m_vPolyFlagEndLocalOffset.IsNonZero())
	{
		TInteractiveMeshState* pState = m_pState;
		if (pState)
		{
			bool bFound = false;
			TVector vStartPosLocal(0.0f, 0.0f, 0.0f);
			const TVector& vEndPosLocal = GetNPCSettings().m_vPolyFlagEndLocalOffset;
			for (unsigned int i = 0; i < (unsigned int)pState->m_dMeshAttachment.Length(); ++i)
			{
				TInteractiveAttachment& att = pState->m_dMeshAttachment.At(i);
				if (att.m_dAttachmentName.Contains(GetNPCSettings().m_idsPolyFlagStartAttachmentName))
				{
					bFound = true;
					vStartPosLocal = att.m_offset;
					break;
				}
			}
			if (bFound)
			{
				TVector vStartWorld = Mtx_GetWorld() * vStartPosLocal;
				TVector vEndWorld = Mtx_GetWorld() * vEndPosLocal;
				TAIPath path;
				if (TAIMgr::GetPathFinder()->FindPath(((ICharacter*)TGO::GetPlayer())->GetAI(), vStartWorld, vEndWorld, path, PATHTYPE_INVALID))
				{
					for (unsigned int i = 0; i < (unsigned int)path.dPathNodes.Length(); ++i)
					{
						TAIPathNode& node = path.dPathNodes.At(i);
						TNMArea* pArea = TNavMesh::GetSingleton()->GetArea(node.pPathNode->m_data);
						if (pArea)
						{
							TNMEdgeAtr* pAtr = pArea->CreateEdgeAttribute(node.pPathNode->m_data.m_edge);
							if (pAtr)
							{
								if (GetNPCSettings().m_bMarkNavPolysUpwardOnly)
									pAtr->m_Flags.Set(1);
								else if (GetNPCSettings().m_bMarkNavPolysDownwardOnly)
									pAtr->m_Flags.Set(0);
							}
						}
					}
				}
			}
		}
	}
}











































IInteractiveMeshTrigger::IInteractiveMeshTrigger() : m_pIMS(0), m_bActivateObject(false), m_bDeactivateObject(false), m_bActivatePhysics(false), m_bDeactivatePhysics(false), m_bAllowPlayerUse(false), m_bDisallowPlayerUse(false), m_bAllowNPCUse(false), m_bDisallowNPCUse(false), m_bInterrupt(false), m_bTriggerMeshOnly(false), m_pChar(0) // FUNCTION: SHH 0x103c3ae0
{
	m_idsChangeType = TIDStringLiteral("None");
	m_idsChangeState = TIDStringLiteral("None");
}

void IInteractiveMeshTrigger::Prop_Serialize() // FUNCTION: SHH 0x103c3cb0
{
	Parent::Prop_Serialize();
	if (!m_dTypeNames.Length())
		m_dTypeNames.Add(TIDStringLiteral("None"));
	if (!m_dStateNames.Length())
		m_dStateNames.Add(TIDStringLiteral("None"));
	if (!m_dAttachmentNames.Length())
		m_dAttachmentNames.Add(TIDStringLiteral("None"));
	GetClassScriptDef()->Prop_AddInstPtr("InteractiveMesh", m_pIMS, 0)->SetHelpText("Set the Interactive Mesh to control")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	GetClassScriptDef()->Prop_AddBool("Activate Object", m_bActivateObject, 0)->SetHelpText("If the object is inactive this will activate it.");
	GetClassScriptDef()->Prop_AddBool("Deactivate Object", m_bDeactivateObject, 0)->SetHelpText("If the object is active this will deactivate it.");
	GetClassScriptDef()->Prop_AddBool("Activate Physics", m_bActivatePhysics, 0)->SetHelpText("If the object is inactive this will activate it.");
	GetClassScriptDef()->Prop_AddBool("Deactivate Physics", m_bDeactivatePhysics, 0)->SetHelpText("If the object is active this will deactivate it.");
	GetClassScriptDef()->Prop_AddBool("Allow Player to Use", m_bAllowPlayerUse, 0)->SetHelpText("Set this and the IMS will allow the player to use it.");
	GetClassScriptDef()->Prop_AddBool("Disallow Player to Use", m_bDisallowPlayerUse, 0)->SetHelpText("Set this and the IMS will no longer allow the player to use it.");
	GetClassScriptDef()->Prop_AddBool("Allow NPC to Use", m_bAllowNPCUse, 0)->SetHelpText("Set this and the IMS will allow the player to use it.");
	GetClassScriptDef()->Prop_AddBool("Disallow NPC to Use", m_bDisallowNPCUse, 0)->SetHelpText("Set this and the IMS will no longer allow the player to use it.");
	GetClassScriptDef()->Prop_AddBool("Interrupt", m_bInterrupt, 0)->SetHelpText("This will interupt anyone using the IMS. In other words if any character is using the IMS they will disengage.");
	GetClassScriptDef()->Prop_AddDataDrpIDStr("Change To Type", m_idsChangeType, 0, m_dTypeNames)->SetHelpText("Select the Type of mesh. NOTE: to change the type you MUST choose a state")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	GetClassScriptDef()->Prop_AddDataDrpIDStr("Change To State", m_idsChangeState, 0, m_dStateNames)->SetHelpText("Select the State of mesh")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	GetClassScriptDef()->Prop_AddInstPtr("Force Character", m_pChar, 0)->SetHelpText("Set this to the character you want to force to use this IMS: Leave it blank for the player")->nSlayEdPropType = SLAYED_UPDATE_DRAW_INFO;
	GetClassScriptDef()->Prop_AddDataDrpIDStr("AttachmentPoint", m_idsAttachmentName, 0, m_dAttachmentNames)->SetHelpText("Select the State Attachment")->SetHelpText("This is the name of the attachment point you want to use. This is how we distinguish which interaction is used. This is usually just attachmentPoint1 or 2. Ask the scripter which one to use.");
	GetClassScriptDef()->Prop_AddBool("TriggerMeshOnly", m_bTriggerMeshOnly, 0)->SetHelpText("Set to true if you only want to trigger the mesh and not the player to use it.");
}





















void IInteractiveMeshTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x103c41f0 frame 0x374 vs retail 0x360: our first five At(i) sites (type loop) reserve 4 bytes each, retail reserves none; code otherwise instruction-equal
{
	Parent::SlayEd_QueryDrawInfo(dList);
	if (m_pIMS)
	{
		dList.Add(new TInstRenderDataLink(this, m_pIMS, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));

		m_dTypeNames.Clear();
		TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		if (pGroup && pProfile)
		{
			for (unsigned int i = 0, num = pGroup->m_dMeshType.Length(); i < num; ++i)
			{
				if (pGroup->m_dMeshType.At(i).m_dProfileName.IsEmpty())
					m_dTypeNames.Add(pGroup->m_dMeshType.At(i).m_idsTypeName);
				else
				{
					for (unsigned int j = 0, numj = pGroup->m_dMeshType.At(i).m_dProfileName.Length(); j < numj; ++j)
					{
						if (pProfile->m_dProfileName.Contains(pGroup->m_dMeshType.At(i).m_dProfileName[j]))
						{
							m_dTypeNames.Add(pGroup->m_dMeshType.At(i).m_idsTypeName);
							j = numj;
						}
					}
				}
			}
		}
		if (!m_dTypeNames.Contains(TIDStringLiteral("None")))
			m_dTypeNames.Add(TIDStringLiteral("None"));
		if (!m_dTypeNames.Contains(m_idsChangeType))
			m_idsChangeType = TIDStringLiteral("None");

		m_dStateNames.Clear();
		TInteractiveMeshType* pType = NULL;
		if (m_idsChangeType != TIDStringLiteral("None"))
			pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_idsChangeType);
		else
			pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_pIMS->m_idsType);
		if (!pType)
			return;
		for (unsigned int i = 0, num = pType->m_dMeshState.Length(); i < num; ++i)
		{
			if (pType->m_dMeshState.At(i).m_dProfileName.IsEmpty())
				m_dStateNames.Add(pType->m_dMeshState.At(i).m_idsStateName);
			else
			{
				for (unsigned int j = 0, numj = pType->m_dMeshState.At(i).m_dProfileName.Length(); j < numj; ++j)
				{
					if (pProfile->m_dProfileName.Contains(pType->m_dMeshState.At(i).m_dProfileName[j]))
					{
						m_dStateNames.Add(pType->m_dMeshState.At(i).m_idsStateName);
						j = numj;
					}
				}
			}
		}
		if (!m_dStateNames.Contains(TIDStringLiteral("None")))
			m_dStateNames.Add(TIDStringLiteral("None"));
		if (!m_dStateNames.Contains(m_idsChangeState))
			m_idsChangeState = TIDStringLiteral("None");

		TInteractiveMeshState* pState = NULL;
		if (m_idsChangeState != TIDStringLiteral("None"))
			pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pProfile, pType, m_idsChangeState);
		else
			pState = TInteractiveMeshManager::GetSingleton()->GetMeshState(pProfile, pType, m_pIMS->m_idsState);
		if (!pState)
			return;
		m_dAttachmentNames.Clear();
		m_dAttachmentNames.Add(TIDStringLiteral(""));
		for (unsigned int i = 0, num = pState->m_dMeshAttachment.Length(); i < num; ++i)
			m_dAttachmentNames.Add(pState->m_dMeshAttachment.At(i).m_dAttachmentName);
		if (!m_dAttachmentNames.Contains(m_idsAttachmentName))
			m_idsAttachmentName = TIDStringLiteral("");
	}
	else
	{
		m_dTypeNames.Clear();
		m_dTypeNames.Add(TIDStringLiteral("None"));
		m_idsChangeType = TIDStringLiteral("None");
		m_dStateNames.Clear();
		m_dStateNames.Add(TIDStringLiteral("None"));
		m_idsChangeState = TIDStringLiteral("None");
		m_dAttachmentNames.Clear();
		m_dAttachmentNames.Add(TIDStringLiteral(""));
		m_idsAttachmentName = TIDStringLiteral("");
	}

	if (m_pChar)
		dList.Add(new TInstRenderDataLink(this, m_pChar, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}

























const char* IInteractiveMeshTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x103c5210
{
	return "interactivemeshtrigger";
}

void IInteractiveMeshTrigger::PreCache() // FUNCTION: SHH 0x103c5220
{

	if (m_pIMS && !m_idsChangeType.IsEmpty())
	{
		TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		if (!pGroup)
			return;

		TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		// The original checks the group a second time where the profile is meant.
		if (!pGroup)
			return;
		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_idsChangeType);
		if (!pType)
			return;

		pType->PreCache(m_pIMS, false);
	}
}

bool IInteractiveMeshTrigger::Init() // FUNCTION: SHH 0x103c53c0
{
	bool bRet = Parent::Init();
	return bRet;
}


void IInteractiveMeshTrigger::InitInLevel() // FUNCTION: SHH 0x103c53e0
{
	if (!m_pIMS)
		Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger< %i > IMS Link is Empty.", GetID()));

	if (m_pIMS && !m_idsChangeType.IsEmpty() && m_idsChangeType != TIDStringLiteral("None"))
	{
		TInteractiveMeshGroup* pGroup = TInteractiveMeshManager::GetSingleton()->GetMeshGroup(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		if (!pGroup)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger< %i >: Linked IMS < %i >: not Initialized.", GetID(), m_pIMS->GetID()));
			return;
		}

		TInteractiveMeshProfile* pProfile = TInteractiveMeshManager::GetSingleton()->GetMeshProfile(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
		if (!pProfile)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger< %i >: Linked IMS < %i >: not Initialized.", GetID(), m_pIMS->GetID()));
			return;
		}

		TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_idsChangeType);
		if (!pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger< %i >: Change To Type '%s' not Valid.", GetID(), m_idsChangeType.ToCharPtr()));
			return;
		}

		pType->Init(m_pIMS, false);
	}
}




void IInteractiveMeshTrigger::Trigger() // FUNCTION: SHH 0x103c5a80
{
	IObject::Trigger();
	if (!m_pIMS)
		return;

	if (m_bActivateObject)
		m_pIMS->Activate();
	if (m_bDeactivateObject)
		m_pIMS->Deactivate();
	if (m_bActivatePhysics)
		m_pIMS->ActivatePhysics(true);
	if (m_bDeactivatePhysics)
		m_pIMS->ActivatePhysics(false);
	if (m_bAllowPlayerUse)
		m_pIMS->m_bCanPlayerUse = true;
	if (m_bDisallowPlayerUse)
		m_pIMS->m_bCanPlayerUse = false;
	if (m_bAllowNPCUse)
		m_pIMS->m_bCanNPCUse = true;
	if (m_bDisallowNPCUse)
		m_pIMS->m_bCanNPCUse = false;

	if (!m_idsChangeState.IsEmpty() && m_idsChangeState != TIDStringLiteral("None"))
	{
		if (!m_idsChangeType.IsEmpty() && m_idsChangeState != TIDStringLiteral("None")) // R36: original checks m_idsChangeState != "None" instead of m_idsChangeType != "None"
			m_pIMS->m_idsType = m_idsChangeType;
		m_pIMS->StopAllSounds();
		m_pIMS->m_idsState = m_idsChangeState;
		m_pIMS->ResetMesh();
		if (!m_pIMS->m_pProfile || !m_pIMS->m_pGroup || !m_pIMS->m_pType)
			return;
		m_pIMS->CreateBounds();
		m_pIMS->SetState(m_pIMS->m_idsState, true, false);
		m_pIMS->ResetState();
		if (m_pIMS->m_pState->m_dMeshAttachment.Length() && m_pIMS->m_pState->m_dMeshAttachment[0].m_AnimationHandle.IsPtrValid())
		{
			m_pIMS->m_pMesh->TweenToAnimation(0, m_pIMS->m_pState->m_dMeshAttachment[0].m_AnimationHandle, 0.0f, 0.0f, 0.0f, -1.0f, false, 1.0f);
			m_pIMS->m_pMesh->UpdateSlotAnimTime(0, 0.0f, false, 1.0f, 0.061f);
		}
	}

	if (!m_idsAttachmentName.IsEmpty() && m_idsAttachmentName != TIDStringLiteral(""))
	{
		if (m_pChar)
			m_pIMS->m_characterID = m_pChar->GetID();
		else
			m_pIMS->m_characterID = TGO::GetPlayer()->GetID();
		m_pIMS->m_automaticStartAttachment = m_idsAttachmentName;
		m_pIMS->m_bTriggerMeshOnly = m_bTriggerMeshOnly;
		m_pIMS->AutomaticStartInteraction(false, false);
	}

	if (m_bInterrupt)
	{
		ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_pIMS->m_characterID, false));
		m_pIMS->Interrupt();
		if (pChar)
			pChar->ExecuteScript(TIDStringLiteral("CallBlendFromCommittedState"), 0.0f, 0);
	}
}















void IInteractiveMesh::ScriptBind(TScriptBindInstanceCounter* pBind) // FUNCTION: SHH 0x103c65a0
{
	TInteractiveMeshManager* pMgr = TInteractiveMeshManager::GetSingleton();
	m_pGroup = pMgr->GetMeshGroup(TIDStringLiteral(mesh.m_file.GetFile(REMOVE_EXT)));
	if (!m_pGroup)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptBind Error: Could not find the Group for mesh %s", m_idsType.ToCharPtr(), m_idsState.ToCharPtr(), mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	m_pProfile = pMgr->GetMeshProfile(TIDStringLiteral(mesh.m_file.GetFile(REMOVE_EXT)));
	if (!m_pProfile)
	{
		Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptBind Error: Could not find the Profile for mesh %s", m_idsType.ToCharPtr(), m_idsState.ToCharPtr(), mesh.m_file.GetFile(REMOVE_EXT)));
		return;
	}
	m_pGroup->ClearFlags();
	if (m_bForceAllTypeAssetLoad || m_pGroup->m_bForceLoadAllTypeAssets)
	{
		for (unsigned int i = 0, num = m_pGroup->m_dMeshType.Length(); i < num; ++i)
			m_pGroup->m_dMeshType[i].ScriptBind(this, pBind, true);
	}
	else
	{
		m_pType = pMgr->GetMeshType(m_pProfile, m_pGroup, m_idsType);
		if (!m_pType)
		{
			Warning(WARNING_Scripting, TString("IInteractiveMesh< %s - %s > ScriptBind Error: Could not find the Type for mesh %s", m_idsType.ToCharPtr(), m_idsState.ToCharPtr(), m_idsType.ToCharPtr(), mesh.m_file.GetFile(REMOVE_EXT)));
			return;
		}
		m_pType->ScriptBind(this, pBind, false);
	}
}





void IInteractiveMesh::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x103c6a20
{
	IObject::Serialize(aArchive);


	TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
	if (pCounter)
		ScriptBind(pCounter);
}

void IInteractiveMeshTrigger::ScriptBind() // FUNCTION: SHH 0x103c6a60
{
	if (m_pIMS)
	{
		if (!m_idsChangeType.IsEmpty() && m_idsChangeType != TIDStringLiteral("None"))
		{
			TInteractiveMeshManager* pMgr = TInteractiveMeshManager::GetSingleton();
			TInteractiveMeshGroup* pGroup = pMgr->GetMeshGroup(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
			if (!pGroup)
			{
				Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger:%d < %s - %s > ScriptBind Error: Could not find the Group for mesh %s", GetID(), m_pIMS->m_idsType.ToCharPtr(), m_pIMS->m_idsState.ToCharPtr(), m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
				return;
			}
			TInteractiveMeshProfile* pProfile = pMgr->GetMeshProfile(TIDStringLiteral(m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
			if (!pProfile)
			{
				Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger:%d < %s - %s > ScriptBind Error: Could not find the Profile for mesh %s", GetID(), m_pIMS->m_idsType.ToCharPtr(), m_pIMS->m_idsState.ToCharPtr(), m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
				return;
			}
			pGroup->ClearFlags();
			TScriptBindInstanceCounter* pScriptCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
			if (pScriptCounter)
			{
				TInteractiveMeshType* pType = TInteractiveMeshManager::GetSingleton()->GetMeshType(pProfile, pGroup, m_idsChangeType);
				if (!pType)
				{
					Warning(WARNING_Scripting, TString("IInteractiveMeshTrigger:%d < %s - %s > ScriptBind Error: Could not find the ChangeType %s for mesh %s", GetID(), m_pIMS->m_idsType.ToCharPtr(), m_pIMS->m_idsState.ToCharPtr(), m_idsChangeType.ToCharPtr(), m_pIMS->mesh.m_file.GetFile(REMOVE_EXT)));
					return;
				}
				pType->ScriptBind(m_pIMS, pScriptCounter, false);
			}
		}
	}
}












































// FUNCTION: SHH 0x103d9560 ?Contains@?$TArray@UTIDString@@@@QBE_NABUTIDString@@@Z
// FUNCTION: SHH 0x103d9cd0 ??0?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE@XZ
// FUNCTION: SHH 0x103d9d50 ??1?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAE@XZ
// FUNCTION: SHH 0x103d9e80 ?Clear@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXXZ
// FUNCTION: SHH 0x103d9f40 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEXXZ
// FUNCTION: SHH 0x103d9f80 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEXXZ
// FUNCTION: SHH 0x103da080 ?Remove@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x103dd340 ??1?$TSList@H@@QAE@XZ
// FUNCTION: SHH 0x103dd360 ?Clear@?$TSList@H@@QAEXXZ
// FUNCTION: SHH 0x103dd4e0 ?PushBack@?$TSList@H@@QAEXABH@Z
// FUNCTION: SHH 0x103ddec0 ??1?$TArray@PAUTInteractiveRequirements@@@@UAE@XZ
// FUNCTION: SHH 0x103ddfb0 ?Clear@?$TArray@PAUTInteractiveRequirements@@@@QAEXXZ
// FUNCTION: SHH 0x103de030 ?OnHeapSwitch@?$TArray@PAUTInteractiveRequirements@@@@UAEXXZ
// FUNCTION: SHH 0x103de070 ?OnHeapReset@?$TArray@PAUTInteractiveRequirements@@@@UAEXXZ
// FUNCTION: SHH 0x103de130 ?Add@?$TArray@PAUTInteractiveRequirements@@@@QAEHABQAUTInteractiveRequirements@@@Z
// FUNCTION: SHH 0x103de290 ?Remove@?$TArray@PAUTInteractiveRequirements@@@@QAE_NH@Z
// FUNCTION: SHH 0x103df970 ?Contains@?$TArray@PAUIPickup@@@@QBE_NABQAUIPickup@@@Z
// FUNCTION: SHH 0x103e5550 ??$rtti_cast@UTInstRenderDataMesh@@@@YAPAUTInstRenderDataMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x103e5940 ??_G?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5e80 ??_G?$TArray@PAUTInteractiveRequirements@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e6100 ?At@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEAAUTAttachment@TMeshAttachmentInfo@@H@Z
// FUNCTION: SHH 0x103e61f0 ?At@?$TArray@UTOverlapData@@@@QBEABUTOverlapData@@H@Z
// FUNCTION: SHH 0x103e6ee0 ?At@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEAAU?$IInstancePtr@UIPickup@@@@H@Z
// FUNCTION: SHH 0x103e6fd0 ?Erase@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXPAU?$IInstancePtr@UIPickup@@@@0@Z
// FUNCTION: SHH 0x103e9530 ?At@?$TArray@PAUTInteractiveRequirements@@@@QAEAAPAUTInteractiveRequirements@@H@Z
// FUNCTION: SHH 0x103e9620 ?Erase@?$TArray@PAUTInteractiveRequirements@@@@QAEXPAPAUTInteractiveRequirements@@0@Z
// FUNCTION: SHH 0x103e9700 ?Expand@?$TArray@PAUTInteractiveRequirements@@@@AAEXH@Z
// FUNCTION: SHH 0x103e97a0 ?MoveToNewBuffer@?$TArray@PAUTInteractiveRequirements@@@@AAEXXZ
// FUNCTION: SHH 0x103fe430 ?SetAllocLength@?$TArray@PAUTInteractiveRequirements@@@@QAEXH@Z
// FUNCTION: SHH 0x103fe5e0 ?Allocate@?$TArray@PAUTInteractiveRequirements@@@@CAPAPAUTInteractiveRequirements@@H@Z
// FUNCTION: SHH 0x10404470 ??0?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404540 ?Reset@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10404690 ?Add@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEHABUTAttachment@TMeshAttachmentInfo@@@Z
// FUNCTION: SHH 0x104048d0 ?Erase@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXPAUTAttachment@TMeshAttachmentInfo@@0@Z
// FUNCTION: SHH 0x10404a20 ?Reset@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x10404de0 ??0?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404eb0 ?Reset@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXXZ
// FUNCTION: SHH 0x104051d0 ??1?$IInstancePtr@UIPickup@@@@QAE@XZ
// FUNCTION: SHH 0x1040fb90 ?Expand@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x1040fc30 ?MoveToNewBuffer@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@AAEXXZ
// FUNCTION: SHH 0x1040fcb0 ??$Add@PBUTAttachment@TMeshAttachmentInfo@@@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXPBUTAttachment@TMeshAttachmentInfo@@0@Z
// FUNCTION: SHH 0x1040ffd0 ?Expand@?$TArray@U?$IInstancePtr@UIPickup@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10410150 ??$Add@PBU?$IInstancePtr@UIPickup@@@@@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXPBU?$IInstancePtr@UIPickup@@@@0@Z
// FUNCTION: SHH 0x104153a0 ?Allocate@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@CAPAUTAttachment@TMeshAttachmentInfo@@H@Z
// FUNCTION: SHH 0x104159f0 ?Allocate@?$TArray@U?$IInstancePtr@UIPickup@@@@@@CAPAU?$IInstancePtr@UIPickup@@@@H@Z

template bool TArray<TIDString>::Contains(TIDString const&)const ;
template TArray<IInstancePtr<IPickup> >::TArray();
template TArray<IInstancePtr<IPickup> >::~TArray();
template void TArray<IInstancePtr<IPickup> >::Clear();
template void TArray<IInstancePtr<IPickup> >::OnHeapSwitch();
template void TArray<IInstancePtr<IPickup> >::OnHeapReset();
template bool TArray<IInstancePtr<IPickup> >::Remove(int);
template TSList<int>::~TSList();
template void TSList<int>::Clear();
template void TSList<int>::PushBack(int const&);
template TArray<TInteractiveRequirements*>::~TArray();
template void TArray<TInteractiveRequirements*>::Clear();
template void TArray<TInteractiveRequirements*>::OnHeapSwitch();
template void TArray<TInteractiveRequirements*>::OnHeapReset();
template int TArray<TInteractiveRequirements*>::Add(TInteractiveRequirements* const&);
template bool TArray<TInteractiveRequirements*>::Remove(int);
template bool TArray<IPickup*>::Contains(IPickup* const&)const ;
template TInstRenderDataMesh* rtti_cast<TInstRenderDataMesh>(TRTTI*);
template TMeshAttachmentInfo::TAttachment& TArray<TMeshAttachmentInfo::TAttachment>::At(int);
template TOverlapData const& TArray<TOverlapData>::At(int)const ;
template IInstancePtr<IPickup>& TArray<IInstancePtr<IPickup> >::At(int);
template void TArray<IInstancePtr<IPickup> >::Erase(IInstancePtr<IPickup>*, IInstancePtr<IPickup>*);
template TInteractiveRequirements*& TArray<TInteractiveRequirements*>::At(int);
template void TArray<TInteractiveRequirements*>::Erase(TInteractiveRequirements**, TInteractiveRequirements**);
template void TArray<TInteractiveRequirements*>::Expand(int);
template void TArray<TInteractiveRequirements*>::MoveToNewBuffer();
template void TArray<TInteractiveRequirements*>::SetAllocLength(int);
template TInteractiveRequirements** TArray<TInteractiveRequirements*>::Allocate(int);
template TArray<TMeshAttachmentInfo::TAttachment>::TArray(TArray<TMeshAttachmentInfo::TAttachment> const&);
template void TArray<TMeshAttachmentInfo::TAttachment>::Reset();
template int TArray<TMeshAttachmentInfo::TAttachment>::Add(TMeshAttachmentInfo::TAttachment const&);
template void TArray<TMeshAttachmentInfo::TAttachment>::Erase(TMeshAttachmentInfo::TAttachment*, TMeshAttachmentInfo::TAttachment*);
template void TArray<TTypeInfoPrim>::Reset();
template TArray<IInstancePtr<IPickup> >::TArray(TArray<IInstancePtr<IPickup> > const&);
template void TArray<IInstancePtr<IPickup> >::Reset();
template IInstancePtr<IPickup>::~IInstancePtr();
template void TArray<TMeshAttachmentInfo::TAttachment>::Expand(int);
template void TArray<TMeshAttachmentInfo::TAttachment>::MoveToNewBuffer();
template void TArray<TMeshAttachmentInfo::TAttachment>::Add<TMeshAttachmentInfo::TAttachment const*>(TMeshAttachmentInfo::TAttachment const*, TMeshAttachmentInfo::TAttachment const*);
template void TArray<IInstancePtr<IPickup> >::Expand(int);
template void TArray<IInstancePtr<IPickup> >::Add<IInstancePtr<IPickup> const*>(IInstancePtr<IPickup> const*, IInstancePtr<IPickup> const*);
template TMeshAttachmentInfo::TAttachment* TArray<TMeshAttachmentInfo::TAttachment>::Allocate(int);
template IInstancePtr<IPickup>* TArray<IInstancePtr<IPickup> >::Allocate(int);
// FUNCTION: SHH 0x103df6c0 ??1?$IInstancePtr@UIInteractiveMeshTrigger@@@@QAE@XZ
template IInstancePtr<IInteractiveMeshTrigger>::~IInstancePtr();
// FUNCTION: SHH 0x103df960 ??1?$IInstancePtr@UIInteractiveMesh@@@@QAE@XZ
template IInstancePtr<IInteractiveMesh>::~IInstancePtr();

// FUNCTION: SHH 0x103da0f0 ??0?$TArray@UTInteractiveRequiredItem@@@@QAE@XZ
template TArray<TInteractiveRequiredItem>::TArray();
// FUNCTION: SHH 0x103da170 ??1?$TArray@UTInteractiveRequiredItem@@@@UAE@XZ
template TArray<TInteractiveRequiredItem>::~TArray();
// FUNCTION: SHH 0x103da270 ?OnHeapSwitch@?$TArray@UTInteractiveRequiredItem@@@@UAEXXZ
template void TArray<TInteractiveRequiredItem>::OnHeapSwitch();
// FUNCTION: SHH 0x103da2b0 ?OnHeapReset@?$TArray@UTInteractiveRequiredItem@@@@UAEXXZ
template void TArray<TInteractiveRequiredItem>::OnHeapReset();
// FUNCTION: SHH 0x103da380 ?Remove@?$TArray@UTInteractiveRequiredItem@@@@QAE_NH@Z
template bool TArray<TInteractiveRequiredItem>::Remove(int);
// FUNCTION: SHH 0x103da3f0 ??0?$TArray@UTInteractiveItem@@@@QAE@XZ
template TArray<TInteractiveItem>::TArray();
// FUNCTION: SHH 0x103da470 ??1?$TArray@UTInteractiveItem@@@@UAE@XZ
template TArray<TInteractiveItem>::~TArray();
// FUNCTION: SHH 0x103da570 ?Clear@?$TArray@UTInteractiveItem@@@@QAEXXZ
template void TArray<TInteractiveItem>::Clear();
// FUNCTION: SHH 0x103da610 ?OnHeapSwitch@?$TArray@UTInteractiveItem@@@@UAEXXZ
template void TArray<TInteractiveItem>::OnHeapSwitch();
// FUNCTION: SHH 0x103da650 ?OnHeapReset@?$TArray@UTInteractiveItem@@@@UAEXXZ
template void TArray<TInteractiveItem>::OnHeapReset();
// FUNCTION: SHH 0x103da720 ??0?$TArray@UTInteractiveSound@@@@QAE@XZ
template TArray<TInteractiveSound>::TArray();
// FUNCTION: SHH 0x103da7a0 ??1?$TArray@UTInteractiveSound@@@@UAE@XZ
template TArray<TInteractiveSound>::~TArray();
// FUNCTION: SHH 0x103da8c0 ?OnHeapSwitch@?$TArray@UTInteractiveSound@@@@UAEXXZ
template void TArray<TInteractiveSound>::OnHeapSwitch();
// FUNCTION: SHH 0x103da900 ?OnHeapReset@?$TArray@UTInteractiveSound@@@@UAEXXZ
template void TArray<TInteractiveSound>::OnHeapReset();
// FUNCTION: SHH 0x103da9f0 ??0?$TArray@UTInteractiveFX@@@@QAE@XZ
template TArray<TInteractiveFX>::TArray();
// FUNCTION: SHH 0x103daa70 ??1?$TArray@UTInteractiveFX@@@@UAE@XZ
template TArray<TInteractiveFX>::~TArray();
// FUNCTION: SHH 0x103dab90 ?OnHeapSwitch@?$TArray@UTInteractiveFX@@@@UAEXXZ
template void TArray<TInteractiveFX>::OnHeapSwitch();
// FUNCTION: SHH 0x103dabd0 ?OnHeapReset@?$TArray@UTInteractiveFX@@@@UAEXXZ
template void TArray<TInteractiveFX>::OnHeapReset();
// FUNCTION: SHH 0x103dacc0 ??0?$TArray@UTInteractiveChunk@@@@QAE@XZ
template TArray<TInteractiveChunk>::TArray();
// FUNCTION: SHH 0x103dad40 ??1?$TArray@UTInteractiveChunk@@@@UAE@XZ
template TArray<TInteractiveChunk>::~TArray();
// FUNCTION: SHH 0x103dae40 ?OnHeapSwitch@?$TArray@UTInteractiveChunk@@@@UAEXXZ
template void TArray<TInteractiveChunk>::OnHeapSwitch();
// FUNCTION: SHH 0x103dae80 ?OnHeapReset@?$TArray@UTInteractiveChunk@@@@UAEXXZ
template void TArray<TInteractiveChunk>::OnHeapReset();
// FUNCTION: SHH 0x103daf50 ??0?$TArray@UTInteractiveMeshModify@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshModify>::TArray(TArray<TInteractiveMeshModify> const&);
// FUNCTION: SHH 0x103db020 ??0?$TArray@UTInteractiveMeshModify@@@@QAE@XZ
template TArray<TInteractiveMeshModify>::TArray();
// FUNCTION: SHH 0x103db0a0 ??1?$TArray@UTInteractiveMeshModify@@@@UAE@XZ
template TArray<TInteractiveMeshModify>::~TArray();
// FUNCTION: SHH 0x103db1c0 ??4?$TArray@UTInteractiveMeshModify@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshModify>& TArray<TInteractiveMeshModify>::operator=(TArray<TInteractiveMeshModify> const&);
// FUNCTION: SHH 0x103db2d0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshModify@@@@UAEXXZ
template void TArray<TInteractiveMeshModify>::OnHeapSwitch();
// FUNCTION: SHH 0x103db310 ?OnHeapReset@?$TArray@UTInteractiveMeshModify@@@@UAEXXZ
template void TArray<TInteractiveMeshModify>::OnHeapReset();
// FUNCTION: SHH 0x103db400 ??0?$TArray@UTInteractiveLinkedMesh@@@@QAE@XZ
template TArray<TInteractiveLinkedMesh>::TArray();
// FUNCTION: SHH 0x103db480 ??1?$TArray@UTInteractiveLinkedMesh@@@@UAE@XZ
template TArray<TInteractiveLinkedMesh>::~TArray();
// FUNCTION: SHH 0x103db580 ?OnHeapSwitch@?$TArray@UTInteractiveLinkedMesh@@@@UAEXXZ
template void TArray<TInteractiveLinkedMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x103db5c0 ?OnHeapReset@?$TArray@UTInteractiveLinkedMesh@@@@UAEXXZ
template void TArray<TInteractiveLinkedMesh>::OnHeapReset();
// FUNCTION: SHH 0x103db690 ??0?$TArray@UTInteractiveScriptOverride@@@@QAE@XZ
template TArray<TInteractiveScriptOverride>::TArray();
// FUNCTION: SHH 0x103db710 ??1?$TArray@UTInteractiveScriptOverride@@@@UAE@XZ
template TArray<TInteractiveScriptOverride>::~TArray();
// FUNCTION: SHH 0x103db810 ?OnHeapSwitch@?$TArray@UTInteractiveScriptOverride@@@@UAEXXZ
template void TArray<TInteractiveScriptOverride>::OnHeapSwitch();
// FUNCTION: SHH 0x103db850 ?OnHeapReset@?$TArray@UTInteractiveScriptOverride@@@@UAEXXZ
template void TArray<TInteractiveScriptOverride>::OnHeapReset();
// FUNCTION: SHH 0x103db920 ??0?$TArray@UTInteractiveSnapLinkedMesh@@@@QAE@XZ
template TArray<TInteractiveSnapLinkedMesh>::TArray();
// FUNCTION: SHH 0x103db9a0 ??1?$TArray@UTInteractiveSnapLinkedMesh@@@@UAE@XZ
template TArray<TInteractiveSnapLinkedMesh>::~TArray();
// FUNCTION: SHH 0x103dbaa0 ?OnHeapSwitch@?$TArray@UTInteractiveSnapLinkedMesh@@@@UAEXXZ
template void TArray<TInteractiveSnapLinkedMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x103dbae0 ?OnHeapReset@?$TArray@UTInteractiveSnapLinkedMesh@@@@UAEXXZ
template void TArray<TInteractiveSnapLinkedMesh>::OnHeapReset();
// FUNCTION: SHH 0x103dbbb0 ??0?$TArray@UTInteractiveAttachment@@@@QAE@XZ
template TArray<TInteractiveAttachment>::TArray();
// FUNCTION: SHH 0x103dbc30 ??1?$TArray@UTInteractiveAttachment@@@@UAE@XZ
template TArray<TInteractiveAttachment>::~TArray();
// FUNCTION: SHH 0x103dbd30 ?OnHeapSwitch@?$TArray@UTInteractiveAttachment@@@@UAEXXZ
template void TArray<TInteractiveAttachment>::OnHeapSwitch();
// FUNCTION: SHH 0x103dbd70 ?OnHeapReset@?$TArray@UTInteractiveAttachment@@@@UAEXXZ
template void TArray<TInteractiveAttachment>::OnHeapReset();
// FUNCTION: SHH 0x103dbe40 ??0?$TArray@UTInteractiveChangeState@@@@QAE@XZ
template TArray<TInteractiveChangeState>::TArray();
// FUNCTION: SHH 0x103dbec0 ??1?$TArray@UTInteractiveChangeState@@@@UAE@XZ
template TArray<TInteractiveChangeState>::~TArray();
// FUNCTION: SHH 0x103dbfc0 ?OnHeapSwitch@?$TArray@UTInteractiveChangeState@@@@UAEXXZ
template void TArray<TInteractiveChangeState>::OnHeapSwitch();
// FUNCTION: SHH 0x103dc000 ?OnHeapReset@?$TArray@UTInteractiveChangeState@@@@UAEXXZ
template void TArray<TInteractiveChangeState>::OnHeapReset();
// FUNCTION: SHH 0x103dc0d0 ??0?$TArray@UTInteractiveMeshState@@@@QAE@XZ
template TArray<TInteractiveMeshState>::TArray();
// FUNCTION: SHH 0x103dc150 ??1?$TArray@UTInteractiveMeshState@@@@UAE@XZ
template TArray<TInteractiveMeshState>::~TArray();
// FUNCTION: SHH 0x103dc250 ?OnHeapSwitch@?$TArray@UTInteractiveMeshState@@@@UAEXXZ
template void TArray<TInteractiveMeshState>::OnHeapSwitch();
// FUNCTION: SHH 0x103dc290 ?OnHeapReset@?$TArray@UTInteractiveMeshState@@@@UAEXXZ
template void TArray<TInteractiveMeshState>::OnHeapReset();
// FUNCTION: SHH 0x103dc360 ??0?$TArray@UTInteractiveMeshAnimation@@@@QAE@XZ
template TArray<TInteractiveMeshAnimation>::TArray();
// FUNCTION: SHH 0x103dc3e0 ??1?$TArray@UTInteractiveMeshAnimation@@@@UAE@XZ
template TArray<TInteractiveMeshAnimation>::~TArray();
// FUNCTION: SHH 0x103dc500 ?OnHeapSwitch@?$TArray@UTInteractiveMeshAnimation@@@@UAEXXZ
template void TArray<TInteractiveMeshAnimation>::OnHeapSwitch();
// FUNCTION: SHH 0x103dc540 ?OnHeapReset@?$TArray@UTInteractiveMeshAnimation@@@@UAEXXZ
template void TArray<TInteractiveMeshAnimation>::OnHeapReset();
// FUNCTION: SHH 0x103dc630 ??0?$TArray@UTInteractiveScriptBind@@@@QAE@XZ
template TArray<TInteractiveScriptBind>::TArray();
// FUNCTION: SHH 0x103dc6b0 ??1?$TArray@UTInteractiveScriptBind@@@@UAE@XZ
template TArray<TInteractiveScriptBind>::~TArray();
// FUNCTION: SHH 0x103dc7b0 ?OnHeapSwitch@?$TArray@UTInteractiveScriptBind@@@@UAEXXZ
template void TArray<TInteractiveScriptBind>::OnHeapSwitch();
// FUNCTION: SHH 0x103dc7f0 ?OnHeapReset@?$TArray@UTInteractiveScriptBind@@@@UAEXXZ
template void TArray<TInteractiveScriptBind>::OnHeapReset();
// FUNCTION: SHH 0x103dc8c0 ??0?$TArray@UTInteractiveMeshProfile@@@@QAE@XZ
template TArray<TInteractiveMeshProfile>::TArray();
// FUNCTION: SHH 0x103dc940 ??1?$TArray@UTInteractiveMeshProfile@@@@UAE@XZ
template TArray<TInteractiveMeshProfile>::~TArray();
// FUNCTION: SHH 0x103dca40 ?OnHeapSwitch@?$TArray@UTInteractiveMeshProfile@@@@UAEXXZ
template void TArray<TInteractiveMeshProfile>::OnHeapSwitch();
// FUNCTION: SHH 0x103dca80 ?OnHeapReset@?$TArray@UTInteractiveMeshProfile@@@@UAEXXZ
template void TArray<TInteractiveMeshProfile>::OnHeapReset();
// FUNCTION: SHH 0x103dcb50 ??0?$TArray@UTInteractiveMeshMount@@@@QAE@XZ
template TArray<TInteractiveMeshMount>::TArray();
// FUNCTION: SHH 0x103dcbd0 ??1?$TArray@UTInteractiveMeshMount@@@@UAE@XZ
template TArray<TInteractiveMeshMount>::~TArray();
// FUNCTION: SHH 0x103dccf0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshMount@@@@UAEXXZ
template void TArray<TInteractiveMeshMount>::OnHeapSwitch();
// FUNCTION: SHH 0x103dcd30 ?OnHeapReset@?$TArray@UTInteractiveMeshMount@@@@UAEXXZ
template void TArray<TInteractiveMeshMount>::OnHeapReset();
// FUNCTION: SHH 0x103dce20 ??0?$TArray@UTInteractiveMeshType@@@@QAE@XZ
template TArray<TInteractiveMeshType>::TArray();
// FUNCTION: SHH 0x103dcea0 ??1?$TArray@UTInteractiveMeshType@@@@UAE@XZ
template TArray<TInteractiveMeshType>::~TArray();
// FUNCTION: SHH 0x103dcfa0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshType@@@@UAEXXZ
template void TArray<TInteractiveMeshType>::OnHeapSwitch();
// FUNCTION: SHH 0x103dcfe0 ?OnHeapReset@?$TArray@UTInteractiveMeshType@@@@UAEXXZ
template void TArray<TInteractiveMeshType>::OnHeapReset();
// FUNCTION: SHH 0x103dd0b0 ??0?$TArray@UTInteractiveMeshGroup@@@@QAE@XZ
template TArray<TInteractiveMeshGroup>::TArray();
// FUNCTION: SHH 0x103dd130 ??1?$TArray@UTInteractiveMeshGroup@@@@UAE@XZ
template TArray<TInteractiveMeshGroup>::~TArray();
// FUNCTION: SHH 0x103dd230 ?OnHeapSwitch@?$TArray@UTInteractiveMeshGroup@@@@UAEXXZ
template void TArray<TInteractiveMeshGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x103dd270 ?OnHeapReset@?$TArray@UTInteractiveMeshGroup@@@@UAEXXZ
template void TArray<TInteractiveMeshGroup>::OnHeapReset();
// FUNCTION: SHH 0x103dd570 ??0?$TArray@UTInteractivePlayState@@@@QAE@ABU0@@Z
template TArray<TInteractivePlayState>::TArray(TArray<TInteractivePlayState> const&);
// FUNCTION: SHH 0x103dd640 ??0?$TArray@UTInteractivePlayState@@@@QAE@XZ
template TArray<TInteractivePlayState>::TArray();
// FUNCTION: SHH 0x103dd6c0 ??1?$TArray@UTInteractivePlayState@@@@UAE@XZ
template TArray<TInteractivePlayState>::~TArray();
// FUNCTION: SHH 0x103dd7d0 ?Clear@?$TArray@UTInteractivePlayState@@@@QAEXXZ
template void TArray<TInteractivePlayState>::Clear();
// FUNCTION: SHH 0x103dd870 ?OnHeapSwitch@?$TArray@UTInteractivePlayState@@@@UAEXXZ
template void TArray<TInteractivePlayState>::OnHeapSwitch();
// FUNCTION: SHH 0x103dd8b0 ?OnHeapReset@?$TArray@UTInteractivePlayState@@@@UAEXXZ
template void TArray<TInteractivePlayState>::OnHeapReset();
// FUNCTION: SHH 0x103dd990 ?Add@?$TArray@UTInteractivePlayState@@@@QAEHABUTInteractivePlayState@@@Z
template int TArray<TInteractivePlayState>::Add(TInteractivePlayState const&);
// FUNCTION: SHH 0x103ddae0 ??0?$TArray@UTInteractiveMeshBound@@@@QAE@XZ
template TArray<TInteractiveMeshBound>::TArray();
// FUNCTION: SHH 0x103ddb60 ??1?$TArray@UTInteractiveMeshBound@@@@UAE@XZ
template TArray<TInteractiveMeshBound>::~TArray();
// FUNCTION: SHH 0x103ddc90 ?Reset@?$TArray@UTInteractiveMeshBound@@@@QAEXXZ
template void TArray<TInteractiveMeshBound>::Reset();
// FUNCTION: SHH 0x103ddd80 ?OnHeapSwitch@?$TArray@UTInteractiveMeshBound@@@@UAEXXZ
template void TArray<TInteractiveMeshBound>::OnHeapSwitch();
// FUNCTION: SHH 0x103dddc0 ?OnHeapReset@?$TArray@UTInteractiveMeshBound@@@@UAEXXZ
template void TArray<TInteractiveMeshBound>::OnHeapReset();
// FUNCTION: SHH 0x103de300 ??1?$TArray@UTInteractiveStateBounds@@@@UAE@XZ
template TArray<TInteractiveStateBounds>::~TArray();
// FUNCTION: SHH 0x103de400 ?Reset@?$TArray@UTInteractiveStateBounds@@@@QAEXXZ
template void TArray<TInteractiveStateBounds>::Reset();
// FUNCTION: SHH 0x103de4c0 ?OnHeapSwitch@?$TArray@UTInteractiveStateBounds@@@@UAEXXZ
template void TArray<TInteractiveStateBounds>::OnHeapSwitch();
// FUNCTION: SHH 0x103de500 ?OnHeapReset@?$TArray@UTInteractiveStateBounds@@@@UAEXXZ
template void TArray<TInteractiveStateBounds>::OnHeapReset();
// FUNCTION: SHH 0x103de6d0 ?OnHeapSwitch@?$TArray@UTInteractiveRequirements@@@@UAEXXZ
template void TArray<TInteractiveRequirements>::OnHeapSwitch();
// FUNCTION: SHH 0x103de8e0 ?OnHeapSwitch@?$TArray@UTInteractiveAttachmentOverrideBound@@@@UAEXXZ
template void TArray<TInteractiveAttachmentOverrideBound>::OnHeapSwitch();
// FUNCTION: SHH 0x103deaf0 ?OnHeapSwitch@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@UAEXXZ
template void TArray<TInteractiveAttachmentOverrideFeedback>::OnHeapSwitch();
// FUNCTION: SHH 0x103ded00 ?OnHeapSwitch@?$TArray@UTLinkedMeshMapEntry@@@@UAEXXZ
template void TArray<TLinkedMeshMapEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x103dee80 ??1?$TArray@UTInternalLinkedMesh@@@@UAE@XZ
template TArray<TInternalLinkedMesh>::~TArray();
// FUNCTION: SHH 0x103def80 ?Clear@?$TArray@UTInternalLinkedMesh@@@@QAEXXZ
template void TArray<TInternalLinkedMesh>::Clear();
// FUNCTION: SHH 0x103df010 ?OnHeapSwitch@?$TArray@UTInternalLinkedMesh@@@@UAEXXZ
template void TArray<TInternalLinkedMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x103df050 ?OnHeapReset@?$TArray@UTInternalLinkedMesh@@@@UAEXXZ
template void TArray<TInternalLinkedMesh>::OnHeapReset();
// FUNCTION: SHH 0x103df120 ?Add@?$TArray@UTInternalLinkedMesh@@@@QAEHABUTInternalLinkedMesh@@@Z
template int TArray<TInternalLinkedMesh>::Add(TInternalLinkedMesh const&);
// FUNCTION: SHH 0x103df390 ??1?$TArray@U?$TArray@UTInteractivePlayState@@@@@@UAE@XZ
template TArray<TArray<TInteractivePlayState> >::~TArray();
// FUNCTION: SHH 0x103df4c0 ?Clear@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@QAEXXZ
template void TArray<TArray<TInteractivePlayState> >::Clear();
// FUNCTION: SHH 0x103df580 ?OnHeapSwitch@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@UAEXXZ
template void TArray<TArray<TInteractivePlayState> >::OnHeapSwitch();
// FUNCTION: SHH 0x103df5c0 ?OnHeapReset@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@UAEXXZ
template void TArray<TArray<TInteractivePlayState> >::OnHeapReset();
// FUNCTION: SHH 0x103df6d0 ??0?$TArray@UTInteractiveTriggerList@@@@QAE@XZ
template TArray<TInteractiveTriggerList>::TArray();
// FUNCTION: SHH 0x103df850 ?OnHeapSwitch@?$TArray@UTInteractiveTriggerList@@@@UAEXXZ
template void TArray<TInteractiveTriggerList>::OnHeapSwitch();
// FUNCTION: SHH 0x103e70f0 ?At@?$TArray@UTInteractiveRequiredItem@@@@QAEAAUTInteractiveRequiredItem@@H@Z
template TInteractiveRequiredItem& TArray<TInteractiveRequiredItem>::At(int);
// FUNCTION: SHH 0x103e71f0 ?Erase@?$TArray@UTInteractiveRequiredItem@@@@QAEXPAUTInteractiveRequiredItem@@0@Z
template void TArray<TInteractiveRequiredItem>::Erase(TInteractiveRequiredItem*, TInteractiveRequiredItem*);
// FUNCTION: SHH 0x103e72f0 ??$Destroy@PAUTInteractiveRequiredItem@@@opt@@YAXPAUTInteractiveRequiredItem@@0@Z
template void opt::Destroy<TInteractiveRequiredItem*>(TInteractiveRequiredItem*, TInteractiveRequiredItem*);
// FUNCTION: SHH 0x103e7350 ?At@?$TArray@UTInteractiveItem@@@@QAEAAUTInteractiveItem@@H@Z
template TInteractiveItem& TArray<TInteractiveItem>::At(int);
// FUNCTION: SHH 0x103e7440 ??$Destroy@PAUTInteractiveItem@@@opt@@YAXPAUTInteractiveItem@@0@Z
template void opt::Destroy<TInteractiveItem*>(TInteractiveItem*, TInteractiveItem*);
// FUNCTION: SHH 0x103e74a0 ?At@?$TArray@UTInteractiveSound@@@@QAEAAUTInteractiveSound@@H@Z
template TInteractiveSound& TArray<TInteractiveSound>::At(int);
// FUNCTION: SHH 0x103e7590 ?At@?$TArray@UTInteractiveFX@@@@QAEAAUTInteractiveFX@@H@Z
template TInteractiveFX& TArray<TInteractiveFX>::At(int);
// FUNCTION: SHH 0x103e7680 ?At@?$TArray@UTInteractiveChunk@@@@QAEAAUTInteractiveChunk@@H@Z
template TInteractiveChunk& TArray<TInteractiveChunk>::At(int);
// FUNCTION: SHH 0x103e7780 ??$Destroy@PAUTInteractiveChunk@@@opt@@YAXPAUTInteractiveChunk@@0@Z
template void opt::Destroy<TInteractiveChunk*>(TInteractiveChunk*, TInteractiveChunk*);
// FUNCTION: SHH 0x103e77e0 ?Reset@?$TArray@UTInteractiveMeshModify@@@@QAEXXZ
template void TArray<TInteractiveMeshModify>::Reset();
// FUNCTION: SHH 0x103e78c0 ?At@?$TArray@UTInteractiveMeshModify@@@@QAEAAUTInteractiveMeshModify@@H@Z
template TInteractiveMeshModify& TArray<TInteractiveMeshModify>::At(int);
// FUNCTION: SHH 0x103e79b0 ?Add@?$TArray@UTInteractiveMeshModify@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshModify>::Add(TArray<TInteractiveMeshModify> const&);
// FUNCTION: SHH 0x103e7a40 ?Add@?$TArray@UTInteractiveMeshModify@@@@QAEHABUTInteractiveMeshModify@@@Z
template int TArray<TInteractiveMeshModify>::Add(TInteractiveMeshModify const&);
// FUNCTION: SHH 0x103e7ca0 ?Erase@?$TArray@UTInteractiveMeshModify@@@@QAEXPAUTInteractiveMeshModify@@0@Z
template void TArray<TInteractiveMeshModify>::Erase(TInteractiveMeshModify*, TInteractiveMeshModify*);
// FUNCTION: SHH 0x103e7dc0 ?At@?$TArray@UTInteractiveLinkedMesh@@@@QAEAAUTInteractiveLinkedMesh@@H@Z
template TInteractiveLinkedMesh& TArray<TInteractiveLinkedMesh>::At(int);
// FUNCTION: SHH 0x103e7ec0 ??$Destroy@PAUTInteractiveLinkedMesh@@@opt@@YAXPAUTInteractiveLinkedMesh@@0@Z
template void opt::Destroy<TInteractiveLinkedMesh*>(TInteractiveLinkedMesh*, TInteractiveLinkedMesh*);
// FUNCTION: SHH 0x103e7f40 ?At@?$TArray@UTInteractiveScriptOverride@@@@QAEAAUTInteractiveScriptOverride@@H@Z
template TInteractiveScriptOverride& TArray<TInteractiveScriptOverride>::At(int);
// FUNCTION: SHH 0x103e8040 ??$Destroy@PAUTInteractiveScriptOverride@@@opt@@YAXPAUTInteractiveScriptOverride@@0@Z
template void opt::Destroy<TInteractiveScriptOverride*>(TInteractiveScriptOverride*, TInteractiveScriptOverride*);
// FUNCTION: SHH 0x103e80c0 ?At@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEAAUTInteractiveSnapLinkedMesh@@H@Z
template TInteractiveSnapLinkedMesh& TArray<TInteractiveSnapLinkedMesh>::At(int);
// FUNCTION: SHH 0x103e81b0 ??$Destroy@PAUTInteractiveSnapLinkedMesh@@@opt@@YAXPAUTInteractiveSnapLinkedMesh@@0@Z
template void opt::Destroy<TInteractiveSnapLinkedMesh*>(TInteractiveSnapLinkedMesh*, TInteractiveSnapLinkedMesh*);
// FUNCTION: SHH 0x103e8260 ?At@?$TArray@UTInteractiveAttachment@@@@QAEAAUTInteractiveAttachment@@H@Z
template TInteractiveAttachment& TArray<TInteractiveAttachment>::At(int);
// FUNCTION: SHH 0x103e8350 ??$Destroy@PAUTInteractiveAttachment@@@opt@@YAXPAUTInteractiveAttachment@@0@Z
template void opt::Destroy<TInteractiveAttachment*>(TInteractiveAttachment*, TInteractiveAttachment*);
// FUNCTION: SHH 0x103e83d0 ?At@?$TArray@UTInteractiveChangeState@@@@QAEAAUTInteractiveChangeState@@H@Z
template TInteractiveChangeState& TArray<TInteractiveChangeState>::At(int);
// FUNCTION: SHH 0x103e84d0 ??$Destroy@PAUTInteractiveChangeState@@@opt@@YAXPAUTInteractiveChangeState@@0@Z
template void opt::Destroy<TInteractiveChangeState*>(TInteractiveChangeState*, TInteractiveChangeState*);
// FUNCTION: SHH 0x103e8550 ?At@?$TArray@UTInteractiveMeshState@@@@QAEAAUTInteractiveMeshState@@H@Z
template TInteractiveMeshState& TArray<TInteractiveMeshState>::At(int);
// FUNCTION: SHH 0x103e8650 ??$Destroy@PAUTInteractiveMeshState@@@opt@@YAXPAUTInteractiveMeshState@@0@Z
template void opt::Destroy<TInteractiveMeshState*>(TInteractiveMeshState*, TInteractiveMeshState*);
// FUNCTION: SHH 0x103e86d0 ?At@?$TArray@UTInteractiveMeshAnimation@@@@QAEAAUTInteractiveMeshAnimation@@H@Z
template TInteractiveMeshAnimation& TArray<TInteractiveMeshAnimation>::At(int);
// FUNCTION: SHH 0x103e87c0 ?At@?$TArray@UTInteractiveScriptBind@@@@QAEAAUTInteractiveScriptBind@@H@Z
template TInteractiveScriptBind& TArray<TInteractiveScriptBind>::At(int);
// FUNCTION: SHH 0x103e88b0 ??$Destroy@PAUTInteractiveScriptBind@@@opt@@YAXPAUTInteractiveScriptBind@@0@Z
template void opt::Destroy<TInteractiveScriptBind*>(TInteractiveScriptBind*, TInteractiveScriptBind*);
// FUNCTION: SHH 0x103e8960 ?At@?$TArray@UTInteractiveMeshProfile@@@@QAEAAUTInteractiveMeshProfile@@H@Z
template TInteractiveMeshProfile& TArray<TInteractiveMeshProfile>::At(int);
// FUNCTION: SHH 0x103e8a60 ??$Destroy@PAUTInteractiveMeshProfile@@@opt@@YAXPAUTInteractiveMeshProfile@@0@Z
template void opt::Destroy<TInteractiveMeshProfile*>(TInteractiveMeshProfile*, TInteractiveMeshProfile*);
// FUNCTION: SHH 0x103e8ae0 ?At@?$TArray@UTInteractiveMeshMount@@@@QAEAAUTInteractiveMeshMount@@H@Z
template TInteractiveMeshMount& TArray<TInteractiveMeshMount>::At(int);
// FUNCTION: SHH 0x103e8bd0 ?At@?$TArray@UTInteractiveMeshType@@@@QAEAAUTInteractiveMeshType@@H@Z
template TInteractiveMeshType& TArray<TInteractiveMeshType>::At(int);
// FUNCTION: SHH 0x103e8cd0 ??$Destroy@PAUTInteractiveMeshType@@@opt@@YAXPAUTInteractiveMeshType@@0@Z
template void opt::Destroy<TInteractiveMeshType*>(TInteractiveMeshType*, TInteractiveMeshType*);
// FUNCTION: SHH 0x103e8d50 ?At@?$TArray@UTInteractiveMeshGroup@@@@QAEAAUTInteractiveMeshGroup@@H@Z
template TInteractiveMeshGroup& TArray<TInteractiveMeshGroup>::At(int);
// FUNCTION: SHH 0x103e8e50 ??$Destroy@PAUTInteractiveMeshGroup@@@opt@@YAXPAUTInteractiveMeshGroup@@0@Z
template void opt::Destroy<TInteractiveMeshGroup*>(TInteractiveMeshGroup*, TInteractiveMeshGroup*);
// FUNCTION: SHH 0x103e8ed0 ?At@?$TArray@UTInteractivePlayState@@@@QAEAAUTInteractivePlayState@@H@Z
template TInteractivePlayState& TArray<TInteractivePlayState>::At(int);
// FUNCTION: SHH 0x103e8fc0 ?Add@?$TArray@UTInteractivePlayState@@@@QAEXABU1@@Z
template void TArray<TInteractivePlayState>::Add(TArray<TInteractivePlayState> const&);
// FUNCTION: SHH 0x103e9050 ?Expand@?$TArray@UTInteractivePlayState@@@@AAEXH@Z
template void TArray<TInteractivePlayState>::Expand(int);
// FUNCTION: SHH 0x103e90f0 ?MoveToNewBuffer@?$TArray@UTInteractivePlayState@@@@AAEXXZ
template void TArray<TInteractivePlayState>::MoveToNewBuffer();
// FUNCTION: SHH 0x103e91d0 ?At@?$TArray@UTInteractiveMeshBound@@@@QAEAAUTInteractiveMeshBound@@H@Z
template TInteractiveMeshBound& TArray<TInteractiveMeshBound>::At(int);
// FUNCTION: SHH 0x103e92d0 ?Add@?$TArray@UTInteractiveMeshBound@@@@QAEHABUTInteractiveMeshBound@@@Z
template int TArray<TInteractiveMeshBound>::Add(TInteractiveMeshBound const&);
// FUNCTION: SHH 0x103e9850 ?At@?$TArray@UTInteractiveStateBounds@@@@QAEAAUTInteractiveStateBounds@@H@Z
template TInteractiveStateBounds& TArray<TInteractiveStateBounds>::At(int);
// FUNCTION: SHH 0x103e9940 ?Add@?$TArray@UTInteractiveStateBounds@@@@QAEHABUTInteractiveStateBounds@@@Z
template int TArray<TInteractiveStateBounds>::Add(TInteractiveStateBounds const&);
// FUNCTION: SHH 0x103e9ba0 ??$Destroy@PAUTInteractiveStateBounds@@@opt@@YAXPAUTInteractiveStateBounds@@0@Z
template void opt::Destroy<TInteractiveStateBounds*>(TInteractiveStateBounds*, TInteractiveStateBounds*);
// FUNCTION: SHH 0x103ea340 ?At@?$TArray@UTInternalLinkedMesh@@@@QAEAAUTInternalLinkedMesh@@H@Z
template TInternalLinkedMesh& TArray<TInternalLinkedMesh>::At(int);
// FUNCTION: SHH 0x103ea440 ?Expand@?$TArray@UTInternalLinkedMesh@@@@AAEXH@Z
template void TArray<TInternalLinkedMesh>::Expand(int);
// FUNCTION: SHH 0x103ea4e0 ?MoveToNewBuffer@?$TArray@UTInternalLinkedMesh@@@@AAEXXZ
template void TArray<TInternalLinkedMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x103ea560 ??$Destroy@PAUTInternalLinkedMesh@@@opt@@YAXPAUTInternalLinkedMesh@@0@Z
template void opt::Destroy<TInternalLinkedMesh*>(TInternalLinkedMesh*, TInternalLinkedMesh*);
// FUNCTION: SHH 0x103ea5c0 ?At@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@QAEAAU?$TArray@UTInteractivePlayState@@@@H@Z
template TArray<TInteractivePlayState>& TArray<TArray<TInteractivePlayState> >::At(int);
// FUNCTION: SHH 0x103ea6b0 ?Add@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@QAEHABU?$TArray@UTInteractivePlayState@@@@@Z
template int TArray<TArray<TInteractivePlayState> >::Add(TArray<TInteractivePlayState> const&);
// FUNCTION: SHH 0x103ea9c0 ?Add@?$TArray@UTInteractiveMeshEntry@@@@QAEHABUTInteractiveMeshEntry@@@Z
template int TArray<TInteractiveMeshEntry>::Add(TInteractiveMeshEntry const&);
// FUNCTION: SHH 0x103eab40 ?Add@?$TArray@UTScriptBind@@@@QAEHABUTScriptBind@@@Z
template int TArray<TScriptBind>::Add(TScriptBind const&);
// FUNCTION: SHH 0x103eae20 ??$XML_ElementList@UTInteractiveSound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSound@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveSound>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSound>&, int);
// FUNCTION: SHH 0x103eaff0 ??$XML_ElementList@UTInteractiveSound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSound@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveSound>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSound>&, int);
// FUNCTION: SHH 0x103eb150 ??$XML_ElementList@UTInteractiveSound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSound@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveSound>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSound>&, int);
// FUNCTION: SHH 0x103eb320 ??$XML_ElementList@UTInteractiveFX@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveFX@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveFX>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveFX>&, int);
// FUNCTION: SHH 0x103eb500 ??$XML_ElementList@UTInteractiveFX@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveFX@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveFX>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveFX>&, int);
// FUNCTION: SHH 0x103eb660 ??$XML_ElementList@UTInteractiveFX@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveFX@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveFX>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveFX>&, int);
// FUNCTION: SHH 0x103eb830 ??$XML_ElementList@UTInteractiveChunk@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChunk@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveChunk>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChunk>&, int);
// FUNCTION: SHH 0x103eba80 ??$XML_ElementList@UTInteractiveChunk@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChunk@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveChunk>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChunk>&, int);
// FUNCTION: SHH 0x103ebc10 ??$XML_ElementList@UTInteractiveChunk@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChunk@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveChunk>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChunk>&, int);
// FUNCTION: SHH 0x103ebde0 ??$XML_ElementList@UTInteractiveMeshModify@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshModify@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshModify>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshModify>&, int);
// FUNCTION: SHH 0x103ebfd0 ??$XML_ElementList@UTInteractiveMeshModify@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshModify@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshModify>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshModify>&, int);
// FUNCTION: SHH 0x103ec130 ??$XML_ElementList@UTInteractiveMeshModify@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshModify@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshModify>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshModify>&, int);
// FUNCTION: SHH 0x103ec300 ??$XML_ElementList@UTInteractiveLinkedMesh@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveLinkedMesh@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveLinkedMesh>&, int);
// FUNCTION: SHH 0x103ec4d0 ??$XML_ElementList@UTInteractiveLinkedMesh@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveLinkedMesh@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveLinkedMesh>&, int);
// FUNCTION: SHH 0x103ec630 ??$XML_ElementList@UTInteractiveLinkedMesh@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveLinkedMesh@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveLinkedMesh>&, int);
// FUNCTION: SHH 0x103ecd40 ??$XML_ElementList@UTInteractiveScriptOverride@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptOverride@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveScriptOverride>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptOverride>&, int);
// FUNCTION: SHH 0x103ecf10 ??$XML_ElementList@UTInteractiveScriptOverride@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptOverride@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveScriptOverride>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptOverride>&, int);
// FUNCTION: SHH 0x103ed070 ??$XML_ElementList@UTInteractiveScriptOverride@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptOverride@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveScriptOverride>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptOverride>&, int);
// FUNCTION: SHH 0x103ed510 ??$XML_ElementList@UTInteractiveSnapLinkedMesh@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSnapLinkedMesh@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveSnapLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSnapLinkedMesh>&, int);
// FUNCTION: SHH 0x103ed6d0 ??$XML_ElementList@UTInteractiveSnapLinkedMesh@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSnapLinkedMesh@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveSnapLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSnapLinkedMesh>&, int);
// FUNCTION: SHH 0x103ed800 ??$XML_ElementList@UTInteractiveSnapLinkedMesh@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveSnapLinkedMesh@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveSnapLinkedMesh>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveSnapLinkedMesh>&, int);
// FUNCTION: SHH 0x103ed9d0 ??$XML_ElementList@UTInteractiveAttachment@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveAttachment@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveAttachment>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveAttachment>&, int);
// FUNCTION: SHH 0x103edc20 ??$XML_ElementList@UTInteractiveAttachment@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveAttachment@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveAttachment>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveAttachment>&, int);
// FUNCTION: SHH 0x103eddb0 ??$XML_ElementList@UTInteractiveAttachment@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveAttachment@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveAttachment>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveAttachment>&, int);
// FUNCTION: SHH 0x103edf80 ??$XML_ElementList@UTInteractiveChangeState@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChangeState@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveChangeState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChangeState>&, int);
// FUNCTION: SHH 0x103ee150 ??$XML_ElementList@UTInteractiveChangeState@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChangeState@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveChangeState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChangeState>&, int);
// FUNCTION: SHH 0x103ee2b0 ??$XML_ElementList@UTInteractiveChangeState@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveChangeState@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveChangeState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveChangeState>&, int);
// FUNCTION: SHH 0x103ee480 ??$XML_ElementList@UTInteractiveMeshState@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshState@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshState>&, int);
// FUNCTION: SHH 0x103ee650 ??$XML_ElementList@UTInteractiveMeshState@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshState@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshState>&, int);
// FUNCTION: SHH 0x103ee7b0 ??$XML_ElementList@UTInteractiveMeshState@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshState@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshState>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshState>&, int);
// FUNCTION: SHH 0x103ee980 ??$XML_ElementList@UTInteractiveMeshAnimation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshAnimation@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshAnimation>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshAnimation>&, int);
// FUNCTION: SHH 0x103eeb70 ??$XML_ElementList@UTInteractiveMeshAnimation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshAnimation@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshAnimation>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshAnimation>&, int);
// FUNCTION: SHH 0x103eecd0 ??$XML_ElementList@UTInteractiveMeshAnimation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshAnimation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshAnimation>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshAnimation>&, int);
// FUNCTION: SHH 0x103eeea0 ??$XML_ElementList@UTInteractiveScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptBind@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptBind>&, int);
// FUNCTION: SHH 0x103ef060 ??$XML_ElementList@UTInteractiveScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptBind@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptBind>&, int);
// FUNCTION: SHH 0x103ef1c0 ??$XML_ElementList@UTInteractiveScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveScriptBind@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveScriptBind>&, int);
// FUNCTION: SHH 0x103ef390 ??$XML_ElementList@UTInteractiveMeshProfile@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshProfile@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshProfile>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshProfile>&, int);
// FUNCTION: SHH 0x103ef560 ??$XML_ElementList@UTInteractiveMeshProfile@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshProfile@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshProfile>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshProfile>&, int);
// FUNCTION: SHH 0x103ef6c0 ??$XML_ElementList@UTInteractiveMeshProfile@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshProfile@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshProfile>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshProfile>&, int);
// FUNCTION: SHH 0x103ef890 ??$XML_ElementList@UTInteractiveMeshMount@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshMount@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshMount>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshMount>&, int);
// FUNCTION: SHH 0x103efb10 ??$XML_ElementList@UTInteractiveMeshMount@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshMount@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshMount>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshMount>&, int);
// FUNCTION: SHH 0x103efcd0 ??$XML_ElementList@UTInteractiveMeshMount@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshMount@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshMount>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshMount>&, int);
// FUNCTION: SHH 0x103efea0 ??$XML_ElementList@UTInteractiveMeshType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshType@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshType>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshType>&, int);
// FUNCTION: SHH 0x103f00f0 ??$XML_ElementList@UTInteractiveMeshType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshType@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshType>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshType>&, int);
// FUNCTION: SHH 0x103f0280 ??$XML_ElementList@UTInteractiveMeshType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshType@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshType>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshType>&, int);
// FUNCTION: SHH 0x103f0450 ??$XML_ElementList@UTInteractiveMeshGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshGroup@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshGroup>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshGroup>&, int);
// FUNCTION: SHH 0x103f0620 ??$XML_ElementList@UTInteractiveMeshGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshGroup@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshGroup>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshGroup>&, int);
// FUNCTION: SHH 0x103f0780 ??$XML_ElementList@UTInteractiveMeshGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshGroup@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshGroup>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshGroup>&, int);
// FUNCTION: SHH 0x103f1f80 ??$XML_ElementList@UTInteractiveRequiredItem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveRequiredItem@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveRequiredItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveRequiredItem>&, int);
// FUNCTION: SHH 0x103f2150 ??$XML_ElementList@UTInteractiveRequiredItem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveRequiredItem@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveRequiredItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveRequiredItem>&, int);
// FUNCTION: SHH 0x103f22b0 ??$XML_ElementList@UTInteractiveRequiredItem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveRequiredItem@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveRequiredItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveRequiredItem>&, int);
// FUNCTION: SHH 0x103f2480 ??$XML_ElementList@UTInteractiveItem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveItem@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveItem>&, int);
// FUNCTION: SHH 0x103f2650 ??$XML_ElementList@UTInteractiveItem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveItem@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveItem>&, int);
// FUNCTION: SHH 0x103f27b0 ??$XML_ElementList@UTInteractiveItem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveItem@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveItem>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveItem>&, int);
// FUNCTION: SHH 0x103f5720 ??1?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UAE@XZ
template TProperty_GroupList<TInteractiveRequiredItem>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f5740 ??1?$TProperty_GroupList@UTInteractiveItem@@@@UAE@XZ
template TProperty_GroupList<TInteractiveItem>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f5760 ??1?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UAE@XZ
template TProperty_GroupList<TLinkedMeshMapEntry>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f57e0 ??1?$TProperty_GroupList@UTInteractiveRequirements@@@@UAE@XZ
template TProperty_GroupList<TInteractiveRequirements>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f5910 ??1?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UAE@XZ
template TProperty_GroupList<TInteractiveAttachmentOverrideBound>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f59e0 ??1?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UAE@XZ
template TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f5ad0 ??1?$TProperty_GroupList@UTInteractiveTriggerList@@@@UAE@XZ
template TProperty_GroupList<TInteractiveTriggerList>::~TProperty_GroupList();
// FUNCTION: SHH 0x103f5e60 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveRequiredItem>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f5e90 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveRequiredItem>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f5f10 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveRequiredItem>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f5f40 ?GetTypeName@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveRequiredItem>::GetTypeName();
// FUNCTION: SHH 0x103f5f60 ?NewProperty@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveRequiredItem>::NewProperty()const ;
// FUNCTION: SHH 0x103f6040 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveRequiredItem>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f6070 ?GetValue@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UBEPAUTInteractiveRequiredItem@@QAXF@Z
template TInteractiveRequiredItem* TProperty_GroupList<TInteractiveRequiredItem>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f6110 ?SetValue@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UAEXPAXABQAUTInteractiveRequiredItem@@F@Z
template void TProperty_GroupList<TInteractiveRequiredItem>::SetValue(void*, TInteractiveRequiredItem* const&, short);
// FUNCTION: SHH 0x103f6240 ?SerializeList@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveRequiredItem>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f63a0 ?SerializeItem@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveRequiredItem>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f6400 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveRequiredItem@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveRequiredItem>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f6440 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::NewProperty()const ;
// FUNCTION: SHH 0x103f64f0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103f65e0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f6620 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f6660 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f66c0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f6740 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f67f0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveRequiredItem@@@@QAX@Z
template TArray<TInteractiveRequiredItem>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103f6850 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveRequiredItem@@QAXF@Z
template TInteractiveRequiredItem& TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103f6910 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequiredItem>, TInteractiveRequiredItem, TProperty_GroupInterface, TInteractiveRequiredItem*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103f6990 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveItem>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f69c0 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveItem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveItem>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f6a40 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveItem>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f6a70 ?GetTypeName@?$TProperty_GroupList@UTInteractiveItem@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveItem>::GetTypeName();
// FUNCTION: SHH 0x103f6a90 ?NewProperty@?$TProperty_GroupList@UTInteractiveItem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveItem>::NewProperty()const ;
// FUNCTION: SHH 0x103f6b70 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveItem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveItem>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f6ba0 ?GetValue@?$TProperty_GroupList@UTInteractiveItem@@@@UBEPAUTInteractiveItem@@QAXF@Z
template TInteractiveItem* TProperty_GroupList<TInteractiveItem>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f6c40 ?SetValue@?$TProperty_GroupList@UTInteractiveItem@@@@UAEXPAXABQAUTInteractiveItem@@F@Z
template void TProperty_GroupList<TInteractiveItem>::SetValue(void*, TInteractiveItem* const&, short);
// FUNCTION: SHH 0x103f6d70 ?SerializeList@?$TProperty_GroupList@UTInteractiveItem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveItem>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f6ed0 ?SerializeItem@?$TProperty_GroupList@UTInteractiveItem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveItem>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f6f30 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveItem@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveItem>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f6f70 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::NewProperty()const ;
// FUNCTION: SHH 0x103f7020 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103f7110 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f7150 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f7190 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f71f0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f7270 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f7320 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveItem@@@@QAX@Z
template TArray<TInteractiveItem>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103f7380 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveItem@@QAXF@Z
template TInteractiveItem& TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103f7440 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveItem>, TInteractiveItem, TProperty_GroupInterface, TInteractiveItem*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103f74c0 ?GetTypeInfo@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLinkedMeshMapEntry>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f74f0 ?IsTypeOf@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLinkedMeshMapEntry>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f7570 ?GetParentTypeInfo@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLinkedMeshMapEntry>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f75a0 ?GetTypeName@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLinkedMeshMapEntry>::GetTypeName();
// FUNCTION: SHH 0x103f75c0 ?NewProperty@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLinkedMeshMapEntry>::NewProperty()const ;
// FUNCTION: SHH 0x103f76a0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLinkedMeshMapEntry>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f76d0 ?GetValue@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UBEPAUTLinkedMeshMapEntry@@QAXF@Z
template TLinkedMeshMapEntry* TProperty_GroupList<TLinkedMeshMapEntry>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f79b0 ?SerializeItem@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLinkedMeshMapEntry>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f7a10 ?ConstrainItem@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLinkedMeshMapEntry>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f7a50 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::NewProperty()const ;
// FUNCTION: SHH 0x103f7bd0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f7c10 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f7c50 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f7cb0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f7d30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f7de0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLinkedMeshMapEntry@@@@QAX@Z
template TArray<TLinkedMeshMapEntry>& TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103f7e40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLinkedMeshMapEntry@@QAXF@Z
template TLinkedMeshMapEntry& TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103f7f00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103f7f80 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveRequirements>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f7fb0 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveRequirements>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f8030 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveRequirements>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f8060 ?GetTypeName@?$TProperty_GroupList@UTInteractiveRequirements@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveRequirements>::GetTypeName();
// FUNCTION: SHH 0x103f8080 ?NewProperty@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveRequirements>::NewProperty()const ;
// FUNCTION: SHH 0x103f8160 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveRequirements>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f8190 ?GetValue@?$TProperty_GroupList@UTInteractiveRequirements@@@@UBEPAUTInteractiveRequirements@@QAXF@Z
template TInteractiveRequirements* TProperty_GroupList<TInteractiveRequirements>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f84c0 ?SerializeItem@?$TProperty_GroupList@UTInteractiveRequirements@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveRequirements>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f8520 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveRequirements@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveRequirements>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f8560 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::NewProperty()const ;
// FUNCTION: SHH 0x103f8700 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f8740 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f8780 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f87e0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f8860 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f8910 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveRequirements@@@@QAX@Z
template TArray<TInteractiveRequirements>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103f8970 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveRequirements@@QAXF@Z
template TInteractiveRequirements& TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103f8a30 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103f8ab0 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveAttachmentOverrideBound>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f8ae0 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveAttachmentOverrideBound>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f8b60 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveAttachmentOverrideBound>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f8b90 ?GetTypeName@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveAttachmentOverrideBound>::GetTypeName();
// FUNCTION: SHH 0x103f8bb0 ?NewProperty@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveAttachmentOverrideBound>::NewProperty()const ;
// FUNCTION: SHH 0x103f8c90 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveAttachmentOverrideBound>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f8cc0 ?GetValue@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UBEPAUTInteractiveAttachmentOverrideBound@@QAXF@Z
template TInteractiveAttachmentOverrideBound* TProperty_GroupList<TInteractiveAttachmentOverrideBound>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f9030 ?SerializeItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideBound>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f9090 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideBound>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f90d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::NewProperty()const ;
// FUNCTION: SHH 0x103f9280 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f92c0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f9300 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f9360 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f93e0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f9490 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAX@Z
template TArray<TInteractiveAttachmentOverrideBound>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103f94f0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveAttachmentOverrideBound@@QAXF@Z
template TInteractiveAttachmentOverrideBound& TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103f95b0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103f9630 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103f9660 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103f96e0 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103f9710 ?GetTypeName@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::GetTypeName();
// FUNCTION: SHH 0x103f9730 ?NewProperty@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::NewProperty()const ;
// FUNCTION: SHH 0x103f9810 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103f9840 ?GetValue@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UBEPAUTInteractiveAttachmentOverrideFeedback@@QAXF@Z
template TInteractiveAttachmentOverrideFeedback* TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103f9b70 ?SerializeItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f9bd0 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103f9c10 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::NewProperty()const ;
// FUNCTION: SHH 0x103f9db0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103f9df0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103f9e30 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103f9e90 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103f9f10 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::Constrain(void*, short);
// FUNCTION: SHH 0x103f9fc0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAX@Z
template TArray<TInteractiveAttachmentOverrideFeedback>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103fa020 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveAttachmentOverrideFeedback@@QAXF@Z
template TInteractiveAttachmentOverrideFeedback& TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103fa0e0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103fa160 ?GetTypeInfo@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveTriggerList>::GetTypeInfo()const ;
// FUNCTION: SHH 0x103fa190 ?IsTypeOf@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInteractiveTriggerList>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103fa210 ?GetParentTypeInfo@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInteractiveTriggerList>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103fa240 ?GetTypeName@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInteractiveTriggerList>::GetTypeName();
// FUNCTION: SHH 0x103fa260 ?NewProperty@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInteractiveTriggerList>::NewProperty()const ;
// FUNCTION: SHH 0x103fa340 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInteractiveTriggerList>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x103fa370 ?GetValue@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UBEPAUTInteractiveTriggerList@@QAXF@Z
template TInteractiveTriggerList* TProperty_GroupList<TInteractiveTriggerList>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103fa680 ?SerializeItem@?$TProperty_GroupList@UTInteractiveTriggerList@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInteractiveTriggerList>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103fa6e0 ?ConstrainItem@?$TProperty_GroupList@UTInteractiveTriggerList@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInteractiveTriggerList>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103fa720 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::NewProperty()const ;
// FUNCTION: SHH 0x103fa8b0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x103fa8f0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103fa930 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103fa990 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103faa10 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::Constrain(void*, short);
// FUNCTION: SHH 0x103faac0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInteractiveTriggerList@@@@QAX@Z
template TArray<TInteractiveTriggerList>& TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103fab20 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInteractiveTriggerList@@QAXF@Z
template TInteractiveTriggerList& TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x103fabe0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103fb840 ??4?$TArray@UTTypeInfoPrim@@@@QAEAAU0@ABU0@@Z
template TArray<TTypeInfoPrim>& TArray<TTypeInfoPrim>::operator=(TArray<TTypeInfoPrim> const&);
// FUNCTION: SHH 0x103fbdb0 ??4?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IPickup> >& TArray<IInstancePtr<IPickup> >::operator=(TArray<IInstancePtr<IPickup> > const&);
// FUNCTION: SHH 0x103fbe90 ??4?$TArray@UTInteractiveRequiredItem@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveRequiredItem>& TArray<TInteractiveRequiredItem>::operator=(TArray<TInteractiveRequiredItem> const&);
// FUNCTION: SHH 0x103fbfa0 ?SetLength@?$TArray@UTInteractiveRequiredItem@@@@QAEXHABUTInteractiveRequiredItem@@@Z
template void TArray<TInteractiveRequiredItem>::SetLength(int, TInteractiveRequiredItem const&);
// FUNCTION: SHH 0x103fc0f0 ?Add@?$TArray@UTInteractiveRequiredItem@@@@QAEHABUTInteractiveRequiredItem@@@Z
template int TArray<TInteractiveRequiredItem>::Add(TInteractiveRequiredItem const&);
// FUNCTION: SHH 0x103fc360 ??4?$TArray@UTInteractiveItem@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveItem>& TArray<TInteractiveItem>::operator=(TArray<TInteractiveItem> const&);
// FUNCTION: SHH 0x103fc470 ?SetLength@?$TArray@UTInteractiveItem@@@@QAEXHABUTInteractiveItem@@@Z
template void TArray<TInteractiveItem>::SetLength(int, TInteractiveItem const&);
// FUNCTION: SHH 0x103fc5b0 ?Add@?$TArray@UTInteractiveItem@@@@QAEHABUTInteractiveItem@@@Z
template int TArray<TInteractiveItem>::Add(TInteractiveItem const&);
// FUNCTION: SHH 0x103fc810 ?Remove@?$TArray@UTInteractiveItem@@@@QAE_NH@Z
template bool TArray<TInteractiveItem>::Remove(int);
// FUNCTION: SHH 0x103fc880 ?SetLength@?$TArray@UTInteractiveSound@@@@QAEXHABUTInteractiveSound@@@Z
template void TArray<TInteractiveSound>::SetLength(int, TInteractiveSound const&);
// FUNCTION: SHH 0x103fc9c0 ?SetLength@?$TArray@UTInteractiveFX@@@@QAEXHABUTInteractiveFX@@@Z
template void TArray<TInteractiveFX>::SetLength(int, TInteractiveFX const&);
// FUNCTION: SHH 0x103fcc50 ?SetLength@?$TArray@UTInteractiveMeshModify@@@@QAEXHABUTInteractiveMeshModify@@@Z
template void TArray<TInteractiveMeshModify>::SetLength(int, TInteractiveMeshModify const&);
// FUNCTION: SHH 0x103fcd90 ?Expand@?$TArray@UTInteractiveMeshModify@@@@AAEXH@Z
template void TArray<TInteractiveMeshModify>::Expand(int);
// FUNCTION: SHH 0x103fce30 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshModify@@@@AAEXXZ
template void TArray<TInteractiveMeshModify>::MoveToNewBuffer();
// FUNCTION: SHH 0x103fceb0 ??$Add@PBUTInteractiveMeshModify@@@?$TArray@UTInteractiveMeshModify@@@@QAEXPBUTInteractiveMeshModify@@0@Z
template void TArray<TInteractiveMeshModify>::Add<TInteractiveMeshModify const*>(TInteractiveMeshModify const*, TInteractiveMeshModify const*);
// FUNCTION: SHH 0x103fcef0 ?SetLength@?$TArray@UTInteractiveLinkedMesh@@@@QAEXHABUTInteractiveLinkedMesh@@@Z
template void TArray<TInteractiveLinkedMesh>::SetLength(int, TInteractiveLinkedMesh const&);
// FUNCTION: SHH 0x103fd040 ?SetLength@?$TArray@UTInteractiveScriptOverride@@@@QAEXHABUTInteractiveScriptOverride@@@Z
template void TArray<TInteractiveScriptOverride>::SetLength(int, TInteractiveScriptOverride const&);
// FUNCTION: SHH 0x103fd190 ?SetLength@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXHABUTInteractiveSnapLinkedMesh@@@Z
template void TArray<TInteractiveSnapLinkedMesh>::SetLength(int, TInteractiveSnapLinkedMesh const&);
// FUNCTION: SHH 0x103fd450 ?SetLength@?$TArray@UTInteractiveChangeState@@@@QAEXHABUTInteractiveChangeState@@@Z
template void TArray<TInteractiveChangeState>::SetLength(int, TInteractiveChangeState const&);
// FUNCTION: SHH 0x103fd5a0 ?SetLength@?$TArray@UTInteractiveMeshState@@@@QAEXHABUTInteractiveMeshState@@@Z
template void TArray<TInteractiveMeshState>::SetLength(int, TInteractiveMeshState const&);
// FUNCTION: SHH 0x103fd6f0 ?SetLength@?$TArray@UTInteractiveMeshAnimation@@@@QAEXHABUTInteractiveMeshAnimation@@@Z
template void TArray<TInteractiveMeshAnimation>::SetLength(int, TInteractiveMeshAnimation const&);
// FUNCTION: SHH 0x103fd830 ?SetLength@?$TArray@UTInteractiveScriptBind@@@@QAEXHABUTInteractiveScriptBind@@@Z
template void TArray<TInteractiveScriptBind>::SetLength(int, TInteractiveScriptBind const&);
// FUNCTION: SHH 0x103fd970 ?SetLength@?$TArray@UTInteractiveMeshProfile@@@@QAEXHABUTInteractiveMeshProfile@@@Z
template void TArray<TInteractiveMeshProfile>::SetLength(int, TInteractiveMeshProfile const&);
// FUNCTION: SHH 0x103fdc00 ?SetLength@?$TArray@UTInteractiveMeshType@@@@QAEXHABUTInteractiveMeshType@@@Z
template void TArray<TInteractiveMeshType>::SetLength(int, TInteractiveMeshType const&);
// FUNCTION: SHH 0x103fdd50 ??4?$TArray@UTInteractiveMeshGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshGroup>& TArray<TInteractiveMeshGroup>::operator=(TArray<TInteractiveMeshGroup> const&);
// FUNCTION: SHH 0x103fde30 ?SetLength@?$TArray@UTInteractiveMeshGroup@@@@QAEXHABUTInteractiveMeshGroup@@@Z
template void TArray<TInteractiveMeshGroup>::SetLength(int, TInteractiveMeshGroup const&);
// FUNCTION: SHH 0x103fdf80 ?SetAllocLength@?$TArray@UTInteractivePlayState@@@@QAEXH@Z
template void TArray<TInteractivePlayState>::SetAllocLength(int);
// FUNCTION: SHH 0x103fe1b0 ?Allocate@?$TArray@UTInteractivePlayState@@@@CAPAUTInteractivePlayState@@H@Z
template TInteractivePlayState* TArray<TInteractivePlayState>::Allocate(int);
// FUNCTION: SHH 0x103fe200 ??$Add@PBUTInteractivePlayState@@@?$TArray@UTInteractivePlayState@@@@QAEXPBUTInteractivePlayState@@0@Z
template void TArray<TInteractivePlayState>::Add<TInteractivePlayState const*>(TInteractivePlayState const*, TInteractivePlayState const*);
// FUNCTION: SHH 0x103fe240 ??0?$TArray@UTInteractiveMeshBound@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshBound>::TArray(TArray<TInteractiveMeshBound> const&);
// FUNCTION: SHH 0x103fe310 ?Expand@?$TArray@UTInteractiveMeshBound@@@@AAEXH@Z
template void TArray<TInteractiveMeshBound>::Expand(int);
// FUNCTION: SHH 0x103fe3b0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshBound@@@@AAEXXZ
template void TArray<TInteractiveMeshBound>::MoveToNewBuffer();
// FUNCTION: SHH 0x103fe630 ?Expand@?$TArray@UTInteractiveStateBounds@@@@AAEXH@Z
template void TArray<TInteractiveStateBounds>::Expand(int);
// FUNCTION: SHH 0x103fe6d0 ?MoveToNewBuffer@?$TArray@UTInteractiveStateBounds@@@@AAEXXZ
template void TArray<TInteractiveStateBounds>::MoveToNewBuffer();
// FUNCTION: SHH 0x103ff880 ?SetAllocLength@?$TArray@UTInternalLinkedMesh@@@@QAEXH@Z
template void TArray<TInternalLinkedMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x103ffa40 ?Allocate@?$TArray@UTInternalLinkedMesh@@@@CAPAUTInternalLinkedMesh@@H@Z
template TInternalLinkedMesh* TArray<TInternalLinkedMesh>::Allocate(int);
// FUNCTION: SHH 0x103ffb60 ?Expand@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@AAEXH@Z
template void TArray<TArray<TInteractivePlayState> >::Expand(int);
// FUNCTION: SHH 0x103ffc00 ?MoveToNewBuffer@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@AAEXXZ
template void TArray<TArray<TInteractivePlayState> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10400070 ?At@?$TArray@UTInteractiveMeshEntry@@@@QAEAAUTInteractiveMeshEntry@@H@Z
template TInteractiveMeshEntry& TArray<TInteractiveMeshEntry>::At(int);
// FUNCTION: SHH 0x10400160 ?Expand@?$TArray@UTInteractiveMeshEntry@@@@AAEXH@Z
template void TArray<TInteractiveMeshEntry>::Expand(int);
// FUNCTION: SHH 0x10400200 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshEntry@@@@AAEXXZ
template void TArray<TInteractiveMeshEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x104002f0 ?At@?$TArray@UTScriptBind@@@@QAEAAUTScriptBind@@H@Z
template TScriptBind& TArray<TScriptBind>::At(int);
// FUNCTION: SHH 0x104003e0 ?Expand@?$TArray@UTScriptBind@@@@AAEXH@Z
template void TArray<TScriptBind>::Expand(int);
// FUNCTION: SHH 0x10400480 ?MoveToNewBuffer@?$TArray@UTScriptBind@@@@AAEXXZ
template void TArray<TScriptBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x104013c0 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveRequiredItem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveRequiredItem>* rtti_cast<TProperty_GroupList<TInteractiveRequiredItem> >(TRTTI*);
// FUNCTION: SHH 0x10401430 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveItem@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveItem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveItem>* rtti_cast<TProperty_GroupList<TInteractiveItem> >(TRTTI*);
// FUNCTION: SHH 0x104014a0 ??$rtti_cast@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@@@YAPAU?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLinkedMeshMapEntry>* rtti_cast<TProperty_GroupList<TLinkedMeshMapEntry> >(TRTTI*);
// FUNCTION: SHH 0x10401510 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveRequirements@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveRequirements@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveRequirements>* rtti_cast<TProperty_GroupList<TInteractiveRequirements> >(TRTTI*);
// FUNCTION: SHH 0x10401580 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveAttachmentOverrideBound>* rtti_cast<TProperty_GroupList<TInteractiveAttachmentOverrideBound> >(TRTTI*);
// FUNCTION: SHH 0x104015f0 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>* rtti_cast<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback> >(TRTTI*);
// FUNCTION: SHH 0x10401660 ??$rtti_cast@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@@@YAPAU?$TProperty_GroupList@UTInteractiveTriggerList@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInteractiveTriggerList>* rtti_cast<TProperty_GroupList<TInteractiveTriggerList> >(TRTTI*);
// FUNCTION: SHH 0x10404fa0 ?Add@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IPickup> >::Add(TArray<IInstancePtr<IPickup> > const&);
// FUNCTION: SHH 0x104051e0 ??0?$TArray@UTInteractiveRequiredItem@@@@QAE@ABU0@@Z
template TArray<TInteractiveRequiredItem>::TArray(TArray<TInteractiveRequiredItem> const&);
// FUNCTION: SHH 0x104052b0 ?Reset@?$TArray@UTInteractiveRequiredItem@@@@QAEXXZ
template void TArray<TInteractiveRequiredItem>::Reset();
// FUNCTION: SHH 0x10405370 ?Add@?$TArray@UTInteractiveRequiredItem@@@@QAEXABU1@@Z
template void TArray<TInteractiveRequiredItem>::Add(TArray<TInteractiveRequiredItem> const&);
// FUNCTION: SHH 0x10405410 ?SetAllocLength@?$TArray@UTInteractiveRequiredItem@@@@QAEXH@Z
template void TArray<TInteractiveRequiredItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10405590 ?Expand@?$TArray@UTInteractiveRequiredItem@@@@AAEXH@Z
template void TArray<TInteractiveRequiredItem>::Expand(int);
// FUNCTION: SHH 0x10405630 ?MoveToNewBuffer@?$TArray@UTInteractiveRequiredItem@@@@AAEXXZ
template void TArray<TInteractiveRequiredItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x104056b0 ??0?$TArray@UTInteractiveItem@@@@QAE@ABU0@@Z
template TArray<TInteractiveItem>::TArray(TArray<TInteractiveItem> const&);
// FUNCTION: SHH 0x10405780 ?Reset@?$TArray@UTInteractiveItem@@@@QAEXXZ
template void TArray<TInteractiveItem>::Reset();
// FUNCTION: SHH 0x10405840 ?Add@?$TArray@UTInteractiveItem@@@@QAEXABU1@@Z
template void TArray<TInteractiveItem>::Add(TArray<TInteractiveItem> const&);
// FUNCTION: SHH 0x104058d0 ?Erase@?$TArray@UTInteractiveItem@@@@QAEXPAUTInteractiveItem@@0@Z
template void TArray<TInteractiveItem>::Erase(TInteractiveItem*, TInteractiveItem*);
// FUNCTION: SHH 0x104059c0 ?SetAllocLength@?$TArray@UTInteractiveItem@@@@QAEXH@Z
template void TArray<TInteractiveItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10405b30 ?Expand@?$TArray@UTInteractiveItem@@@@AAEXH@Z
template void TArray<TInteractiveItem>::Expand(int);
// FUNCTION: SHH 0x10405bd0 ?MoveToNewBuffer@?$TArray@UTInteractiveItem@@@@AAEXXZ
template void TArray<TInteractiveItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x10405c50 ??0?$TArray@UTInteractiveSound@@@@QAE@ABU0@@Z
template TArray<TInteractiveSound>::TArray(TArray<TInteractiveSound> const&);
// FUNCTION: SHH 0x10405d20 ?Add@?$TArray@UTInteractiveSound@@@@QAEHABUTInteractiveSound@@@Z
template int TArray<TInteractiveSound>::Add(TInteractiveSound const&);
// FUNCTION: SHH 0x10405f70 ?Erase@?$TArray@UTInteractiveSound@@@@QAEXPAUTInteractiveSound@@0@Z
template void TArray<TInteractiveSound>::Erase(TInteractiveSound*, TInteractiveSound*);
// FUNCTION: SHH 0x10406080 ?SetAllocLength@?$TArray@UTInteractiveSound@@@@QAEXH@Z
template void TArray<TInteractiveSound>::SetAllocLength(int);
// FUNCTION: SHH 0x104061e0 ?Expand@?$TArray@UTInteractiveSound@@@@AAEXH@Z
template void TArray<TInteractiveSound>::Expand(int);
// FUNCTION: SHH 0x10406280 ??0?$TArray@UTInteractiveFX@@@@QAE@ABU0@@Z
template TArray<TInteractiveFX>::TArray(TArray<TInteractiveFX> const&);
// FUNCTION: SHH 0x10406350 ?Add@?$TArray@UTInteractiveFX@@@@QAEHABUTInteractiveFX@@@Z
template int TArray<TInteractiveFX>::Add(TInteractiveFX const&);
// FUNCTION: SHH 0x104065a0 ?Erase@?$TArray@UTInteractiveFX@@@@QAEXPAUTInteractiveFX@@0@Z
template void TArray<TInteractiveFX>::Erase(TInteractiveFX*, TInteractiveFX*);
// FUNCTION: SHH 0x104066c0 ?SetAllocLength@?$TArray@UTInteractiveFX@@@@QAEXH@Z
template void TArray<TInteractiveFX>::SetAllocLength(int);
// FUNCTION: SHH 0x10406820 ?Expand@?$TArray@UTInteractiveFX@@@@AAEXH@Z
template void TArray<TInteractiveFX>::Expand(int);
// FUNCTION: SHH 0x104068c0 ??0?$TArray@UTInteractiveChunk@@@@QAE@ABU0@@Z
template TArray<TInteractiveChunk>::TArray(TArray<TInteractiveChunk> const&);
// FUNCTION: SHH 0x10406990 ?Add@?$TArray@UTInteractiveChunk@@@@QAEHABUTInteractiveChunk@@@Z
template int TArray<TInteractiveChunk>::Add(TInteractiveChunk const&);
// FUNCTION: SHH 0x10406cf0 ?SetAllocLength@?$TArray@UTInteractiveChunk@@@@QAEXH@Z
template void TArray<TInteractiveChunk>::SetAllocLength(int);
// FUNCTION: SHH 0x10406eb0 ?Expand@?$TArray@UTInteractiveChunk@@@@AAEXH@Z
template void TArray<TInteractiveChunk>::Expand(int);
// FUNCTION: SHH 0x10406f50 ?SetAllocLength@?$TArray@UTInteractiveMeshModify@@@@QAEXH@Z
template void TArray<TInteractiveMeshModify>::SetAllocLength(int);
// FUNCTION: SHH 0x10407100 ?Allocate@?$TArray@UTInteractiveMeshModify@@@@CAPAUTInteractiveMeshModify@@H@Z
template TInteractiveMeshModify* TArray<TInteractiveMeshModify>::Allocate(int);
// FUNCTION: SHH 0x10407210 ??0?$TArray@UTInteractiveLinkedMesh@@@@QAE@ABU0@@Z
template TArray<TInteractiveLinkedMesh>::TArray(TArray<TInteractiveLinkedMesh> const&);
// FUNCTION: SHH 0x104072e0 ?Add@?$TArray@UTInteractiveLinkedMesh@@@@QAEHABUTInteractiveLinkedMesh@@@Z
template int TArray<TInteractiveLinkedMesh>::Add(TInteractiveLinkedMesh const&);
// FUNCTION: SHH 0x10407550 ?Erase@?$TArray@UTInteractiveLinkedMesh@@@@QAEXPAUTInteractiveLinkedMesh@@0@Z
template void TArray<TInteractiveLinkedMesh>::Erase(TInteractiveLinkedMesh*, TInteractiveLinkedMesh*);
// FUNCTION: SHH 0x10407650 ?SetAllocLength@?$TArray@UTInteractiveLinkedMesh@@@@QAEXH@Z
template void TArray<TInteractiveLinkedMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x10407810 ?Expand@?$TArray@UTInteractiveLinkedMesh@@@@AAEXH@Z
template void TArray<TInteractiveLinkedMesh>::Expand(int);
// FUNCTION: SHH 0x104078b0 ??0?$TArray@UTInteractiveScriptOverride@@@@QAE@ABU0@@Z
template TArray<TInteractiveScriptOverride>::TArray(TArray<TInteractiveScriptOverride> const&);
// FUNCTION: SHH 0x10407980 ?Add@?$TArray@UTInteractiveScriptOverride@@@@QAEHABUTInteractiveScriptOverride@@@Z
template int TArray<TInteractiveScriptOverride>::Add(TInteractiveScriptOverride const&);
// FUNCTION: SHH 0x10407bf0 ?Erase@?$TArray@UTInteractiveScriptOverride@@@@QAEXPAUTInteractiveScriptOverride@@0@Z
template void TArray<TInteractiveScriptOverride>::Erase(TInteractiveScriptOverride*, TInteractiveScriptOverride*);
// FUNCTION: SHH 0x10407cf0 ?SetAllocLength@?$TArray@UTInteractiveScriptOverride@@@@QAEXH@Z
template void TArray<TInteractiveScriptOverride>::SetAllocLength(int);
// FUNCTION: SHH 0x10407e70 ?Expand@?$TArray@UTInteractiveScriptOverride@@@@AAEXH@Z
template void TArray<TInteractiveScriptOverride>::Expand(int);
// FUNCTION: SHH 0x10407f10 ??0?$TArray@UTInteractiveSnapLinkedMesh@@@@QAE@ABU0@@Z
template TArray<TInteractiveSnapLinkedMesh>::TArray(TArray<TInteractiveSnapLinkedMesh> const&);
// FUNCTION: SHH 0x10407fe0 ?Add@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEHABUTInteractiveSnapLinkedMesh@@@Z
template int TArray<TInteractiveSnapLinkedMesh>::Add(TInteractiveSnapLinkedMesh const&);
// FUNCTION: SHH 0x10408260 ?Erase@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXPAUTInteractiveSnapLinkedMesh@@0@Z
template void TArray<TInteractiveSnapLinkedMesh>::Erase(TInteractiveSnapLinkedMesh*, TInteractiveSnapLinkedMesh*);
// FUNCTION: SHH 0x10408370 ?SetAllocLength@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXH@Z
template void TArray<TInteractiveSnapLinkedMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x104084e0 ?Expand@?$TArray@UTInteractiveSnapLinkedMesh@@@@AAEXH@Z
template void TArray<TInteractiveSnapLinkedMesh>::Expand(int);
// FUNCTION: SHH 0x10408580 ??0?$TArray@UTInteractiveAttachment@@@@QAE@ABU0@@Z
template TArray<TInteractiveAttachment>::TArray(TArray<TInteractiveAttachment> const&);
// FUNCTION: SHH 0x10408650 ?Add@?$TArray@UTInteractiveAttachment@@@@QAEHABUTInteractiveAttachment@@@Z
template int TArray<TInteractiveAttachment>::Add(TInteractiveAttachment const&);
// FUNCTION: SHH 0x104088a0 ?Erase@?$TArray@UTInteractiveAttachment@@@@QAEXPAUTInteractiveAttachment@@0@Z
template void TArray<TInteractiveAttachment>::Erase(TInteractiveAttachment*, TInteractiveAttachment*);
// FUNCTION: SHH 0x10408990 ?SetAllocLength@?$TArray@UTInteractiveAttachment@@@@QAEXH@Z
template void TArray<TInteractiveAttachment>::SetAllocLength(int);
// FUNCTION: SHH 0x10408b00 ?Expand@?$TArray@UTInteractiveAttachment@@@@AAEXH@Z
template void TArray<TInteractiveAttachment>::Expand(int);
// FUNCTION: SHH 0x10408ba0 ??0?$TArray@UTInteractiveChangeState@@@@QAE@ABU0@@Z
template TArray<TInteractiveChangeState>::TArray(TArray<TInteractiveChangeState> const&);
// FUNCTION: SHH 0x10408c70 ?Add@?$TArray@UTInteractiveChangeState@@@@QAEHABUTInteractiveChangeState@@@Z
template int TArray<TInteractiveChangeState>::Add(TInteractiveChangeState const&);
// FUNCTION: SHH 0x10408ee0 ?Erase@?$TArray@UTInteractiveChangeState@@@@QAEXPAUTInteractiveChangeState@@0@Z
template void TArray<TInteractiveChangeState>::Erase(TInteractiveChangeState*, TInteractiveChangeState*);
// FUNCTION: SHH 0x10408fe0 ?SetAllocLength@?$TArray@UTInteractiveChangeState@@@@QAEXH@Z
template void TArray<TInteractiveChangeState>::SetAllocLength(int);
// FUNCTION: SHH 0x10409160 ?Expand@?$TArray@UTInteractiveChangeState@@@@AAEXH@Z
template void TArray<TInteractiveChangeState>::Expand(int);
// FUNCTION: SHH 0x10409200 ??0?$TArray@UTInteractiveMeshState@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshState>::TArray(TArray<TInteractiveMeshState> const&);
// FUNCTION: SHH 0x104092d0 ?Add@?$TArray@UTInteractiveMeshState@@@@QAEHABUTInteractiveMeshState@@@Z
template int TArray<TInteractiveMeshState>::Add(TInteractiveMeshState const&);
// FUNCTION: SHH 0x10409540 ?Erase@?$TArray@UTInteractiveMeshState@@@@QAEXPAUTInteractiveMeshState@@0@Z
template void TArray<TInteractiveMeshState>::Erase(TInteractiveMeshState*, TInteractiveMeshState*);
// FUNCTION: SHH 0x10409640 ?SetAllocLength@?$TArray@UTInteractiveMeshState@@@@QAEXH@Z
template void TArray<TInteractiveMeshState>::SetAllocLength(int);
// FUNCTION: SHH 0x104097c0 ?Expand@?$TArray@UTInteractiveMeshState@@@@AAEXH@Z
template void TArray<TInteractiveMeshState>::Expand(int);
// FUNCTION: SHH 0x10409860 ??0?$TArray@UTInteractiveMeshAnimation@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshAnimation>::TArray(TArray<TInteractiveMeshAnimation> const&);
// FUNCTION: SHH 0x10409930 ?Add@?$TArray@UTInteractiveMeshAnimation@@@@QAEHABUTInteractiveMeshAnimation@@@Z
template int TArray<TInteractiveMeshAnimation>::Add(TInteractiveMeshAnimation const&);
// FUNCTION: SHH 0x10409b90 ?Erase@?$TArray@UTInteractiveMeshAnimation@@@@QAEXPAUTInteractiveMeshAnimation@@0@Z
template void TArray<TInteractiveMeshAnimation>::Erase(TInteractiveMeshAnimation*, TInteractiveMeshAnimation*);
// FUNCTION: SHH 0x10409cb0 ?SetAllocLength@?$TArray@UTInteractiveMeshAnimation@@@@QAEXH@Z
template void TArray<TInteractiveMeshAnimation>::SetAllocLength(int);
// FUNCTION: SHH 0x10409e10 ?Expand@?$TArray@UTInteractiveMeshAnimation@@@@AAEXH@Z
template void TArray<TInteractiveMeshAnimation>::Expand(int);
// FUNCTION: SHH 0x10409eb0 ??0?$TArray@UTInteractiveScriptBind@@@@QAE@ABU0@@Z
template TArray<TInteractiveScriptBind>::TArray(TArray<TInteractiveScriptBind> const&);
// FUNCTION: SHH 0x10409f80 ?Add@?$TArray@UTInteractiveScriptBind@@@@QAEHABUTInteractiveScriptBind@@@Z
template int TArray<TInteractiveScriptBind>::Add(TInteractiveScriptBind const&);
// FUNCTION: SHH 0x1040a1c0 ?Erase@?$TArray@UTInteractiveScriptBind@@@@QAEXPAUTInteractiveScriptBind@@0@Z
template void TArray<TInteractiveScriptBind>::Erase(TInteractiveScriptBind*, TInteractiveScriptBind*);
// FUNCTION: SHH 0x1040a2b0 ?SetAllocLength@?$TArray@UTInteractiveScriptBind@@@@QAEXH@Z
template void TArray<TInteractiveScriptBind>::SetAllocLength(int);
// FUNCTION: SHH 0x1040a460 ?Expand@?$TArray@UTInteractiveScriptBind@@@@AAEXH@Z
template void TArray<TInteractiveScriptBind>::Expand(int);
// FUNCTION: SHH 0x1040a500 ??0?$TArray@UTInteractiveMeshProfile@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshProfile>::TArray(TArray<TInteractiveMeshProfile> const&);
// FUNCTION: SHH 0x1040a5d0 ?Add@?$TArray@UTInteractiveMeshProfile@@@@QAEHABUTInteractiveMeshProfile@@@Z
template int TArray<TInteractiveMeshProfile>::Add(TInteractiveMeshProfile const&);
// FUNCTION: SHH 0x1040a840 ?Erase@?$TArray@UTInteractiveMeshProfile@@@@QAEXPAUTInteractiveMeshProfile@@0@Z
template void TArray<TInteractiveMeshProfile>::Erase(TInteractiveMeshProfile*, TInteractiveMeshProfile*);
// FUNCTION: SHH 0x1040a940 ?SetAllocLength@?$TArray@UTInteractiveMeshProfile@@@@QAEXH@Z
template void TArray<TInteractiveMeshProfile>::SetAllocLength(int);
// FUNCTION: SHH 0x1040ab00 ?Expand@?$TArray@UTInteractiveMeshProfile@@@@AAEXH@Z
template void TArray<TInteractiveMeshProfile>::Expand(int);
// FUNCTION: SHH 0x1040aba0 ??0?$TArray@UTInteractiveMeshMount@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshMount>::TArray(TArray<TInteractiveMeshMount> const&);
// FUNCTION: SHH 0x1040ac70 ?Add@?$TArray@UTInteractiveMeshMount@@@@QAEHABUTInteractiveMeshMount@@@Z
template int TArray<TInteractiveMeshMount>::Add(TInteractiveMeshMount const&);
// FUNCTION: SHH 0x1040aef0 ?Erase@?$TArray@UTInteractiveMeshMount@@@@QAEXPAUTInteractiveMeshMount@@0@Z
template void TArray<TInteractiveMeshMount>::Erase(TInteractiveMeshMount*, TInteractiveMeshMount*);
// FUNCTION: SHH 0x1040b010 ?SetAllocLength@?$TArray@UTInteractiveMeshMount@@@@QAEXH@Z
template void TArray<TInteractiveMeshMount>::SetAllocLength(int);
// FUNCTION: SHH 0x1040b170 ?Expand@?$TArray@UTInteractiveMeshMount@@@@AAEXH@Z
template void TArray<TInteractiveMeshMount>::Expand(int);
// FUNCTION: SHH 0x1040b210 ??0?$TArray@UTInteractiveMeshType@@@@QAE@ABU0@@Z
template TArray<TInteractiveMeshType>::TArray(TArray<TInteractiveMeshType> const&);
// FUNCTION: SHH 0x1040b2e0 ?Add@?$TArray@UTInteractiveMeshType@@@@QAEHABUTInteractiveMeshType@@@Z
template int TArray<TInteractiveMeshType>::Add(TInteractiveMeshType const&);
// FUNCTION: SHH 0x1040b540 ?Erase@?$TArray@UTInteractiveMeshType@@@@QAEXPAUTInteractiveMeshType@@0@Z
template void TArray<TInteractiveMeshType>::Erase(TInteractiveMeshType*, TInteractiveMeshType*);
// FUNCTION: SHH 0x1040b640 ?SetAllocLength@?$TArray@UTInteractiveMeshType@@@@QAEXH@Z
template void TArray<TInteractiveMeshType>::SetAllocLength(int);
// FUNCTION: SHH 0x1040b800 ?Expand@?$TArray@UTInteractiveMeshType@@@@AAEXH@Z
template void TArray<TInteractiveMeshType>::Expand(int);
// FUNCTION: SHH 0x1040b8a0 ?Reset@?$TArray@UTInteractiveMeshGroup@@@@QAEXXZ
template void TArray<TInteractiveMeshGroup>::Reset();
// FUNCTION: SHH 0x1040b960 ?Add@?$TArray@UTInteractiveMeshGroup@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshGroup>::Add(TArray<TInteractiveMeshGroup> const&);
// FUNCTION: SHH 0x1040ba00 ?Add@?$TArray@UTInteractiveMeshGroup@@@@QAEHABUTInteractiveMeshGroup@@@Z
template int TArray<TInteractiveMeshGroup>::Add(TInteractiveMeshGroup const&);
// FUNCTION: SHH 0x1040bc70 ?Erase@?$TArray@UTInteractiveMeshGroup@@@@QAEXPAUTInteractiveMeshGroup@@0@Z
template void TArray<TInteractiveMeshGroup>::Erase(TInteractiveMeshGroup*, TInteractiveMeshGroup*);
// FUNCTION: SHH 0x1040bd70 ?SetAllocLength@?$TArray@UTInteractiveMeshGroup@@@@QAEXH@Z
template void TArray<TInteractiveMeshGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x1040bf30 ?Expand@?$TArray@UTInteractiveMeshGroup@@@@AAEXH@Z
template void TArray<TInteractiveMeshGroup>::Expand(int);
// FUNCTION: SHH 0x1040bfd0 ?Erase@?$TArray@UTInteractivePlayState@@@@QAEXPAUTInteractivePlayState@@0@Z
template void TArray<TInteractivePlayState>::Erase(TInteractivePlayState*, TInteractivePlayState*);
// FUNCTION: SHH 0x1040c0e0 ?Add@?$TArray@UTInteractiveMeshBound@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshBound>::Add(TArray<TInteractiveMeshBound> const&);
// FUNCTION: SHH 0x1040c180 ?SetAllocLength@?$TArray@UTInteractiveMeshBound@@@@QAEXH@Z
template void TArray<TInteractiveMeshBound>::SetAllocLength(int);
// FUNCTION: SHH 0x1040c2f0 ?Allocate@?$TArray@UTInteractiveMeshBound@@@@CAPAUTInteractiveMeshBound@@H@Z
template TInteractiveMeshBound* TArray<TInteractiveMeshBound>::Allocate(int);
// FUNCTION: SHH 0x1040c410 ?SetAllocLength@?$TArray@UTInteractiveStateBounds@@@@QAEXH@Z
template void TArray<TInteractiveStateBounds>::SetAllocLength(int);
// FUNCTION: SHH 0x1040c580 ?Allocate@?$TArray@UTInteractiveStateBounds@@@@CAPAUTInteractiveStateBounds@@H@Z
template TInteractiveStateBounds* TArray<TInteractiveStateBounds>::Allocate(int);
// FUNCTION: SHH 0x1040c7c0 ?Expand@?$TArray@UTInteractiveRequirements@@@@AAEXH@Z
template void TArray<TInteractiveRequirements>::Expand(int);
// FUNCTION: SHH 0x1040c9e0 ?Expand@?$TArray@UTInteractiveAttachmentOverrideBound@@@@AAEXH@Z
template void TArray<TInteractiveAttachmentOverrideBound>::Expand(int);
// FUNCTION: SHH 0x1040cc00 ?Expand@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@AAEXH@Z
template void TArray<TInteractiveAttachmentOverrideFeedback>::Expand(int);
// FUNCTION: SHH 0x1040cd20 ?Expand@?$TArray@UTLinkedMeshMapEntry@@@@AAEXH@Z
template void TArray<TLinkedMeshMapEntry>::Expand(int);
// FUNCTION: SHH 0x1040ce80 ?Erase@?$TArray@UTInternalLinkedMesh@@@@QAEXPAUTInternalLinkedMesh@@0@Z
template void TArray<TInternalLinkedMesh>::Erase(TInternalLinkedMesh*, TInternalLinkedMesh*);
// FUNCTION: SHH 0x1040cf80 ?SetAllocLength@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@QAEXH@Z
template void TArray<TArray<TInteractivePlayState> >::SetAllocLength(int);
// FUNCTION: SHH 0x1040d0e0 ?Allocate@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@CAPAU?$TArray@UTInteractivePlayState@@@@H@Z
template TArray<TInteractivePlayState>* TArray<TArray<TInteractivePlayState> >::Allocate(int);
// FUNCTION: SHH 0x1040d130 ??$UninitializedCopy@PAU?$TArray@UTInteractivePlayState@@@@PAU1@@opt@@YAXPAU?$TArray@UTInteractivePlayState@@@@00@Z
template void opt::UninitializedCopy<TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*>(TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*);
// FUNCTION: SHH 0x1040d2e0 ?Expand@?$TArray@UTInteractiveTriggerList@@@@AAEXH@Z
template void TArray<TInteractiveTriggerList>::Expand(int);
// FUNCTION: SHH 0x1040d400 ?SetAllocLength@?$TArray@UTInteractiveMeshEntry@@@@QAEXH@Z
template void TArray<TInteractiveMeshEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x1040d650 ?Allocate@?$TArray@UTInteractiveMeshEntry@@@@CAPAUTInteractiveMeshEntry@@H@Z
template TInteractiveMeshEntry* TArray<TInteractiveMeshEntry>::Allocate(int);
// FUNCTION: SHH 0x1040d6a0 ?SetAllocLength@?$TArray@UTScriptBind@@@@QAEXH@Z
template void TArray<TScriptBind>::SetAllocLength(int);
// FUNCTION: SHH 0x1040d800 ?Allocate@?$TArray@UTScriptBind@@@@CAPAUTScriptBind@@H@Z
template TScriptBind* TArray<TScriptBind>::Allocate(int);
// FUNCTION: SHH 0x10410190 ?Allocate@?$TArray@UTInteractiveRequiredItem@@@@CAPAUTInteractiveRequiredItem@@H@Z
template TInteractiveRequiredItem* TArray<TInteractiveRequiredItem>::Allocate(int);
// FUNCTION: SHH 0x104101e0 ??$Add@PBUTInteractiveRequiredItem@@@?$TArray@UTInteractiveRequiredItem@@@@QAEXPBUTInteractiveRequiredItem@@0@Z
template void TArray<TInteractiveRequiredItem>::Add<TInteractiveRequiredItem const*>(TInteractiveRequiredItem const*, TInteractiveRequiredItem const*);
// FUNCTION: SHH 0x104102f0 ?Allocate@?$TArray@UTInteractiveItem@@@@CAPAUTInteractiveItem@@H@Z
template TInteractiveItem* TArray<TInteractiveItem>::Allocate(int);
// FUNCTION: SHH 0x10410340 ??$Add@PBUTInteractiveItem@@@?$TArray@UTInteractiveItem@@@@QAEXPBUTInteractiveItem@@0@Z
template void TArray<TInteractiveItem>::Add<TInteractiveItem const*>(TInteractiveItem const*, TInteractiveItem const*);
// FUNCTION: SHH 0x10410450 ??4?$TArray@UTInteractiveSound@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveSound>& TArray<TInteractiveSound>::operator=(TArray<TInteractiveSound> const&);
// FUNCTION: SHH 0x10410530 ?Add@?$TArray@UTInteractiveSound@@@@QAEXABU1@@Z
template void TArray<TInteractiveSound>::Add(TArray<TInteractiveSound> const&);
// FUNCTION: SHH 0x104105c0 ?Allocate@?$TArray@UTInteractiveSound@@@@CAPAUTInteractiveSound@@H@Z
template TInteractiveSound* TArray<TInteractiveSound>::Allocate(int);
// FUNCTION: SHH 0x10410610 ?MoveToNewBuffer@?$TArray@UTInteractiveSound@@@@AAEXXZ
template void TArray<TInteractiveSound>::MoveToNewBuffer();
// FUNCTION: SHH 0x10410820 ??4?$TArray@UTInteractiveFX@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveFX>& TArray<TInteractiveFX>::operator=(TArray<TInteractiveFX> const&);
// FUNCTION: SHH 0x10410900 ?Add@?$TArray@UTInteractiveFX@@@@QAEXABU1@@Z
template void TArray<TInteractiveFX>::Add(TArray<TInteractiveFX> const&);
// FUNCTION: SHH 0x10410990 ?Allocate@?$TArray@UTInteractiveFX@@@@CAPAUTInteractiveFX@@H@Z
template TInteractiveFX* TArray<TInteractiveFX>::Allocate(int);
// FUNCTION: SHH 0x104109e0 ?MoveToNewBuffer@?$TArray@UTInteractiveFX@@@@AAEXXZ
template void TArray<TInteractiveFX>::MoveToNewBuffer();
// FUNCTION: SHH 0x10410bf0 ??4?$TArray@UTInteractiveChunk@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveChunk>& TArray<TInteractiveChunk>::operator=(TArray<TInteractiveChunk> const&);
// FUNCTION: SHH 0x10410cd0 ?Add@?$TArray@UTInteractiveChunk@@@@QAEXABU1@@Z
template void TArray<TInteractiveChunk>::Add(TArray<TInteractiveChunk> const&);
// FUNCTION: SHH 0x10410d70 ?Allocate@?$TArray@UTInteractiveChunk@@@@CAPAUTInteractiveChunk@@H@Z
template TInteractiveChunk* TArray<TInteractiveChunk>::Allocate(int);
// FUNCTION: SHH 0x10410fe0 ??4?$TArray@UTInteractiveLinkedMesh@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveLinkedMesh>& TArray<TInteractiveLinkedMesh>::operator=(TArray<TInteractiveLinkedMesh> const&);
// FUNCTION: SHH 0x104110f0 ?Add@?$TArray@UTInteractiveLinkedMesh@@@@QAEXABU1@@Z
template void TArray<TInteractiveLinkedMesh>::Add(TArray<TInteractiveLinkedMesh> const&);
// FUNCTION: SHH 0x10411190 ?Allocate@?$TArray@UTInteractiveLinkedMesh@@@@CAPAUTInteractiveLinkedMesh@@H@Z
template TInteractiveLinkedMesh* TArray<TInteractiveLinkedMesh>::Allocate(int);
// FUNCTION: SHH 0x104111e0 ?MoveToNewBuffer@?$TArray@UTInteractiveLinkedMesh@@@@AAEXXZ
template void TArray<TInteractiveLinkedMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10411330 ??4?$TArray@UTInteractiveScriptOverride@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveScriptOverride>& TArray<TInteractiveScriptOverride>::operator=(TArray<TInteractiveScriptOverride> const&);
// FUNCTION: SHH 0x10411410 ?Add@?$TArray@UTInteractiveScriptOverride@@@@QAEXABU1@@Z
template void TArray<TInteractiveScriptOverride>::Add(TArray<TInteractiveScriptOverride> const&);
// FUNCTION: SHH 0x104114b0 ?Allocate@?$TArray@UTInteractiveScriptOverride@@@@CAPAUTInteractiveScriptOverride@@H@Z
template TInteractiveScriptOverride* TArray<TInteractiveScriptOverride>::Allocate(int);
// FUNCTION: SHH 0x10411500 ?MoveToNewBuffer@?$TArray@UTInteractiveScriptOverride@@@@AAEXXZ
template void TArray<TInteractiveScriptOverride>::MoveToNewBuffer();
// FUNCTION: SHH 0x10411650 ??4?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveSnapLinkedMesh>& TArray<TInteractiveSnapLinkedMesh>::operator=(TArray<TInteractiveSnapLinkedMesh> const&);
// FUNCTION: SHH 0x10411730 ?Add@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXABU1@@Z
template void TArray<TInteractiveSnapLinkedMesh>::Add(TArray<TInteractiveSnapLinkedMesh> const&);
// FUNCTION: SHH 0x104117c0 ?Allocate@?$TArray@UTInteractiveSnapLinkedMesh@@@@CAPAUTInteractiveSnapLinkedMesh@@H@Z
template TInteractiveSnapLinkedMesh* TArray<TInteractiveSnapLinkedMesh>::Allocate(int);
// FUNCTION: SHH 0x10411810 ?MoveToNewBuffer@?$TArray@UTInteractiveSnapLinkedMesh@@@@AAEXXZ
template void TArray<TInteractiveSnapLinkedMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10411990 ??4?$TArray@UTInteractiveAttachment@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveAttachment>& TArray<TInteractiveAttachment>::operator=(TArray<TInteractiveAttachment> const&);
// FUNCTION: SHH 0x10411a70 ?Add@?$TArray@UTInteractiveAttachment@@@@QAEXABU1@@Z
template void TArray<TInteractiveAttachment>::Add(TArray<TInteractiveAttachment> const&);
// FUNCTION: SHH 0x10411b00 ?Allocate@?$TArray@UTInteractiveAttachment@@@@CAPAUTInteractiveAttachment@@H@Z
template TInteractiveAttachment* TArray<TInteractiveAttachment>::Allocate(int);
// FUNCTION: SHH 0x10411ca0 ??4?$TArray@UTInteractiveChangeState@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveChangeState>& TArray<TInteractiveChangeState>::operator=(TArray<TInteractiveChangeState> const&);
// FUNCTION: SHH 0x10411d80 ?Add@?$TArray@UTInteractiveChangeState@@@@QAEXABU1@@Z
template void TArray<TInteractiveChangeState>::Add(TArray<TInteractiveChangeState> const&);
// FUNCTION: SHH 0x10411e20 ?Allocate@?$TArray@UTInteractiveChangeState@@@@CAPAUTInteractiveChangeState@@H@Z
template TInteractiveChangeState* TArray<TInteractiveChangeState>::Allocate(int);
// FUNCTION: SHH 0x10411e70 ?MoveToNewBuffer@?$TArray@UTInteractiveChangeState@@@@AAEXXZ
template void TArray<TInteractiveChangeState>::MoveToNewBuffer();
// FUNCTION: SHH 0x10411fc0 ??4?$TArray@UTInteractiveMeshState@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshState>& TArray<TInteractiveMeshState>::operator=(TArray<TInteractiveMeshState> const&);
// FUNCTION: SHH 0x104120a0 ?Add@?$TArray@UTInteractiveMeshState@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshState>::Add(TArray<TInteractiveMeshState> const&);
// FUNCTION: SHH 0x10412140 ?Allocate@?$TArray@UTInteractiveMeshState@@@@CAPAUTInteractiveMeshState@@H@Z
template TInteractiveMeshState* TArray<TInteractiveMeshState>::Allocate(int);
// FUNCTION: SHH 0x10412190 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshState@@@@AAEXXZ
template void TArray<TInteractiveMeshState>::MoveToNewBuffer();
// FUNCTION: SHH 0x104122e0 ??4?$TArray@UTInteractiveMeshAnimation@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshAnimation>& TArray<TInteractiveMeshAnimation>::operator=(TArray<TInteractiveMeshAnimation> const&);
// FUNCTION: SHH 0x104123f0 ?Add@?$TArray@UTInteractiveMeshAnimation@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshAnimation>::Add(TArray<TInteractiveMeshAnimation> const&);
// FUNCTION: SHH 0x10412480 ?Allocate@?$TArray@UTInteractiveMeshAnimation@@@@CAPAUTInteractiveMeshAnimation@@H@Z
template TInteractiveMeshAnimation* TArray<TInteractiveMeshAnimation>::Allocate(int);
// FUNCTION: SHH 0x104124d0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshAnimation@@@@AAEXXZ
template void TArray<TInteractiveMeshAnimation>::MoveToNewBuffer();
// FUNCTION: SHH 0x104126e0 ??4?$TArray@UTInteractiveScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveScriptBind>& TArray<TInteractiveScriptBind>::operator=(TArray<TInteractiveScriptBind> const&);
// FUNCTION: SHH 0x104127c0 ?Add@?$TArray@UTInteractiveScriptBind@@@@QAEXABU1@@Z
template void TArray<TInteractiveScriptBind>::Add(TArray<TInteractiveScriptBind> const&);
// FUNCTION: SHH 0x10412850 ?Allocate@?$TArray@UTInteractiveScriptBind@@@@CAPAUTInteractiveScriptBind@@H@Z
template TInteractiveScriptBind* TArray<TInteractiveScriptBind>::Allocate(int);
// FUNCTION: SHH 0x104128a0 ?MoveToNewBuffer@?$TArray@UTInteractiveScriptBind@@@@AAEXXZ
template void TArray<TInteractiveScriptBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x104129e0 ??4?$TArray@UTInteractiveMeshProfile@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshProfile>& TArray<TInteractiveMeshProfile>::operator=(TArray<TInteractiveMeshProfile> const&);
// FUNCTION: SHH 0x10412ac0 ?Add@?$TArray@UTInteractiveMeshProfile@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshProfile>::Add(TArray<TInteractiveMeshProfile> const&);
// FUNCTION: SHH 0x10412b60 ?Allocate@?$TArray@UTInteractiveMeshProfile@@@@CAPAUTInteractiveMeshProfile@@H@Z
template TInteractiveMeshProfile* TArray<TInteractiveMeshProfile>::Allocate(int);
// FUNCTION: SHH 0x10412bb0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshProfile@@@@AAEXXZ
template void TArray<TInteractiveMeshProfile>::MoveToNewBuffer();
// FUNCTION: SHH 0x10412d00 ??4?$TArray@UTInteractiveMeshMount@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshMount>& TArray<TInteractiveMeshMount>::operator=(TArray<TInteractiveMeshMount> const&);
// FUNCTION: SHH 0x10412de0 ?Add@?$TArray@UTInteractiveMeshMount@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshMount>::Add(TArray<TInteractiveMeshMount> const&);
// FUNCTION: SHH 0x10412e70 ?Allocate@?$TArray@UTInteractiveMeshMount@@@@CAPAUTInteractiveMeshMount@@H@Z
template TInteractiveMeshMount* TArray<TInteractiveMeshMount>::Allocate(int);
// FUNCTION: SHH 0x104130e0 ??4?$TArray@UTInteractiveMeshType@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshType>& TArray<TInteractiveMeshType>::operator=(TArray<TInteractiveMeshType> const&);
// FUNCTION: SHH 0x104131f0 ?Add@?$TArray@UTInteractiveMeshType@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshType>::Add(TArray<TInteractiveMeshType> const&);
// FUNCTION: SHH 0x10413290 ?Allocate@?$TArray@UTInteractiveMeshType@@@@CAPAUTInteractiveMeshType@@H@Z
template TInteractiveMeshType* TArray<TInteractiveMeshType>::Allocate(int);
// FUNCTION: SHH 0x104132e0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshType@@@@AAEXXZ
template void TArray<TInteractiveMeshType>::MoveToNewBuffer();
// FUNCTION: SHH 0x10413430 ?Allocate@?$TArray@UTInteractiveMeshGroup@@@@CAPAUTInteractiveMeshGroup@@H@Z
template TInteractiveMeshGroup* TArray<TInteractiveMeshGroup>::Allocate(int);
// FUNCTION: SHH 0x10413480 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshGroup@@@@AAEXXZ
template void TArray<TInteractiveMeshGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10413500 ??$Add@PBUTInteractiveMeshGroup@@@?$TArray@UTInteractiveMeshGroup@@@@QAEXPBUTInteractiveMeshGroup@@0@Z
template void TArray<TInteractiveMeshGroup>::Add<TInteractiveMeshGroup const*>(TInteractiveMeshGroup const*, TInteractiveMeshGroup const*);
// FUNCTION: SHH 0x10413610 ??4?$TArray@UTInteractivePlayState@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractivePlayState>& TArray<TInteractivePlayState>::operator=(TArray<TInteractivePlayState> const&);
// FUNCTION: SHH 0x104136f0 ?Erase@?$TArray@UTInteractiveMeshBound@@@@QAEXPAUTInteractiveMeshBound@@0@Z
template void TArray<TInteractiveMeshBound>::Erase(TInteractiveMeshBound*, TInteractiveMeshBound*);
// FUNCTION: SHH 0x10413820 ??$Add@PBUTInteractiveMeshBound@@@?$TArray@UTInteractiveMeshBound@@@@QAEXPBUTInteractiveMeshBound@@0@Z
template void TArray<TInteractiveMeshBound>::Add<TInteractiveMeshBound const*>(TInteractiveMeshBound const*, TInteractiveMeshBound const*);
// FUNCTION: SHH 0x10413940 ?Erase@?$TArray@UTInteractiveStateBounds@@@@QAEXPAUTInteractiveStateBounds@@0@Z
template void TArray<TInteractiveStateBounds>::Erase(TInteractiveStateBounds*, TInteractiveStateBounds*);
// FUNCTION: SHH 0x104145e0 ?Erase@?$TArray@U?$TArray@UTInteractivePlayState@@@@@@QAEXPAU?$TArray@UTInteractivePlayState@@@@0@Z
template void TArray<TArray<TInteractivePlayState> >::Erase(TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*);
// FUNCTION: SHH 0x10414700 ??$Move@PAU?$TArray@UTInteractivePlayState@@@@PAU1@@opt@@YAXPAU?$TArray@UTInteractivePlayState@@@@00@Z
template void opt::Move<TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*>(TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*, TArray<TInteractivePlayState>*);
// FUNCTION: SHH 0x10414a50 ?Erase@?$TArray@UTInteractiveMeshEntry@@@@QAEXPAUTInteractiveMeshEntry@@0@Z
template void TArray<TInteractiveMeshEntry>::Erase(TInteractiveMeshEntry*, TInteractiveMeshEntry*);
// FUNCTION: SHH 0x10414b60 ?Erase@?$TArray@UTScriptBind@@@@QAEXPAUTScriptBind@@0@Z
template void TArray<TScriptBind>::Erase(TScriptBind*, TScriptBind*);
// FUNCTION: SHH 0x10415c00 ?Reset@?$TArray@UTInteractiveSound@@@@QAEXXZ
template void TArray<TInteractiveSound>::Reset();
// FUNCTION: SHH 0x10415ce0 ??$Add@PBUTInteractiveSound@@@?$TArray@UTInteractiveSound@@@@QAEXPBUTInteractiveSound@@0@Z
template void TArray<TInteractiveSound>::Add<TInteractiveSound const*>(TInteractiveSound const*, TInteractiveSound const*);
// FUNCTION: SHH 0x10415d20 ?Reset@?$TArray@UTInteractiveFX@@@@QAEXXZ
template void TArray<TInteractiveFX>::Reset();
// FUNCTION: SHH 0x10415e00 ??$Add@PBUTInteractiveFX@@@?$TArray@UTInteractiveFX@@@@QAEXPBUTInteractiveFX@@0@Z
template void TArray<TInteractiveFX>::Add<TInteractiveFX const*>(TInteractiveFX const*, TInteractiveFX const*);
// FUNCTION: SHH 0x10415e40 ?Reset@?$TArray@UTInteractiveChunk@@@@QAEXXZ
template void TArray<TInteractiveChunk>::Reset();
// FUNCTION: SHH 0x10415f00 ??$Add@PBUTInteractiveChunk@@@?$TArray@UTInteractiveChunk@@@@QAEXPBUTInteractiveChunk@@0@Z
template void TArray<TInteractiveChunk>::Add<TInteractiveChunk const*>(TInteractiveChunk const*, TInteractiveChunk const*);
// FUNCTION: SHH 0x10416010 ?Reset@?$TArray@UTInteractiveLinkedMesh@@@@QAEXXZ
template void TArray<TInteractiveLinkedMesh>::Reset();
// FUNCTION: SHH 0x104160d0 ??$Add@PBUTInteractiveLinkedMesh@@@?$TArray@UTInteractiveLinkedMesh@@@@QAEXPBUTInteractiveLinkedMesh@@0@Z
template void TArray<TInteractiveLinkedMesh>::Add<TInteractiveLinkedMesh const*>(TInteractiveLinkedMesh const*, TInteractiveLinkedMesh const*);
// FUNCTION: SHH 0x104161f0 ?Reset@?$TArray@UTInteractiveScriptOverride@@@@QAEXXZ
template void TArray<TInteractiveScriptOverride>::Reset();
// FUNCTION: SHH 0x104162b0 ??$Add@PBUTInteractiveScriptOverride@@@?$TArray@UTInteractiveScriptOverride@@@@QAEXPBUTInteractiveScriptOverride@@0@Z
template void TArray<TInteractiveScriptOverride>::Add<TInteractiveScriptOverride const*>(TInteractiveScriptOverride const*, TInteractiveScriptOverride const*);
// FUNCTION: SHH 0x104163d0 ?Reset@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXXZ
template void TArray<TInteractiveSnapLinkedMesh>::Reset();
// FUNCTION: SHH 0x10416490 ??$Add@PBUTInteractiveSnapLinkedMesh@@@?$TArray@UTInteractiveSnapLinkedMesh@@@@QAEXPBUTInteractiveSnapLinkedMesh@@0@Z
template void TArray<TInteractiveSnapLinkedMesh>::Add<TInteractiveSnapLinkedMesh const*>(TInteractiveSnapLinkedMesh const*, TInteractiveSnapLinkedMesh const*);
// FUNCTION: SHH 0x104165f0 ?Reset@?$TArray@UTInteractiveAttachment@@@@QAEXXZ
template void TArray<TInteractiveAttachment>::Reset();
// FUNCTION: SHH 0x104166b0 ??$Add@PBUTInteractiveAttachment@@@?$TArray@UTInteractiveAttachment@@@@QAEXPBUTInteractiveAttachment@@0@Z
template void TArray<TInteractiveAttachment>::Add<TInteractiveAttachment const*>(TInteractiveAttachment const*, TInteractiveAttachment const*);
// FUNCTION: SHH 0x104167d0 ?Reset@?$TArray@UTInteractiveChangeState@@@@QAEXXZ
template void TArray<TInteractiveChangeState>::Reset();
// FUNCTION: SHH 0x10416890 ??$Add@PBUTInteractiveChangeState@@@?$TArray@UTInteractiveChangeState@@@@QAEXPBUTInteractiveChangeState@@0@Z
template void TArray<TInteractiveChangeState>::Add<TInteractiveChangeState const*>(TInteractiveChangeState const*, TInteractiveChangeState const*);
// FUNCTION: SHH 0x104169a0 ?Reset@?$TArray@UTInteractiveMeshState@@@@QAEXXZ
template void TArray<TInteractiveMeshState>::Reset();
// FUNCTION: SHH 0x10416a60 ??$Add@PBUTInteractiveMeshState@@@?$TArray@UTInteractiveMeshState@@@@QAEXPBUTInteractiveMeshState@@0@Z
template void TArray<TInteractiveMeshState>::Add<TInteractiveMeshState const*>(TInteractiveMeshState const*, TInteractiveMeshState const*);
// FUNCTION: SHH 0x10416b80 ?Reset@?$TArray@UTInteractiveMeshAnimation@@@@QAEXXZ
template void TArray<TInteractiveMeshAnimation>::Reset();
// FUNCTION: SHH 0x10416c60 ??$Add@PBUTInteractiveMeshAnimation@@@?$TArray@UTInteractiveMeshAnimation@@@@QAEXPBUTInteractiveMeshAnimation@@0@Z
template void TArray<TInteractiveMeshAnimation>::Add<TInteractiveMeshAnimation const*>(TInteractiveMeshAnimation const*, TInteractiveMeshAnimation const*);
// FUNCTION: SHH 0x10416ca0 ?Reset@?$TArray@UTInteractiveScriptBind@@@@QAEXXZ
template void TArray<TInteractiveScriptBind>::Reset();
// FUNCTION: SHH 0x10416d60 ??$Add@PBUTInteractiveScriptBind@@@?$TArray@UTInteractiveScriptBind@@@@QAEXPBUTInteractiveScriptBind@@0@Z
template void TArray<TInteractiveScriptBind>::Add<TInteractiveScriptBind const*>(TInteractiveScriptBind const*, TInteractiveScriptBind const*);
// FUNCTION: SHH 0x10416e90 ?Reset@?$TArray@UTInteractiveMeshProfile@@@@QAEXXZ
template void TArray<TInteractiveMeshProfile>::Reset();
// FUNCTION: SHH 0x10416f50 ??$Add@PBUTInteractiveMeshProfile@@@?$TArray@UTInteractiveMeshProfile@@@@QAEXPBUTInteractiveMeshProfile@@0@Z
template void TArray<TInteractiveMeshProfile>::Add<TInteractiveMeshProfile const*>(TInteractiveMeshProfile const*, TInteractiveMeshProfile const*);
// FUNCTION: SHH 0x10417070 ?Reset@?$TArray@UTInteractiveMeshMount@@@@QAEXXZ
template void TArray<TInteractiveMeshMount>::Reset();
// FUNCTION: SHH 0x10417160 ??$Add@PBUTInteractiveMeshMount@@@?$TArray@UTInteractiveMeshMount@@@@QAEXPBUTInteractiveMeshMount@@0@Z
template void TArray<TInteractiveMeshMount>::Add<TInteractiveMeshMount const*>(TInteractiveMeshMount const*, TInteractiveMeshMount const*);
// FUNCTION: SHH 0x104171a0 ?Reset@?$TArray@UTInteractiveMeshType@@@@QAEXXZ
template void TArray<TInteractiveMeshType>::Reset();
// FUNCTION: SHH 0x10417260 ??$Add@PBUTInteractiveMeshType@@@?$TArray@UTInteractiveMeshType@@@@QAEXPBUTInteractiveMeshType@@0@Z
template void TArray<TInteractiveMeshType>::Add<TInteractiveMeshType const*>(TInteractiveMeshType const*, TInteractiveMeshType const*);
// FUNCTION: SHH 0x10417460 ?Reset@?$TArray@UTInteractivePlayState@@@@QAEXXZ
template void TArray<TInteractivePlayState>::Reset();
// FUNCTION: SHH 0x10417530 ??4?$TArray@UTInteractiveMeshBound@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshBound>& TArray<TInteractiveMeshBound>::operator=(TArray<TInteractiveMeshBound> const&);

// FUNCTION: SHH 0x103e5980 ??_G?$TArray@UTInteractiveRequiredItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e59c0 ??_G?$TArray@UTInteractiveItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5a00 ??_E?$TArray@UTInteractiveSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5a40 ??_E?$TArray@UTInteractiveFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5a80 ??_G?$TArray@UTInteractiveChunk@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5ac0 ??_E?$TArray@UTInteractiveMeshModify@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5b00 ??_G?$TArray@UTInteractiveLinkedMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5b40 ??_G?$TArray@UTInteractiveScriptOverride@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5b80 ??_E?$TArray@UTInteractiveSnapLinkedMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5bc0 ??_G?$TArray@UTInteractiveAttachment@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5c00 ??_E?$TArray@UTInteractiveChangeState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5c40 ??_G?$TArray@UTInteractiveMeshState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5c80 ??_G?$TArray@UTInteractiveMeshAnimation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5cc0 ??_E?$TArray@UTInteractiveScriptBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5d00 ??_E?$TArray@UTInteractiveMeshProfile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5d40 ??_G?$TArray@UTInteractiveMeshMount@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5d80 ??_G?$TArray@UTInteractiveMeshType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5dc0 ??_E?$TArray@UTInteractiveMeshGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5e00 ??_G?$TArray@UTInteractivePlayState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5e40 ??_G?$TArray@UTInteractiveMeshBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5ec0 ??_G?$TArray@UTInteractiveStateBounds@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e6000 ??_E?$TArray@UTInternalLinkedMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e6040 ??_G?$TArray@U?$TArray@UTInteractivePlayState@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fac60 ??_E?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103faca0 ??_E?$TProperty_GroupList@UTInteractiveItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103face0 ??_E?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103faeb0 ??_E?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb0f0 ??_E?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb280 ??_E?$TProperty_GroupList@UTInteractiveTriggerList@@@@UAEPAXI@Z

// FUNCTION: SHH 0x103fb760 ??4?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEAAU0@ABU0@@Z
template TArray<TMeshAttachmentInfo::TAttachment>& TArray<TMeshAttachmentInfo::TAttachment>::operator=(TArray<TMeshAttachmentInfo::TAttachment> const&);
// FUNCTION: SHH 0x10404600 ?Add@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXABU1@@Z
template void TArray<TMeshAttachmentInfo::TAttachment>::Add(TArray<TMeshAttachmentInfo::TAttachment> const&);
// FUNCTION: SHH 0x10405030 ?Add@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEHABU?$IInstancePtr@UIPickup@@@@@Z
template int TArray<IInstancePtr<IPickup> >::Add(IInstancePtr<IPickup> const&);
// FUNCTION: SHH 0x10406bf0 ?Erase@?$TArray@UTInteractiveChunk@@@@QAEXPAUTInteractiveChunk@@0@Z
template void TArray<TInteractiveChunk>::Erase(TInteractiveChunk*, TInteractiveChunk*);
// FUNCTION: SHH 0x10410070 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIPickup@@@@@@AAEXXZ
template void TArray<IInstancePtr<IPickup> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10415820 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IPickup> >::SetAllocLength(int);
// FUNCTION: SHH 0x104178d0 ??$Move@PAU?$IInstancePtr@UIPickup@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPickup@@@@00@Z
template void opt::Move<IInstancePtr<IPickup>*, IInstancePtr<IPickup>*>(IInstancePtr<IPickup>*, IInstancePtr<IPickup>*, IInstancePtr<IPickup>*);


// FUNCTION: SHH 0x103fad20 ??_G?$TProperty_GroupList@UTInteractiveRequirements@@@@UAEPAXI@Z


// FUNCTION: SHH 0x103d95d0 ??0?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAE@XZ
template TArray<TResource<HavokAnimationAPI::THavokAnimData> >::TArray();
// FUNCTION: SHH 0x103d9650 ?OnHeapSwitch@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@UAEXXZ
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::OnHeapSwitch();
// FUNCTION: SHH 0x103d9690 ?OnHeapReset@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@UAEXXZ
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::OnHeapReset();
// FUNCTION: SHH 0x103d9770 ?SetLength@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXHABU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::SetLength(int, TResource<HavokAnimationAPI::THavokAnimData> const&);
// FUNCTION: SHH 0x103de5d0 ??1?$TArray@UTInteractiveRequirements@@@@UAE@XZ
template TArray<TInteractiveRequirements>::~TArray();
// FUNCTION: SHH 0x103de710 ?OnHeapReset@?$TArray@UTInteractiveRequirements@@@@UAEXXZ
template void TArray<TInteractiveRequirements>::OnHeapReset();
// FUNCTION: SHH 0x103de7e0 ??1?$TArray@UTInteractiveAttachmentOverrideBound@@@@UAE@XZ
template TArray<TInteractiveAttachmentOverrideBound>::~TArray();
// FUNCTION: SHH 0x103de920 ?OnHeapReset@?$TArray@UTInteractiveAttachmentOverrideBound@@@@UAEXXZ
template void TArray<TInteractiveAttachmentOverrideBound>::OnHeapReset();
// FUNCTION: SHH 0x103de9f0 ??1?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@UAE@XZ
template TArray<TInteractiveAttachmentOverrideFeedback>::~TArray();
// FUNCTION: SHH 0x103deb30 ?OnHeapReset@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@UAEXXZ
template void TArray<TInteractiveAttachmentOverrideFeedback>::OnHeapReset();
// FUNCTION: SHH 0x103dec00 ??1?$TArray@UTLinkedMeshMapEntry@@@@UAE@XZ
template TArray<TLinkedMeshMapEntry>::~TArray();
// FUNCTION: SHH 0x103ded40 ?OnHeapReset@?$TArray@UTLinkedMeshMapEntry@@@@UAEXXZ
template void TArray<TLinkedMeshMapEntry>::OnHeapReset();
// FUNCTION: SHH 0x103dee10 ?Remove@?$TArray@UTLinkedMeshMapEntry@@@@QAE_NH@Z
template bool TArray<TLinkedMeshMapEntry>::Remove(int);
// FUNCTION: SHH 0x103df750 ??1?$TArray@UTInteractiveTriggerList@@@@UAE@XZ
template TArray<TInteractiveTriggerList>::~TArray();
// FUNCTION: SHH 0x103df890 ?OnHeapReset@?$TArray@UTInteractiveTriggerList@@@@UAEXXZ
template void TArray<TInteractiveTriggerList>::OnHeapReset();
// FUNCTION: SHH 0x103e57f0 ??1?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@UAE@XZ
template TArray<TResource<HavokAnimationAPI::THavokAnimData> >::~TArray();
// FUNCTION: SHH 0x103e6ae0 ?At@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@H@Z
template TResource<HavokAnimationAPI::THavokAnimData>& TArray<TResource<HavokAnimationAPI::THavokAnimData> >::At(int);
// FUNCTION: SHH 0x103e6bd0 ?Erase@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@0@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Erase(TResource<HavokAnimationAPI::THavokAnimData>*, TResource<HavokAnimationAPI::THavokAnimData>*);
// FUNCTION: SHH 0x103e6cd0 ?Expand@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@AAEXH@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Expand(int);
// FUNCTION: SHH 0x103e9c50 ?At@?$TArray@UTInteractiveRequirements@@@@QAEAAUTInteractiveRequirements@@H@Z
template TInteractiveRequirements& TArray<TInteractiveRequirements>::At(int);
// FUNCTION: SHH 0x103e9d50 ??$Destroy@PAUTInteractiveRequirements@@@opt@@YAXPAUTInteractiveRequirements@@0@Z
template void opt::Destroy<TInteractiveRequirements*>(TInteractiveRequirements*, TInteractiveRequirements*);
// FUNCTION: SHH 0x103e9dd0 ?At@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAEAAUTInteractiveAttachmentOverrideBound@@H@Z
template TInteractiveAttachmentOverrideBound& TArray<TInteractiveAttachmentOverrideBound>::At(int);
// FUNCTION: SHH 0x103e9ed0 ??$Destroy@PAUTInteractiveAttachmentOverrideBound@@@opt@@YAXPAUTInteractiveAttachmentOverrideBound@@0@Z
template void opt::Destroy<TInteractiveAttachmentOverrideBound*>(TInteractiveAttachmentOverrideBound*, TInteractiveAttachmentOverrideBound*);
// FUNCTION: SHH 0x103e9f30 ?At@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAEAAUTInteractiveAttachmentOverrideFeedback@@H@Z
template TInteractiveAttachmentOverrideFeedback& TArray<TInteractiveAttachmentOverrideFeedback>::At(int);
// FUNCTION: SHH 0x103ea030 ??$Destroy@PAUTInteractiveAttachmentOverrideFeedback@@@opt@@YAXPAUTInteractiveAttachmentOverrideFeedback@@0@Z
template void opt::Destroy<TInteractiveAttachmentOverrideFeedback*>(TInteractiveAttachmentOverrideFeedback*, TInteractiveAttachmentOverrideFeedback*);
// FUNCTION: SHH 0x103ea0b0 ?At@?$TArray@UTLinkedMeshMapEntry@@@@QAEAAUTLinkedMeshMapEntry@@H@Z
template TLinkedMeshMapEntry& TArray<TLinkedMeshMapEntry>::At(int);
// FUNCTION: SHH 0x103ea1a0 ?Erase@?$TArray@UTLinkedMeshMapEntry@@@@QAEXPAUTLinkedMeshMapEntry@@0@Z
template void TArray<TLinkedMeshMapEntry>::Erase(TLinkedMeshMapEntry*, TLinkedMeshMapEntry*);
// FUNCTION: SHH 0x103ea290 ??$Destroy@PAUTLinkedMeshMapEntry@@@opt@@YAXPAUTLinkedMeshMapEntry@@0@Z
template void opt::Destroy<TLinkedMeshMapEntry*>(TLinkedMeshMapEntry*, TLinkedMeshMapEntry*);
// FUNCTION: SHH 0x103ea870 ?At@?$TArray@UTInteractiveTriggerList@@@@QAEAAUTInteractiveTriggerList@@H@Z
template TInteractiveTriggerList& TArray<TInteractiveTriggerList>::At(int);
// FUNCTION: SHH 0x103ea960 ??$Destroy@PAUTInteractiveTriggerList@@@opt@@YAXPAUTInteractiveTriggerList@@0@Z
template void opt::Destroy<TInteractiveTriggerList*>(TInteractiveTriggerList*, TInteractiveTriggerList*);
// FUNCTION: SHH 0x103f7770 ?SetValue@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UAEXPAXABQAUTLinkedMeshMapEntry@@F@Z
template void TProperty_GroupList<TLinkedMeshMapEntry>::SetValue(void*, TLinkedMeshMapEntry* const&, short);
// FUNCTION: SHH 0x103f7870 ?SerializeList@?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLinkedMeshMapEntry>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f7b00 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLinkedMeshMapEntry>, TLinkedMeshMapEntry, TProperty_GroupInterface, TLinkedMeshMapEntry*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103f8230 ?SetValue@?$TProperty_GroupList@UTInteractiveRequirements@@@@UAEXPAXABQAUTInteractiveRequirements@@F@Z
template void TProperty_GroupList<TInteractiveRequirements>::SetValue(void*, TInteractiveRequirements* const&, short);
// FUNCTION: SHH 0x103f8360 ?SerializeList@?$TProperty_GroupList@UTInteractiveRequirements@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveRequirements>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f8610 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveRequirements>, TInteractiveRequirements, TProperty_GroupInterface, TInteractiveRequirements*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103f8d60 ?SetValue@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UAEXPAXABQAUTInteractiveAttachmentOverrideBound@@F@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideBound>::SetValue(void*, TInteractiveAttachmentOverrideBound* const&, short);
// FUNCTION: SHH 0x103f8ea0 ?SerializeList@?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideBound>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f9180 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideBound>, TInteractiveAttachmentOverrideBound, TProperty_GroupInterface, TInteractiveAttachmentOverrideBound*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103f98e0 ?SetValue@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UAEXPAXABQAUTInteractiveAttachmentOverrideFeedback@@F@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::SetValue(void*, TInteractiveAttachmentOverrideFeedback* const&, short);
// FUNCTION: SHH 0x103f9a10 ?SerializeList@?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103f9cc0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveAttachmentOverrideFeedback>, TInteractiveAttachmentOverrideFeedback, TProperty_GroupInterface, TInteractiveAttachmentOverrideFeedback*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103fa410 ?SetValue@?$TProperty_GroupList@UTInteractiveTriggerList@@@@UAEXPAXABQAUTInteractiveTriggerList@@F@Z
template void TProperty_GroupList<TInteractiveTriggerList>::SetValue(void*, TInteractiveTriggerList* const&, short);
// FUNCTION: SHH 0x103fa520 ?SerializeList@?$TProperty_GroupList@UTInteractiveTriggerList@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInteractiveTriggerList>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x103fa7d0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInteractiveTriggerList>, TInteractiveTriggerList, TProperty_GroupInterface, TInteractiveTriggerList*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103fb920 ?SetAllocLength@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXH@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::SetAllocLength(int);
// FUNCTION: SHH 0x103fcb00 ?SetLength@?$TArray@UTInteractiveChunk@@@@QAEXHABUTInteractiveChunk@@@Z
template void TArray<TInteractiveChunk>::SetLength(int, TInteractiveChunk const&);
// FUNCTION: SHH 0x103fd310 ?SetLength@?$TArray@UTInteractiveAttachment@@@@QAEXHABUTInteractiveAttachment@@@Z // The generated attachment array growth cleanup differs in its first unwind funclet.
template void TArray<TInteractiveAttachment>::SetLength(int, TInteractiveAttachment const&);
// FUNCTION: SHH 0x103fdac0 ?SetLength@?$TArray@UTInteractiveMeshMount@@@@QAEXHABUTInteractiveMeshMount@@@Z
template void TArray<TInteractiveMeshMount>::SetLength(int, TInteractiveMeshMount const&);
// FUNCTION: SHH 0x103fe750 ?SetLength@?$TArray@UTInteractiveRequirements@@@@QAEXHABUTInteractiveRequirements@@@Z
template void TArray<TInteractiveRequirements>::SetLength(int, TInteractiveRequirements const&);
// FUNCTION: SHH 0x103fe8a0 ?Add@?$TArray@UTInteractiveRequirements@@@@QAEHABUTInteractiveRequirements@@@Z
template int TArray<TInteractiveRequirements>::Add(TInteractiveRequirements const&);
// FUNCTION: SHH 0x103feb10 ?Remove@?$TArray@UTInteractiveRequirements@@@@QAE_NH@Z
template bool TArray<TInteractiveRequirements>::Remove(int);
// FUNCTION: SHH 0x103feb80 ?SetLength@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAEXHABUTInteractiveAttachmentOverrideBound@@@Z
template void TArray<TInteractiveAttachmentOverrideBound>::SetLength(int, TInteractiveAttachmentOverrideBound const&);
// FUNCTION: SHH 0x103fecd0 ?Add@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAEHABUTInteractiveAttachmentOverrideBound@@@Z
template int TArray<TInteractiveAttachmentOverrideBound>::Add(TInteractiveAttachmentOverrideBound const&);
// FUNCTION: SHH 0x103fef30 ?Remove@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAE_NH@Z
template bool TArray<TInteractiveAttachmentOverrideBound>::Remove(int);
// FUNCTION: SHH 0x103fefa0 ?SetLength@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAEXHABUTInteractiveAttachmentOverrideFeedback@@@Z
template void TArray<TInteractiveAttachmentOverrideFeedback>::SetLength(int, TInteractiveAttachmentOverrideFeedback const&);
// FUNCTION: SHH 0x103ff0f0 ?Add@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAEHABUTInteractiveAttachmentOverrideFeedback@@@Z
template int TArray<TInteractiveAttachmentOverrideFeedback>::Add(TInteractiveAttachmentOverrideFeedback const&);
// FUNCTION: SHH 0x103ff360 ?Remove@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAE_NH@Z
template bool TArray<TInteractiveAttachmentOverrideFeedback>::Remove(int);
// FUNCTION: SHH 0x103ff3d0 ?SetLength@?$TArray@UTLinkedMeshMapEntry@@@@QAEXHABUTLinkedMeshMapEntry@@@Z
template void TArray<TLinkedMeshMapEntry>::SetLength(int, TLinkedMeshMapEntry const&);
// FUNCTION: SHH 0x103ff570 ?Add@?$TArray@UTLinkedMeshMapEntry@@@@QAEHABUTLinkedMeshMapEntry@@@Z
template int TArray<TLinkedMeshMapEntry>::Add(TLinkedMeshMapEntry const&);
// FUNCTION: SHH 0x103ffc80 ?SetLength@?$TArray@UTInteractiveTriggerList@@@@QAEXHABUTInteractiveTriggerList@@@Z
template void TArray<TInteractiveTriggerList>::SetLength(int, TInteractiveTriggerList const&);
// FUNCTION: SHH 0x103ffdc0 ?Add@?$TArray@UTInteractiveTriggerList@@@@QAEHABUTInteractiveTriggerList@@@Z
template int TArray<TInteractiveTriggerList>::Add(TInteractiveTriggerList const&);
// FUNCTION: SHH 0x10400000 ?Remove@?$TArray@UTInteractiveTriggerList@@@@QAE_NH@Z
template bool TArray<TInteractiveTriggerList>::Remove(int);
// FUNCTION: SHH 0x10404af0 ??0?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAE@ABU0@@Z
template TArray<TResource<HavokAnimationAPI::THavokAnimData> >::TArray(TArray<TResource<HavokAnimationAPI::THavokAnimData> > const&);
// FUNCTION: SHH 0x10404bc0 ?Allocate@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@CAPAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@H@Z
template TResource<HavokAnimationAPI::THavokAnimData>* TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Allocate(int);
// FUNCTION: SHH 0x1040c6c0 ?Erase@?$TArray@UTInteractiveRequirements@@@@QAEXPAUTInteractiveRequirements@@0@Z
template void TArray<TInteractiveRequirements>::Erase(TInteractiveRequirements*, TInteractiveRequirements*);
// FUNCTION: SHH 0x1040c860 ?MoveToNewBuffer@?$TArray@UTInteractiveRequirements@@@@AAEXXZ
template void TArray<TInteractiveRequirements>::MoveToNewBuffer();
// FUNCTION: SHH 0x1040c8e0 ?Erase@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAEXPAUTInteractiveAttachmentOverrideBound@@0@Z
template void TArray<TInteractiveAttachmentOverrideBound>::Erase(TInteractiveAttachmentOverrideBound*, TInteractiveAttachmentOverrideBound*);
// FUNCTION: SHH 0x1040ca80 ?MoveToNewBuffer@?$TArray@UTInteractiveAttachmentOverrideBound@@@@AAEXXZ
template void TArray<TInteractiveAttachmentOverrideBound>::MoveToNewBuffer();
// FUNCTION: SHH 0x1040cb00 ?Erase@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAEXPAUTInteractiveAttachmentOverrideFeedback@@0@Z
template void TArray<TInteractiveAttachmentOverrideFeedback>::Erase(TInteractiveAttachmentOverrideFeedback*, TInteractiveAttachmentOverrideFeedback*);
// FUNCTION: SHH 0x1040cca0 ?MoveToNewBuffer@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@AAEXXZ
template void TArray<TInteractiveAttachmentOverrideFeedback>::MoveToNewBuffer();
// FUNCTION: SHH 0x1040cdc0 ?MoveToNewBuffer@?$TArray@UTLinkedMeshMapEntry@@@@AAEXXZ
template void TArray<TLinkedMeshMapEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x1040d1f0 ?Erase@?$TArray@UTInteractiveTriggerList@@@@QAEXPAUTInteractiveTriggerList@@0@Z
template void TArray<TInteractiveTriggerList>::Erase(TInteractiveTriggerList*, TInteractiveTriggerList*);
// FUNCTION: SHH 0x1040d380 ?MoveToNewBuffer@?$TArray@UTInteractiveTriggerList@@@@AAEXXZ
template void TArray<TInteractiveTriggerList>::MoveToNewBuffer();
// FUNCTION: SHH 0x1040fcf0 ??4?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEAAU0@ABU0@@Z
template TArray<TResource<HavokAnimationAPI::THavokAnimData> >& TArray<TResource<HavokAnimationAPI::THavokAnimData> >::operator=(TArray<TResource<HavokAnimationAPI::THavokAnimData> > const&);
// FUNCTION: SHH 0x1040fdd0 ?Add@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXABU1@@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Add(TArray<TResource<HavokAnimationAPI::THavokAnimData> > const&);
// FUNCTION: SHH 0x10410dc0 ?MoveToNewBuffer@?$TArray@UTInteractiveChunk@@@@AAEXXZ
template void TArray<TInteractiveChunk>::MoveToNewBuffer();
// FUNCTION: SHH 0x10411b50 ?MoveToNewBuffer@?$TArray@UTInteractiveAttachment@@@@AAEXXZ // The generated copy and exception cleanup differ from the retail specialization.
template void TArray<TInteractiveAttachment>::MoveToNewBuffer();
// FUNCTION: SHH 0x10412ec0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshMount@@@@AAEXXZ
template void TArray<TInteractiveMeshMount>::MoveToNewBuffer();
// FUNCTION: SHH 0x10413a40 ?SetAllocLength@?$TArray@UTInteractiveRequirements@@@@QAEXH@Z
template void TArray<TInteractiveRequirements>::SetAllocLength(int);
// FUNCTION: SHH 0x10413c00 ?Allocate@?$TArray@UTInteractiveRequirements@@@@CAPAUTInteractiveRequirements@@H@Z
template TInteractiveRequirements* TArray<TInteractiveRequirements>::Allocate(int);
// FUNCTION: SHH 0x10413d20 ?SetAllocLength@?$TArray@UTInteractiveAttachmentOverrideBound@@@@QAEXH@Z
template void TArray<TInteractiveAttachmentOverrideBound>::SetAllocLength(int);
// FUNCTION: SHH 0x10413ee0 ?Allocate@?$TArray@UTInteractiveAttachmentOverrideBound@@@@CAPAUTInteractiveAttachmentOverrideBound@@H@Z
template TInteractiveAttachmentOverrideBound* TArray<TInteractiveAttachmentOverrideBound>::Allocate(int);
// FUNCTION: SHH 0x10414000 ?SetAllocLength@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@QAEXH@Z
template void TArray<TInteractiveAttachmentOverrideFeedback>::SetAllocLength(int);
// FUNCTION: SHH 0x104141c0 ?Allocate@?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@CAPAUTInteractiveAttachmentOverrideFeedback@@H@Z
template TInteractiveAttachmentOverrideFeedback* TArray<TInteractiveAttachmentOverrideFeedback>::Allocate(int);
// STUB: SHH 0x104142e0 ?SetAllocLength@?$TArray@UTLinkedMeshMapEntry@@@@QAEXH@Z // The shared array allocator uses a different growth and relocation branch for this record.
template void TArray<TLinkedMeshMapEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10414450 ?Allocate@?$TArray@UTLinkedMeshMapEntry@@@@CAPAUTLinkedMeshMapEntry@@H@Z
template TLinkedMeshMapEntry* TArray<TLinkedMeshMapEntry>::Allocate(int);
// FUNCTION: SHH 0x104147d0 ?SetAllocLength@?$TArray@UTInteractiveTriggerList@@@@QAEXH@Z
template void TArray<TInteractiveTriggerList>::SetAllocLength(int);
// FUNCTION: SHH 0x10414940 ?Allocate@?$TArray@UTInteractiveTriggerList@@@@CAPAUTInteractiveTriggerList@@H@Z
template TInteractiveTriggerList* TArray<TInteractiveTriggerList>::Allocate(int);
// FUNCTION: SHH 0x10415230 ?SetAllocLength@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXH@Z // The shared array template emits a different initialization or cleanup sequence.
template void TArray<TMeshAttachmentInfo::TAttachment>::SetAllocLength(int);
// FUNCTION: SHH 0x104154b0 ?Reset@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXXZ
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Reset();
// FUNCTION: SHH 0x10415580 ?Add@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEHABU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@Z
template int TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Add(TResource<HavokAnimationAPI::THavokAnimData> const&);
// FUNCTION: SHH 0x104156d0 ??$Add@PBU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@QAEXPBU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@0@Z
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::Add<TResource<HavokAnimationAPI::THavokAnimData> const*>(TResource<HavokAnimationAPI::THavokAnimData> const*, TResource<HavokAnimationAPI::THavokAnimData> const*);
// FUNCTION: SHH 0x10417800 ?MoveToNewBuffer@?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@AAEXXZ
template void TArray<TResource<HavokAnimationAPI::THavokAnimData> >::MoveToNewBuffer();
// FUNCTION: SHH 0x103e57b0 ??_G?$TArray@U?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5f00 ??_E?$TArray@UTInteractiveRequirements@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5f40 ??_E?$TArray@UTInteractiveAttachmentOverrideBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5f80 ??_E?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5fc0 ??_E?$TArray@UTLinkedMeshMapEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e6080 ??_E?$TArray@UTInteractiveTriggerList@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10417e80 ?CreateInstance@?$TScriptDefTemplate@UIInteractiveMesh@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInteractiveMesh>::CreateInstance();
// FUNCTION: SHH 0x10418000 ?GetTypeInfo@?$TScriptDefTemplate@UIInteractiveMesh@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IInteractiveMesh>::GetTypeInfo();
// FUNCTION: SHH 0x10418030 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInteractiveMesh@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInteractiveMesh>::CreateDefaultInstance();
// FUNCTION: SHH 0x10418220 ?CreateInstance@?$TScriptDefTemplate@UIInteractiveMeshTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInteractiveMeshTrigger>::CreateInstance();
// FUNCTION: SHH 0x104183a0 ?GetTypeInfo@?$TScriptDefTemplate@UIInteractiveMeshTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IInteractiveMeshTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x104183d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInteractiveMeshTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInteractiveMeshTrigger>::CreateDefaultInstance();

// FUNCTION: SHH 0x103d8c10 ?GetTypeInfo@IInteractiveMesh@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x103d8c40 ?IsTypeOf@IInteractiveMesh@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x103d8ce0 ?GetParentTypeInfo@IInteractiveMesh@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x103d8d10 ?GetTypeName@IInteractiveMesh@@UAEPBDXZ

// FUNCTION: SHH 0x103d8d30 ?IsEditorType@IInteractiveMesh@@UBE_NXZ

// FUNCTION: SHH 0x103d92a0 ?GetTypeInfo@IInteractiveMeshTrigger@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x103d92d0 ?IsTypeOf@IInteractiveMeshTrigger@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x103d9360 ?GetParentTypeInfo@IInteractiveMeshTrigger@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x103d9390 ?GetTypeName@IInteractiveMeshTrigger@@UAEPBDXZ

// FUNCTION: SHH 0x103d93b0 ?IsEditorType@IInteractiveMeshTrigger@@UBE_NXZ

// FUNCTION: SHH 0x104181d0 ??_G?$TScriptDefTemplate@UIInteractiveMesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10418570 ??_G?$TScriptDefTemplate@UIInteractiveMeshTrigger@@@@UAEPAXI@Z

// FUNCTION: SHH 0x103d9870 ??0?$TArray@W4EAICharClass@@@@QAE@XZ
template TArray<EAICharClass>::TArray();

// FUNCTION: SHH 0x103d98f0 ??1?$TArray@W4EAICharClass@@@@UAE@XZ
template TArray<EAICharClass>::~TArray();

// FUNCTION: SHH 0x103d9a00 ?OnHeapSwitch@?$TArray@W4EAICharClass@@@@UAEXXZ
template void TArray<EAICharClass>::OnHeapSwitch();

// FUNCTION: SHH 0x103d9a40 ?OnHeapReset@?$TArray@W4EAICharClass@@@@UAEXXZ
template void TArray<EAICharClass>::OnHeapReset();

// FUNCTION: SHH 0x103d9b20 ?Add@?$TArray@W4EAICharClass@@@@QAEHABW4EAICharClass@@@Z
template int TArray<EAICharClass>::Add(const EAICharClass&);

// FUNCTION: SHH 0x103d9c70 ?Contains@?$TArray@W4EAICharClass@@@@QBE_NABW4EAICharClass@@@Z
template bool TArray<EAICharClass>::Contains(const EAICharClass&) const;

// FUNCTION: SHH 0x103e5900 ??_G?$TArray@W4EAICharClass@@@@UAEPAXI@Z

// FUNCTION: SHH 0x103e6d70 ?Expand@?$TArray@W4EAICharClass@@@@AAEXH@Z
template void TArray<EAICharClass>::Expand(int);

// FUNCTION: SHH 0x103e6e10 ?MoveToNewBuffer@?$TArray@W4EAICharClass@@@@AAEXXZ
template void TArray<EAICharClass>::MoveToNewBuffer();

// FUNCTION: SHH 0x103fbb40 ?SetAllocLength@?$TArray@W4EAICharClass@@@@QAEXH@Z
template void TArray<EAICharClass>::SetAllocLength(int);

// FUNCTION: SHH 0x103fbd60 ?Allocate@?$TArray@W4EAICharClass@@@@CAPAW4EAICharClass@@H@Z
template EAICharClass* TArray<EAICharClass>::Allocate(int);

// FUNCTION: SHH 0x10404c10 ??0?$TArray@W4EAICharClass@@@@QAE@ABU0@@Z
template TArray<EAICharClass>::TArray(const TArray<EAICharClass>&);

// FUNCTION: SHH 0x10404ce0 ?Erase@?$TArray@W4EAICharClass@@@@QAEXPAW4EAICharClass@@0@Z
template void TArray<EAICharClass>::Erase(EAICharClass*, EAICharClass*);

// FUNCTION: SHH 0x1040fe60 ??4?$TArray@W4EAICharClass@@@@QAEAAU0@ABU0@@Z
template TArray<EAICharClass>& TArray<EAICharClass>::operator=(const TArray<EAICharClass>&);

// FUNCTION: SHH 0x1040ff40 ?Add@?$TArray@W4EAICharClass@@@@QAEXABU1@@Z
template void TArray<EAICharClass>::Add(const TArray<EAICharClass>&);

// FUNCTION: SHH 0x10415710 ?Reset@?$TArray@W4EAICharClass@@@@QAEXXZ
template void TArray<EAICharClass>::Reset();

// FUNCTION: SHH 0x104157e0 ??$Add@PBW4EAICharClass@@@?$TArray@W4EAICharClass@@@@QAEXPBW4EAICharClass@@0@Z
template void TArray<EAICharClass>::Add<const EAICharClass*>(const EAICharClass*, const EAICharClass*);

// FUNCTION: SHH 0x103d8340 ??1TProfiled@@QAE@XZ
// FUNCTION: SHH 0x103d8360 ??1TInternalLinkedMesh@@QAE@XZ
// FUNCTION: SHH 0x103d8400 ??0TInternalLinkedMesh@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103d8600 ??1TCharacterClassRestrictions@@QAE@XZ
// FUNCTION: SHH 0x103d8690 ??1TInteractiveFeedback@@QAE@XZ
// FUNCTION: SHH 0x103d8880 ??1TInteractiveMeshNPCSettings@@QAE@XZ
// FUNCTION: SHH 0x103d8b20 ??_GTInteractiveMeshBound@@UAEPAXI@Z
// FUNCTION: SHH 0x103d8b60 ??1TInteractiveRequiredItem@@QAE@XZ
// FUNCTION: SHH 0x103d8b80 ??1TInteractiveItem@@QAE@XZ
// FUNCTION: SHH 0x103d8d40 ??_GIInteractiveMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x103d8f00 ??1TInteractiveStateBounds@@QAE@XZ
// FUNCTION: SHH 0x103d93c0 ??_GIInteractiveMeshTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x103d9400 ??1IInteractiveMeshTrigger@@UAE@XZ
// FUNCTION: SHH 0x103f40b0 ??4TInteractiveRequiredItem@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103f4160 ??0TInteractiveMeshModify@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103f4200 ??1TInteractiveMeshModify@@QAE@XZ
// FUNCTION: SHH 0x103f4280 ??4TInteractiveMeshModify@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103f42e0 ??0TInteractiveMeshBound@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103f46c0 ??1TInteractiveSound@@QAE@XZ
// FUNCTION: SHH 0x103f4740 ??1TInteractiveFX@@QAE@XZ
// FUNCTION: SHH 0x103f47c0 ??1TInteractiveChunk@@QAE@XZ
// FUNCTION: SHH 0x103f4880 ??1TInteractiveLinkedMesh@@QAE@XZ
// FUNCTION: SHH 0x103f4970 ??1TInteractiveScriptOverride@@QAE@XZ
// FUNCTION: SHH 0x103f4ba0 ??1TInteractiveSnapLinkedMesh@@QAE@XZ
// FUNCTION: SHH 0x103f4c00 ??1TInteractiveAttachment@@QAE@XZ
// FUNCTION: SHH 0x103f4ed0 ??1TInteractiveChangeState@@QAE@XZ
// FUNCTION: SHH 0x103f5060 ??1TInteractiveMeshState@@QAE@XZ
// FUNCTION: SHH 0x103f51f0 ??1TInteractiveMeshAnimation@@QAE@XZ
// FUNCTION: SHH 0x103f5270 ??1TInteractiveScriptBind@@QAE@XZ
// FUNCTION: SHH 0x103f52d0 ??1TInteractiveMeshProfile@@QAE@XZ
// FUNCTION: SHH 0x103f53f0 ??1TInteractiveMeshMount@@QAE@XZ
// FUNCTION: SHH 0x103f5470 ??1TInteractiveMeshType@@QAE@XZ
// FUNCTION: SHH 0x103f55e0 ??1TInteractiveMeshGroup@@QAE@XZ
// FUNCTION: SHH 0x103f5800 ??1TInteractiveRequirements@@QAE@XZ
// FUNCTION: SHH 0x103f5930 ??1TInteractiveAttachmentOverrideBound@@QAE@XZ
// FUNCTION: SHH 0x103f5a00 ??1TInteractiveAttachmentOverrideFeedback@@QAE@XZ
// FUNCTION: SHH 0x103f5af0 ??1TInteractiveTriggerList@@QAE@XZ
// FUNCTION: SHH 0x103f5b80 ??4TInteractiveItem@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103f5bf0 ??0TInteractiveFeedback@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103fad60 ??4TInteractiveRequirements@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103faef0 ??4TInteractiveAttachmentOverrideBound@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103fb130 ??4TInteractiveAttachmentOverrideFeedback@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103fb2c0 ??4TInteractiveTriggerList@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103fb380 ??4TInteractiveFeedback@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104016d0 ??0TInteractiveRequiredItem@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401780 ??0TInteractiveItem@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401830 ??0TInteractiveSound@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401900 ??_GTInteractiveSound@@QAEPAXI@Z
// FUNCTION: SHH 0x104019a0 ??0TInteractiveFX@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401a60 ??_GTInteractiveFX@@QAEPAXI@Z
// FUNCTION: SHH 0x10401b00 ??0TInteractiveChunk@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401d20 ??_GTInteractiveMeshModify@@QAEPAXI@Z
// FUNCTION: SHH 0x10401dc0 ??0TInteractiveLinkedMesh@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10401f90 ??0TInteractiveScriptOverride@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104024d0 ??0TInteractiveAttachment@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10402bc0 ??0TInteractiveChangeState@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10402ee0 ??0TInteractiveMeshState@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403280 ??0TInteractiveMeshAnimation@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403330 ??_GTInteractiveMeshAnimation@@QAEPAXI@Z
// FUNCTION: SHH 0x104033d0 ??0TInteractiveScriptBind@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403470 ??0TInteractiveMeshProfile@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403610 ??0TInteractiveMeshMount@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104036e0 ??_GTInteractiveMeshMount@@QAEPAXI@Z
// FUNCTION: SHH 0x10403780 ??0TInteractiveMeshType@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104039a0 ??0TInteractiveMeshGroup@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403bd0 ??0TInteractiveRequirements@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10403d90 ??0TInteractiveAttachmentOverrideBound@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404010 ??0TInteractiveAttachmentOverrideFeedback@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104041c0 ??0TInteractiveTriggerList@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104042d0 ??0TCharacterClassRestrictions@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404380 ??0TInteractiveMeshNPCSettings@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1040df10 ??4TInteractiveSound@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040dfa0 ??4TInteractiveFX@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040e040 ??4TInteractiveChunk@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040e1f0 ??4TInteractiveLinkedMesh@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040e350 ??4TInteractiveScriptOverride@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040e7a0 ??4TInteractiveAttachment@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040edb0 ??4TInteractiveChangeState@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f020 ??4TInteractiveMeshState@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f350 ??4TInteractiveMeshAnimation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f3c0 ??4TInteractiveScriptBind@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f430 ??4TInteractiveMeshProfile@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f560 ??4TInteractiveMeshMount@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f5d0 ??4TInteractiveMeshType@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f790 ??4TInteractiveMeshGroup@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040f950 ??4TInternalLinkedMesh@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040fa70 ??4TCharacterClassRestrictions@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1040fae0 ??4TInteractiveMeshNPCSettings@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10414f30 ??4TInteractiveMeshBound@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x103d8570 ??0TCharacterClassRestrictions@@QAE@XZ
// FUNCTION: SHH 0x103d87a0 ??0TBounds@@QAE@XZ
// FUNCTION: SHH 0x103d8860 ??1TBounds@@QAE@XZ
// FUNCTION: SHH 0x103d8ab0 ??1TScriptBind@@QAE@XZ
// FUNCTION: SHH 0x103d8f60 ??1TAttachment@TMeshAttachmentInfo@@QAE@XZ
// FUNCTION: SHH 0x103dd3d0 ?Remove@?$TSList@H@@QAE?AUiterator@1@U21@@Z
// FUNCTION: SHH 0x103e2690 ??$XML_ElementList@UTInteractiveMeshGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshGroup@@@@H@Z
// FUNCTION: SHH 0x103f4600 ??0TScriptBind@@QAE@ABU0@@Z
// FUNCTION: SHH 0x103fb5a0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequiredItem@@@@UTInteractiveRequiredItem@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb5e0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveItem@@@@UTInteractiveItem@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb6a0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideBound@@@@UTInteractiveAttachmentOverrideBound@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103ffa90 ??$UninitializedCopy@PAUTInternalLinkedMesh@@PAU1@@opt@@YAXPAUTInternalLinkedMesh@@00@Z
// FUNCTION: SHH 0x10407150 ??$UninitializedCopy@PAUTInteractiveMeshModify@@PAU1@@opt@@YAXPAUTInteractiveMeshModify@@00@Z
// FUNCTION: SHH 0x1040c340 ??$UninitializedCopy@PAUTInteractiveMeshBound@@PAU1@@opt@@YAXPAUTInteractiveMeshBound@@00@Z
// FUNCTION: SHH 0x1040c5d0 ??$UninitializedCopy@PAUTInteractiveStateBounds@@PAU1@@opt@@YAXPAUTInteractiveStateBounds@@00@Z
// FUNCTION: SHH 0x1040d850 ??$UninitializedCopy@PAUTScriptBind@@PAU1@@opt@@YAXPAUTScriptBind@@00@Z
// FUNCTION: SHH 0x1040de20 ??0TAttachment@TMeshAttachmentInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10410220 ??$UninitializedCopy@PAUTInteractiveRequiredItem@@PAU1@@opt@@YAXPAUTInteractiveRequiredItem@@00@Z
// FUNCTION: SHH 0x10410380 ??$UninitializedCopy@PAUTInteractiveItem@@PAU1@@opt@@YAXPAUTInteractiveItem@@00@Z
// FUNCTION: SHH 0x10410690 ??$UninitializedCopy@PAUTInteractiveSound@@PAU1@@opt@@YAXPAUTInteractiveSound@@00@Z
// FUNCTION: SHH 0x10410750 ??$Move@PAUTInteractiveSound@@PAU1@@opt@@YAXPAUTInteractiveSound@@00@Z
// FUNCTION: SHH 0x10410a60 ??$UninitializedCopy@PAUTInteractiveFX@@PAU1@@opt@@YAXPAUTInteractiveFX@@00@Z
// FUNCTION: SHH 0x10410b20 ??$Move@PAUTInteractiveFX@@PAU1@@opt@@YAXPAUTInteractiveFX@@00@Z
// FUNCTION: SHH 0x10410e40 ??$UninitializedCopy@PAUTInteractiveChunk@@PAU1@@opt@@YAXPAUTInteractiveChunk@@00@Z
// FUNCTION: SHH 0x10410f10 ??$Move@PAUTInteractiveMeshModify@@PAU1@@opt@@YAXPAUTInteractiveMeshModify@@00@Z
// FUNCTION: SHH 0x10411260 ??$UninitializedCopy@PAUTInteractiveLinkedMesh@@PAU1@@opt@@YAXPAUTInteractiveLinkedMesh@@00@Z
// FUNCTION: SHH 0x10411580 ??$UninitializedCopy@PAUTInteractiveScriptOverride@@PAU1@@opt@@YAXPAUTInteractiveScriptOverride@@00@Z
// FUNCTION: SHH 0x10411890 ??$UninitializedCopy@PAUTInteractiveSnapLinkedMesh@@PAU1@@opt@@YAXPAUTInteractiveSnapLinkedMesh@@00@Z
// FUNCTION: SHH 0x10411bd0 ??$UninitializedCopy@PAUTInteractiveAttachment@@PAU1@@opt@@YAXPAUTInteractiveAttachment@@00@Z // The generated attachment copy cleanup differs in the first unwind funclet.
// FUNCTION: SHH 0x10411ef0 ??$UninitializedCopy@PAUTInteractiveChangeState@@PAU1@@opt@@YAXPAUTInteractiveChangeState@@00@Z
// FUNCTION: SHH 0x10412210 ??$UninitializedCopy@PAUTInteractiveMeshState@@PAU1@@opt@@YAXPAUTInteractiveMeshState@@00@Z
// FUNCTION: SHH 0x10412550 ??$UninitializedCopy@PAUTInteractiveMeshAnimation@@PAU1@@opt@@YAXPAUTInteractiveMeshAnimation@@00@Z
// FUNCTION: SHH 0x10412610 ??$Move@PAUTInteractiveMeshAnimation@@PAU1@@opt@@YAXPAUTInteractiveMeshAnimation@@00@Z
// FUNCTION: SHH 0x10412920 ??$UninitializedCopy@PAUTInteractiveScriptBind@@PAU1@@opt@@YAXPAUTInteractiveScriptBind@@00@Z
// FUNCTION: SHH 0x10412c30 ??$UninitializedCopy@PAUTInteractiveMeshProfile@@PAU1@@opt@@YAXPAUTInteractiveMeshProfile@@00@Z
// FUNCTION: SHH 0x10412f40 ??$UninitializedCopy@PAUTInteractiveMeshMount@@PAU1@@opt@@YAXPAUTInteractiveMeshMount@@00@Z
// FUNCTION: SHH 0x10413010 ??$Move@PAUTInteractiveMeshMount@@PAU1@@opt@@YAXPAUTInteractiveMeshMount@@00@Z
// FUNCTION: SHH 0x10413360 ??$UninitializedCopy@PAUTInteractiveMeshType@@PAU1@@opt@@YAXPAUTInteractiveMeshType@@00@Z
// FUNCTION: SHH 0x10413540 ??$UninitializedCopy@PAUTInteractiveMeshGroup@@PAU1@@opt@@YAXPAUTInteractiveMeshGroup@@00@Z
// FUNCTION: SHH 0x10413860 ??$Move@PAUTInteractiveMeshBound@@PAU1@@opt@@YAXPAUTInteractiveMeshBound@@00@Z
// FUNCTION: SHH 0x10413c50 ??$UninitializedCopy@PAUTInteractiveRequirements@@PAU1@@opt@@YAXPAUTInteractiveRequirements@@00@Z
// FUNCTION: SHH 0x10413f30 ??$UninitializedCopy@PAUTInteractiveAttachmentOverrideBound@@PAU1@@opt@@YAXPAUTInteractiveAttachmentOverrideBound@@00@Z
// FUNCTION: SHH 0x10414210 ??$UninitializedCopy@PAUTInteractiveAttachmentOverrideFeedback@@PAU1@@opt@@YAXPAUTInteractiveAttachmentOverrideFeedback@@00@Z
// FUNCTION: SHH 0x10414510 ??$MoveOpt@PAUTInternalLinkedMesh@@PAU1@@detail@opt@@YAXPAUTInternalLinkedMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10414990 ??$UninitializedCopy@PAUTInteractiveTriggerList@@PAU1@@opt@@YAXPAUTInteractiveTriggerList@@00@Z
// FUNCTION: SHH 0x10414c80 ??$Move@PAUTScriptBind@@PAU1@@opt@@YAXPAUTScriptBind@@00@Z
// FUNCTION: SHH 0x104151b0 ??4TScriptBind@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104153f0 ??$UninitializedCopy@PAUTAttachment@TMeshAttachmentInfo@@PAU12@@opt@@YAXPAUTAttachment@TMeshAttachmentInfo@@00@Z
// FUNCTION: SHH 0x10415a40 ??$MoveOpt@PAUTInteractiveRequiredItem@@PAU1@@detail@opt@@YAXPAUTInteractiveRequiredItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10415b20 ??$MoveOpt@PAUTInteractiveItem@@PAU1@@detail@opt@@YAXPAUTInteractiveItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10415f40 ??$MoveOpt@PAUTInteractiveChunk@@PAU1@@detail@opt@@YAXPAUTInteractiveChunk@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10416110 ??$MoveOpt@PAUTInteractiveLinkedMesh@@PAU1@@detail@opt@@YAXPAUTInteractiveLinkedMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104162f0 ??$MoveOpt@PAUTInteractiveScriptOverride@@PAU1@@detail@opt@@YAXPAUTInteractiveScriptOverride@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104164d0 ??$MoveOpt@PAUTInteractiveSnapLinkedMesh@@PAU1@@detail@opt@@YAXPAUTInteractiveSnapLinkedMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104166f0 ??$MoveOpt@PAUTInteractiveAttachment@@PAU1@@detail@opt@@YAXPAUTInteractiveAttachment@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104168d0 ??$MoveOpt@PAUTInteractiveChangeState@@PAU1@@detail@opt@@YAXPAUTInteractiveChangeState@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10416aa0 ??$MoveOpt@PAUTInteractiveMeshState@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshState@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10416da0 ??$MoveOpt@PAUTInteractiveScriptBind@@PAU1@@detail@opt@@YAXPAUTInteractiveScriptBind@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10416f90 ??$MoveOpt@PAUTInteractiveMeshProfile@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshProfile@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104172a0 ??$MoveOpt@PAUTInteractiveMeshType@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417380 ??$MoveOpt@PAUTInteractiveMeshGroup@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshGroup@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417610 ??$MoveOpt@PAUTInteractiveStateBounds@@PAU1@@detail@opt@@YAXPAUTInteractiveStateBounds@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417730 ??$Move@PAUTLinkedMeshMapEntry@@PAU1@@opt@@YAXPAUTLinkedMeshMapEntry@@00@Z
// FUNCTION: SHH 0x10417970 ??$MoveOpt@PAUTInteractiveRequirements@@PAU1@@detail@opt@@YAXPAUTInteractiveRequirements@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417a50 ??$MoveOpt@PAUTInteractiveAttachmentOverrideBound@@PAU1@@detail@opt@@YAXPAUTInteractiveAttachmentOverrideBound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417b20 ??$MoveOpt@PAUTInteractiveAttachmentOverrideFeedback@@PAU1@@detail@opt@@YAXPAUTInteractiveAttachmentOverrideFeedback@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417c00 ??$placement_new@UTLinkedMeshMapEntry@@U1@@@YAPAUTLinkedMeshMapEntry@@PAXABU0@@Z
// FUNCTION: SHH 0x10417cd0 ??$MoveOpt@PAUTInteractiveTriggerList@@PAU1@@detail@opt@@YAXPAUTInteractiveTriggerList@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10417d90 ??$MoveOpt@PAUTAttachment@TMeshAttachmentInfo@@PAU12@@detail@opt@@YAXPAUTAttachment@TMeshAttachmentInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x103d8a70 ??1TInteractiveMeshScriptBindsXML@@QAE@XZ
// FUNCTION: SHH 0x103d8a90 ??1TInteractiveMeshBindSystem@@QAE@XZ
void TInteractiveMeshGroup::Cleanup() // FUNCTION: SHH 0x10393df0
{
	ClearFlags();
	for (unsigned int i = 0, nLength = m_dMeshType.Length(); i < nLength; ++i)
		m_dMeshType.At(i).Cleanup();
}


void TInteractiveScriptOverride::Cleanup() // FUNCTION: SHH 0x1038a200
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	if (m_pFailedSequence)
		m_pFailedSequence->Cleanup();
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
		m_dLinkedMesh.At(i).Cleanup();
}

void TInteractiveAttachment::Cleanup() // FUNCTION: SHH 0x1038f970
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	if (m_pFailedSequence)
		m_pFailedSequence->Cleanup();
	for (unsigned int i = 0, num = m_dScriptOverride.Length(); i < num; ++i)
		m_dScriptOverride.At(i).Cleanup();
	for (unsigned int i = 0, num = m_dLinkedMesh.Length(); i < num; ++i)
		m_dLinkedMesh.At(i).Cleanup();
}

void TInteractiveMeshState::Cleanup() // FUNCTION: SHH 0x10390ab0
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	for (unsigned int i = 0, num = m_dMeshAttachment.Length(); i < num; ++i)
		m_dMeshAttachment.At(i).Cleanup();
	for (unsigned int i = 0, num = m_dChangeState.Length(); i < num; ++i)
		m_dChangeState.At(i).Cleanup();
}

void TInteractiveMeshType::Cleanup() // FUNCTION: SHH 0x10392df0
{
	ClearFlags();
	for (unsigned int i = 0, num = m_dMeshAnimation.Length(); i < num; ++i)
		m_dMeshAnimation.At(i).Cleanup();
	for (unsigned int i = 0, num = m_dScriptBind.Length(); i < num; ++i)
		m_dScriptBind.At(i).Cleanup();
	for (unsigned int i = 0, num = m_dMeshState.Length(); i < num; ++i)
		m_dMeshState.At(i).Cleanup();
}

void TInteractionFailedSequence::Cleanup() // FUNCTION: SHH 0x10388390
{
	ClearFlags();
	m_AnimationHandle = TResource<HavokAnimationAPI::THavokAnimData>::Null;
	for (unsigned int i = 0, nLength = m_dLinkedMesh.Length(); i < nLength; ++i)
		m_dLinkedMesh.At(i).Cleanup();
}
// FUNCTION: SHH 0x103dfc80 ??$XML_ElementList@UTInteractiveSound@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveSound@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveSound>(char const*, TArray<TInteractiveSound>&, int);
// FUNCTION: SHH 0x103dfe80 ??$XML_ElementList@UTInteractiveFX@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveFX@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveFX>(char const*, TArray<TInteractiveFX>&, int);
// FUNCTION: SHH 0x103e0080 ??$XML_ElementList@UTInteractiveChunk@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveChunk@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveChunk>(char const*, TArray<TInteractiveChunk>&, int);
// FUNCTION: SHH 0x103e0280 ??$XML_ElementList@UTInteractiveMeshModify@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshModify@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshModify>(char const*, TArray<TInteractiveMeshModify>&, int);
// FUNCTION: SHH 0x103e0480 ??$XML_ElementList@UTInteractiveLinkedMesh@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveLinkedMesh@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveLinkedMesh>(char const*, TArray<TInteractiveLinkedMesh>&, int);
// FUNCTION: SHH 0x103e0900 ??$XML_ElementList@UTInteractiveScriptOverride@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveScriptOverride@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveScriptOverride>(char const*, TArray<TInteractiveScriptOverride>&, int);
// FUNCTION: SHH 0x103e1480 ??$XML_ElementList@UTInteractiveSnapLinkedMesh@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveSnapLinkedMesh@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveSnapLinkedMesh>(char const*, TArray<TInteractiveSnapLinkedMesh>&, int);
// FUNCTION: SHH 0x103e1680 ??$XML_ElementList@UTInteractiveAttachment@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveAttachment@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveAttachment>(char const*, TArray<TInteractiveAttachment>&, int);
// FUNCTION: SHH 0x103e1890 ??$XML_ElementList@UTInteractiveChangeState@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveChangeState@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveChangeState>(char const*, TArray<TInteractiveChangeState>&, int);
// FUNCTION: SHH 0x103e1a90 ??$XML_ElementList@UTInteractiveMeshState@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshState@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshState>(char const*, TArray<TInteractiveMeshState>&, int);
// FUNCTION: SHH 0x103e1c90 ??$XML_ElementList@UTInteractiveMeshAnimation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshAnimation@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshAnimation>(char const*, TArray<TInteractiveMeshAnimation>&, int);
// FUNCTION: SHH 0x103e1e90 ??$XML_ElementList@UTInteractiveScriptBind@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveScriptBind@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveScriptBind>(char const*, TArray<TInteractiveScriptBind>&, int);
// FUNCTION: SHH 0x103e2090 ??$XML_ElementList@UTInteractiveMeshProfile@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshProfile@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshProfile>(char const*, TArray<TInteractiveMeshProfile>&, int);
// FUNCTION: SHH 0x103e2290 ??$XML_ElementList@UTInteractiveMeshMount@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshMount@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshMount>(char const*, TArray<TInteractiveMeshMount>&, int);
// FUNCTION: SHH 0x103e2490 ??$XML_ElementList@UTInteractiveMeshType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshType@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveMeshType>(char const*, TArray<TInteractiveMeshType>&, int);
// FUNCTION: SHH 0x103e4320 ??$XML_ElementList@UTInteractiveRequiredItem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveRequiredItem@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveRequiredItem>(char const*, TArray<TInteractiveRequiredItem>&, int);
// FUNCTION: SHH 0x103e4520 ??$XML_ElementList@UTInteractiveItem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveItem@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TInteractiveItem>(char const*, TArray<TInteractiveItem>&, int);
// FUNCTION: SHH 0x103e0680 ??$XML_Element@UTInteractionFailedSequence@@@TXMLPropertyFormatter@@QAEXPBDAAUTInteractionFailedSequence@@00@Z
template void TXMLPropertyFormatter::XML_Element<TInteractionFailedSequence>(char const*, TInteractionFailedSequence&, char const*, char const*);
// FUNCTION: SHH 0x103e07c0 ??$XML_Element@UTInteractiveRequirements@@@TXMLPropertyFormatter@@QAEXPBDAAUTInteractiveRequirements@@00@Z
template void TXMLPropertyFormatter::XML_Element<TInteractiveRequirements>(char const*, TInteractiveRequirements&, char const*, char const*);
// STUB: SHH 0x103e0b00 ??$XML_Element@UTBounds@@@TXMLPropertyFormatter@@QAEXPBDAAUTBounds@@00@Z
template void TXMLPropertyFormatter::XML_Element<TBounds>(char const*, TBounds&, char const*, char const*);
// FUNCTION: SHH 0x103e0fd0 ??$XML_Element@UTCylinderBound@@@TXMLPropertyFormatter@@QAEXPBDAAUTCylinderBound@@00@Z
template void TXMLPropertyFormatter::XML_Element<TCylinderBound>(char const*, TCylinderBound&, char const*, char const*);
// FUNCTION: SHH 0x103e1180 ??$XML_Element@UTSphereBound@@@TXMLPropertyFormatter@@QAEXPBDAAUTSphereBound@@00@Z
template void TXMLPropertyFormatter::XML_Element<TSphereBound>(char const*, TSphereBound&, char const*, char const*);
// FUNCTION: SHH 0x103e12e0 ??$XML_Element@UTBoxBound@@@TXMLPropertyFormatter@@QAEXPBDAAUTBoxBound@@00@Z
template void TXMLPropertyFormatter::XML_Element<TBoxBound>(char const*, TBoxBound&, char const*, char const*);
// FUNCTION: SHH 0x103e41e0 ??$XML_Element@UTInteractiveRequiredItem@@@TXMLPropertyFormatter@@QAEXPBDAAUTInteractiveRequiredItem@@00@Z
template void TXMLPropertyFormatter::XML_Element<TInteractiveRequiredItem>(char const*, TInteractiveRequiredItem&, char const*, char const*);
// FUNCTION: SHH 0x103e62e0 ??$XML_Element@UTCylinderBound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCylinderBound@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TCylinderBound>(TXMLPropertyFormatter&, char const*, TCylinderBound&, char const*, char const*);
// FUNCTION: SHH 0x103e65a0 ??$XML_Element@UTSphereBound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSphereBound@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TSphereBound>(TXMLPropertyFormatter&, char const*, TSphereBound&, char const*, char const*);
// FUNCTION: SHH 0x103e6840 ??$XML_Element@UTBoxBound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBoxBound@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TBoxBound>(TXMLPropertyFormatter&, char const*, TBoxBound&, char const*, char const*);
// FUNCTION: SHH 0x103ec800 ??$XML_Element@UTInteractionFailedSequence@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractionFailedSequence@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TInteractionFailedSequence>(TXMLPropertyFormatter&, char const*, TInteractionFailedSequence&, char const*, char const*);
// FUNCTION: SHH 0x103ecaa0 ??$XML_Element@UTInteractiveRequirements@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveRequirements@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TInteractiveRequirements>(TXMLPropertyFormatter&, char const*, TInteractiveRequirements&, char const*, char const*);
// STUB: SHH 0x103ed240 ??$XML_Element@UTBounds@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBounds@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TBounds>(TXMLPropertyFormatter&, char const*, TBounds&, char const*, char const*);
// FUNCTION: SHH 0x103f1ce0 ??$XML_Element@UTInteractiveRequiredItem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveRequiredItem@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TInteractiveRequiredItem>(TXMLPropertyFormatter&, char const*, TInteractiveRequiredItem&, char const*, char const*);
// FUNCTION: SHH 0x104144a0 ??$UninitializedCopy@PAUTLinkedMeshMapEntry@@PAU1@@opt@@YAXPAUTLinkedMeshMapEntry@@00@Z
template void opt::UninitializedCopy<TLinkedMeshMapEntry*, TLinkedMeshMapEntry*>(TLinkedMeshMapEntry*, TLinkedMeshMapEntry*, TLinkedMeshMapEntry*);

#include "../../GScriptCore/Scripting.h"
#include "../AIPathFinder.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "Slayer/standard/StdBitField.h"

// FUNCTION: SHH 0x103d94e0 ?Set@?$TBitField@$0EA@@@QAEXI@Z
template void TBitField<64>::Set(unsigned int);
// FUNCTION: SHH 0x103df9d0 ??0?$TArray@UTAIPathNode@@@@QAE@XZ
template TArray<TAIPathNode>::TArray();
// FUNCTION: SHH 0x103dfa50 ??1?$TArray@UTAIPathNode@@@@UAE@XZ
template TArray<TAIPathNode>::~TArray();
// FUNCTION: SHH 0x103dfb60 ?OnHeapSwitch@?$TArray@UTAIPathNode@@@@UAEXXZ
template void TArray<TAIPathNode>::OnHeapSwitch();
// FUNCTION: SHH 0x103dfba0 ?OnHeapReset@?$TArray@UTAIPathNode@@@@UAEXXZ
template void TArray<TAIPathNode>::OnHeapReset();
// FUNCTION: SHH 0x103e5680 ??$rtti_cast@UTGMAnimMeshAHO@@@@YAPAUTGMAnimMeshAHO@@PAUTRTTI@@@Z
template TGMAnimMeshAHO* rtti_cast<TGMAnimMeshAHO>(TRTTI*);
// FUNCTION: SHH 0x103ead30 ?At@?$TArray@UTAIPathNode@@@@QAEAAUTAIPathNode@@H@Z
template TAIPathNode& TArray<TAIPathNode>::At(int);
// FUNCTION: SHH 0x1040da00 ??$Serialize@UTInteractiveMeshXML@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshXML@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TInteractiveMeshXML>(TXMLPropertyFormatter&, char const*, TInteractiveMeshXML&, TArchive&);
// FUNCTION: SHH 0x1040db60 ??$Serialize@UTInteractiveMeshBindSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshBindSystem@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TInteractiveMeshBindSystem>(TXMLPropertyFormatter&, char const*, TInteractiveMeshBindSystem&, TArchive&);
// FUNCTION: SHH 0x1040dcc0 ??$Serialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TInteractiveMeshScriptBindsXML>(TXMLPropertyFormatter&, char const*, TInteractiveMeshScriptBindsXML&, TArchive&);
// FUNCTION: SHH 0x103e60c0 ??_G?$TArray@UTAIPathNode@@@@UAEPAXI@Z

// FUNCTION: SHH 0x103d8090 ??_GTInstRenderDataAttachmentHandler@@UAEPAXI@Z

// FUNCTION: SHH 0x103e4120 ??$Prop_AddInstPtrList@UIPickup@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIPickup@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<IPickup>(const char*, TArray<IInstancePtr<IPickup> >&, short, unsigned short);
// FUNCTION: SHH 0x103e55c0 ??$Prop_AddInstPtr@UIInteractiveMeshTrigger@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInteractiveMeshTrigger@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IInteractiveMeshTrigger>(const char*, IInstancePtr<IInteractiveMeshTrigger>&, unsigned short);
// FUNCTION: SHH 0x103e56f0 ??$Prop_AddInstPtr@UIInteractiveMesh@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInteractiveMesh@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IInteractiveMesh>(const char*, IInstancePtr<IInteractiveMesh>&, unsigned short);
// FUNCTION: SHH 0x103f16a0 ??$Prop_AddGrpList__@UTInteractiveRequiredItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveRequiredItem@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveRequiredItem, TScriptDef>(const char*, TArray<TInteractiveRequiredItem>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f19c0 ??$Prop_AddGrpList__@UTInteractiveItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveItem@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveItem, TScriptDef>(const char*, TArray<TInteractiveItem>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f3060 ??$Prop_AddGrpList__@UTLinkedMeshMapEntry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLinkedMeshMapEntry@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLinkedMeshMapEntry, TScriptDef>(const char*, TArray<TLinkedMeshMapEntry>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f3390 ??$Prop_AddGrpList__@UTInteractiveRequirements@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveRequirements@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveRequirements, TScriptDef>(const char*, TArray<TInteractiveRequirements>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f36b0 ??$Prop_AddGrpList__@UTInteractiveAttachmentOverrideBound@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveAttachmentOverrideBound@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveAttachmentOverrideBound, TScriptDef>(const char*, TArray<TInteractiveAttachmentOverrideBound>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f3a70 ??$Prop_AddGrpList__@UTInteractiveAttachmentOverrideFeedback@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveAttachmentOverrideFeedback@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveAttachmentOverrideFeedback, TScriptDef>(const char*, TArray<TInteractiveAttachmentOverrideFeedback>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103f3d90 ??$Prop_AddGrpList__@UTInteractiveTriggerList@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInteractiveTriggerList@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TInteractiveTriggerList, TScriptDef>(const char*, TArray<TInteractiveTriggerList>&, short, unsigned short, const char*, int);

TInstRenderData3DText::TInstRenderData3DText(const char* strText, const TVector2& vOffset) // FUNCTION: SHH 0x103d80d0
	: TInstRenderData(RENDER_DEFAULT), m_strText(strText), m_vPosition(0.0f, 0.0f, 0.0f), m_vOffset(vOffset)
{
}

// FUNCTION: SHH 0x103d82c0 ??_GTInstRenderData3DText@@UAEPAXI@Z


// FUNCTION: SHH 0x103e4720 ??$rtti_cast@UIMovingProp@@@@YAPAUIMovingProp@@PAUTRTTI@@@Z
template IMovingProp* rtti_cast<IMovingProp>(TRTTI*);
// FUNCTION: SHH 0x103e3650 ??$XML_SerializeBinary@UTInteractiveMeshXML@@@TXMLDataLoader@@SA_NAAUTInteractiveMeshXML@@ABUTFileName@@@Z
#include "XMLDataLoader.hpp"
template bool TXMLDataLoader::XML_SerializeBinary<TInteractiveMeshXML>(TInteractiveMeshXML&, TFileName const&);
// FUNCTION: SHH 0x103e3840 ??$XML_SerializeText@UTInteractiveMeshBindSystem@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshBindSystem@@ABUTFileName@@PAX@Z
template bool TXMLDataLoader::XML_SerializeText<TInteractiveMeshBindSystem>(char const*, TInteractiveMeshBindSystem&, TFileName const&, void*);
// FUNCTION: SHH 0x103e3ac0 ??$XML_SerializeBinary@UTInteractiveMeshBindSystem@@@TXMLDataLoader@@SA_NAAUTInteractiveMeshBindSystem@@ABUTFileName@@@Z
template bool TXMLDataLoader::XML_SerializeBinary<TInteractiveMeshBindSystem>(TInteractiveMeshBindSystem&, TFileName const&);
// FUNCTION: SHH 0x103e3cb0 ??$XML_SerializeText@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@PAX@Z
template bool TXMLDataLoader::XML_SerializeText<TInteractiveMeshScriptBindsXML>(char const*, TInteractiveMeshScriptBindsXML&, TFileName const&, void*);
// FUNCTION: SHH 0x103e3f30 ??$XML_SerializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@@Z
template bool TXMLDataLoader::XML_SerializeBinary<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, TFileName const&);
// FUNCTION: SHH 0x103f0950 ??$Res_DeserializeBinary@UTInteractiveMeshXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TInteractiveMeshXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x103f0e70 ??$Res_DeserializeText@UTInteractiveMeshXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TInteractiveMeshXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x103f13a0 ??$XML_SerializeBinary@UTInteractiveMeshXML@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshXML@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TInteractiveMeshXML>(TInteractiveMeshXML&, TArchive&);
// FUNCTION: SHH 0x103f14a0 ??$XML_SerializeBinary@UTInteractiveMeshBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshBindSystem@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TInteractiveMeshBindSystem>(TInteractiveMeshBindSystem&, TArchive&);
// FUNCTION: SHH 0x103f15a0 ??$XML_SerializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, TArchive&);
// FUNCTION: SHH 0x103f2980 ??$Res_DeserializeBinary@UTMeshAttachmentInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TMeshAttachmentInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x103f2ea0 ??$Res_DeserializeText@UTMeshAttachmentInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TMeshAttachmentInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10400500 ??$XML_DeserializeBinary@UTInteractiveMeshXML@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshXML@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TInteractiveMeshXML>(TInteractiveMeshXML&, TArchive&);
// FUNCTION: SHH 0x10400750 ??$XML_DeserializeText@UTInteractiveMeshXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshXML@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshXML>(char const*, TInteractiveMeshXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10400880 ??$Serialize@UTInteractiveMeshXML@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshXML@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TInteractiveMeshXML>(char const*, TInteractiveMeshXML&, TArchive&);
// FUNCTION: SHH 0x10400990 ??$SerializeMain@UTInteractiveMeshBindSystem@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTInteractiveMeshBindSystem@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::SerializeMain<TInteractiveMeshBindSystem>(char const*, TInteractiveMeshBindSystem&, TString const&, TFileName const&, TSaxParserInterface*);
// FUNCTION: SHH 0x10400b90 ??$Serialize@UTInteractiveMeshBindSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshBindSystem@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TInteractiveMeshBindSystem>(char const*, TInteractiveMeshBindSystem&, TArchive&);
// FUNCTION: SHH 0x10400cd0 ??$XML_Element@UTScriptBindList@@@TXMLPropertyFormatter@@QAEXPBDAAUTScriptBindList@@00@Z
template void TXMLPropertyFormatter::XML_Element<TScriptBindList>(char const*, TScriptBindList&, char const*, char const*);
// FUNCTION: SHH 0x10400e10 ??$XML_Element@UTScriptBindList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindList@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TScriptBindList>(TXMLPropertyFormatter&, char const*, TScriptBindList&, char const*, char const*);
// FUNCTION: SHH 0x104010b0 ??$SerializeMain@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::SerializeMain<TInteractiveMeshScriptBindsXML>(char const*, TInteractiveMeshScriptBindsXML&, TString const&, TFileName const&, TSaxParserInterface*);
// FUNCTION: SHH 0x104012b0 ??$Serialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TInteractiveMeshScriptBindsXML>(char const*, TInteractiveMeshScriptBindsXML&, TArchive&);
// FUNCTION: SHH 0x1040d910 ??$XML_DeserializeText@UTInteractiveMeshXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshXML@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshXML>(char const*, TInteractiveMeshXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10414d50 ??$Deserialize@UTInteractiveMeshXML@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshXML@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TInteractiveMeshXML>(char const*, TInteractiveMeshXML&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x103e2890 ??$XML_Deserialize@UTInteractiveMeshXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshXML@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TInteractiveMeshXML>(const char*, TInteractiveMeshXML&, const TFileName&, bool);
// FUNCTION: SHH 0x103e4790 ??$XML_Deserialize@UTMeshAttachmentInfo@@@TXMLDataLoader@@SA_NPBDAAUTMeshAttachmentInfo@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TMeshAttachmentInfo>(const char*, TMeshAttachmentInfo&, const TFileName&, bool);
// FUNCTION: SHH 0x103f0af0 ??$XML_DeserializeDelegate@UTInteractiveMeshXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshXML@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TInteractiveMeshXML>(const char*, TInteractiveMeshXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x103f1030 ??$XML_SerializeBinaryOnlyIfNeeded@UTInteractiveMeshXML@@@TXMLDataLoader@@SAXAAUTInteractiveMeshXML@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TInteractiveMeshXML>(TInteractiveMeshXML&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x103f2b20 ??$XML_DeserializeDelegate@UTMeshAttachmentInfo@@@TXMLDataLoader@@SA_NPBDAAUTMeshAttachmentInfo@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TMeshAttachmentInfo>(const char*, TMeshAttachmentInfo&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x103fb620 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLinkedMeshMapEntry@@@@UTLinkedMeshMapEntry@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb660 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveRequirements@@@@UTInteractiveRequirements@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb6e0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveAttachmentOverrideFeedback@@@@UTInteractiveAttachmentOverrideFeedback@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103fb720 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInteractiveTriggerList@@@@UTInteractiveTriggerList@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103d91e0 ??0TAIPath@@QAE@XZ
// FUNCTION: SHH 0x103d9280 ??1TAIPath@@QAE@XZ
// FUNCTION: SHH 0x103d8e90 ??0TInteractiveStateBounds@@QAE@XZ
// FUNCTION: SHH 0x103d8d80 ??0TAttachment@TMeshAttachmentInfo@@QAE@XZ
// FUNCTION: SHH 0x103d8900 ??1TInteractiveMeshXML@@QAE@XZ
