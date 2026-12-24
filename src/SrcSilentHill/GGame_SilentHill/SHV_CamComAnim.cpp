#include "CameraPriorityNames.h"
#include "SHV_CharClassNames.h"
#include "CameraDebugModes.h"
#include <Slayer\standard\TPropertySystem.h>
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComAnim.h"
#include "InstanceManager.h"
#include "GO.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "StdDynArray.hpp"
#include <limits.h>
#include "TXMLPropertyFormatter.hpp"
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "SceneBoneAnimAPI.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "ICameraControl.h"
#include "TInstRenderData.h"
#include "XMLDataLoader.hpp"
#include "./PC/StdMathMatrix_pc.hpp"
// Register the camera animation trigger with the instance manager.
INSTANCE_IMPLEMENT(ITriggerCamComAnim, IEntity) // FUNCTION: SHH 0x10cfbb30 // FUNCTION: SHH 0x10cfbb40 // FUNCTION: SHH 0x10cfbb50 // FUNCTION: SHH 0x10cfbb60 // FUNCTION: SHH 0x10cfbb70
TArray<TString> TCamComAnim::TCameraAnim::s_dAnimationNames;

























// Starts at the beginning of the first animation, without any blending.
TCamComAnim::TCamComAnim() : m_CurrentAnimation(0), m_ElapsedTime(0.0f), m_AnimationTweenTime(0.0f), m_AnimationTotalTweenTime(0.0f), m_CameraTweenTime(0.0f), m_CameraTotalTweenTime(0.0f), m_AnimationMatrix(true), m_LastAnimationMatrix(true), m_bTweenFov(false) // FUNCTION: SHH 0x10cfbbb0
{
}




// Has nothing to release beyond the members.
TCamComAnim::~TCamComAnim() // FUNCTION: SHH 0x10cfbcb0
{
}




