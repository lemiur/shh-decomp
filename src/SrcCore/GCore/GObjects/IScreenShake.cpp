#include "XMLHeader.h"
#include "IScreenShake.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "StdMem_Track.h"
#include "GO.h"
#include "ICameraControl.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../TGCoreInterface.h"
#include "IStreamedCinematicManager.h"
#include "TKeyframe.h"
#include "CameraTools.h"
#include "TInstRenderData.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
enum { MANAGERFLAG_UNK2000 = 0x2000, MANAGERFLAG_UNK80000 = 0x80000 };


























bool IScreenShake::m_globalEnable = true;

INSTANCE_IMPLEMENT(IScreenShake, IEntity) // FUNCTION: SHH 0x104ab1f0 // FUNCTION: SHH 0x104ab200 // FUNCTION: SHH 0x104ab210 // FUNCTION: SHH 0x104ab220 // FUNCTION: SHH 0x104ab230
// Turns the camera movement of all screen shakes on or off.
void IScreenShake::SetGlobalEnable(bool status) // FUNCTION: SHH 0x104ab270
{
	m_globalEnable = status;
}
// Starts as a 3 second shake with rumble, felt within 10 feet, that fades out over 1.5 seconds more.
IScreenShake::IScreenShake() // FUNCTION: SHH 0x104ab280
{








	m_maxDist = 240.0f;
	m_minDist = 42.0f;
	m_usePerlin = true;
	m_pPerlin1D = 0;
	m_perlinSpec.m_scale = 10.0f;
	m_perlinSpec.m_iterations = 1;
	m_perlinSpec.m_beta = 2.0f;
	m_perlinSpec.m_alpha = 2.0f;
	managerFlags |= MANAGERFLAG_UNK2000 | MANAGERFLAG_UNK80000;
	m_fRadius = 10.0f;
	m_fMagnitude = 8.0f;
	m_fRollSeverity = 0.06f;
	m_bUseDirectionBias = false;
	m_directionBias.Set(0.0f, 0.0f, 0.0f);
	m_directionMagnitude.Set(1.0f, 1.0f, 1.0f);
	m_directionBiasRotation.Identity();
	m_fDuration = 3.0f;
	m_fFallOff = 1.5f;
	m_soundVolumeScale = 1.0f;
	m_fRate = 0.05f;
	m_bPlaying = false;
	m_fTick = 0.0f;
	m_fRateTick = 0.0f;
	m_fPlayRateTick = 0.0f;
	m_fPlayMagnitude = 0.0f;
	m_fRadiusSquared = 0.0f;
	m_bSpawnedDynamically = false;
	m_bRumble = true;
	m_bDisableShake = false;
	Sleep_Allow(false);
}
// Frees the noise generator.
IScreenShake::~IScreenShake() // FUNCTION: SHH 0x104ab530
{
	delete m_pPerlin1D;
}
// Sets up the sound and, unless plain random movement is chosen, the noise generator.
bool IScreenShake::Init() // FUNCTION: SHH 0x104ab5e0
{
	if (!IEntity::Init())
		return false;

	if (m_usePerlin)
	{
		m_pPerlin1D = new TPerlinNoise(1);
		m_pPerlin1D->m_noiseSpec = m_perlinSpec;
	}




	mSound.Init();
	mSound.LinkToObject(GetID());

	return true;
}
// Exposes the shake settings along with those shared by all objects.
void IScreenShake::Prop_Serialize() // FUNCTION: SHH 0x104ab6e0
{
	IEntity::Prop_Serialize();
	Prop_Serialize(GetClassScriptDef());

}
// Adds the noise, distance, strength, timing, sound and rumble settings to a script definition.
void IScreenShake::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x104ab710
{
	pDef->Prop_AddBool("Perlin Noise?(Otherwise Random)", m_usePerlin, 0);
	pDef->Prop_AddDrp("Noise Type", m_perlinSpec.m_noiseType, 0, noiseTypeList, 3);
	pDef->Prop_AddInt("Octaves (Iterations)", m_perlinSpec.m_iterations, 0, 1, 8)->SetHelpText("Higher Number here means more complexity/iterations. High complexities may result in slower performance!");
	pDef->Prop_AddFlt("Smoothing Multiplier", m_perlinSpec.m_alpha, 0, 1.0f, 5.0f)->SetHelpText("1 = Stronger Hi Freq. Influence, 3 = Stronger Lo Freq. Influence");
	pDef->Prop_AddFlt("Frequency Multiplier", m_perlinSpec.m_beta, 0, 1.0f, 5.0f)->SetHelpText("1 = No Freq. Scale Per Iteration, 3 = 3x Freq. Per Iteration");
	pDef->Prop_AddFlt("Scale", m_perlinSpec.m_scale, 0, -10000.0f, 10000.0f);
	pDef->Prop_AddFlt("Y Aspect Ratio", m_perlinSpec.m_yAspectRatio, 0, -50.0f, 50.0f);
	pDef->Prop_AddFlt("Low Threshold", m_perlinSpec.m_threshLow, 0, 0.0f, 100.0f);
	pDef->Prop_AddFlt("High Threshold", m_perlinSpec.m_threshHigh, 0, 0.001f, 100.0f);
	pDef->Prop_AddFlt("(Max) Distance before Zero Strength (in)", m_maxDist, 0, 0.0f, 100000.0f)->SetHelpText("A radius of 0.0 will cause the screen to shake from any distance.")->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("(Min) Distance at Full Strength (in)", m_minDist, 0, 0.0f, 100000.0f)->SetHelpText("A radius of 0.0 will cause the screen to shake from any distance.")->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Radius (ft)", m_fRadius, 0, 0.0f, 100000.0f)->SetHelpText("A radius of 0.0 will cause the screen to shake from any distance.")->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Magnitude (in)", m_fMagnitude, 0, 0.0f, 100.0f);
	pDef->Prop_AddFlt("Roll Severity", m_fRollSeverity, 0, 0.0f, 1.0f)->SetHelpText("How much to 'roll' the camera during the shake. 0.0f = none.");
	pDef->Prop_AddFlt("Duration (sec)", m_fDuration, 0, 0.0f, 100.0f);
	pDef->Prop_AddFlt("Fall off (sec)", m_fFallOff, 0, 0.0f, 10.0f);
	pDef->Prop_AddFlt("Rate (sec)", m_fRate, 0, 0.0f, 1.0f);
	pDef->Prop_AddGrp_("Sound", mSound, 0, __FILE__, __LINE__);
	pDef->Prop_AddFlt("Sound Volume Scale", m_soundVolumeScale, 0, 0.0f, 1.0f);
	pDef->Prop_AddBool("Rumble?", m_bRumble, 0);
	pDef->Prop_AddBool("Disable Shaking", m_bDisableShake, 0)->SetHelpText("Setting this to true will prevent the screen from shaking.  Use this in combination with Rumble to cause vibration with no screen shaking");
}
// Starts the shake from the beginning, with its sound, rumble and effect on the camera.
void IScreenShake::Trigger() // FUNCTION: SHH 0x104abb00
{
	m_noiseRndSeed = TGO::Rand(1.0f) * 100.0;
	m_bPlaying = true;
	m_fTick = 0.0f;
	m_fRateTick = 0.0f;
	m_fPlayRateTick = 0.0f;
	m_fRadiusSquared = MSqr(m_fRadius * 12.0);
	m_fPlayMagnitude = m_fMagnitude;
	m_fPrevRoll = 0.0f;
	m_fDeltaRoll = 0.0f;
	m_vPrevShakePos.Set(0.0f, 0.0f, 0.0f);
	m_vDeltaShakePos.Set(0.0f, 0.0f, 0.0f);

	SetManagerFlags(managerFlags | 8);

	mSound.Play();
	UpdatePlayMagnitude();

	if (m_bRumble && IStandard->base.pIF->pStaticParams)
	{
		TGCoreInterface::GetGCoreInterface()->PlayGlobalRumble("ScreenShake", m_fDuration, 0.0f, m_fFallOff, false, GetID(), m_fRadius * 12.0);
	}


	if (!m_bDisableShake)
	{


		IObject* pObj = TGO::GetCamera();
		if (pObj)
		{
			ICameraControlManager* pMasterCam = rtti_cast<ICameraControlManager>(pObj);
			if (pMasterCam)
				pMasterCam->AddScreenShake(this);
		}
	}
}
// Stops the shake at once, together with its sound and rumble.
void IScreenShake::UnTrigger() // FUNCTION: SHH 0x104abd50
{
	m_bPlaying = false;
	mSound.Stop();
	IObject* pCamera = TGO::GetCamera();
	if (pCamera)
	{
		ICameraControlManager* unk1 = rtti_cast<ICameraControlManager>(pCamera);
		if (unk1)
			unk1->RemoveScreenShake(this);
	}
	if (m_bRumble && IStandard->base.pIF->pStaticParams)
		TGCoreInterface::GetGCoreInterface()->StopGlobalRumble("ScreenShake");
	SetManagerFlags(managerFlags & ~8);




}
// Starts the shake when it is tried out in the editor.
void IScreenShake::SlayEd_Trigger() // FUNCTION: SHH 0x104abe00
{
	Trigger();

}

