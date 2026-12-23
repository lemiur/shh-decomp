// include: c:\slayer\pc\slayer\stdglobal
// include: c:\slayer\pc\slayer\engine\egraphics\geometry
#include "RenderAPI.h"
#include "IGroundFogControl.h"
#include "InstanceManager.h"
#include "GO.h"
#include "IMesh.h"
#include "TInstRenderData.h"
#include "StdMathInclude.h"
#include "RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_GroundFogHole.h"
#include "../../GMesh/GMMesh.h"
INSTANCE_IMPLEMENT(IGroundFogControl, IEntity) // FUNCTION: SHH 0x1029c4d0 // FUNCTION: SHH 0x1029c4e0 // FUNCTION: SHH 0x1029c4f0 // FUNCTION: SHH 0x1029c500 // FUNCTION: SHH 0x1029c510
// flags: /D RND_EXTERNAL




























// Starts with a fog hole that shrinks from size 1000 to 0 in 15 seconds, and with fog that fades in from fully
// transparent. The time for the way back is also 15 seconds, and is not exposed in the editor.
IGroundFogControl::IGroundFogControl() // FUNCTION: SHH 0x1029c550
	: m_pRndMeshStatic(0), m_pFogObject(0), m_pObjectToCenterOn(0),
	  m_FogHoleDelayTime(1.0f), m_FogHoleDelayTimer(0.0f), m_ForwardTime(15.0f), m_ReverseTime(15.0f),
	  m_Timer(0.0f), m_StartHeight(50.0f), m_EndHeight(0.0f), m_StartSize(1000.0f), m_EndSize(0.0f),
	  m_FadeTimer(0.0f), m_FadeInTime(0.5f), m_StartAlpha(0.0f), m_EndAlpha(1.0f),
	  m_IsReversed(false), m_IsFading(false), m_StartOff(false), m_EndOff(false)
{}
// Nothing to release beyond the members.
IGroundFogControl::~IGroundFogControl() // FUNCTION: SHH 0x1029c730
{
}




// Draws a line in the editor from this object to the fog object that it controls.
void IGroundFogControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1029c790
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pFogObject)
		dList.Add(new TInstRenderDataLink(this, m_pFogObject, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}



// Exposes the fog mesh, the start and end size and height of the hole, the delay and times, the fade of the
// fog, and the object that the hole is centred on.
void IGroundFogControl::Prop_Serialize() // FUNCTION: SHH 0x1029c910
{
	IObject::Prop_Serialize();
	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddInstPtr("Fog", m_pFogObject, 0);
	pProp = GetScriptDef()->Prop_AddComp("Fog Name", m_FogModelName, 0, ESceneComponentType(6));
	pProp = GetScriptDef()->Prop_AddFlt("Hole Control Delay", m_FogHoleDelayTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("This is the time to wait before the hole starts changing size.");
	pProp = GetScriptDef()->Prop_AddFlt("Start Size", m_StartSize, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Size", m_EndSize, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Start Height", m_StartHeight, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Height", m_EndHeight, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Forward Time", m_ForwardTime, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Fade In Time", m_FadeInTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("This is the time in seconds it takes for the fog mesh to fade in.");
	pProp = GetScriptDef()->Prop_AddFlt("Start Alpha", m_StartAlpha, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Alpha", m_EndAlpha, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddInstPtr("Trigger When Done", m_pTriggerWhenDone, 0);
	pProp = GetScriptDef()->Prop_AddBool("Start with Fog Invisible", m_StartOff, 0);
	pProp->SetHelpText("When the game starts the fog will be turned off.");
	pProp = GetScriptDef()->Prop_AddBool("End with Fog Invisible", m_EndOff, 0);
	pProp->SetHelpText("When this object is untriggered and finishes its control the fog mesh will be set invisible.");
	pProp = GetScriptDef()->Prop_AddInstPtr("Object to center on", m_pObjectToCenterOn, 0);
	pProp->SetHelpText("The fog hole will center on this object.  NULL means it will center on the player.");
}




// Centres the hole on the player, unless another object was chosen.
bool IGroundFogControl::Init() // FUNCTION: SHH 0x1029cdf0
{
	if (!IEntity::Init())
		return false;

	if (!m_pObjectToCenterOn)
		m_pObjectToCenterOn = TGO::GetPlayer();

	return true;
}



// Finds the fog to control: the mesh of the linked object or, without one, the mesh with the given name in the
// world's sectors. Hides the fog if it is set to start invisible.
void IGroundFogControl::InitInLevel() // FUNCTION: SHH 0x1029ce80
{
	IObject::InitInLevel();

	if (m_pFogObject && m_pFogObject->m_pMesh)
		m_FogModel = m_pFogObject->m_pMesh->m_pModel;

	if (!m_FogModel.IsPtrValid())
	{
		char* pName = StrChr(*m_FogModelName, ':');
		TResource<TRndWorld>& World = TRndWorld::GetWorld();
		if (pName && World.IsPtrValid())
		{
			pName++;
			TRndWorld& rWorld = *World;
			for (int i = 0, sectorCount = rWorld.GetNumOfSectors(); i < sectorCount; i++)
			{
				TResource<TRndSector> Sector = rWorld.GetSector(i, false);
				if (!Sector.IsPtrValid())
					continue;
				TRndSector* pSector = Sector.GetPtr();
				for (int j = 0, nModels = pSector->GetModelCount(); j < nModels; j++)
				{
					TResource<TRndModel>& Model = pSector->GetModel(j);
					if (!Model.IsPtrValid())
						continue;
					TRndModel& rModel = *Model;
					unsigned short MeshIndex;
					if (!rModel.GetMesh(TIDString(pName), MeshIndex))
						continue;
					m_pRndMeshStatic = rModel.GetMesh(MeshIndex);
					break;
				}
			}
		}
	}

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsPtrValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (!pRndRenderable)
		return;

	if (m_StartOff)
		pRndRenderable->SetGhostingStateFlag();
}


// Moves the fog hole along with its centre object. After the delay the hole changes from its start size to its
// end size, and the object to trigger when done is triggered. After an untrigger, the hole changes back first,
// then jumps to the end size while the fog fades out. Stops ticking once finished.
void IGroundFogControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1029d290
{
	IObject::Tick(params);

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsResourceValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (!pRndRenderable)
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return;
	}

	IObject* pObject = m_pObjectToCenterOn;
	const TMatrix4& PlayerMatrix = pObject->Mtx_GetWorld();

	if (!m_IsReversed)
	{
		m_FogHoleDelayTimer -= params.elapsed;
		if (m_FogHoleDelayTimer <= 0.0f)
		{
			float Time = m_Timer + params.elapsed;
			if (Time >= m_ForwardTime)
			{
				if (m_pTriggerWhenDone)
					SendTrigger(m_pTriggerWhenDone, false);
				SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
			}
			m_Timer = MathRange(Time, 0.0f, m_ForwardTime);
			float Scale = m_Timer / m_ForwardTime;
			float Size = m_StartSize + (m_EndSize - m_StartSize) * Scale;
			float Height = m_StartHeight + (m_EndHeight - m_StartHeight) * Scale;
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, Size, 0.0f, Height, TResource<TRndMaterial>::Null);
		}
		else
		{
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, m_StartSize, 0.0f, m_StartHeight, TResource<TRndMaterial>::Null);
		}
	}
	else
	{
		m_FogHoleDelayTimer -= params.elapsed;
		if (m_FogHoleDelayTimer <= 0.0f)
			m_IsFading = true;

		if (m_Timer < m_ReverseTime)
		{
			float Time = m_Timer + params.elapsed;
			m_Timer = MathRange(Time, 0.0f, m_ReverseTime);
			float Scale = 1.0f - (m_Timer / m_ReverseTime);
			float Size = m_StartSize + (m_EndSize - m_StartSize) * Scale;
			float Height = m_StartHeight + (m_EndHeight - m_StartHeight) * Scale;
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, Size, 0.0f, Height, TResource<TRndMaterial>::Null);
		}
		else
		{
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, m_EndSize, 0.0f, m_EndHeight, TResource<TRndMaterial>::Null);
		}
	}

	if (m_IsFading)
	{
		float Time = m_FadeTimer + params.elapsed;
		if (Time >= m_FadeInTime)
		{
			m_IsFading = false;
			if (m_IsReversed)
			{
				SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
				if (m_EndOff)
					pRndRenderable->SetGhostingStateFlag();
			}
		}
		m_FadeTimer = MathRange(Time, 0.0f, m_FadeInTime);
		float Scale = m_FadeTimer / m_FadeInTime;
		if (m_IsReversed)
			Scale = 1.0f - Scale;
		float Alpha = m_StartAlpha + (m_EndAlpha - m_StartAlpha) * Scale;
		pRndRenderable->VisualHint_Tint(Alpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
	}
}

































































































