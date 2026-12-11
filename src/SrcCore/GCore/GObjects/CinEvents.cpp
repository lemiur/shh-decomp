// CinEvents.cpp -- streamed cinematic event implementations
#include "CinEvents.h"
#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"
#undef GetObject
#include "GO.h"
#include "StdAssert.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "XMLSpecialFXManager.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ICinematicsPlayer.h"
#include "ICutscene.h"
#include "ILetterBox.h"
#define LETTERBOX_DEFAULT_SIZE 0.217f
#include "IPickup.h"
#include "Footsteps.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial.h"
static inline TResourceManager* IResource()
{
	return StdGetInterface()->base.pIF->pRes;
}
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CharacterInventory.h"

#include "../../GMesh/GMAnimMesh.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"


void TCinEvent_TickEvent::FrameTick(int tick, IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10749ab0
{
	if (tick == m_tick)
		Event_Trigger(pCine);
}



void TCinEvent_TickEvent::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10749ae0
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("Frame", m_tick);
}



void TCinEvent_LoadMesh::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10749b20
{
	if (!m_className.IsEmpty())
		pCine->LoadMesh(TIDString(m_meshName), *m_className, NULL, NULL, false, m_renderLinks, m_startGhosted, m_startAnimGhosted, m_endGhosted, m_disableFromStreaming, m_DialogueId);
	else
		pCine->LoadMesh(TIDString(m_meshName), *m_meshPath, *m_subMesh, *m_textureSuffix, true, m_renderLinks, m_startGhosted, m_startAnimGhosted, m_endGhosted, m_disableFromStreaming, m_DialogueId);

	m_meshName.Empty();
	m_meshPath.Empty();
	m_className.Empty();
	m_subMesh.Empty();
	m_textureSuffix.Empty();
}




void TCinEvent_LoadMesh::PreCache(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10749d10
{
	if (!m_className.IsEmpty())
	{
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_className, RESOURCETYPE_MODEL))
		{
			IStandard->base.pIF->pRes->PreCache(m_className, RESOURCETYPE_MODEL, 0);
			TFileName attachmentXMLFile(m_className, LOWERCASE);
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
				IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
				IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
			else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
				IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
			IStandard->base.pIF->pRes->PreCache(m_className, RESOURCETYPE_SKELETON_MODEL, 0);
		}
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshPath, RESOURCETYPE_MODEL))
	{
		IStandard->base.pIF->pRes->PreCache(m_meshPath, RESOURCETYPE_MODEL, 0);
		TFileName attachmentXMLFile(m_meshPath, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
		IStandard->base.pIF->pRes->PreCache(m_meshPath, RESOURCETYPE_SKELETON_MODEL, 0);
	}
	else if (StdGetInterface()->base.pIF->pRes->QueryResourceExists(m_meshName, RESOURCETYPE_MODEL))
	{
		IStandard->base.pIF->pRes->PreCache(m_meshName, RESOURCETYPE_MODEL, 0);
		TFileName attachmentXMLFile(m_meshName, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
		IStandard->base.pIF->pRes->PreCache(m_meshName, RESOURCETYPE_SKELETON_MODEL, 0);
	}
}















void TCinEvent_LoadMesh::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1074a260
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("File", m_meshPath);
	formatter.XML_Attr("SubMesh", m_subMesh);
	formatter.XML_Attr("TextureSuffix", m_textureSuffix);
	formatter.XML_Attr("ClassName", m_className);
	formatter.XML_Attr("StartGhosted", m_startGhosted);
	formatter.XML_Attr("StartAnimGhosted", m_startAnimGhosted);
	formatter.XML_Attr("EndGhosted", m_endGhosted);
	formatter.XML_Attr("DisableStreaming", m_disableFromStreaming);
	formatter.XML_Attr("DialogueId", m_DialogueId);
	formatter.XML_ElementList("CinMeshRenderLink", m_renderLinks, INT_MAX);
}









TCinEvent_LinkInstance::TCinEvent_LinkInstance() : m_endGhosted(false), m_setPositionAtStartup(false), m_setPositionAtExit(false), m_bRestoreOriginalPosition(false), m_renderBoundOffsetY(0.0f) // FUNCTION: SHH 0x1074a360
{}





void TCinEvent_LinkInstance::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074a410
{
	if (!m_instanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName));
		if (pObject && pObject->IsTypeOf(ICinematicsPlayer::GetRTTI()))
			pObject = TGO::GetPlayer();

		if (pObject)
		{
			pObject->managerFlags |= 0x200000;

			if (m_DialogueId.Length())
			{
				pObject->m_SpeakerTag = m_DialogueId;
			}
		}

		pCine->ReserveMeshInstance(TIDString(m_meshName), m_setPositionAtStartup, m_instanceName);
	}
}



void TCinEvent_LinkInstance::Event_StartPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074a590
{
	if (!m_instanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName));
		if (pObject && pObject->IsTypeOf(ICinematicsPlayer::GetRTTI()))
			pObject = TGO::GetPlayer();

		if (pObject)
		{
			if (m_bRestoreOriginalPosition)
			{
				m_originalPosition = pObject->Mtx_GetWorld();
			}

			pCine->AssignMeshInstance(TIDString(m_meshName), pObject, m_endGhosted);
		}
		else
		{
			Warning(WARNING_Cinematics, TString("Could not find instance named '%s' for object '%s' in CinEvent_LinkInstance.", *m_instanceName, *m_meshName));
		}
	}
}