// Reads the list of camera animations.
void TCamComAnim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfbd10
{
	f.XML_ElementList("CameraAnimation", m_dAnimations, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}





// Loads every camera animation in the list. A missing or corrupt file only causes a warning; that animation
// then has no effect.
void TCamComAnim::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10cfbd40
{
	TCameraControlComponentBase::Init(pOwner);

	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations[i];


		if (IStandard->base.pIF->Res()->QueryResourceExists(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			animHandle = IStandard->base.pIF->Res()->GetResource(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM);

			IStandard->base.pIF->Res()->Lock(animHandle.m_pResBase, 0);

			if (animHandle.IsPtrValid())
			{
				CamAnim.m_AnimationHandle = animHandle;
			}
			else
			{
				Warning(WARNING_Cinematics, TString("TCamComAnim: Corrupt camera animation file %s", CamAnim.m_AnimationName.GetBufPtr()));
			}
		}
		else
		{
			Warning(WARNING_Cinematics, TString("TCamComAnim: resource \"%s\" doesn't exist.", CamAnim.m_AnimationName.GetBufPtr()));
		}
	}

}

// Loads the animations in the list into memory ahead of time. Missing files are skipped without a warning.
void TCamComAnim::PreCache(ICameraControl* pOwner) // FUNCTION: SHH 0x10cfc0c0
{


	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations.At(i);


		if (IStandard->base.pIF->Res()->QueryResourceExists(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			IStandard->base.pIF->Res()->PreCache(animHandle, CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM);

		}
	}
}

// Turns the view and sets the field of view as the animation says. When it ends, the first one starts again.
void TCamComAnim::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10cfc220
{
	if (m_CurrentAnimation >= m_dAnimations.Length())
		return;

	float Elapsed = TGO::Time_GetModifiedElapsed();
	TCameraAnim& CamAnim = m_dAnimations[m_CurrentAnimation];
	TResource<HavokAnimationAPI::THavokAnimData>& animHandle = CamAnim.m_AnimationHandle;
	if (!animHandle.IsPtrValid())
		return;

	float AnimLength = TAnimationAPI::Anim_GetLength(animHandle);
	m_ElapsedTime += Elapsed * CamAnim.m_TimeScale;
	if (m_ElapsedTime >= AnimLength)
	{
		if (CamAnim.m_pTriggerWhenAnimationIsDone)
			m_pOwner->SendTrigger(CamAnim.m_pTriggerWhenAnimationIsDone, false);

		m_ElapsedTime = 0.0f;
		PlayAnimation(0);
	}

	if (!TAnimationAPI::Anim_GetCameraData(animHandle, m_ElapsedTime, m_AnimationData, 0))
		return;

	{
		TQuat q(m_AnimationData.rotation.x, m_AnimationData.rotation.y, m_AnimationData.rotation.z, m_AnimationData.rotation.w);
		m_AnimationMatrix = MMatrixFromQuat(q);
		m_AnimationMatrix.rl = m_AnimationData.translation;
	}

	m_Fov = ConvertFOV(m_AnimationData.fov);

	if (m_AnimationTweenTime < m_AnimationTotalTweenTime)
	{
		float Scale = m_AnimationTweenTime / m_AnimationTotalTweenTime;
		TCameraUtility::InterpolateCameraMatrix(Scale, m_LastAnimationMatrix, m_AnimationMatrix);
		m_Fov = m_LastFov + (m_Fov - m_LastFov) * Scale;
		m_AnimationTweenTime += Elapsed;
	}

	float interpIn = 1.0f;
	if (m_CameraTweenTime < m_CameraTotalTweenTime)
	{
		interpIn = m_CameraTweenTime / m_CameraTotalTweenTime;
		m_CameraTweenTime += Elapsed;
	}

	TVector Direction = modified.m_foc - modified.m_pos;
	TVector focDirection = (*m_AnimationMatrix.Get_Matrix3()) * Direction;
	modified.m_foc = modified.m_pos + focDirection * interpIn + Direction * (1.0f - interpIn);

	if (m_bTweenFov)
	{
		modified.m_fov = modified.m_fov + (m_Fov - modified.m_fov) * interpIn;
	}
	else
	{
		modified.m_fov = m_Fov;
	}
}


























// Starts the current animation from the beginning and blends the camera into it over half a second.
void TCamComAnim::Trigger() // FUNCTION: SHH 0x10cfc860
{
	ResetVariables();
	m_CameraTweenTime = 0.0f;
	m_CameraTotalTweenTime = 0.5f;
	m_bTweenFov = true;
}






// Starts the current animation from the beginning. The arguments are not used.
void TCamComAnim::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10cfc8a0
{
	ResetVariables();
}



// Goes back to the start of the animation and of the blend into it, and lets the field of view follow the
// animation directly instead of blending.
void TCamComAnim::ResetVariables() // FUNCTION: SHH 0x10cfc8c0
{
	m_ElapsedTime = 0.0f;
	m_CameraTweenTime = 0.0f;
	m_bTweenFov = false;
}





// Adds the name and time of the current animation, and its present offset, field of view and rotation, to the
// debug text.
void TCamComAnim::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cfc900
{
	dStrings.Add(TColorString(g_colorCyan, "    << Anim >>"));
	if (m_CurrentAnimation < m_dAnimations.Length())
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      anim: %s time: %.2f", *m_dAnimations[m_CurrentAnimation].m_AnimationName, m_ElapsedTime)));
	}
	dStrings.Add(TColorString(g_colorWhite, TString("      anim offset: <%.3f %.3f %.3f> fov %.3f", m_AnimationData.translation.x, m_AnimationData.translation.y, m_AnimationData.translation.z, ConvertFOV(m_AnimationData.fov))));
	dStrings.Add(TColorString(g_colorWhite, TString("      anim rotation:  <%.3f %.3f %.3f %.3f>", m_AnimationData.rotation.x, m_AnimationData.rotation.y, m_AnimationData.rotation.z, m_AnimationData.rotation.w)));
}








// Does nothing: this component reacts to no messages.
void TCamComAnim::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10cfcd50
{
	// The original extracts the message ID but defines no handlers here.
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;
}


// Starts the animation with this name. Does nothing if the list does not contain it.
void TCamComAnim::PlayAnimation(const TString& AnimationName) // FUNCTION: SHH 0x10cfcd70
{
	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		if (m_dAnimations[i].m_AnimationName == AnimationName)
		{
			PlayAnimation(i);
			break;
		}
	}
}



// Starts an animation and blends into it from the current one over half a second. Does nothing if it is not
// loaded or holds no camera data. The index is not checked.
void TCamComAnim::PlayAnimation(int Index) // FUNCTION: SHH 0x10cfce10
{
	TCameraAnim& CamAnim = m_dAnimations[Index];
	TResource<HavokAnimationAPI::THavokAnimData>& animHandle = CamAnim.m_AnimationHandle;
	if (!animHandle.IsPtrValid())
		return;


	TCineCameraNode AnimationData;
	if (!TAnimationAPI::Anim_GetCameraData(animHandle, 0.0f, AnimationData, 0))
		return;

	m_LastAnimationMatrix = m_AnimationMatrix;
	m_LastFov = m_Fov;
	m_CurrentAnimation = Index;
	m_AnimationTweenTime = 0.0f;
	m_AnimationTotalTweenTime = 0.5f;


	ResetVariables();
}





// Exposes the list of camera animations to the editor.
void TCamComAnim::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cfcef0
{
	pScriptDef->Prop_AddGrpList_("Camera Animations", m_dAnimations, 256, 0, __FILE__, __LINE__);
}














