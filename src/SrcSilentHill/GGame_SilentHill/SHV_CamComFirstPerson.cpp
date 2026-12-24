#include "RenderAPI.h"
#include "CameraPriorityNames.h"
#include "SHV_CharClassNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComFirstPerson.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
#include "GO.h"
#include "ICharacter.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "SHV_IAlex.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "Geometry/rndModel.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"

// Turns the player and the view towards what he is looking at: the target of his head tracking, else the spot
// his lit flashlight points at, else a point 300 units ahead of the current camera. Pitch is limited to 67.5
// degrees.
void TSHVCamComFirstPerson::ResetVariables() // FUNCTION: SHH 0x10edce60
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());





	ASSERT(pPlayer);
	IObject* pTarget = pPlayer->m_headtrackmgr.GetTargetSelector().GetTarget();
	TMatrix4 invPlayerMtx;
	Matrix4Inverse(&invPlayerMtx, &pPlayer->Mtx_GetWorld());
	invPlayerMtx.rl = TVector::ZERO;
	TVector vDir;
	if (pTarget)
	{
		vDir = pTarget->Mtx_GetWorld().rl - TGO::GetEyeLocation(pPlayer);
	}
	else
	{
		IAlex* pAlex = rtti_cast<IAlex>(pPlayer);
		if (pAlex && TFlashlight::m_bOn)
		{
			vDir = pAlex->m_LightFlashlight.GetCurrentTargetMat().GetTranslation() - TGO::GetEyeLocation(pAlex);
		}
		else
		{
			TMatrix4 camMtx(TGO::GetCamera()->Mtx_GetWorld());
			vDir = (camMtx.rz * 300.0f + camMtx.rl) - TGO::GetEyeLocation(pPlayer);
		}
	}
	vDir = invPlayerMtx * vDir;
	vDir.Normalize();
	m_localPitch = MASin(vDir.y);
	float fYaw = MATan(vDir.z, vDir.x);
	TMatrix3 mRot;
	Matrix3Construct(mRot, 0.0f, fYaw, 0.0f);
	TMatrix4 mPlayer;
	mPlayer.rl = pPlayer->Mtx_GetWorld().rl;
	Matrix3Mul(mPlayer.Get_Matrix3(), pPlayer->Mtx_GetWorld().Get_Matrix3(), &mRot);
	pPlayer->Mtx_SetWorld(mPlayer, true);
	m_localPitch = MClamp(m_localPitch, -1.17809725f, 1.17809725f);
	m_bFadingOut = true;
}








// Starts looking straight ahead, with the player visible and both fade distances at 0.
TSHVCamComFirstPerson::TSHVCamComFirstPerson() : m_pFadedPickup(0), m_localYaw(0.0f), m_localPitch(0.0f), m_fadeInDistanceSquared(0.0f), m_fadeOutDistanceSquared(0.0f), m_bFadingIn(false), m_bFadingOut(false), m_bFadedOut(false) // FUNCTION: SHH 0x10edd330
{
}

// Nothing to release beyond the members. It does not make a hidden player visible again.
TSHVCamComFirstPerson::~TSHVCamComFirstPerson() // FUNCTION: SHH 0x10edd3b0
{
}