void TCinEvent_LinkInstance::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074a7b0
{
	if ((m_setPositionAtExit || m_bRestoreOriginalPosition) && !m_instanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_instanceName));
		if (pObject && pObject->IsTypeOf(ICinematicsPlayer::GetRTTI()))
			pObject = TGO::GetPlayer();
		if (pObject)
		{
			if (m_setPositionAtExit)
			{
				pCine->SetMeshInstanceToFinalPosition(TIDString(m_meshName), m_instanceName);
			}
			else
			{
				pObject->Mtx_SetWorld(m_originalPosition, true);
			}
			if (m_renderBoundOffsetY != 0.0)
			{
				IMesh* pIMesh = rtti_cast<IMesh>(pObject);
				if (pIMesh)
				{
					pIMesh->m_vRndBoundOffset = TVector(0.0f, m_renderBoundOffsetY, 0.0f);
				}
			}
			if (!(pObject->managerFlags & 8))
			{
				TGTickParams params;
				params.elapsed = 0.2f;
				pObject->SetManagerFlags(pObject->managerFlags | 8);
				pObject->Tick(params);
				pObject->SetManagerFlags(pObject->managerFlags & ~8);
			}
		}
	}
}








void TCinEvent_LinkInstance::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1074aa70
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("InstanceName", m_instanceName);
	formatter.XML_Attr("EndGhosted", m_endGhosted);
	formatter.XML_Attr("SetPositionAtStartup", m_setPositionAtStartup);
	formatter.XML_Attr("SetPositionAtExit", m_setPositionAtExit);
	formatter.XML_Attr("DialogueId", m_DialogueId);
	formatter.XML_Attr("RestorePosition", m_bRestoreOriginalPosition);
	formatter.XML_Attr("RenderBoundOffsetY", m_renderBoundOffsetY);
}



void TCinEvent_LoadFX::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074ab30
{
	if (!m_fxID.IsEmpty())
	{
		IFXHandleManager::PreCacheEffect(m_fxID);
	}
}

void TCinEvent_LoadFX::PreCache(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074ab80
{
	if (!m_fxID.IsEmpty())
	{
		IFXHandleManager::PreCacheEffect(m_fxID);
	}
}


void TCinEvent_LoadFX::Event_StartPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074abd0
{
	if (!m_fxID.IsEmpty())
	{
		m_pFX = IFXHandleManager::SpawnHandle(m_fxID, pCine);
		pCine->LoadFX(TIDString(m_meshName), m_pFX, *m_refID, m_offset, m_rotation, m_attachmentName);
	}
}



void TCinEvent_LoadFX::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074acb0
{
	if (m_autoUntrigger && m_pFX)
	{
		m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		IFXHandleManager::ReleaseHandle(m_pFX, false);
		m_pFX = 0;
	}
}



void TCinEvent_LoadFX::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1074ad10
{
	TCinEventNode::XML_Serialize(formatter);
	formatter.XML_Attr("MeshName", m_meshName);
	formatter.XML_Attr("ID", m_fxID);
	formatter.XML_Attr("RefID", m_refID);
	formatter.XML_Attr("OffsetX", m_offset.x);
	formatter.XML_Attr("OffsetY", m_offset.y);
	formatter.XML_Attr("OffsetZ", m_offset.z);
	formatter.XML_Attr("RotX", m_rotation.x);
	formatter.XML_Attr("RotY", m_rotation.y);
	formatter.XML_Attr("RotZ", m_rotation.z);
	formatter.XML_Attr("AttachmentName", m_attachmentName);
	formatter.XML_Attr("AutoUnTrigger", m_autoUntrigger);
}



void TCinEvent_ControlWeapon::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074ae10
{
	pCine->ReserveMeshInstance(TIDString(m_meshName), false, "");
}



void TCinEvent_ControlWeapon::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074aea0 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEventNode::XML_Serialize(f);
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("OwnerName", m_ownerName);
}




void TCinEvent_ControlWeapon::Event_StartPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074aef0
{
	IObject* pObj = TGO::GetObjectByName(TIDString(m_ownerName));
	if (!pObj)
	{
		TStreamedCinematicObject* cinObj = pCine->FindObject(TIDString(m_ownerName));
		if (cinObj)
			pObj = cinObj->m_pObject;
	}
	if (pObj)
	{
		if (pObj->Disabled())
		{
			Warning(WARNING_LevelDesign, TString("CinEvent_ControlSaber attempted to bind mesh '%s' to object named '%s' but the object instance has been deleted!", *m_meshName, *m_ownerName));
			return;
		}
		if (rtti_cast<ICinematicsPlayer>(pObj))
			pObj = TGO::GetPlayer();
		ICharacter* c = rtti_cast<ICharacter>(pObj);
		if (c)
		{
			if (c->Ghosted())
				c->UnGhost();
			if (c->Inventory())
			{
				IPickup* p = c->Inventory()->HeldItem();
				if (p)
				{
					if (pCine->AssignMeshInstance(TIDString(m_meshName), p, false))
					{
						p->m_moveMode = 0;
						p->m_fTickDuringStreamedCinematic = true;
					}
				}
			}
		}
		else
			Warning(WARNING_Cinematics, TString("Mesh '%s' is not a character, could not get weapon", *m_ownerName));
	}
	else
		Warning(WARNING_Cinematics, TString("Could not find weapon owner named '%s' in scene", *m_ownerName));
}




void TCinEvent_ControlWeapon::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b350
{
	TStreamedCinematicObject* pObject = pCine->FindObject(TIDString(m_meshName));
	IPickup* pWeapon;
	if (pObject && (pWeapon = rtti_cast<IPickup>(pObject->m_pObject)) != NULL)
	{

		pWeapon->m_moveMode = 2;
		pWeapon->UnGhost();
	}
}



void TCinEvent_GhostObject::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b400
{
	pCine->HideObject(TIDString(m_meshName), m_hide);
}



void TCinEvent_GhostObject::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074b470
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("Hide", m_hide);
}



void TCinEvent_HideMaterial::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b4c0
{
	TStreamedCinematicObject* pObject = pCine->FindObject(TIDString(m_meshName));
	TGMMesh* pGMMesh;
	if (pObject && (pGMMesh = pObject->m_pObject->Mesh()) != NULL)
	{
		pGMMesh->m_pModel->SetMaterialVisibility(TIDString(*m_materialName), !m_hide);
	}

}



void TCinEvent_HideMaterial::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074b5b0
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("MaterialName", m_materialName);
	f.XML_Attr("Hide", m_hide);
}