// Advances the shake in the game.
void IScreenShake::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104abe20
{
	DoTick(params.elapsed);
}
// Advances the shake, except in streamed cinematics, picking new offsets until it has faded out.
void IScreenShake::DoTick(float fElapsed) // FUNCTION: SHH 0x104abe40
{

	if (IStreamedCinematicManager::IsStreamingCinePlaying())
		return;

	if (m_bPlaying)
	{
		m_fTick += fElapsed;

		if (m_fTick > m_fDuration + m_fFallOff)
		{
			SetManagerFlags(managerFlags & ~8);

			m_bPlaying = false;
			mSound.Stop();

			IObject* pObj = TGO::GetCamera();
			if (pObj)
			{
				ICameraControlManager* pMasterCam = rtti_cast<ICameraControlManager>(pObj);
				if (pMasterCam)
					pMasterCam->RemoveScreenShake(this);
			}

			if (m_bSpawnedDynamically)
				TGO::Object_Delete(this);

			return;
		}

		UpdatePlayMagnitude();
		m_fPlayRateTick += fElapsed;

		if (m_fPlayRateTick >= m_fRateTick)
		{
			m_vPrevShakePos += m_vDeltaShakePos;

			float fFactor = m_pPerlin1D ? m_pPerlin1D->PerlinNoise1D(m_fTick + m_noiseRndSeed) : TGO::Rand(1.0f);

			TVector newPos = TGO::RandNormal() * fFactor;

			if (m_bUseDirectionBias)
			{
				TVector temp = (newPos * TVector(m_directionMagnitude)) + TVector(m_directionBias);
				Matrix3Transform(&newPos, &m_directionBiasRotation, &temp);
			}

			m_vDeltaShakePos = newPos - m_vPrevShakePos;

			m_fRateTick = m_vDeltaShakePos.Length() * m_fRate;
			m_fPlayRateTick = 0.0f;
		}
	}







}
// Advances the shake while it is being tried out in the editor.
int IScreenShake::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x104ac260
{
	DoTick(fElapsed);
	return IEntity::SlayEd_Tick(fElapsed);




}
// Moves the camera by the current shake offset; it never rolls. Returns false if nothing was moved.
bool IScreenShake::UpdateCamera(TMatrix4& matrix) // FUNCTION: SHH 0x104ac290
{
	if (!m_globalEnable)
		return false;

	bool bReturn = false;

	if (m_bPlaying && m_fRateTick != 0.0)
	{






		TVector temp = (m_vPrevShakePos + (m_vDeltaShakePos * (m_fPlayRateTick / m_fRateTick))) * m_fPlayMagnitude;
		matrix.rl += temp;


		float rotScale = m_fPlayMagnitude / (m_fMagnitude + 0.00001f);
		ApplyRotation(matrix, matrix.rz, (m_fPrevRoll + (m_fDeltaRoll * (m_fPlayRateTick / m_fRateTick))) * rotScale);

		bReturn = true;
	}

	return bReturn;
}

