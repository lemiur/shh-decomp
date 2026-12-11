#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "IUVScrollControl.h"
#include "StdSequenceOptimizers.hpp"
#include "StdRTTI.h"
#include "TCine_Events.h"
#include "InstanceManager.h"
#include "GO.h"
// include: c:\slayer\PC
#include "../../GMesh/GMMesh.h"
INSTANCE_IMPLEMENT(IUVScrollControl, IEntity) // FUNCTION: SHH 0x102b8830 // FUNCTION: SHH 0x102b8840 // FUNCTION: SHH 0x102b8850 // FUNCTION: SHH 0x102b8860 // FUNCTION: SHH 0x102b8870
#include "TCinematic.h"
#include "TCinematics.h"
// flags: /D RND_EXTERNAL
#define DEGREES_TO_RADIANS 0.017453292f
#include "TInstRenderData.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
static inline TEInterface* Interface_GetGameInterface() { return IStandard->base.pIF; }
IUVScrollControl::IUVScrollControl() // FUNCTION: SHH 0x102b88b0
{
	m_Timer = 0.0f;
}




IUVScrollControl::~IUVScrollControl() // FUNCTION: SHH 0x102b8920
{
}

void IUVScrollControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x102b8980
{
	for (int i = 0, Count = m_dUVScrollMesh.Length(); i < Count; ++i)
	{
		bool bNone = true;
		TUVScrollMesh& mesh = m_dUVScrollMesh[i];
		if (mesh.m_pObject.GetPtr())
		{
			dList.Add(new TInstRenderDataLink(this, mesh.m_pObject, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
			TGMMesh* pMesh = 0;
			TGMMeshSpec* pMeshSpec = 0;
			mesh.m_pObject->Mesh_Get(pMeshSpec, pMesh);
			if (pMeshSpec)
			{
				TRndModel* pModel = (TRndModel*)Interface_GetGameInterface()->Res()->Lock(pMeshSpec->m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
				if (pModel && pModel->GetNumMeshes())
				{
					mesh.m_dMeshNameList.Clear();
					for (int j = 0, numMeshes = pModel->GetNumMeshes(); j < numMeshes; ++j)
					{
						TRndMeshStatic* pSubMesh = pModel->GetMesh(j);
						bNone = false;
						mesh.m_dMeshNameList.Add(pSubMesh->GetName());
					}
				}
			}
		}
		if (bNone)
		{
			mesh.m_dMeshNameList.Clear();
			mesh.m_dMeshNameList.Add("None");
		}
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}














const char* IUVScrollControl::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102b8d20
{
	return "uvscroll";
}




void IUVScrollControl::Prop_Serialize() // FUNCTION: SHH 0x102b8d30
{
	IEntity::Prop_Serialize();

	TProperty* pProp = GetScriptDef()->Prop_AddGrpList_("Meshes", m_dUVScrollMesh, 256, 0, __FILE__, __LINE__);
}





bool IUVScrollControl::Init() // FUNCTION: SHH 0x102b8da0
{
	return true;
}

static void InitScrollMesh(TUVScrollMesh* mesh) // STUB: SHH 0x102b8e00 static InitScrollMesh // The model and sector lookup temporaries differ in the stack frame.
{
	TUVScrollMesh& UVScrollMesh = *mesh;
	if (UVScrollMesh.m_pObject.GetPtr() && UVScrollMesh.m_pObject->Mesh())
	{
		TResource<TRndModel> model = UVScrollMesh.m_pObject->Mesh()->m_pModel;
		UVScrollMesh.m_Model = model;
		if (model.IsResourceValid() && model->GetNumMeshes())
		{
			if (!UVScrollMesh.m_dSubMeshList.IsEmpty())
			{
				int count = UVScrollMesh.m_dSubMeshList.Length();
				if (!UVScrollMesh.m_SceneMeshName.IsEmpty())
					count++;
				UVScrollMesh.m_dSubMesh.SetLength(count, 0);
				for (int i = 0, n = UVScrollMesh.m_dSubMesh.Length(); i < n; ++i)
					UVScrollMesh.m_dSubMesh[i] = 0;
			}
			for (int i = 0, n = UVScrollMesh.m_dSubMeshList.Length(); i < n; ++i)
			{
				TString& subMeshName = UVScrollMesh.m_dSubMeshList[i];
				for (int j = 0, numMeshes = model->GetNumMeshes(); j < numMeshes; ++j)
				{
					TRndMeshStatic* pSubMesh = model->GetMesh(j);
					if (StrICmp(pSubMesh->GetName(), subMeshName.GetBufPtr()) == 0)
					{
						UVScrollMesh.m_dSubMesh[i] = pSubMesh;
						break;
					}
				}
			}
		}
	}

	if (!UVScrollMesh.m_SceneMeshName.IsEmpty())
	{
		char* pColon = StrChr(UVScrollMesh.m_SceneMeshName.GetBufPtr(), ':');
		TResource<TRndWorld>& World = TRndWorld::GetWorld();
		if (pColon && World.IsPtrValid())
		{
			pColon++;
			TRndWorld& rndWorld = *World;
			for (int i = 0, nSectors = rndWorld.GetNumOfSectors(); i < nSectors; ++i)
			{
				TResource<TRndSector> sector = rndWorld.GetSector(i, false);
				if (!sector.IsPtrValid())
					continue;
				TRndSector* pSector = sector.GetPtr();
				for (int j = 0, nModels = pSector->GetModelCount(); j < nModels; ++j)
				{
					TResource<TRndModel>& modelRes = pSector->GetModel(j);
					if (!modelRes.IsPtrValid())
						continue;
					UVScrollMesh.m_Model = modelRes;
					TRndModel& model = *modelRes;
					unsigned short meshIdx;
					if (!model.GetMesh(TIDString(pColon), meshIdx))
						continue;
					if (UVScrollMesh.m_dSubMesh.IsEmpty())
					{
						UVScrollMesh.m_dSubMesh.SetLength(1, 0);
						UVScrollMesh.m_dSubMesh[0] = 0;
					}
					UVScrollMesh.m_dSubMesh[UVScrollMesh.m_dSubMesh.Length() - 1] = model.GetMesh(meshIdx);
					break;
				}
			}
		}
	}
}

void IUVScrollControl::InitInLevel() // FUNCTION: SHH 0x102b8db0
{
	for (int i = 0; i < m_dUVScrollMesh.Length(); ++i)
		InitScrollMesh(&m_dUVScrollMesh.At(i));
}




















void IUVScrollControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102b93a0
{
	if (m_pCinematics)
	{
		TCinematic* pCinematic = m_pCinematics->GetCinematicList()[0];

		for (int i = 0, numMeshes = m_dUVScrollMesh.Length(); i < numMeshes; i++)
		{
			TUVScrollMesh& UVScrollMesh = m_dUVScrollMesh[i];
			if (!UVScrollMesh.m_IsScrolling)
				continue;


			if (!UVScrollMesh.m_Model.IsResourceValid())
				continue;


			ControlTexture(UVScrollMesh, 0, pCinematic->GetCineDiffusePositionList(), pCinematic->GetCineDiffuseRotationList(), pCinematic->GetCineDiffuseScaleList());
			ControlTexture(UVScrollMesh, 1, pCinematic->GetCineNormalPositionList(), pCinematic->GetCineNormalRotationList(), pCinematic->GetCineNormalScaleList());
			ControlTexture(UVScrollMesh, 2, pCinematic->GetCineSpecularPositionList(), pCinematic->GetCineSpecularRotationList(), pCinematic->GetCineSpecularScaleList());
			ControlTexture(UVScrollMesh, 3, pCinematic->GetCineAlphaPositionList(), pCinematic->GetCineAlphaRotationList(), pCinematic->GetCineAlphaScaleList());
		}


		m_Timer += params.elapsed;
		if (m_Timer > pCinematic->GetLastEventTime())
		{
			if (pCinematic->IsLooping())
				m_Timer = 0.0f;
			else
				m_Timer = pCinematic->GetLastEventTime();

		}
	}
}

void IUVScrollControl::ControlTexture(TUVScrollMesh& UVScrollMesh, int TextureIndex, TCineList& PositionList, TCineList& RotationList, TCineList& ScaleList) // FUNCTION: SHH 0x102b9590
{
	bool bModified = false;
	TVector2& center = UVScrollMesh.m_CenterPoint;
	TMatrix3 ScrollMatrix;
	ScrollMatrix.Identity();
	ScrollMatrix.rz.x = -center.x;
	ScrollMatrix.rz.y = -center.y;
	if (!RotationList.IsEmpty())
	{
		bModified = true;
		ProcessEvents(RotationList, ScrollMatrix, ProcessRotationEvent);
	}
	if (!ScaleList.IsEmpty())
	{
		bModified = true;
		ProcessEvents(ScaleList, ScrollMatrix, ProcessScaleEvent);
	}
	ScrollMatrix.rz.x += center.x;
	ScrollMatrix.rz.y += center.y;
	if (!PositionList.IsEmpty())
	{
		bModified = true;
		ProcessEvents(PositionList, ScrollMatrix, ProcessPositionEvent);
	}
	if (bModified)
	{
		if (UVScrollMesh.m_dSubMesh.IsEmpty())
		{
			if (UVScrollMesh.m_pObject->Mesh()->m_pModel.IsResourceValid())
				UVScrollMesh.m_pObject->Mesh()->m_pModel->VisualHint_UVMod(ScrollMatrix, TextureIndex, TResource<TRndMaterial>::Null);
		}
		else
		{
			for (int i = 0, n = UVScrollMesh.m_dSubMesh.Length(); i < n; ++i)
			{
				TRndMeshStatic* pSubMesh = UVScrollMesh.m_dSubMesh.At(i);
				pSubMesh->VisualHint_UVMod(ScrollMatrix, TextureIndex, TResource<TRndMaterial>::Null);
			}
		}
	}
}





















void IUVScrollControl::Trigger() // FUNCTION: SHH 0x102b98b0
{
	StartScroll();
}





void IUVScrollControl::UnTrigger() // FUNCTION: SHH 0x102b98d0
{
	EndScroll();
}





bool IUVScrollControl::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x102b98f0 // The original-unit byte and referent check is pending.
{
	switch (nType)
	{
	case 30001:
	case 30002:
	case 30003:
	case 30004:
	case 30005:
	case 30006:
	case 30007:
	case 30008:
	case 30009:
	case 30010:
	case 30011:
	case 30012:
		return true;
	}



	return IObject::Cine_IsEventTypeSupported(nType);
}






void IUVScrollControl::StartScroll() // FUNCTION: SHH 0x102b9930
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0, numMeshes = m_dUVScrollMesh.Length(); i < numMeshes; i++)
	{
		TUVScrollMesh& mesh = m_dUVScrollMesh[i];

		if ((!mesh.m_pObject || !mesh.m_pObject->Mesh() || !mesh.m_pObject->Mesh()->m_pModel.IsPtrValid())
			&& mesh.m_dSubMesh.IsEmpty())
			continue;
		mesh.m_IsScrolling = true;
	}
}





void IUVScrollControl::EndScroll() // FUNCTION: SHH 0x102b9a50 // The revised loop needs comparison in the original unit.
{
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	for (int i = 0, nMeshes = m_dUVScrollMesh.Length(); i < nMeshes; ++i)
	{
		TUVScrollMesh& uvScrollMesh = m_dUVScrollMesh.At(i);
		uvScrollMesh.m_IsScrolling = false;
	}
}






void IUVScrollControl::ProcessEvents(TCineList& List, TMatrix3& Matrix, void (*ProcessEventFunction)(float, TCine_Event*, TCine_Event*, TMatrix3&)) // FUNCTION: SHH 0x102b9ac0
{
	TCineList::TEventIterator i = List.Begin();
	TCineList::TEventIterator iEnd;


	TCine_Interp* pLastEvent = rtti_cast<TCine_Interp>(*i);
	for (; !pLastEvent && i != iEnd; ++i)
	{
	}

	for (; i != iEnd; ++i)
	{
		TCine_Interp* pEvent = rtti_cast<TCine_Interp>(*i);
		if (!pEvent)
			continue;




		if (pEvent->GetBeginTime() >= m_Timer && m_Timer > pLastEvent->GetBeginTime())
		{

			float fScale = (m_Timer - pLastEvent->GetBeginTime()) / (pEvent->GetBeginTime() - pLastEvent->GetBeginTime());
			float SmoothScale = (sinf((fScale * 180.0 - 90.0) * DEGREES_TO_RADIANS) + 1.0) * 0.5;
			float Blend = fScale < 0.5 ? pLastEvent->m_fTimeInterp : pEvent->m_fTimeInterp;

			float Scale = SmoothScale * Blend + fScale * (1.0f - Blend);

			ProcessEventFunction(Scale, pLastEvent, pEvent, Matrix);
			break;
		}


		pLastEvent = pEvent;
	}
}





void IUVScrollControl::ProcessPositionEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix) // FUNCTION: SHH 0x102b9cf0
{
	ASSERT( ( cineDiffusePosition == pEvent->GetEventType() ) || ( cineSpecularPosition == pEvent->GetEventType() ) || ( cineNormalPosition == pEvent->GetEventType() ) || ( cineAlphaPosition == pEvent->GetEventType() ) );
	ASSERT( pEvent->IsTypeOf( GETID( TCine_ScrollingTexturePosition ) ) );
	ASSERT( pPrevEvent->IsTypeOf( GETID( TCine_ScrollingTexturePosition ) ) );


	TCine_ScrollingTexturePosition* pPosition = static_cast<TCine_ScrollingTexturePosition*>(pEvent);
	TCine_ScrollingTexturePosition* pPrevPosition = static_cast<TCine_ScrollingTexturePosition*>(pPrevEvent);
	Matrix.rz.x += pPrevPosition->m_Position.x + (pPosition->m_Position.x - pPrevPosition->m_Position.x) * Scale;
	Matrix.rz.y += pPrevPosition->m_Position.y + (pPosition->m_Position.y - pPrevPosition->m_Position.y) * Scale;
}





void IUVScrollControl::ProcessRotationEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix) // FUNCTION: SHH 0x102b9ec0
{
	ASSERT( ( cineDiffuseRotation == pEvent->GetEventType() ) || ( cineSpecularRotation == pEvent->GetEventType() ) || ( cineNormalRotation == pEvent->GetEventType() ) || ( cineAlphaRotation == pEvent->GetEventType() ) );
	ASSERT( pEvent->IsTypeOf( GETID( TCine_ScrollingTextureRotation ) ) );
	ASSERT( pPrevEvent->IsTypeOf( GETID( TCine_ScrollingTextureRotation ) ) );


	TCine_ScrollingTextureRotation* pCurrRotation = static_cast<TCine_ScrollingTextureRotation*>(pEvent);
	TCine_ScrollingTextureRotation* pPrevRotation = static_cast<TCine_ScrollingTextureRotation*>(pPrevEvent);

	float NewAngle = (pPrevRotation->m_Angle + (pCurrRotation->m_Angle - pPrevRotation->m_Angle) * Scale) * DEGREES_TO_RADIANS;
	float CosAngle = cosf(NewAngle);
	float SinAngle = sinf(NewAngle);

	float x = Matrix.rz.x * CosAngle + Matrix.rz.y * -SinAngle;
	float y = Matrix.rz.x * SinAngle + Matrix.rz.y * CosAngle;

	Matrix.rx.x = CosAngle;
	Matrix.ry.y = CosAngle;
	Matrix.rx.y = SinAngle;
	Matrix.ry.x = -SinAngle;

	Matrix.rz.x = x;
	Matrix.rz.y = y;
}