void TCinEvent_PlaySound::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b610
{
	if (!m_soundFile.IsEmpty())
	{

		if (!mSound.Init(m_soundFile))
		{
			Warning(WARNING_Cinematics, TString("[TCinEvent_PlaySound] Could not init specified sound '%s'", *m_soundFile));
		}
		else
			mSound.LinkToObject(pCine->GetID());
	}
}






void TCinEvent_PlaySound::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b760
{
	if (mSound.IsValid())
	{
		mSound.Set3DPosition(pCine->Mtx_GetWorld());
		mSound.Play();
	}
}



void TCinEvent_PlaySound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074b7a0
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("File", m_soundFile);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("Pitch", m_pitch);
	f.XML_Attr("Range", m_range);
}




void TCinEvent_TriggerFX::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b810
{
	for (int i = 0; PARTICLE_EVENT_NAMES[i]; ++i)
	{
		if (StrICmp(PARTICLE_EVENT_NAMES[i], *m_eventName) == 0)
		{
			m_event = static_cast<EParticleEventMsg>(i);
			break;
		}
	}
}


void TCinEvent_TriggerFX::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b870
{
	pCine->TriggerFX(TIDString(m_meshName), *m_refID, m_event);
}



void TCinEvent_TriggerFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074b8f0
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("RefID", m_refID);
	f.XML_Attr("Event", m_eventName);
}



void TCinEvent_TriggerIObject::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074b950
{
	IObject* pObject = TGO::GetObject(m_id, false);
	if (pObject)
	{
		if (m_bTrigger)
			pObject->Trigger();
		else
			pObject->UnTrigger();
	}
}



void TCinEvent_TriggerIObject::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074b9b0
{
	TCinEvent_TickEvent::XML_Serialize(f);

	f.XML_Attr("ObjectID", m_id);
	f.XML_Attr("Trigger", m_bTrigger);
}



TCinEvent_TriggerHUDMesh::TCinEvent_TriggerHUDMesh() : m_IsOn(true) // FUNCTION: SHH 0x1074ba00
{}




void TCinEvent_TriggerHUDMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074ba80 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("IsOn", m_IsOn);
	f.XML_Attr("SequenceName", m_SequenceName);
}




void TCinEvent_TriggerHUDMesh::Event_Trigger(IStreamedCinematicManager*) // FUNCTION: SHH 0x1074bad0
{
	ASSERT(false);
}




TCinEvent_GhostPlayer::TCinEvent_GhostPlayer() : m_GhostPlayer(true) // FUNCTION: SHH 0x1074bb10
{}




void TCinEvent_GhostPlayer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074bb50 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("GhostPlayer", m_GhostPlayer);
}



void TCinEvent_GhostPlayer::Event_Trigger(IStreamedCinematicManager*) // FUNCTION: SHH 0x1074bb90
{
	if (m_GhostPlayer)
		TGO::GetPlayer()->Ghost();
	else
		TGO::GetPlayer()->UnGhost();
}



void TCinEvent_GhostPlayer::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074bbe0
{
	if (m_GhostPlayer)
		TGO::GetPlayer()->UnGhost();
}







TCinEvent_GhostLevelObject::TCinEvent_GhostLevelObject() : m_GhostObject(true), m_EndGhosted(false) // FUNCTION: SHH 0x1074bc20
{}





void TCinEvent_GhostLevelObject::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074bca0 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("GhostObject", m_GhostObject);
	f.XML_Attr("EndGhosted", m_EndGhosted);
	f.XML_Attr("ObjectName", m_ObjectName);
}




void TCinEvent_GhostLevelObject::Event_Trigger(IStreamedCinematicManager* __formal) // FUNCTION: SHH 0x1074bd00
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
	{
		Warning(WARNING_Cinematics, TString("CinEvent_GhostLevelObject: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
		return;
	}

	if (m_GhostObject)
		pObject->Ghost();
	else
		pObject->UnGhost();
}



void TCinEvent_GhostLevelObject::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074be20
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
	{
		Warning(WARNING_Cinematics, TString("TCinEvent_GhostLevelObject: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
		return;
	}

	if (m_EndGhosted)
		pObject->Ghost();
	else
		pObject->UnGhost();
}





TCinEvent_LetterBoxControl::TCinEvent_LetterBoxControl() : m_Enable(false), m_Time(0.0f) // FUNCTION: SHH 0x1074bf40
{}




void TCinEvent_LetterBoxControl::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074bf90 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("On", m_Enable);
	f.XML_Attr("TransitionTime", m_Time);
}



void TCinEvent_LetterBoxControl::Event_Trigger(IStreamedCinematicManager*) // FUNCTION: SHH 0x1074bfe0
{


	if (m_Enable)
	{
		ICutscene* pCutscene = ICutscene::GetCurrent();
		if (pCutscene)
			static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, m_Time, pCutscene->GetClosePercentage());
		else
			static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, m_Time, LETTERBOX_DEFAULT_SIZE);
	}
	else
		static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, m_Time, LETTERBOX_DEFAULT_SIZE);
}






TCinEvent_ShowMaterial::TCinEvent_ShowMaterial() : m_ShowMaterial(true) // FUNCTION: SHH 0x1074c080
{}




void TCinEvent_ShowMaterial::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074c100
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("ShowMaterial", m_ShowMaterial);
	f.XML_Attr("MaterialName", m_MaterialName);
	f.XML_Attr("ObjectName", m_ObjectName);
}



void TCinEvent_ShowMaterial::PreCache(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074c160
{

	if (!m_MaterialName.IsEmpty())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(m_MaterialName, RESOURCETYPE_MATERIAL, 0);
	}
}



void TCinEvent_ShowMaterial::Event_Trigger(IStreamedCinematicManager* __formal) // FUNCTION: SHH 0x1074c1c0
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowMaterial: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
		return;
	}

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowMaterial: object \"%s\" has no mesh!", m_ObjectName.ToCharPtr()));
		return;
	}

	bool bSuccess = pMesh->m_pModel->SetMaterialVisibility(m_MaterialName, m_ShowMaterial);



	ASSERTMSG(bSuccess, TErrorString("CinEvent_ShowMaterial failed matName=\"%s\" objName=\"%s\", probably matName isn't a part of objName's mesh.", m_MaterialName.ToCharPtr(), m_ObjectName.ToCharPtr()));

}