// Starts at normal speed, without an animation or an object to trigger.
TCamComAnim::TCameraAnim::TCameraAnim() : m_TimeScale(1.0f), m_pTriggerWhenAnimationIsDone(0) // FUNCTION: SHH 0x10cfcf30
{
}




// Reads the file name of the animation and its speed. The object to trigger is not read.
void TCamComAnim::TCameraAnim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfcf80 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("Name", m_AnimationName);
	f.XML_Attr("TimeScale", m_TimeScale);
}



// Exposes the animation, its speed and the object to trigger when it ends. In the editor, the animation is
// chosen from the names listed in the navigation camera's file.
void TCamComAnim::TCameraAnim::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cfcfc0
{
	if (TGO::RunningEditor())
	{
		if (s_dAnimationNames.IsEmpty() || s_dAnimationNames[0] == TString("None"))
		{
			ICameraControl cam;
			TXMLDataLoader::XML_Deserialize("Camera", cam, "navigation", false);
			TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(cam.FindComponent(0x1c));
			if (pCamComAnim)
			{
				const TArray<TCameraAnim>& dAnims = pCamComAnim->GetAnimations();
				for (int i = 0, Count = dAnims.Length(); i < Count; ++i)
				{
					s_dAnimationNames.Add(dAnims[i].m_AnimationName);
				}
			}
		}

		if (s_dAnimationNames.IsEmpty())
		{
			s_dAnimationNames.Add(TString("None"));
		}

		pScriptDef->Prop_AddDynDrpStr("Camera Animation", m_AnimationName, 0, s_dAnimationNames);
	}
	else
	{
		pScriptDef->Prop_AddStr("Camera Animation", m_AnimationName, 0);
	}
	pScriptDef->Prop_AddFlt("Time Scale", m_TimeScale, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddInstPtr("Trigger When Animation Is Done", m_pTriggerWhenAnimationIsDone, 0);
}




















// Starts without a camera, which means the player's camera.
ITriggerCamComAnim::ITriggerCamComAnim() : m_pCamera(0) // FUNCTION: SHH 0x10cfd330
{
}
// Draws a link to the chosen camera and adds the animation names; if "None" is first, adds them on every call.
void ITriggerCamComAnim::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10cfd3c0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	if (m_pCamera)
	{
		dList.Add(new TInstRenderDataLink(this, m_pCamera, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	}
	if (m_dAnimationNames.IsEmpty() || m_dAnimationNames[0] == TString("None"))
	{
		ICameraControl cam;
		TXMLDataLoader::XML_Deserialize("Camera", cam, "navigation", false);
		TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(cam.FindComponent(0x1c));
		if (pCamComAnim)
		{
			const TArray<TCamComAnim::TCameraAnim>& dAnims = pCamComAnim->GetAnimations();
			for (int i = 0, Count = dAnims.Length(); i < Count; ++i)
			{
				m_dAnimationNames.Add(dAnims[i].m_AnimationName);
			}
		}
	}
}













// Exposes the camera to use and the name of the animation. In the editor, the name is chosen from the list that
// SlayEd_QueryDrawInfo() fills.
void ITriggerCamComAnim::Prop_Serialize() // FUNCTION: SHH 0x10cfd830
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	pProp = GetClassScriptDef()->Prop_AddInstPtr("Camera to use", m_pCamera, 0);
	pProp->nSlayEdPropType = 2; // The name of SlayEd property type 2 is unknown.
	pProp->SetHelpText("Leave blank in order to use the player camera.");

	if (TGO::RunningEditor())
	{
		if (m_dAnimationNames.IsEmpty())
		{
			m_dAnimationNames.Add(TString("None"));
		}

		pProp = GetClassScriptDef()->Prop_AddDataDrpStr("Camera Animation", m_AnimationName, 0, m_dAnimationNames);
	}
	else
	{
		pProp = GetClassScriptDef()->Prop_AddStr("Camera Animation", m_AnimationName, 0);
	}
}



// Plays the animation on the primary camera, but only if that is the "Navigation" camera. If another camera was
// chosen in the editor, nothing happens.
void ITriggerCamComAnim::Trigger() // FUNCTION: SHH 0x10cfd970
{
	Parent::Trigger();
	if (m_AnimationName.IsEmpty())
		return;
	if (!m_pCamera)
	{
		ICameraControlManager* pManager = TGO::Interface_MasterCamera();
		ICameraControl* pCamera = pManager->GetPrimaryCamera();
		if (StrCmp("Navigation", pCamera->GetName()) == 0)
		{
			TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(pCamera->FindComponent(0x1c));
			if (pCamComAnim)
			{
				pCamComAnim->PlayAnimation(m_AnimationName);
			}
		}
	}
}




// FUNCTION: SHH 0x10cfe610 ??_EITriggerCamComAnim@@UAEPAXI@Z
// FUNCTION: SHH 0x10d00be0 ?CreateInstance@?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d00d60 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d00d90 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerCamComAnim@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d00f30 ??_G?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10cfe4b0 ??_ETCamComAnim@@UAEPAXI@Z // Body requires reconstruction.


// FUNCTION: SHH 0x10cff5d0 ??1TCameraAnim@TCamComAnim@@QAE@XZ // Body requires reconstruction.
// FUNCTION: SHH 0x10cff5f0 ??1?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAE@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d000d0 ??_G?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEPAXI@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d00110 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // Not emitted by the reconstructed callers.



#include "SHV_CamComAnim.h"
#include "StdRtti.h"

struct TRTTI;

// FUNCTION: SHH 0x10cfeb40 ??$rtti_cast@UTCamComAnim@@@@YAPAUTCamComAnim@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10cfe6b0 ??0?$TArray@UTCameraAnim@TCamComAnim@@@@QAE@XZ

// FUNCTION: SHH 0x10cfe730 ??1?$TArray@UTCameraAnim@TCamComAnim@@@@UAE@XZ

// FUNCTION: SHH 0x10cfe830 ?OnHeapSwitch@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ

// FUNCTION: SHH 0x10cfe870 ?OnHeapReset@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ

// FUNCTION: SHH 0x10cfebb0 ??_E?$TArray@UTCameraAnim@TCamComAnim@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cfebf0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAUTCameraAnim@TCamComAnim@@H@Z

// FUNCTION: SHH 0x10cfece0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QBEABUTCameraAnim@TCamComAnim@@H@Z

// FUNCTION: SHH 0x10d00150 ?SetLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXHABUTCameraAnim@TCamComAnim@@@Z

// FUNCTION: SHH 0x10d002d0 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEHABUTCameraAnim@TCamComAnim@@@Z

// FUNCTION: SHH 0x10d00620 ?Erase@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPAUTCameraAnim@TCamComAnim@@0@Z

// FUNCTION: SHH 0x10d00740 ?SetAllocLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXH@Z

// FUNCTION: SHH 0x10d008e0 ?Expand@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXH@Z

// FUNCTION: SHH 0x10d00980 ?MoveToNewBuffer@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXXZ

// FUNCTION: SHH 0x10d00a40 ?Allocate@?$TArray@UTCameraAnim@TCamComAnim@@@@CAPAUTCameraAnim@TCamComAnim@@H@Z

























// FUNCTION: SHH 0x10cfe940 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z
// FUNCTION: SHH 0x10cfedd0 ??$Destroy@PAUTCameraAnim@TCamComAnim@@@opt@@YAXPAUTCameraAnim@TCamComAnim@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cfee30 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cfefc0 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cff0e0 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10cff2b0 ??$Prop_AddGrpList__@UTCameraAnim@TCamComAnim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@FG0H@Z
// FUNCTION: SHH 0x10cff610 ?GetTypeInfo@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE?AUTTypeInfoPrim@@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff640 ?IsTypeOf@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE_NUTTypeInfoPrim@@@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff6c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE?AUTTypeInfoPrim@@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff6f0 ?GetTypeName@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEPBDXZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff710 ?NewProperty@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAUTProperty@@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff7f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAXQAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff820 ?GetValue@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAUTCameraAnim@TCamComAnim@@QAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff8c0 ?SetValue@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEXPAXABQAUTCameraAnim@TCamComAnim@@F@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cff9e0 ?SerializeList@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXAAUTArchive@@PAX1@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffb10 ?SerializeItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXAAUTArchive@@PAX1F@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffb70 ?ConstrainItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXPAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffbb0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffc60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffd20 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffd60 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffda0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffe00 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cffe80 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cfff30 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTCameraAnim@TCamComAnim@@@@QAX@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10cfff90 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTCameraAnim@TCamComAnim@@QAXF@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d00050 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d00540 ?Remove@?$TArray@UTCameraAnim@TCamComAnim@@@@QAE_NH@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d005b0 ??$rtti_cast@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@@@YAPAU?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@PAUTRTTI@@@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d00a90 ??$Move@PAUTCameraAnim@TCamComAnim@@PAU12@@opt@@YAXPAUTCameraAnim@TCamComAnim@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d00b20 ??$placement_new@UTCameraAnim@TCamComAnim@@U12@@@YAPAUTCameraAnim@TCamComAnim@@PAXABU01@@Z // Awaiting the owning inline or template body.

// FUNCTION: SHH 0x10cfda40 static ValidateName
