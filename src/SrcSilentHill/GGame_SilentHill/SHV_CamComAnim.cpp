#include <Slayer\standard\TPropertySystem.h>
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComAnim.h"
#include "InstanceManager.h"
#include "GO.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "StdDynArray.hpp"
#include <limits.h>
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"






// Register the camera animation trigger with the instance manager.
INSTANCE_IMPLEMENT(ITriggerCamComAnim, IEntity) // FUNCTION: SHH 0x10cfbb30 // FUNCTION: SHH 0x10cfbb40 // FUNCTION: SHH 0x10cfbb50 // FUNCTION: SHH 0x10cfbb60 // FUNCTION: SHH 0x10cfbb70



























TCamComAnim::TCamComAnim() : m_CurrentAnimation(0), m_ElapsedTime(0.0f), m_AnimationTweenTime(0.0f), m_AnimationTotalTweenTime(0.0f), m_CameraTweenTime(0.0f), m_CameraTotalTweenTime(0.0f), m_AnimationMatrix(true), m_LastAnimationMatrix(true), m_bTweenFov(false) // FUNCTION: SHH 0x10cfbbb0
{
}





TCamComAnim::~TCamComAnim() // FUNCTION: SHH 0x10cfbcb0
{
}





void TCamComAnim::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10cfbd10 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_ElementList("CameraAnimation", m_dAnimations, INT_MAX);
}








void TCamComAnim::Init(ICameraControl* pOwner) // STUB: SHH 0x10cfbd40 // File-name construction and the warning path use different temporary lifetimes.
{
	TCameraControlComponentBase::Init(pOwner);

	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations.At(i);


		if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(CamAnim.m_AnimationName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			animHandle = IStandard->base.pIF->Res()->GetResource(TFileName(CamAnim.m_AnimationName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM);

			IStandard->base.pIF->Res()->Lock(animHandle.GetResourceBase(), 0);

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


void TCamComAnim::PreCache(ICameraControl* pOwner) // STUB: SHH 0x10cfc0c0 // The file-name overload and query temporary still expand differently.
{


	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations.At(i);


		if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(CamAnim.m_AnimationName, LOWERCASE), RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			animHandle = IStandard->base.pIF->Res()->PreCache( // The original discards the precached handle.
				TIDString(TFileName(CamAnim.m_AnimationName, LOWERCASE).GetFile(REMOVE_EXT)), RESOURCETYPE_SKELETON_ANIM, 0);
		}
	}
}


// STUB: SHH 0x10cfc220 ?ModifyCameraData@TCamComAnim@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.
























































































void TCamComAnim::Trigger() // FUNCTION: SHH 0x10cfc860
{
	ResetVariables();
	m_CameraTweenTime = 0.0f;
	m_CameraTotalTweenTime = 0.5f;
	m_bTweenFov = true;
}







void TCamComAnim::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10cfc8a0
{
	ResetVariables();
}





void TCamComAnim::ResetVariables() // FUNCTION: SHH 0x10cfc8c0
{
	m_ElapsedTime = 0.0f;
	m_CameraTweenTime = 0.0f;
	m_bTweenFov = false;
}







// STUB: SHH 0x10cfc900 ?GetDebugStrings@TCamComAnim@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.



















void TCamComAnim::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10cfcd50
{
	// The original extracts the message ID but defines no handlers here.
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;
}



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






void TCamComAnim::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cfcef0
{
	pScriptDef->Prop_AddGrpList_("Camera Animations", m_dAnimations, 256, 0, __FILE__, __LINE__);
}















TCamComAnim::TCameraAnim::TCameraAnim() : m_TimeScale(1.0f), m_pTriggerWhenAnimationIsDone(0) // FUNCTION: SHH 0x10cfcf30
{
}





void TCamComAnim::TCameraAnim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfcf80 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Attr("Name", m_AnimationName);
	f.XML_Attr("TimeScale", m_TimeScale);
}