TCinEvent_TextureSwap::TCinEvent_TextureSwap() : m_TextureNdx(0), m_MaterialNdx(0), m_MeshNdx(0) // FUNCTION: SHH 0x1074c410
{}




void TCinEvent_TextureSwap::Init(IStreamedCinematicManager* pManager) // FUNCTION: SHH 0x1074c4e0
{
	TFileName fileName(m_TextureName);
	IResource()->Lock(m_TextureHandle.m_pResBase, NULL);
	if (!m_TextureHandle.IsPtrValid())
	{
		Warning(WARNING_Cinematics, TString("TCinEvent_TextureSwap: texture \"%s\" does not exist!", *m_TextureName).GetBufPtr());
	}
}



void TCinEvent_TextureSwap::PreCache(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074c620
{
	TFileName fileName(m_TextureName, LOWERCASE);

	StdGetInterface()->base.pIF->pRes->PreCache(m_TextureHandle, fileName, RESOURCETYPE_TEXTURE, 0);
}



void TCinEvent_TextureSwap::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074c6c0
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("TextureName", m_TextureName);
	f.XML_Attr("ObjectName", m_ObjectName);
	f.XML_Attr("MeshIndex", m_MeshNdx);
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("MaterialIndex", m_MaterialNdx);
	f.XML_Attr("MaterialName", m_materialName);
	f.XML_Attr("TextureIndex", m_TextureNdx);
}



void TCinEvent_TextureSwap::Event_Trigger(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x1074c770
{
	if (!m_TextureHandle.IsPtrValid())
		return;

	TStreamedCinematicObject* pCinObj = cine->FindObject(TIDString(m_ObjectName));

	IObject* pObject = NULL;
	if (!pCinObj)
		pObject = TGO::GetObjectByName(m_ObjectName);
	else
		pObject = pCinObj->m_pObject;
	if (!pObject)
	{
		Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
		return;
	}

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
	{
		Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: object \"%s\" has no mesh!", m_ObjectName.ToCharPtr()));
		return;
	}


	if (!pMesh->m_pModel.IsResourceValid())
	{
		Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: object \"%s\" mesh is not loaded!", m_ObjectName.ToCharPtr()));
		return;
	}


	TRndMeshStatic* mesh = NULL;


	if (!m_meshName.IsEmpty())
	{
		unsigned short index;
		if (pMesh->m_pModel->GetMesh(m_meshName, index))
			mesh = pMesh->m_pModel->GetMesh(index);
		else
		{
			Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: object \"%s\" has no mesh %s!", m_ObjectName.ToCharPtr(), m_meshName.ToCharPtr()));
			return;
		}
	}
	else
	{
		mesh = pMesh->m_pModel->GetMesh(m_MeshNdx);
		if (!mesh)
		{
			Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: object \"%s\" has no mesh #%d!", m_ObjectName.ToCharPtr(), m_MeshNdx));
			return;
		}
	}

	TResource<TRndMaterial> mat;
	ASSERT(mesh);
	if (!m_materialName.IsEmpty())
	{
		for (int i = 0; i < mesh->GetNumGeometries(); ++i)
		{
			TIDString name = mesh->GetMaterial(i)->GetNameID();
			if (name == m_materialName)
				mat = mesh->GetMaterial(i);
		}
		if (!mat.IsPtrValid())
		{
			Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: mesh %d of object \"%s\" has no material %s!", m_MeshNdx, m_ObjectName.ToCharPtr(), m_materialName.ToCharPtr()));
			return;
		}
	}
	else
	{
		mat = mesh->GetMaterial(m_MaterialNdx);
		if (!mat.IsPtrValid())
		{
			Warning(WARNING_Cinematics, TErrorString("TCinEvent_TextureSwap: mesh %d of object \"%s\" has no material %d!", m_MeshNdx, m_ObjectName.ToCharPtr(), m_MaterialNdx));
			return;
		}
	}



	ASSERT(mat.IsPtrValid());

	if (pCinObj)
	{
		TTextureHintRecord rec;
		rec.m_material = mat;
		rec.m_texture = m_TextureHandle;
		rec.m_TextureIndex = m_TextureNdx;
		pCinObj->m_textureHints.Add(rec);
	}
	else
	{
		mat->SetTexture(m_TextureNdx, m_TextureHandle);
	}
}













TCinEvent_ShowSubMesh::TCinEvent_ShowSubMesh() : m_ShowSubMesh(true) // FUNCTION: SHH 0x1074d030
{}




void TCinEvent_ShowSubMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074d0b0
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("ShowSubMesh", m_ShowSubMesh);
	f.XML_Attr("SubMeshName", m_SubMeshName);
	f.XML_Attr("ObjectName", m_ObjectName);
}




void TCinEvent_ShowSubMesh::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074d110
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
	{
		TStreamedCinematicObject* pCinObj = pCine->FindObject(TIDString(m_ObjectName));
		if (pCinObj)
			pObject = pCinObj->m_pObject;
		if (!pObject)
		{
			Warning(WARNING_Cinematics, TString("CinEvent_ShowSubMesh: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
			return;
		}
	}
	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh || !pMesh->m_pModel.IsPtrValid())
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowSubMesh: object \"%s\" has no mesh!", m_ObjectName.ToCharPtr()));
		return;
	}
	unsigned short Index;
	if (pMesh->m_pModel->GetMesh(m_SubMeshName, Index))
	{
		TRndMeshStatic* pSubMesh = pMesh->m_pModel->GetMesh(Index);
		if (m_ShowSubMesh)
			pSubMesh->ClearGhostingStateFlag();
		else
			pSubMesh->SetGhostingStateFlag();
	}
	else
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowSubMesh: object \"%s\" has no submesh named \"%s\"!", m_ObjectName.ToCharPtr(), *m_SubMeshName.ToString()));
	}
}