// Reads or writes the fade distances. They have no effect: ModifyCameraData hides the player at any distance.
void TSHVCamComFirstPerson::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10edd3d0
{
	f.XML_Attr("FadeInDistance", m_fadeInDistanceSquared);
	f.XML_Attr("FadeOutDistance", m_fadeOutDistanceSquared);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Squares both fade distances, so that they can be compared with squared lengths.
void TSHVCamComFirstPerson::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10edd410
{
	m_fadeInDistanceSquared *= m_fadeInDistanceSquared;
	m_fadeOutDistanceSquared *= m_fadeOutDistanceSquared;
	Parent::Init(pOwner);
}
// Views from the player's eyes; input turns him and pitches the view. Hides him except during cinematics.
void TSHVCamComFirstPerson::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10edd470
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	modified.m_pos = TGO::GetEyeLocation(pPlayer);
	bool bPitchChanged = false;
	if (MAbs(input.m_rotInput.y) > 0.2f || (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
	{
		float fRate = 0.0f;
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			static float s_fMousePitchSensitivity = 22.5f; fRate = MAbs(input.m_rotInput.y * s_fMousePitchSensitivity * modified.m_elapsed);
		}
		else
		{
			fRate = input.m_rotInput.y * input.m_rotInput.y * 1.5f * modified.m_elapsed;
		}
		if (IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert)
		{
			fRate *= -1.0f;
		}
		if (input.m_rotInput.y > 0.0f)
		{
			m_localPitch = TCameraTools::AddRate(m_localPitch, 5.0f, fRate);
			bPitchChanged = true;
		}
		else if (input.m_rotInput.y < 0.0f)
		{
			m_localPitch = TCameraTools::AddRate(m_localPitch, -5.0f, fRate);
			bPitchChanged = true;
		}
	}

	if (MAbs(input.m_rotInput.x) > 0.1f || (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
	{
		float fRate = 0.0f;
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			static float s_fMouseYawSensitivity = 40.0f; fRate = MAbs(input.m_rotInput.x * s_fMouseYawSensitivity * modified.m_elapsed);
		}
		else
		{
			fRate = input.m_rotInput.x * input.m_rotInput.x * 1.5f * modified.m_elapsed;
		}
		float fDeltaYaw = 0.0f;
		if (input.m_rotInput.x > 0.0f)
		{
			fDeltaYaw = TCameraTools::AddRate(0.0f, 5.0f, fRate);
		}
		else if (input.m_rotInput.x < 0.0f)
		{
			fDeltaYaw = TCameraTools::AddRate(0.0f, -5.0f, fRate);
		}
		TMatrix3 mRot;
		Matrix3Construct(mRot, 0.0f, fDeltaYaw, 0.0f);
		TMatrix4 mPlayer;
		mPlayer.rl = pPlayer->Mtx_GetWorld().rl;
		Matrix3Mul(mPlayer.Get_Matrix3(), pPlayer->Mtx_GetWorld().Get_Matrix3(), &mRot);
		pPlayer->Mtx_SetWorld(mPlayer, true);
	}

	if (bPitchChanged)
	{
		m_localPitch = MClamp(m_localPitch, -1.17809725f, 1.17809725f);
	}

	float fCos = MAbs(cosf(m_localPitch));
	float fSin = sinf(m_localPitch);
	TVector vLook(0.0f, fSin, fCos * 1.0f);
	vLook = *pPlayer->Mtx_GetWorld().Get_Matrix3() * vLook;
	modified.m_foc = modified.m_pos + vLook;

	if (m_bFadingOut)
	{
		TVector vDiff = TGO::GetCamera()->Mtx_GetWorld().rl - pPlayer->Mtx_GetWorld().rl;
		vDiff.y = 0.0f;
		if (vDiff.LengthSquared() < m_fadeOutDistanceSquared)
		{
			m_bFadingOut = false;
			FadePlayer(true);
		}
	}

	if (m_bFadingIn)
	{
		TVector vDiff = TGO::GetCamera()->Mtx_GetWorld().rl - pPlayer->Mtx_GetWorld().rl;
		vDiff.y = 0.0f;
		if (vDiff.LengthSquared() >= m_fadeInDistanceSquared)
		{
			m_bFadingIn = false;
			FadePlayer(false);
		}
	}

	if (pPlayer->PlayingCinematic())
	{
		FadePlayer(false);
	}
	else
	{
		FadePlayer(true);
	}
}













// Nothing to load ahead of time.
void TSHVCamComFirstPerson::PreCache(ICameraControl* pOwner) // FUNCTION: SHH 0x10eddde0
{
}

// Adds no settings of its own to the editor.
void TSHVCamComFirstPerson::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10edddf0
{
	Parent::Prop_Serialize(pScriptDef);
}
// Adds the pitch and yaw in radians to the debug text. The yaw is always 0, since the player turns instead.
void TSHVCamComFirstPerson::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10edde10
{
	Parent::GetDebugStrings(dStrings);
	dStrings.Add(TColorString(g_colorRed, TString("pitch = %f yaw = %f", m_localPitch, m_localYaw)));
}
void TSHVCamComFirstPerson::Trigger() // FUNCTION: SHH 0x10eddf20
{
	ResetVariables();
}

// Asks for the player to be shown again. ModifyCameraData still hides him, so BlendFinal has to show him.
void TSHVCamComFirstPerson::UnTrigger() // FUNCTION: SHH 0x10eddf40
{
	m_bFadingIn = true;
}

// Ignores all messages.
void TSHVCamComFirstPerson::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10eddf60
{
}

// Turns the player and the view towards his current point of interest again. The reset time is ignored.
void TSHVCamComFirstPerson::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10eddf70
{
	ResetVariables();
}


// Shows the player again once the blend to another camera is complete.
void TSHVCamComFirstPerson::BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10eddf90
{
	if (!BlendingIn)
	{
		FadePlayer(false);
	}
}
// Hides (true) or shows (false) the player and the item in his hand at once, without a fade.
void TSHVCamComFirstPerson::FadePlayer(bool bFadeOut) // FUNCTION: SHH 0x10eddfb0
{
	if (m_bFadedOut && !bFadeOut)
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer)
		{
			pPlayer->m_pMesh->m_pModel->SetVisibilityForNormalCameras(true);
			if (m_pFadedPickup)
			{
				m_pFadedPickup->m_pMesh->m_pModel->SetVisibilityForNormalCameras(true);
				m_pFadedPickup = 0;
			}
		}
		m_bFadedOut = false;
	}
	else if (!m_bFadedOut && bFadeOut)
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer)
		{
			pPlayer->m_pMesh->m_pModel->SetVisibilityForNormalCameras(false);
			TCharacterInventory* pInv = pPlayer->Inventory();
			if (pInv)
			{
				IPickup* pHeld = pInv->HeldItem();
				if (pHeld)
				{
					pHeld->m_pMesh->m_pModel->SetVisibilityForNormalCameras(false);
					m_pFadedPickup = pHeld;
				}
			}
		}
		m_bFadedOut = true;
	}
}









































// FUNCTION: SHH 0x10ede870 ??_ETSHVCamComFirstPerson@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10ede110 static ValidateName