// Works out the current strength, which drops after the main duration and with the player's distance. A radius
// of 0 means that distance does not matter.
void IScreenShake::UpdatePlayMagnitude() // FUNCTION: SHH 0x104ac400
{
	m_fPlayMagnitude = m_fMagnitude;

	float fFallOffTick = m_fTick - m_fDuration;

	if (fFallOffTick > 0.0)
	{
		float fall_off_fraction = fFallOffTick / m_fFallOff;
		ASSERT(0 <= fall_off_fraction && fall_off_fraction <= 1);
		m_fPlayMagnitude *= (1.0 - fall_off_fraction);
	}


	if (m_fRadiusSquared != 0.0)
	{
		float fDistanceSquared = 0.0f;

		if (TGO::GetPlayer())
		{
			fDistanceSquared = (IInstance::GetPlayerTransform()->rl - Mtx_GetWorld().rl).LengthSquared();
		}

		if (fDistanceSquared < m_fRadiusSquared)
		{
			m_fPlayMagnitude *= (1.0 - (fDistanceSquared / m_fRadiusSquared));
		}
		else
		{
			m_fPlayMagnitude = 0.0f;
		}
	}




}
// Draws the shake's icon and its radius in the editor.
void IScreenShake::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104ac5e0
{
	TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_fRadius * 12.0);
	pSphere->m_nFilter = RENDER_BOUND;
	dList.Add(pSphere);
	dList.Add(new TInstRenderDataSprite("ScreenShake", 32.0f));
	IEntity::SlayEd_QueryDrawInfo(dList);





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104acee0 ??_GIScreenShake@@UAEPAXI@Z
// FUNCTION: SHH 0x104ad320 ??_G?$TScriptDefTemplate@UIScreenShake@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104acdc0 ?GetTypeInfo@IScreenShake@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104acdf0 ?IsTypeOf@IScreenShake@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ace80 ?GetParentTypeInfo@IScreenShake@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104aceb0 ?GetTypeName@IScreenShake@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104aced0 ?IsEditorType@IScreenShake@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104acf20 ??DTVector@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x104acfd0 ?CreateInstance@?$TScriptDefTemplate@UIScreenShake@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ad150 ?GetTypeInfo@?$TScriptDefTemplate@UIScreenShake@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104ad180 ?CreateDefaultInstance@?$TScriptDefTemplate@UIScreenShake@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