TCinEvent_EnableCulling::TCinEvent_EnableCulling() : m_EnableCulling(false) // FUNCTION: SHH 0x1074d520
{}





void TCinEvent_EnableCulling::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074d5a0 // Needs the original XML formatter expansion and property call sequence.
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("EnableCulling", m_EnableCulling);
	f.XML_Attr("ObjectName", m_ObjectName);
}




void TCinEvent_EnableCulling::Event_Trigger(IStreamedCinematicManager* __formal) // FUNCTION: SHH 0x1074d5f0
{
	IObject* pObject = TGO::GetObjectByName(m_ObjectName);
	if (!pObject)
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowSubMesh: object \"%s\" does not exist!", m_ObjectName.ToCharPtr()));
		return;
	}


	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh || !pMesh->m_pModel.IsPtrValid())
	{
		Warning(WARNING_Cinematics, TString("CinEvent_ShowSubMesh: object \"%s\" has no mesh!", m_ObjectName.ToCharPtr()));
	}
	else if (m_EnableCulling)
	{
		pMesh->m_StopCulling = false;
	}
	else
	{
		pMesh->m_StopCulling = true;
		pMesh->m_pModel->DisableFrustumCulling();
	}


}



TCinEvent_TriggerFacialSequence::TCinEvent_TriggerFacialSequence() : m_iSpeed(100) // FUNCTION: SHH 0x1074d810
{}




void TCinEvent_TriggerFacialSequence::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074d890
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("InstanceName", m_strInstanceName);
	f.XML_Attr("FacialSequence", m_strFacialSequence);
	f.XML_Attr("Speed", m_iSpeed);
}



void TCinEvent_TriggerFacialSequence::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074d8f0
{
	if (!m_strInstanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_strInstanceName));
		if (pObject && pObject->IsTypeOf(ICinematicsPlayer::GetRTTI()))
			pObject = TGO::GetPlayer();

		if (pObject)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);

			if (pCharacter)
			{
				pCharacter->PlayFacialSequence(*m_strFacialSequence, m_iSpeed);
			}
		}
		else
		{
			Warning(WARNING_Cinematics, TString("Could not find instance named '%s' in CinEvent_TriggerFacialSequence.", *m_strInstanceName));
		}
	}
}



TCinEvent_SetFacialMood::TCinEvent_SetFacialMood() // FUNCTION: SHH 0x1074dac0
{}




void TCinEvent_SetFacialMood::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074db40
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("InstanceName", m_strInstanceName);
	f.XML_Attr("FacialMood", m_strFacialMood);
}



void TCinEvent_SetFacialMood::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074db90
{
	if (!m_strInstanceName.IsEmpty())
	{
		IObject* pObject = TGO::GetObjectByName(TIDString(m_strInstanceName));
		if (pObject && pObject->IsTypeOf(ICinematicsPlayer::GetRTTI()))
			pObject = TGO::GetPlayer();

		if (pObject)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);

			if (pCharacter)
			{
				pCharacter->SetMood(*m_strFacialMood);
			}
		}
		else
		{
			Warning(WARNING_Cinematics, TString("Could not find instance named '%s' in CinEvent_TriggerFacialSequence.", *m_strInstanceName));
		}
	}
}

void TCinEvent_TriggerDepthOfField::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074dd60
{
	TCinEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Far", m_Far);
	f.XML_Attr("FocusPoint", m_FocusPoint);
	f.XML_Attr("Near", m_Near);
	f.XML_Attr("Power", m_Power);
	f.XML_Attr("RampTime", m_rampTime);
	f.XML_Attr("Enabled", m_bEnable);
}

void TCinEvent_TriggerDepthOfField::Event_Trigger(IStreamedCinematicManager*) // FUNCTION: SHH 0x1074de00
{
	enum { CINEMATIC_DOF_CHANNEL = 6 };
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(m_Near, m_FocusPoint, m_Far, m_Power, m_bEnable, m_rampTime, CINEMATIC_DOF_CHANNEL);
}
void TCinEvent_PlayFootStep::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074de60
{
	if (m_linkedMeshName.IsEmpty())
	{
		Warning(WARNING_Cinematics, TErrorString("Empty mesh name trying to link footsteps"));
	}
	m_pObject = pCine->FindObject(TIDString(m_linkedMeshName))->m_pObject;
	if (!m_pObject)
	{
		Warning(WARNING_Cinematics, TErrorString("Mesh Instance %s is not linked cannot associate footsteps", *m_linkedMeshName));
	}
	ICharacter* pCharacter = rtti_cast<ICharacter>(m_pObject);
	if (pCharacter)
	{
		m_pFootstepManager = pCharacter->m_pFootstepManager;
	}
	else
	{
		m_pFootstepManager = new TFootstepManager(m_pObject, TString(""));
		m_bCreatedFootstepManager = true;
	}
	ASSERTMSG(m_pFootstepManager, TErrorString("NULL footstep manager for cinematic character %s talk to Neal", *m_linkedMeshName));
}


void TCinEvent_PlayFootStep::Event_Trigger(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074e140
{
	if (m_boneName.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("Footstep event for cinematic character with mesh name %s missing bonename!", *m_linkedMeshName));
		return;
	}
	if (!m_loopID.IsEmpty())
	{
		m_pFootstepManager->PlayLooping(*m_loopID, TIDString("Default"), *m_type, *m_option, m_boneName, m_volume, m_range);
		return;
	}



	float pitch = 1.0f;
	if (m_pitchVariation != 0.0f)
	{
		float var = m_pitchVariation;
		var *= 0.01f;
		pitch += var * 0.5f;
		var = TGO::Rand(var);
		pitch -= var;
	}
	if (m_pFootstepManager)
	{
		if (!StrICmp(*m_type, "WallSplat"))
		{
			if (m_pFootstepManager)
				m_pFootstepManager->Play(TIDString("Default"), *m_type, *m_option, m_boneName, m_volume, m_range, pitch);
		}
		else
		{


			TGMAnimMesh* pMesh = rtti_cast<TGMAnimMesh>(m_pObject->Mesh());
			ASSERTMSG(pMesh, TErrorString("Trying to play a footstep on a non skeleton mesh talk to neal"));


			TCollision coll;
			TMatrix4 boneWTM;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pMesh->GetSkelInst(), TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), m_boneName), boneWTM);
			if (TGO::TestCollision_LineTrace(coll, boneWTM.rl + TVector::UNITY * 32.0f, boneWTM.rl + TVector::UNITY * -32.0f, 0.0f, 0x6001c, 0, 0))
			{
				const TBaseProperty* pMaterial = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(coll.m_surfaceMaterialId);

				m_pFootstepManager->Play(pMaterial->m_name, *m_type, *m_option, m_boneName, m_volume, m_range, pitch);
			}
		}
	}

}