// }




// Shows the fog and starts to fade it in. The hole starts to change after the delay.
void IGroundFogControl::Trigger() // FUNCTION: SHH 0x1029dac0
{
	IObject::Trigger();

	m_FogHoleDelayTimer = m_FogHoleDelayTime;
	m_FadeTimer = 0.0f;
	m_Timer = 0.0f;

	m_IsReversed = false;
	m_IsFading = true;

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsResourceValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (pRndRenderable)
	{
		pRndRenderable->ClearGhostingStateFlag();
		pRndRenderable->VisualHint_Tint(m_StartAlpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
	}
}





















// }




// Starts the way back: the hole returns to its start size, and after the delay the fog fades out.
void IGroundFogControl::UnTrigger() // FUNCTION: SHH 0x1029dc60
{
	IEntity::UnTrigger();

	m_FogHoleDelayTimer = m_FogHoleDelayTime + m_ReverseTime;
	m_FadeTimer = 0.0f;
	m_Timer = 0.0f;

	m_IsReversed = true;
	m_IsFading = false;


	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1029e410 ??_EIGroundFogControl@@UAEPAXI@Z
// FUNCTION: SHH 0x1029e930 ??_GTRndVisualHint_GroundFogHole@@UAEPAXI@Z
// FUNCTION: SHH 0x1029eed0 ??_E?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1029e450 ?GetMesh@TRndModel@@QBEPAUTRndMeshStatic@@G@Z
// FUNCTION: SHH 0x1029e960 ??D?$TResource@UTRndModel@@@@QAEAAUTRndModel@@XZ

// FUNCTION: SHH 0x1029ea10 ??D?$TResource@UTRndWorld@@@@QAEAAUTRndWorld@@XZ
struct TRndWorld;

// FUNCTION: SHH 0x1029eac0 ??$Prop_AddInstPtr@UIMesh@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMesh@@@@G@Z

// FUNCTION: SHH 0x1029eb80 ?CreateInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1029ed00 ?GetTypeInfo@?$TScriptDefTemplate@UIGroundFogControl@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1029ed30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@MAEPAUIInstance@@XZ