// STUB: SHH 0x10cfcfc0 ?Prop_Serialize@TCameraAnim@TCamComAnim@@QAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.






















































ITriggerCamComAnim::ITriggerCamComAnim() : m_pCamera(0) // FUNCTION: SHH 0x10cfd330
{
}

// STUB: SHH 0x10cfd3c0 ?SlayEd_QueryDrawInfo@ITriggerCamComAnim@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z // Needs ICameraControl and TCamComAnim for the editor list. // Not emitted by the reconstructed callers.





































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





// STUB: SHH 0x10cfd970 ?Trigger@ITriggerCamComAnim@@UAEXXZ // Needs ICameraControl and TCamComAnim. // Retail body needs reconstruction.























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
#include "StdRTTI.h"

struct TRTTI;

// FUNCTION: SHH 0x10cfeb40 ??$rtti_cast@UTCamComAnim@@@@YAPAUTCamComAnim@@PAUTRTTI@@@Z
template TCamComAnim* rtti_cast<TCamComAnim>(TRTTI*);

// FUNCTION: SHH 0x10cfe6b0 ??0?$TArray@UTCameraAnim@TCamComAnim@@@@QAE@XZ
template TArray<TCamComAnim::TCameraAnim>::TArray();
// FUNCTION: SHH 0x10cfe730 ??1?$TArray@UTCameraAnim@TCamComAnim@@@@UAE@XZ
template TArray<TCamComAnim::TCameraAnim>::~TArray();
// FUNCTION: SHH 0x10cfe830 ?OnHeapSwitch@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ
template void TArray<TCamComAnim::TCameraAnim>::OnHeapSwitch();
// FUNCTION: SHH 0x10cfe870 ?OnHeapReset@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ
template void TArray<TCamComAnim::TCameraAnim>::OnHeapReset();
// FUNCTION: SHH 0x10cfebb0 ??_E?$TArray@UTCameraAnim@TCamComAnim@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cfebf0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAUTCameraAnim@TCamComAnim@@H@Z
template TCamComAnim::TCameraAnim& TArray<TCamComAnim::TCameraAnim>::At(int);
// FUNCTION: SHH 0x10cfece0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QBEABUTCameraAnim@TCamComAnim@@H@Z
template TCamComAnim::TCameraAnim const& TArray<TCamComAnim::TCameraAnim>::At(int) const;
// FUNCTION: SHH 0x10d00150 ?SetLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXHABUTCameraAnim@TCamComAnim@@@Z
template void TArray<TCamComAnim::TCameraAnim>::SetLength(int, TCamComAnim::TCameraAnim const&);
// FUNCTION: SHH 0x10d002d0 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEHABUTCameraAnim@TCamComAnim@@@Z
template int TArray<TCamComAnim::TCameraAnim>::Add(TCamComAnim::TCameraAnim const&);
// FUNCTION: SHH 0x10d00620 ?Erase@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPAUTCameraAnim@TCamComAnim@@0@Z
template void TArray<TCamComAnim::TCameraAnim>::Erase(TCamComAnim::TCameraAnim*, TCamComAnim::TCameraAnim*);
// FUNCTION: SHH 0x10d00740 ?SetAllocLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXH@Z
template void TArray<TCamComAnim::TCameraAnim>::SetAllocLength(int);
// FUNCTION: SHH 0x10d008e0 ?Expand@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXH@Z
template void TArray<TCamComAnim::TCameraAnim>::Expand(int);
// FUNCTION: SHH 0x10d00980 ?MoveToNewBuffer@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXXZ
template void TArray<TCamComAnim::TCameraAnim>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d00a40 ?Allocate@?$TArray@UTCameraAnim@TCamComAnim@@@@CAPAUTCameraAnim@TCamComAnim@@H@Z
template TCamComAnim::TCameraAnim* TArray<TCamComAnim::TCameraAnim>::Allocate(int);
























// STUB: SHH 0x10cfe940 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // XML helper locals, stack layout or inline boundaries differ from retail.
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