void IUVScrollControl::ProcessScaleEvent(float Scale, TCine_Event* pPrevEvent, TCine_Event* pEvent, TMatrix3& Matrix) // FUNCTION: SHH 0x102ba120
{
	ASSERT( ( cineDiffuseScale == pEvent->GetEventType() ) || ( cineSpecularScale == pEvent->GetEventType() ) || ( cineNormalScale == pEvent->GetEventType() ) || ( cineAlphaScale == pEvent->GetEventType() ) );
	ASSERT( pEvent->IsTypeOf( GETID( TCine_ScrollingTextureScale ) ) );
	ASSERT( pPrevEvent->IsTypeOf( GETID( TCine_ScrollingTextureScale ) ) );





	TCine_ScrollingTextureScale* pScale = static_cast<TCine_ScrollingTextureScale*>(pEvent);
	TCine_ScrollingTextureScale* pPrevScale = static_cast<TCine_ScrollingTextureScale*>(pPrevEvent);
	float ScaleX = pPrevScale->m_Scale.x + (pScale->m_Scale.x - pPrevScale->m_Scale.x) * Scale;
	float ScaleY = pPrevScale->m_Scale.y + (pScale->m_Scale.y - pPrevScale->m_Scale.y) * Scale;
	Matrix.rx.x *= ScaleX;
	Matrix.rx.y *= ScaleY;
	Matrix.ry.x *= ScaleX;
	Matrix.ry.y *= ScaleY;
	Matrix.rz.x *= ScaleX;
	Matrix.rz.y *= ScaleY;
}
