void TCinEvent_PlayFootStep::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074e9d0
{
	TCinEventNode::XML_Serialize(f);
	f.XML_Attr("MeshName", m_linkedMeshName);
	f.XML_Attr("Type", m_type);
	f.XML_Attr("Option", m_option);
	f.XML_Attr("LoopID", m_loopID);
	f.XML_Attr("BoneName", m_boneName);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("PitchVariation", m_pitchVariation);
	f.XML_Attr("Range", m_range);
	f.XML_ElementList("Frame", m_dFrames, INT_MAX);
}

TCinEvent_PlayFootStep::~TCinEvent_PlayFootStep() // FUNCTION: SHH 0x1074eab0
{
	if (m_bCreatedFootstepManager)
	{
		delete m_pFootstepManager;
	}
}

void TCinEvent_PlayFootStep::FrameTick(int tick, IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1074ebb0
{
	int i = 0;
	for (int count = m_dFrames.Length(); i < count; ++i)
	{

		if (tick == m_dFrames[i].m_frameNumber)
			Event_Trigger(pCine);
	}
}

void TCinEvent_PlayFootStep::TFootstepFrame::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1074ec20
{
	f.XML_Attr("Number", m_frameNumber);
}

// FUNCTION: SHH 0x10750230 ?GetTypeInfo@TCinEvent_LinkInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750260 ?IsTypeOf@TCinEvent_LinkInstance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107502e0 ?GetParentTypeInfo@TCinEvent_LinkInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750310 ?GetTypeName@TCinEvent_LinkInstance@@UAEPBDXZ
// FUNCTION: SHH 0x10750330 ?XML_GetInstName@TCinEvent_LinkInstance@@UBEPBDXZ
// FUNCTION: SHH 0x10750390 ??1TCinEvent_LinkInstance@@UAE@XZ
// FUNCTION: SHH 0x10750420 ?GetTypeInfo@TCinEvent_TriggerHUDMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750450 ?IsTypeOf@TCinEvent_TriggerHUDMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107504d0 ?GetParentTypeInfo@TCinEvent_TriggerHUDMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750500 ?GetTypeName@TCinEvent_TriggerHUDMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10750520 ?XML_GetInstName@TCinEvent_TriggerHUDMesh@@UBEPBDXZ
// FUNCTION: SHH 0x107505c0 ?GetTypeInfo@TCinEvent_GhostPlayer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107505f0 ?IsTypeOf@TCinEvent_GhostPlayer@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10750670 ?GetParentTypeInfo@TCinEvent_GhostPlayer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107506a0 ?GetTypeName@TCinEvent_GhostPlayer@@UAEPBDXZ
// FUNCTION: SHH 0x107506c0 ?XML_GetInstName@TCinEvent_GhostPlayer@@UBEPBDXZ
// FUNCTION: SHH 0x10750720 ?GetTypeInfo@TCinEvent_GhostLevelObject@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750750 ?IsTypeOf@TCinEvent_GhostLevelObject@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107507d0 ?GetParentTypeInfo@TCinEvent_GhostLevelObject@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750800 ?GetTypeName@TCinEvent_GhostLevelObject@@UAEPBDXZ
// FUNCTION: SHH 0x10750820 ?XML_GetInstName@TCinEvent_GhostLevelObject@@UBEPBDXZ
// FUNCTION: SHH 0x107508c0 ?GetTypeInfo@TCinEvent_LetterBoxControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107508f0 ?IsTypeOf@TCinEvent_LetterBoxControl@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10750970 ?GetParentTypeInfo@TCinEvent_LetterBoxControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107509a0 ?GetTypeName@TCinEvent_LetterBoxControl@@UAEPBDXZ
// FUNCTION: SHH 0x107509c0 ?XML_GetInstName@TCinEvent_LetterBoxControl@@UBEPBDXZ
// FUNCTION: SHH 0x10750a20 ?GetTypeInfo@TCinEvent_ShowMaterial@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750a50 ?IsTypeOf@TCinEvent_ShowMaterial@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10750ad0 ?GetParentTypeInfo@TCinEvent_ShowMaterial@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750b00 ?GetTypeName@TCinEvent_ShowMaterial@@UAEPBDXZ
// FUNCTION: SHH 0x10750b20 ?XML_GetInstName@TCinEvent_ShowMaterial@@UBEPBDXZ
// FUNCTION: SHH 0x10750be0 ?GetTypeInfo@TCinEvent_TextureSwap@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750c10 ?IsTypeOf@TCinEvent_TextureSwap@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10750c90 ?GetParentTypeInfo@TCinEvent_TextureSwap@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750cc0 ?GetTypeName@TCinEvent_TextureSwap@@UAEPBDXZ
// FUNCTION: SHH 0x10750ce0 ?XML_GetInstName@TCinEvent_TextureSwap@@UBEPBDXZ
// FUNCTION: SHH 0x10750d40 ??1TCinEvent_TextureSwap@@UAE@XZ
// FUNCTION: SHH 0x10750de0 ?GetTypeInfo@TCinEvent_ShowSubMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750e10 ?IsTypeOf@TCinEvent_ShowSubMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10750e90 ?GetParentTypeInfo@TCinEvent_ShowSubMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750ec0 ?GetTypeName@TCinEvent_ShowSubMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10750ee0 ?XML_GetInstName@TCinEvent_ShowSubMesh@@UBEPBDXZ
// FUNCTION: SHH 0x10750fa0 ?GetTypeInfo@TCinEvent_EnableCulling@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10750fd0 ?IsTypeOf@TCinEvent_EnableCulling@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10751050 ?GetParentTypeInfo@TCinEvent_EnableCulling@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10751080 ?GetTypeName@TCinEvent_EnableCulling@@UAEPBDXZ
// FUNCTION: SHH 0x107510a0 ?XML_GetInstName@TCinEvent_EnableCulling@@UBEPBDXZ
// FUNCTION: SHH 0x10751140 ?GetTypeInfo@TCinEvent_TriggerFacialSequence@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10751170 ?IsTypeOf@TCinEvent_TriggerFacialSequence@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107511f0 ?GetParentTypeInfo@TCinEvent_TriggerFacialSequence@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10751220 ?GetTypeName@TCinEvent_TriggerFacialSequence@@UAEPBDXZ
// FUNCTION: SHH 0x10751240 ?XML_GetInstName@TCinEvent_TriggerFacialSequence@@UBEPBDXZ
// FUNCTION: SHH 0x10751300 ?GetTypeInfo@TCinEvent_SetFacialMood@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10751330 ?IsTypeOf@TCinEvent_SetFacialMood@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107513b0 ?GetParentTypeInfo@TCinEvent_SetFacialMood@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107513e0 ?GetTypeName@TCinEvent_SetFacialMood@@UAEPBDXZ
// FUNCTION: SHH 0x10751400 ?XML_GetInstName@TCinEvent_SetFacialMood@@UBEPBDXZ

// FUNCTION: SHH 0x10751640 ?Add@?$TArray@UTTextureHintRecord@@@@QAEHABUTTextureHintRecord@@@Z
template int TArray<TTextureHintRecord>::Add(TTextureHintRecord const&);
// FUNCTION: SHH 0x10751e10 ?Expand@?$TArray@UTTextureHintRecord@@@@AAEXH@Z
template void TArray<TTextureHintRecord>::Expand(int);
// FUNCTION: SHH 0x10751eb0 ?MoveToNewBuffer@?$TArray@UTTextureHintRecord@@@@AAEXXZ
template void TArray<TTextureHintRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x10751f90 ?At@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAEAAUTFootstepFrame@TCinEvent_PlayFootStep@@H@Z
template TCinEvent_PlayFootStep::TFootstepFrame& TArray<TCinEvent_PlayFootStep::TFootstepFrame>::At(int);
// FUNCTION: SHH 0x107521c0 ??$XML_ElementList@UTCinMeshRenderLink@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCinMeshRenderLink@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TCinMeshRenderLink>(TXMLPropertyFormatter&, char const*, TArray<TCinMeshRenderLink>&, int);
// FUNCTION: SHH 0x10752350 ??$XML_ElementList@UTCinMeshRenderLink@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCinMeshRenderLink@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCinMeshRenderLink>(TXMLPropertyFormatter&, char const*, TArray<TCinMeshRenderLink>&, int);
// FUNCTION: SHH 0x10752470 ??$XML_ElementList@UTCinMeshRenderLink@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCinMeshRenderLink@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCinMeshRenderLink>(TXMLPropertyFormatter&, char const*, TArray<TCinMeshRenderLink>&, int);
// FUNCTION: SHH 0x10752640 ??$XML_ElementList@UTFootstepFrame@TCinEvent_PlayFootStep@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TCinEvent_PlayFootStep::TFootstepFrame>(TXMLPropertyFormatter&, char const*, TArray<TCinEvent_PlayFootStep::TFootstepFrame>&, int);
// FUNCTION: SHH 0x10752780 ??$XML_ElementList@UTFootstepFrame@TCinEvent_PlayFootStep@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCinEvent_PlayFootStep::TFootstepFrame>(TXMLPropertyFormatter&, char const*, TArray<TCinEvent_PlayFootStep::TFootstepFrame>&, int);
// FUNCTION: SHH 0x10752850 ??$XML_ElementList@UTFootstepFrame@TCinEvent_PlayFootStep@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCinEvent_PlayFootStep::TFootstepFrame>(TXMLPropertyFormatter&, char const*, TArray<TCinEvent_PlayFootStep::TFootstepFrame>&, int);
// FUNCTION: SHH 0x10752be0 ?SetAllocLength@?$TArray@UTTextureHintRecord@@@@QAEXH@Z
template void TArray<TTextureHintRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x10752e20 ?Allocate@?$TArray@UTTextureHintRecord@@@@CAPAUTTextureHintRecord@@H@Z
template TTextureHintRecord* TArray<TTextureHintRecord>::Allocate(int);
// FUNCTION: SHH 0x10752e70 ?SetLength@?$TArray@UTCinMeshRenderLink@@@@QAEXHABUTCinMeshRenderLink@@@Z
template void TArray<TCinMeshRenderLink>::SetLength(int, TCinMeshRenderLink const&);
// FUNCTION: SHH 0x10752fc0 ?SetLength@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAEXHABUTFootstepFrame@TCinEvent_PlayFootStep@@@Z
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::SetLength(int, TCinEvent_PlayFootStep::TFootstepFrame const&);
// FUNCTION: SHH 0x10753260 ?Erase@?$TArray@UTTextureHintRecord@@@@QAEXPAUTTextureHintRecord@@0@Z
template void TArray<TTextureHintRecord>::Erase(TTextureHintRecord*, TTextureHintRecord*);
// FUNCTION: SHH 0x10753370 ?At@?$TArray@UTCinMeshRenderLink@@@@QAEAAUTCinMeshRenderLink@@H@Z
template TCinMeshRenderLink& TArray<TCinMeshRenderLink>::At(int);
// FUNCTION: SHH 0x10753460 ?Add@?$TArray@UTCinMeshRenderLink@@@@QAEHABUTCinMeshRenderLink@@@Z
template int TArray<TCinMeshRenderLink>::Add(TCinMeshRenderLink const&);
// FUNCTION: SHH 0x10753630 ?Erase@?$TArray@UTCinMeshRenderLink@@@@QAEXPAUTCinMeshRenderLink@@0@Z
template void TArray<TCinMeshRenderLink>::Erase(TCinMeshRenderLink*, TCinMeshRenderLink*);
// FUNCTION: SHH 0x10753710 ?SetAllocLength@?$TArray@UTCinMeshRenderLink@@@@QAEXH@Z
template void TArray<TCinMeshRenderLink>::SetAllocLength(int);
// FUNCTION: SHH 0x10753880 ?Expand@?$TArray@UTCinMeshRenderLink@@@@AAEXH@Z
template void TArray<TCinMeshRenderLink>::Expand(int);
// FUNCTION: SHH 0x10753920 ?Add@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAEHABUTFootstepFrame@TCinEvent_PlayFootStep@@@Z
template int TArray<TCinEvent_PlayFootStep::TFootstepFrame>::Add(TCinEvent_PlayFootStep::TFootstepFrame const&);
// FUNCTION: SHH 0x10753a70 ?Erase@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAEXPAUTFootstepFrame@TCinEvent_PlayFootStep@@0@Z
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::Erase(TCinEvent_PlayFootStep::TFootstepFrame*, TCinEvent_PlayFootStep::TFootstepFrame*);
// FUNCTION: SHH 0x10753b70 ?SetAllocLength@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAEXH@Z
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::SetAllocLength(int);
// FUNCTION: SHH 0x10753d90 ?Expand@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@AAEXH@Z
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::Expand(int);
// FUNCTION: SHH 0x10753e30 ?Allocate@?$TArray@UTCinMeshRenderLink@@@@CAPAUTCinMeshRenderLink@@H@Z
template TCinMeshRenderLink* TArray<TCinMeshRenderLink>::Allocate(int);
// FUNCTION: SHH 0x10753e80 ?MoveToNewBuffer@?$TArray@UTCinMeshRenderLink@@@@AAEXXZ
template void TArray<TCinMeshRenderLink>::MoveToNewBuffer();
// FUNCTION: SHH 0x10753fc0 ?Allocate@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@CAPAUTFootstepFrame@TCinEvent_PlayFootStep@@H@Z
template TCinEvent_PlayFootStep::TFootstepFrame* TArray<TCinEvent_PlayFootStep::TFootstepFrame>::Allocate(int);
// FUNCTION: SHH 0x10754010 ?MoveToNewBuffer@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@AAEXXZ
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::MoveToNewBuffer();




// FUNCTION: SHH 0x10750350 ??_GTCinEvent_LinkInstance@@UAEPAXI@Z
// FUNCTION: SHH 0x10750540 ??_ETCinEvent_TriggerHUDMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x107506e0 ??_GTCinEvent_GhostPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x10750840 ??_ETCinEvent_GhostLevelObject@@UAEPAXI@Z
// FUNCTION: SHH 0x107509e0 ??_ETCinEvent_LetterBoxControl@@UAEPAXI@Z
// FUNCTION: SHH 0x10750b40 ??_GTCinEvent_ShowMaterial@@UAEPAXI@Z
// FUNCTION: SHH 0x10750d00 ??_GTCinEvent_TextureSwap@@UAEPAXI@Z
// FUNCTION: SHH 0x10750f00 ??_ETCinEvent_ShowSubMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x107510c0 ??_GTCinEvent_EnableCulling@@UAEPAXI@Z
// FUNCTION: SHH 0x10751260 ??_GTCinEvent_TriggerFacialSequence@@UAEPAXI@Z
// FUNCTION: SHH 0x10751420 ??_GTCinEvent_SetFacialMood@@UAEPAXI@Z
// FUNCTION: SHH 0x107514c0 ??$XML_Attr@E@TXMLPropertyFormatter@@QAE_NPBDAAE@Z
// FUNCTION: SHH 0x107517b0 ??$XML_Attr@G@TXMLPropertyFormatter@@QAE_NPBDAAG@Z
// FUNCTION: SHH 0x10751930 ??$XML_ElementList@UTCinMeshRenderLink@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCinMeshRenderLink@@@@H@Z
// FUNCTION: SHH 0x10751b10 ??$rtti_cast@UICinematicsPlayer@@@@YAPAUICinematicsPlayer@@PAUTRTTI@@@Z
template ICinematicsPlayer* rtti_cast<ICinematicsPlayer>(TRTTI*);
// FUNCTION: SHH 0x10751b80 ??$XML_ElementList@UTFootstepFrame@TCinEvent_PlayFootStep@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@H@Z
// FUNCTION: SHH 0x10751d60 ??$XML_Attr@E@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAE@Z
// FUNCTION: SHH 0x10752080 ??$XML_Attr@G@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAG@Z
// FUNCTION: SHH 0x10752130 ??$GetIntValue@G@@YAXAAGABUTString@@@Z
// FUNCTION: SHH 0x10752a20 ??1TCinMeshRenderLink@@QAE@XZ
// FUNCTION: SHH 0x10752a40 ??$SerializeAttribute@E@TXMLPropNodeLink@@QAEXPBDABE@Z // Needs the original template body or its instantiating caller.
// FUNCTION: SHH 0x107530c0 ??$SerializeAttribute@G@TXMLPropNodeLink@@QAEXPBDABG@Z
// FUNCTION: SHH 0x10753f00 ??$UninitializedCopy@PAUTCinMeshRenderLink@@PAU1@@opt@@YAXPAUTCinMeshRenderLink@@00@Z
// FUNCTION: SHH 0x107540e0 ??$MoveOpt@PAUTCinMeshRenderLink@@PAU1@@detail@opt@@YAXPAUTCinMeshRenderLink@@00U?$IsPODTag@$0A@@01@@Z
