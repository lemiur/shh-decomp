#ifndef CINEVENTS_H
#define CINEVENTS_H

#include "CinEventManager.h"
#include "IStreamedCinematicManager.h"
#include "StdMathMatrix.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXEventMapper.h"

struct IObject;
struct IStreamedCinematicManager;
struct TCinMeshRenderLink;
struct TFXHandle;
struct TFileName;
struct TFootstepManager;
struct TRndTexture;
struct TTypeInfoPrim;
struct TXMLPropertyFormatter;

// The name of this declaration macro is reconstructed.
#define CINEVENT_XML_NAME(Name) \
	virtual const char* XML_GetInstName() const { return XML_GetName(); } \
	static const char* XML_GetName() { return "CinEvent_" #Name; }








struct TCinEvent_LoadMesh : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_LoadMesh, TCinEventNode)
	CINEVENT_XML_NAME(LoadMesh)

	TCinEvent_LoadMesh() : m_startGhosted(false), m_startAnimGhosted(false), m_endGhosted(true), m_disableFromStreaming(false) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	virtual void PreCache(IStreamedCinematicManager* pCine);
private:
	bool m_startGhosted;
	bool m_startAnimGhosted;
	bool m_endGhosted;
	bool m_disableFromStreaming;
	TString m_meshName;
	TString m_meshPath;
	TString m_subMesh;
	TString m_textureSuffix;
	TString m_className;
	TString m_DialogueId;
	TArray<TCinMeshRenderLink> m_renderLinks;
};




struct TCinEvent_LinkInstance : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_LinkInstance, TCinEventNode)
	CINEVENT_XML_NAME(LinkInstance)
	TCinEvent_LinkInstance();
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
private:
	TString m_meshName;
	TString m_instanceName;
	bool m_endGhosted;
	bool m_setPositionAtStartup;
	bool m_setPositionAtExit;
	bool m_bRestoreOriginalPosition;
	TMatrix4 m_originalPosition;
	TString m_DialogueId;
	float m_renderBoundOffsetY;
};





struct TCinEvent_LoadFX : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_LoadFX, TCinEventNode)
	CINEVENT_XML_NAME(LoadFX)

	TCinEvent_LoadFX() : m_offset(0.0f, 0.0f, 0.0f), m_rotation(0.0f, 0.0f, 0.0f), m_autoUntrigger(true), m_pFX(0) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	virtual void PreCache(IStreamedCinematicManager* pCine);
private:
	TString m_meshName;
	TIDString m_fxID;
	TString m_refID;
	TIDString m_attachmentName;
	TVector m_offset;
	TVector m_rotation;
	bool m_autoUntrigger;
	TFXHandle* m_pFX;
};






struct TCinEvent_ControlWeapon : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_ControlWeapon, TCinEventNode)
	CINEVENT_XML_NAME(ControlWeapon)

	TCinEvent_ControlWeapon() {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine);
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
private:
	TString m_meshName;
	TString m_ownerName;
};









struct TCinEvent_TickEvent : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_TickEvent, TCinEventNode)

	TCinEvent_TickEvent() : m_tick(0) {}
	virtual void FrameTick(int tick, IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager*) = 0;
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	int GetTick() const;
protected:
	int m_tick;
};






struct TCinEvent_GhostObject : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_GhostObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(GhostObject)

	TCinEvent_GhostObject() : m_hide(false) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	bool m_hide;
	TString m_meshName;
};




struct TCinEvent_HideMaterial : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_HideMaterial, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(HideMaterial)

	TCinEvent_HideMaterial() : m_hide(false) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	bool m_hide;
	TString m_meshName;
	TString m_materialName;
};






struct TCinEvent_PlaySound : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_PlaySound, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(PlaySound)

	TCinEvent_PlaySound() : m_volume(80.0f), m_pitch(1.0f), m_range(1000.0f) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	float m_volume;
	float m_pitch;
	float m_range;
	TString m_soundFile;
	GSound mSound;
};





struct TCinEvent_PlayFootStep : public TCinEventNode
{
	RTTI_DECLARE_NO_ID(TCinEvent_PlayFootStep, TCinEventNode)
	CINEVENT_XML_NAME(PlayFootStep)