TUVScrollMesh::TUVScrollMesh() : m_pObject(0), m_CenterPoint(0.5f, 0.5f) // FUNCTION: SHH 0x102ba380
{
	m_IsScrolling = false;
	if (TGO::RunningEditor())
	{
		TString str("None"); m_dMeshNameList.Add(str);
	}
}


void TUVScrollMesh::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102ba480
{


	TProperty* pProp = 0;
	pProp = pScriptDef->Prop_AddInstPtr("Mesh", m_pObject, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Mesh to use for uv scrolling.");
	pProp = pScriptDef->Prop_AddComp("Scene Mesh", m_SceneMeshName, 0, esctModel);
	pProp->SetHelpText("The names of the meshes in the scene file.");

	pProp = pScriptDef->Prop_AddFlt("Center point X", m_CenterPoint.x, 0, -1e38f, 1e38f);
	pProp->SetHelpText("The point that rotation and scaling will take place.");
	pProp = pScriptDef->Prop_AddFlt("Center point Y", m_CenterPoint.y, 0, -1e38f, 1e38f);
	pProp->SetHelpText("The point that rotation and scaling will take place.");

	if (TGO::RunningEditor())
	{
		pProp = pScriptDef->Prop_AddDataDrpStrList("Mesh Names", m_dSubMeshList, 256, 0, m_dMeshNameList);
	}
	else
	{
		pScriptDef->Prop_AddStrList("Mesh Names", m_dSubMeshList, 256, 0);
	}
}

// FUNCTION: SHH 0x102bb310 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@XZ
// FUNCTION: SHH 0x102bb390 ??1?$TArray@PAUTRndMeshStatic@@@@UAE@XZ
// FUNCTION: SHH 0x102bb480 ?OnHeapSwitch@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb4c0 ?OnHeapReset@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb580 ?SetLength@?$TArray@PAUTRndMeshStatic@@@@QAEXHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bb980 ??_G?$TArray@PAUTRndMeshStatic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102bba00 ?At@?$TArray@PAUTRndMeshStatic@@@@QAEAAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bbaf0 ?Erase@?$TArray@PAUTRndMeshStatic@@@@QAEXPAPAUTRndMeshStatic@@0@Z
// FUNCTION: SHH 0x102bbbd0 ?Expand@?$TArray@PAUTRndMeshStatic@@@@AAEXH@Z
// FUNCTION: SHH 0x102bbdc0 ?At@?$TArray@PAUTCinematic@@@@QAEAAPAUTCinematic@@H@Z
// FUNCTION: SHH 0x102bcfc0 ?SetAllocLength@?$TArray@PAUTRndMeshStatic@@@@QAEXH@Z
// FUNCTION: SHH 0x102bd710 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102bd7e0 ?Reset@?$TArray@PAUTRndMeshStatic@@@@QAEXXZ
// FUNCTION: SHH 0x102bd920 ?Add@?$TArray@PAUTRndMeshStatic@@@@QAEHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bda80 ?Allocate@?$TArray@PAUTRndMeshStatic@@@@CAPAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bdce0 ?MoveToNewBuffer@?$TArray@PAUTRndMeshStatic@@@@AAEXXZ
// FUNCTION: SHH 0x102bdd90 ??$Add@PBQAUTRndMeshStatic@@@?$TArray@PAUTRndMeshStatic@@@@QAEXPBQAUTRndMeshStatic@@0@Z

template TArray<TRndMeshStatic*>::TArray();
template TArray<TRndMeshStatic*>::~TArray();
template void TArray<TRndMeshStatic*>::OnHeapSwitch();
template void TArray<TRndMeshStatic*>::OnHeapReset();
template void TArray<TRndMeshStatic*>::SetLength(int, TRndMeshStatic* const&);
template TRndMeshStatic*& TArray<TRndMeshStatic*>::At(int);
template void TArray<TRndMeshStatic*>::Erase(TRndMeshStatic**, TRndMeshStatic**);
template void TArray<TRndMeshStatic*>::Expand(int);
template TCinematic*& TArray<TCinematic*>::At(int);
template void TArray<TRndMeshStatic*>::SetAllocLength(int);
template TArray<TRndMeshStatic*>::TArray(TArray<TRndMeshStatic*> const&);
template void TArray<TRndMeshStatic*>::Reset();
template int TArray<TRndMeshStatic*>::Add(TRndMeshStatic* const&);
template TRndMeshStatic** TArray<TRndMeshStatic*>::Allocate(int);
template void TArray<TRndMeshStatic*>::MoveToNewBuffer();
template void TArray<TRndMeshStatic*>::Add<TRndMeshStatic* const*>(TRndMeshStatic* const*, TRndMeshStatic* const*);
// FUNCTION: SHH 0x102bb680 ??0?$TArray@UTUVScrollMesh@@@@QAE@XZ
template TArray<TUVScrollMesh>::TArray();
// FUNCTION: SHH 0x102bb700 ??1?$TArray@UTUVScrollMesh@@@@UAE@XZ
template TArray<TUVScrollMesh>::~TArray();
// FUNCTION: SHH 0x102bb800 ?OnHeapSwitch@?$TArray@UTUVScrollMesh@@@@UAEXXZ
template void TArray<TUVScrollMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x102bb840 ?OnHeapReset@?$TArray@UTUVScrollMesh@@@@UAEXXZ
template void TArray<TUVScrollMesh>::OnHeapReset();
// FUNCTION: SHH 0x102bbc70 ?At@?$TArray@UTUVScrollMesh@@@@QAEAAUTUVScrollMesh@@H@Z
template TUVScrollMesh& TArray<TUVScrollMesh>::At(int);
// FUNCTION: SHH 0x102bbd60 ??$Destroy@PAUTUVScrollMesh@@@opt@@YAXPAUTUVScrollMesh@@0@Z
template void opt::Destroy<TUVScrollMesh*>(TUVScrollMesh*, TUVScrollMesh*);
// FUNCTION: SHH 0x102bd170 ?SetLength@?$TArray@UTUVScrollMesh@@@@QAEXHABUTUVScrollMesh@@@Z
template void TArray<TUVScrollMesh>::SetLength(int, TUVScrollMesh const&);
// FUNCTION: SHH 0x102bd2b0 ?Add@?$TArray@UTUVScrollMesh@@@@QAEHABUTUVScrollMesh@@@Z
template int TArray<TUVScrollMesh>::Add(TUVScrollMesh const&);
// FUNCTION: SHH 0x102bd510 ?Remove@?$TArray@UTUVScrollMesh@@@@QAE_NH@Z
template bool TArray<TUVScrollMesh>::Remove(int);
// FUNCTION: SHH 0x102bdad0 ?Erase@?$TArray@UTUVScrollMesh@@@@QAEXPAUTUVScrollMesh@@0@Z
template void TArray<TUVScrollMesh>::Erase(TUVScrollMesh*, TUVScrollMesh*);
// FUNCTION: SHH 0x102bdbc0 ?Expand@?$TArray@UTUVScrollMesh@@@@AAEXH@Z
template void TArray<TUVScrollMesh>::Expand(int);
// FUNCTION: SHH 0x102bdc60 ?MoveToNewBuffer@?$TArray@UTUVScrollMesh@@@@AAEXXZ
template void TArray<TUVScrollMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x102bddd0 ?SetAllocLength@?$TArray@UTUVScrollMesh@@@@QAEXH@Z
template void TArray<TUVScrollMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x102bdf40 ?Allocate@?$TArray@UTUVScrollMesh@@@@CAPAUTUVScrollMesh@@H@Z
template TUVScrollMesh* TArray<TUVScrollMesh>::Allocate(int);
// FUNCTION: SHH 0x102bb9c0 ??_G?$TArray@UTUVScrollMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102bd890 ?Add@?$TArray@PAUTRndMeshStatic@@@@QAEXABU1@@Z
template void TArray<TRndMeshStatic*>::Add(TArray<TRndMeshStatic*> const&);
// FUNCTION: SHH 0x102bcee0 ??4?$TArray@PAUTRndMeshStatic@@@@QAEAAU0@ABU0@@Z
template TArray<TRndMeshStatic*>& TArray<TRndMeshStatic*>::operator=(TArray<TRndMeshStatic*> const&);

// FUNCTION: SHH 0x102bc1d0 ??1?$TProperty_GroupList@UTUVScrollMesh@@@@UAE@XZ
template TProperty_GroupList<TUVScrollMesh>::~TProperty_GroupList();
// FUNCTION: SHH 0x102bc280 ?GetTypeInfo@?$TProperty_GroupList@UTUVScrollMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TUVScrollMesh>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102bc2b0 ?IsTypeOf@?$TProperty_GroupList@UTUVScrollMesh@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TUVScrollMesh>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102bc330 ?GetParentTypeInfo@?$TProperty_GroupList@UTUVScrollMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TUVScrollMesh>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102bc360 ?GetTypeName@?$TProperty_GroupList@UTUVScrollMesh@@@@UAEPBDXZ
template char const* TProperty_GroupList<TUVScrollMesh>::GetTypeName();
// FUNCTION: SHH 0x102bc380 ?NewProperty@?$TProperty_GroupList@UTUVScrollMesh@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TUVScrollMesh>::NewProperty()const ;
// FUNCTION: SHH 0x102bc460 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTUVScrollMesh@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TUVScrollMesh>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102bc490 ?GetValue@?$TProperty_GroupList@UTUVScrollMesh@@@@UBEPAUTUVScrollMesh@@QAXF@Z
template TUVScrollMesh* TProperty_GroupList<TUVScrollMesh>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102bc530 ?SetValue@?$TProperty_GroupList@UTUVScrollMesh@@@@UAEXPAXABQAUTUVScrollMesh@@F@Z
template void TProperty_GroupList<TUVScrollMesh>::SetValue(void*, TUVScrollMesh* const&, short);
// FUNCTION: SHH 0x102bc660 ?SerializeList@?$TProperty_GroupList@UTUVScrollMesh@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TUVScrollMesh>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102bc7c0 ?SerializeItem@?$TProperty_GroupList@UTUVScrollMesh@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TUVScrollMesh>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102bc820 ?ConstrainItem@?$TProperty_GroupList@UTUVScrollMesh@@@@MAEXPAXF@Z
template void TProperty_GroupList<TUVScrollMesh>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102bc860 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::NewProperty()const ;
// FUNCTION: SHH 0x102bc910 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102bca00 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102bca40 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102bca80 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102bcae0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102bcb60 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::Constrain(void*, short);
// FUNCTION: SHH 0x102bcc10 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTUVScrollMesh@@@@QAX@Z
template TArray<TUVScrollMesh>& TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102bcc70 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTUVScrollMesh@@QAXF@Z
template TUVScrollMesh& TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102bcd30 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TUVScrollMesh>, TUVScrollMesh, TProperty_GroupInterface, TUVScrollMesh*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102bcdb0 ??_G?$TProperty_GroupList@UTUVScrollMesh@@@@UAEPAXI@Z // The original-unit byte and referent check is pending.
// FUNCTION: SHH 0x102bcea0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTUVScrollMesh@@@@UTUVScrollMesh@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // The original-unit byte and referent check is pending.
// FUNCTION: SHH 0x102bd580 ??$rtti_cast@U?$TProperty_GroupList@UTUVScrollMesh@@@@@@YAPAU?$TProperty_GroupList@UTUVScrollMesh@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TUVScrollMesh>* rtti_cast<TProperty_GroupList<TUVScrollMesh> >(TRTTI*);

// FUNCTION: SHH 0x102bb910 ??$rtti_cast@UTCine_Interp@@@@YAPAUTCine_Interp@@PAUTRTTI@@@Z
template TCine_Interp* rtti_cast<TCine_Interp>(TRTTI*);

// FUNCTION: SHH 0x102bae60 ??_EIUVScrollControl@@UAEPAXI@Z
// FUNCTION: SHH 0x102be110 ?CreateInstance@?$TScriptDefTemplate@UIUVScrollControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102be290 ?GetTypeInfo@?$TScriptDefTemplate@UIUVScrollControl@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102be2c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIUVScrollControl@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102be460 ??_G?$TScriptDefTemplate@UIUVScrollControl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x102bc1f0 ??1TUVScrollMesh@@QAE@XZ // Verify the generated record destructor.
// FUNCTION: SHH 0x102bcdf0 ??4TUVScrollMesh@@QAEAAU0@ABU0@@Z // Verify the generated record assignment.
// FUNCTION: SHH 0x102bd5f0 ??0TUVScrollMesh@@QAE@ABU0@@Z // Verify the generated record copy constructor.
// FUNCTION: SHH 0x102bdf90 ??$UninitializedCopy@PAUTUVScrollMesh@@PAU1@@opt@@YAXPAUTUVScrollMesh@@00@Z // Verify the copy constructor referent.
template void opt::UninitializedCopy<TUVScrollMesh*, TUVScrollMesh*>(TUVScrollMesh*, TUVScrollMesh*, TUVScrollMesh*);
// FUNCTION: SHH 0x102be050 ??$MoveOpt@PAUTUVScrollMesh@@PAU1@@detail@opt@@YAXPAUTUVScrollMesh@@00U?$IsPODTag@$0A@@01@@Z // Verify the record copy and destructor referents.
template void opt::detail::MoveOpt<TUVScrollMesh*, TUVScrollMesh*>(TUVScrollMesh*, TUVScrollMesh*, TUVScrollMesh*, opt::detail::IsPODTag<false>);

// FUNCTION: SHH 0x102bbeb0 ??$Prop_AddGrpList__@UTUVScrollMesh@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTUVScrollMesh@@@@FG0H@Z
// FUNCTION: SHH 0x102baea0 ??0TRndVisualHint_UVMod@@QAE@ABUTMatrix3@@I@Z
// FUNCTION: SHH 0x102bb0c0 ??3TRndVisualHint_UVMod@@SAXPAX@Z
// FUNCTION: SHH 0x102bb0d0 ?Duplicate@TRndVisualHint_UVMod@@MAEPAUTRndVisualHint@@XZ
// FUNCTION: SHH 0x102bb170 ??0TRndVisualHint_UVMod@@QAE@PAU0@@Z
// FUNCTION: SHH 0x102bb2e0 ??_ETRndVisualHint_UVMod@@UAEPAXI@Z