	TCinEvent_PlayFootStep() : m_pObject(0), m_pFootstepManager(0), m_volume(80.0f), m_pitchVariation(0.0f), m_range(1000.0f), m_bCreatedFootstepManager(false) {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void FrameTick(int tick, IStreamedCinematicManager* pCine);
	virtual ~TCinEvent_PlayFootStep();
	struct TFootstepFrame
	{
		void XML_Serialize(TXMLPropertyFormatter& f);
		int m_frameNumber;
	};
private:
	IObject* m_pObject;
	TFootstepManager* m_pFootstepManager;
	float m_volume;
	float m_pitchVariation;
	float m_range;
	TString m_type;
	TString m_option;
	TString m_loopID;
	TIDString m_boneName;
	TString m_linkedMeshName;
	bool m_bCreatedFootstepManager;
	TArray<TCinEvent_PlayFootStep::TFootstepFrame> m_dFrames;
};




struct TCinEvent_TriggerFX : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TriggerFX, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerFX)

	TCinEvent_TriggerFX() {}
	virtual void Init(IStreamedCinematicManager* pCine);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	TString m_meshName;
	TString m_refID;
	TString m_eventName;
	EParticleEventMsg m_event;
};




struct TCinEvent_TriggerIObject : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TriggerIObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerIObject)
	TCinEvent_TriggerIObject() : m_id(0), m_bTrigger(true) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
private:
	int m_id;
	bool m_bTrigger;
};








struct TCinEvent_TriggerHUDMesh : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TriggerHUDMesh, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerHUDMesh)
	TCinEvent_TriggerHUDMesh();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
	bool m_IsOn;
	TString m_SequenceName;
};










struct TCinEvent_GhostPlayer : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_GhostPlayer, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(GhostPlayer)
	bool m_GhostPlayer;
	TCinEvent_GhostPlayer();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
};











struct TCinEvent_GhostLevelObject : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_GhostLevelObject, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(GhostLevelObject)
private:
	bool m_GhostObject;
	bool m_EndGhosted;
	TIDString m_ObjectName;
public:
	TCinEvent_GhostLevelObject();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine);
};











struct TCinEvent_LetterBoxControl : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_LetterBoxControl, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(LetterBoxControl)
	bool m_Enable;
	float m_Time;
	TCinEvent_LetterBoxControl();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
};










struct TCinEvent_ShowMaterial : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_ShowMaterial, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(ShowMaterial)
	bool m_ShowMaterial;
	TIDString m_MaterialName;
	TIDString m_ObjectName;
	TCinEvent_ShowMaterial();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
	virtual void PreCache(IStreamedCinematicManager* pCine);
};











struct TCinEvent_TextureSwap : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TextureSwap, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TextureSwap)
	TString m_TextureName;
	TIDString m_ObjectName;
	TIDString m_meshName;
	TIDString m_materialName;
	unsigned short m_TextureNdx;
	unsigned short m_MaterialNdx;
	unsigned short m_MeshNdx;
	TResource<TRndTexture> m_TextureHandle;
	TCinEvent_TextureSwap();
	virtual void Init(IStreamedCinematicManager* pManager);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* cine);
	virtual void PreCache(IStreamedCinematicManager* pCine);
};











struct TCinEvent_ShowSubMesh : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_ShowSubMesh, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(ShowSubMesh)
	bool m_ShowSubMesh;
	TIDString m_SubMeshName;
	TIDString m_ObjectName;
	TCinEvent_ShowSubMesh();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
};











struct TCinEvent_EnableCulling : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_EnableCulling, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(EnableCulling)
	bool m_EnableCulling;
	TIDString m_ObjectName;
	TCinEvent_EnableCulling();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
};





struct TCinEvent_TriggerFacialSequence : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TriggerFacialSequence, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerFacialSequence)
	TString m_strInstanceName;
	TString m_strFacialSequence;
	unsigned char m_iSpeed;
	TCinEvent_TriggerFacialSequence();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
};





struct TCinEvent_SetFacialMood : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_SetFacialMood, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(SetFacialMood)
	TString m_strInstanceName;
	TString m_strFacialMood;
	TCinEvent_SetFacialMood();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* pCine);
};




struct TCinEvent_TriggerDepthOfField : public TCinEvent_TickEvent
{
	RTTI_DECLARE_NO_ID(TCinEvent_TriggerDepthOfField, TCinEvent_TickEvent)
	CINEVENT_XML_NAME(TriggerDepthOfField)
	float m_Near;
	float m_FocusPoint;
	float m_Far;
	float m_Power;
	float m_rampTime;
	bool m_bEnable;









	TCinEvent_TriggerDepthOfField() : m_Near(1.0f), m_FocusPoint(20.0f), m_Far(1500.0f), m_Power(0.0f), m_rampTime(0.0f), m_bEnable(true) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Trigger(IStreamedCinematicManager* );
};

#undef CINEVENT_XML_NAME

#endif
