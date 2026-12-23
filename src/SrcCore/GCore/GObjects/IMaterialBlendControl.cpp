#include "RenderAPI.h"
#include <Slayer\standard\TPropertySystem.h>
#include "IMesh.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "IMaterialBlendControl.h"
#include "StdSequenceOptimizers.hpp"
#include "InstanceManager.h"
#include "StdRtti.h"
#include "GO.h"
// include: c:\slayer\PC
#include "../../GMesh/GMMesh.h"
#include "TInstRenderData.h"
#include "StdTimer.h"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "RndModel.hpp"
#include "StdMathInclude.h"
#include "StdAssert.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Lerp.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
INSTANCE_IMPLEMENT(IMaterialBlendControl, IEntity) // FUNCTION: SHH 0x102aa430 // FUNCTION: SHH 0x102aa440 // FUNCTION: SHH 0x102aa450 // FUNCTION: SHH 0x102aa460 // FUNCTION: SHH 0x102aa470
// Starts with an empty list of meshes to blend.
IMaterialBlendControl::IMaterialBlendControl() // FUNCTION: SHH 0x102aa4b0
{
}
// flags: /D RND_EXTERNAL



// Drops the references to the render meshes, which still belong to their models.
IMaterialBlendControl::~IMaterialBlendControl() // FUNCTION: SHH 0x102aa510
{
	ForgetMeshes();
}




// Names the icon the level editor draws for this object.
const char* IMaterialBlendControl::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102aa580
{
	return "mat_blender";
}



// Draws the editor links to each mesh and to the object it triggers when done, and fills the list of part names
// offered for each mesh.
void IMaterialBlendControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102aa590
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		bool bNoMesh = true;
		TMaterialBlendMesh& blendMesh = m_dMaterialBlendMesh[i];

		if (blendMesh.m_pMesh)
		{
			dList.Add(new TInstRenderDataLink(this, blendMesh.m_pMesh, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
			dList.Add(new TInstRenderDataLink(this, blendMesh.m_pTriggerWhenDone, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));


			TRndModel* pModel = (TRndModel*)IEngine()->Res()->Lock(blendMesh.m_pMesh->mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
			if (pModel && pModel->GetNumMeshes())
			{
				blendMesh.m_dMeshNameList.Clear();
				for (int j = 0, CountJ = pModel->GetNumMeshes(); j < CountJ; ++j)
				{
					TRndMeshStatic* pMesh = pModel->GetMesh(j);
					bNoMesh = false;
					blendMesh.m_dMeshNameList.Add(pMesh->GetName());
				}
			}
		}

		if (bNoMesh)
		{
			blendMesh.m_dMeshNameList.Clear();
			blendMesh.m_dMeshNameList.Add("None");
		}
	}
}










// Exposes the list of meshes to blend, each with its own blend settings.
void IMaterialBlendControl::Prop_Serialize() // FUNCTION: SHH 0x102aaa60
{
	IObject::Prop_Serialize();

	TProperty* pProp = GetScriptDef()->Prop_AddGrpList_("Meshes", m_dMaterialBlendMesh, 256, 0, __FILE__, __LINE__);
}




// Splits each scene mesh name of the form "sector:mesh" and looks up the sector's index. Warns about a name
// without a colon.
void IMaterialBlendControl::InitInLevel() // FUNCTION: SHH 0x102aaad0
{
	IObject::InitInLevel();

	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	const TArray<TString>& dSectorNames = pWorld->GetSectorFileNames();

#define SECTOR_NAME_LENGTH 256
	char SectorName[SECTOR_NAME_LENGTH];
	TIDString SectorString;

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];

		if (!Mesh.m_SceneMeshName.IsEmpty())
		{
			const char* pMeshName = StrChr(*Mesh.m_SceneMeshName, ':');
			if (!pMeshName)
			{
				Warning(WARNING_LevelDesign, TString("IMaterialBlendControl %s is trying to use a mesh that is named incorrectly. Mesh name: \"%s\".", *m_instanceName.ToString(), *Mesh.m_SceneMeshName));
				continue;
			}

			int SectorNameLength = pMeshName - *Mesh.m_SceneMeshName;
			ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
			StrNCpy(SectorName, *Mesh.m_SceneMeshName, SectorNameLength);
			SectorName[SectorNameLength] = 0;
			SectorString = TIDString(SectorName);

			for (unsigned int j = 0; j < pWorld->GetNumOfSectors(); ++j)
			{
				if (SectorString == TIDString(*dSectorNames[j]))
				{
					Mesh.m_SceneMeshNameId = TIDString(pMeshName + 1);
					Mesh.m_SectorIndex = j;
					break;
				}
			}
		}
	}
}


// Looks up the render meshes to blend: the named parts of each linked mesh object, and the named mesh in the
// world sector if that sector is loaded.
void IMaterialBlendControl::FindMeshes() // FUNCTION: SHH 0x102ab000
{
	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];
		if (Mesh.m_pMesh && Mesh.m_pMesh->m_pMesh)
		{
			TResource<TRndModel>& pRndModel = Mesh.m_pMesh->m_pMesh->m_pModel;
			if (pRndModel.IsPtrValid() && pRndModel->GetNumMeshes() != 0)
			{
				if (!Mesh.m_dSubMeshList.IsEmpty())
				{
					int ReserveAmount = Mesh.m_dSubMeshList.Length();
					if (!Mesh.m_SceneMeshNameId.IsEmpty())
						++ReserveAmount;

					Mesh.m_dSubMesh.SetLength(ReserveAmount, 0);
					for (int x = 0, CountX = Mesh.m_dSubMesh.Length(); x < CountX; ++x)
						Mesh.m_dSubMesh[x] = 0;
				}

				for (int x = 0, CountX = Mesh.m_dSubMeshList.Length(); x < CountX; ++x)
				{
					TString& MeshString = Mesh.m_dSubMeshList[x];
					for (int j = 0, CountJ = pRndModel->GetNumMeshes(); j < CountJ; ++j)
					{
						TRndMeshStatic* pMesh = pRndModel->GetMesh(j);
						if (StrICmp(pMesh->GetName(), *MeshString) == 0)
						{
							Mesh.m_dSubMesh[x] = pMesh;
							break;
						}
					}
				}
			}
		}

		if (!Mesh.m_SceneMeshNameId.IsEmpty() && Mesh.m_SectorIndex != -1)
		{
			TResource<TRndWorld>& World = TRndWorld::GetWorld();
			if (World.IsPtrValid())
			{
				TRndWorld* pWorld = &(*World);
				TResource<TRndSector> Sector = pWorld->GetSector(Mesh.m_SectorIndex, false);
				if (Sector.IsPtrValid())
				{
					TRndSector* pSector = Sector.GetPtr();
					for (int j = 0, CountJ = pSector->GetModelCount(); j < CountJ; ++j)
					{
						TResource<TRndModel>& Model = pSector->GetModel(j);
						if (!Model.IsPtrValid())
							continue;

						TRndModel* pModel = &(*Model);
						unsigned short MeshIndex;
						if (!pModel->GetMesh(Mesh.m_SceneMeshNameId, MeshIndex))
							continue;

						if (Mesh.m_dSubMesh.IsEmpty())
						{
							Mesh.m_dSubMesh.SetLength(1, 0);
							Mesh.m_dSubMesh[0] = 0;
						}

						Mesh.m_dSubMesh[Mesh.m_dSubMesh.Length() - 1] = pModel->GetMesh(MeshIndex);
						break;
					}
				}
			}
		}
	}
}



















// Drops the references to the render meshes. The next trigger has to look them up again.
void IMaterialBlendControl::ForgetMeshes() // FUNCTION: SHH 0x102ab540
{
	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		mesh.m_dSubMesh.Clear();
	}
}


// Moves each running blend forwards or backwards, passes the progress (0 to 1) to the meshes and fires the
// linked object at the end. A mesh that holds its last frame keeps running after a forward blend. Once nothing
// is blending, it stops ticking and forgets the meshes.
void IMaterialBlendControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102ab5a0
{
	TScopeTimer st_IMaterialBlendControl_Tick(__FILE__, __LINE__, "IMaterialBlendControl_Tick");

	bool IsFinished = true;

	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];

		if (!Mesh.m_IsBlending)
			continue;

		if (Mesh.m_pMesh && Mesh.m_pMesh->m_pMesh && Mesh.m_pMesh->m_pMesh->m_pModel.CanBeStreamed() && !Mesh.m_pMesh->m_pMesh->m_pModel.IsResourceValid())
		{
			Mesh.m_IsBlending = false;
			continue;
		}

		if (!Mesh.m_pMesh && Mesh.m_dSubMesh.IsEmpty())
		{
			Mesh.m_IsBlending = false;
			continue;
		}

		if (!Mesh.m_SceneMeshName.IsEmpty())
		{
			if (Mesh.m_SectorIndex == -1)
			{
				Mesh.m_IsBlending = false;
				continue;
			}

			TResource<TRndSector> Sector = pWorld->GetSector(Mesh.m_SectorIndex, false);
			if (Mesh.m_SceneMeshNameId.IsEmpty() || !Sector.IsPtrValid())
			{
				Mesh.m_IsBlending = false;
				continue;
			}
		}

		if (Mesh.m_IsBlending)
		{
			if (!Mesh.m_BlendingReversed)
			{
				Mesh.m_Timer += params.elapsed;
				if (Mesh.m_Timer >= Mesh.m_BlendTime)
				{
					if (!Mesh.m_SentTrigger && Mesh.m_pTriggerWhenDone)
					{
						Mesh.m_SentTrigger = true;
						SendTrigger(Mesh.m_pTriggerWhenDone, false);
					}
					if (!Mesh.m_HoldOnLastFrame)
						Mesh.m_IsBlending = false;
				}
			}
			else
			{
				Mesh.m_Timer -= params.elapsed;
				if (Mesh.m_Timer <= 0.0f)
				{
					if (!Mesh.m_SentTrigger && Mesh.m_pTriggerWhenReversed)
					{
						Mesh.m_SentTrigger = true;
						SendTrigger(Mesh.m_pTriggerWhenReversed, false);
					}
					Mesh.m_IsBlending = false;
				}
			}

			Mesh.m_Timer = MClamp(Mesh.m_Timer, 0.0f, Mesh.m_BlendTime);
		}

		float Scale = Mesh.m_Timer / Mesh.m_BlendTime;

		if (!Mesh.m_dSubMesh.IsEmpty())
		{
			for (int x = 0, CountX = Mesh.m_dSubMesh.Length(); x < CountX; ++x)
			{
				TRndRenderable* pRnd = Mesh.m_dSubMesh[x];
				if (!pRnd)
					continue;

				pRnd->VisualHint_Lerp(Scale, TResource<TRndMaterial>::Null);
			}
		}
		else
		{
			if (!Mesh.m_pMesh || !Mesh.m_pMesh->m_pMesh)
				continue;

			TResource<TRndModel>& pModel = Mesh.m_pMesh->m_pMesh->m_pModel;
			if (!pModel.IsResourceValid())
				continue;

			pModel->VisualHint_Lerp(Scale, TResource<TRndMaterial>::Null);
		}

		IsFinished = false;
	}

	if (IsFinished)
	{
		SetManagerFlags(managerFlags & ~8);
		ForgetMeshes();
	}
}




















// Starts blending all listed meshes towards their target material.
void IMaterialBlendControl::Trigger() // FUNCTION: SHH 0x102abc20
{
	FindMeshes();
	StartBlend();
}




// Starts blending all listed meshes back to their original material.
void IMaterialBlendControl::UnTrigger() // FUNCTION: SHH 0x102abc40
{
	FindMeshes();
	ReverseBlend();
}




// Runs every blend forwards from wherever it stands now. Entries without a loaded mesh are skipped.
void IMaterialBlendControl::StartBlend() // FUNCTION: SHH 0x102abc60
{
	SetManagerFlags(managerFlags | 8);

	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		if ((!mesh.m_pMesh || !mesh.m_pMesh->Mesh() || !mesh.m_pMesh->Mesh()->m_pModel.IsPtrValid()) && mesh.m_dSubMesh.IsEmpty())
			continue;

		mesh.m_IsBlending = true;
		mesh.m_SentTrigger = false;
		mesh.m_BlendingReversed = false;
	}
}




// Runs every blend backwards from wherever it stands now. Entries without a loaded mesh are skipped.
void IMaterialBlendControl::ReverseBlend() // FUNCTION: SHH 0x102abda0
{
	SetManagerFlags(managerFlags | 8);

	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		if ((!mesh.m_pMesh || !mesh.m_pMesh->Mesh() || !mesh.m_pMesh->Mesh()->m_pModel.IsPtrValid()) && mesh.m_dSubMesh.IsEmpty())
			continue;

		mesh.m_IsBlending = true;
		mesh.m_SentTrigger = false;
		mesh.m_BlendingReversed = true;
	}
}




















// Starts as an idle one second blend with no mesh and no linked triggers.
TMaterialBlendMesh::TMaterialBlendMesh() // FUNCTION: SHH 0x102abee0
	: m_Timer(0.0f), m_BlendTime(1.0f), m_SectorIndex(-1), m_pMesh(0), m_pTriggerWhenDone(0), m_pTriggerWhenReversed(0),
	  m_SentTrigger(false), m_IsBlending(false), m_BlendingReversed(false), m_HoldOnLastFrame(false)
{
	if (TGO::RunningEditor())
		m_dMeshNameList.Add("None");
}




// Exposes the mesh object or scene mesh, the parts to blend, the blend time in seconds, the hold option, and
// the objects to trigger at the end of a forward or reverse blend.
void TMaterialBlendMesh::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102ac040
{
	TProperty* pProp = 0;

	pProp = pScriptDef->Prop_AddInstPtr("Mesh", m_pMesh, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Mesh to use for material blending.");

	pProp = pScriptDef->Prop_AddComp("Scene Mesh", m_SceneMeshName, 0, esctModel);
	pProp->SetHelpText("The names of the meshes in the scene file.");

	pProp = pScriptDef->Prop_AddFlt("Blend Time", m_BlendTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Time to blend between materials.");

	pProp = pScriptDef->Prop_AddBool("Hold on last frame", m_HoldOnLastFrame, 0);
	pProp->SetHelpText("When the material blend is done the target material will render.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger when done", m_pTriggerWhenDone, 0);
	pProp->SetHelpText("Trigger this object when the blend is done blending forward.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger when reversed", m_pTriggerWhenReversed, 0);
	pProp->SetHelpText("Trigger this object when the blend is done blending reverse.");

	if (TGO::RunningEditor())
	{
		pProp = pScriptDef->Prop_AddDataDrpStrList("Mesh Names", m_dSubMeshList, 256, 0, m_dMeshNameList);
	}
	else
	{
		pScriptDef->Prop_AddStrList("Mesh Names", m_dSubMeshList, 256, 0);
	}
}


// FUNCTION: SHH 0x102acca0 ??1?$IInstancePtr@UIMesh@@@@QAE@XZ
// FUNCTION: SHH 0x102accb0 ??0?$TArray@PAUTRndRenderable@@@@QAE@XZ
// FUNCTION: SHH 0x102acd30 ??1?$TArray@PAUTRndRenderable@@@@UAE@XZ
// FUNCTION: SHH 0x102ace20 ?Clear@?$TArray@PAUTRndRenderable@@@@QAEXXZ
// FUNCTION: SHH 0x102acea0 ?OnHeapSwitch@?$TArray@PAUTRndRenderable@@@@UAEXXZ
// FUNCTION: SHH 0x102acee0 ?OnHeapReset@?$TArray@PAUTRndRenderable@@@@UAEXXZ
// FUNCTION: SHH 0x102acfa0 ?SetLength@?$TArray@PAUTRndRenderable@@@@QAEXHABQAUTRndRenderable@@@Z
// FUNCTION: SHH 0x102ad0a0 ??0?$TArray@UTMaterialBlendMesh@@@@QAE@XZ
// FUNCTION: SHH 0x102ad120 ??1?$TArray@UTMaterialBlendMesh@@@@UAE@XZ
// FUNCTION: SHH 0x102ad220 ?OnHeapSwitch@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ
// FUNCTION: SHH 0x102ad260 ?OnHeapReset@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ
// FUNCTION: SHH 0x102ad330 ??_E?$TArray@PAUTRndRenderable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102ad370 ??_G?$TArray@UTMaterialBlendMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102ad3b0 ?At@?$TArray@PAUTRndRenderable@@@@QAEAAPAUTRndRenderable@@H@Z
// FUNCTION: SHH 0x102ad4a0 ?Erase@?$TArray@PAUTRndRenderable@@@@QAEXPAPAUTRndRenderable@@0@Z
// FUNCTION: SHH 0x102ad580 ?Expand@?$TArray@PAUTRndRenderable@@@@AAEXH@Z
// FUNCTION: SHH 0x102ad620 ?At@?$TArray@UTMaterialBlendMesh@@@@QAEAAUTMaterialBlendMesh@@H@Z
// FUNCTION: SHH 0x102ad720 ??$Destroy@PAUTMaterialBlendMesh@@@opt@@YAXPAUTMaterialBlendMesh@@0@Z
// FUNCTION: SHH 0x102ae970 ?SetAllocLength@?$TArray@PAUTRndRenderable@@@@QAEXH@Z
// FUNCTION: SHH 0x102aeee0 ?Remove@?$TArray@UTMaterialBlendMesh@@@@QAE_NH@Z
// FUNCTION: SHH 0x102af180 ??0?$TArray@PAUTRndRenderable@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102af250 ?Reset@?$TArray@PAUTRndRenderable@@@@QAEXXZ
// FUNCTION: SHH 0x102af390 ?Add@?$TArray@PAUTRndRenderable@@@@QAEHABQAUTRndRenderable@@@Z
// FUNCTION: SHH 0x102af4f0 ?Allocate@?$TArray@PAUTRndRenderable@@@@CAPAPAUTRndRenderable@@H@Z
// FUNCTION: SHH 0x102af540 ?Erase@?$TArray@UTMaterialBlendMesh@@@@QAEXPAUTMaterialBlendMesh@@0@Z
// FUNCTION: SHH 0x102af640 ?Expand@?$TArray@UTMaterialBlendMesh@@@@AAEXH@Z
// FUNCTION: SHH 0x102af760 ?MoveToNewBuffer@?$TArray@PAUTRndRenderable@@@@AAEXXZ
// FUNCTION: SHH 0x102af810 ??$Add@PBQAUTRndRenderable@@@?$TArray@PAUTRndRenderable@@@@QAEXPBQAUTRndRenderable@@0@Z
// FUNCTION: SHH 0x102af850 ?SetAllocLength@?$TArray@UTMaterialBlendMesh@@@@QAEXH@Z
// FUNCTION: SHH 0x102afa10 ?Allocate@?$TArray@UTMaterialBlendMesh@@@@CAPAUTMaterialBlendMesh@@H@Z
// FUNCTION: SHH 0x102afc00 ?CreateInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102afd80 ?GetTypeInfo@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102afdb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@MAEPAUIInstance@@XZ
































// FUNCTION: SHH 0x102af300 ?Add@?$TArray@PAUTRndRenderable@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x102ae890 ??4?$TArray@PAUTRndRenderable@@@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x102adaa0 ??1?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAE@XZ

// FUNCTION: SHH 0x102adb70 ?GetTypeInfo@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x102adba0 ?IsTypeOf@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x102adc20 ?GetParentTypeInfo@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x102adc50 ?GetTypeName@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEPBDXZ

// FUNCTION: SHH 0x102adc70 ?NewProperty@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x102add50 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x102add80 ?GetValue@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAUTMaterialBlendMesh@@QAXF@Z

// FUNCTION: SHH 0x102ade20 ?SetValue@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEXPAXABQAUTMaterialBlendMesh@@F@Z

// FUNCTION: SHH 0x102adf50 ?SerializeList@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x102ae0b0 ?SerializeItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x102ae110 ?ConstrainItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x102ae150 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x102ae200 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x102ae2f0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x102ae330 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x102ae370 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x102ae3d0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x102ae450 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x102ae500 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMaterialBlendMesh@@@@QAX@Z

// FUNCTION: SHH 0x102ae560 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMaterialBlendMesh@@QAXF@Z

// FUNCTION: SHH 0x102ae620 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x102aef50 ??$rtti_cast@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@@@YAPAU?$TProperty_GroupList@UTMaterialBlendMesh@@@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x102aeb20 ?SetLength@?$TArray@UTMaterialBlendMesh@@@@QAEXHABUTMaterialBlendMesh@@@Z

// FUNCTION: SHH 0x102aec70 ?Add@?$TArray@UTMaterialBlendMesh@@@@QAEHABUTMaterialBlendMesh@@@Z

// FUNCTION: SHH 0x102af6e0 ?MoveToNewBuffer@?$TArray@UTMaterialBlendMesh@@@@AAEXXZ

// FUNCTION: SHH 0x102aca90 ??_GIMaterialBlendControl@@UAEPAXI@Z // Generated by the blend control lifetime path and pending compile verification.
// FUNCTION: SHH 0x102ad780 ??$Prop_AddGrpList__@UTMaterialBlendMesh@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMaterialBlendMesh@@@@FG0H@Z
// FUNCTION: SHH 0x102adac0 ??1TMaterialBlendMesh@@QAE@XZ // Generated by the array element lifetime path and pending compile verification.
// FUNCTION: SHH 0x102ae6a0 ??_G?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEPAXI@Z // Generated by the group list property lifetime path and pending compile verification.
// FUNCTION: SHH 0x102ae6e0 ??4TMaterialBlendMesh@@QAEAAU0@ABU0@@Z // Generated by the array element assignment path and pending compile verification.
// FUNCTION: SHH 0x102aefc0 ??0TMaterialBlendMesh@@QAE@ABU0@@Z // Generated by the array element copy path and pending compile verification.
// FUNCTION: SHH 0x102aff50 ??_G?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAEPAXI@Z // Generated by the script definition lifetime path and pending compile verification.

// FUNCTION: SHH 0x102afa60 ??$UninitializedCopy@PAUTMaterialBlendMesh@@PAU1@@opt@@YAXPAUTMaterialBlendMesh@@00@Z

// FUNCTION: SHH 0x102afb30 ??$MoveOpt@PAUTMaterialBlendMesh@@PAU1@@detail@opt@@YAXPAUTMaterialBlendMesh@@00U?$IsPODTag@$0A@@01@@Z


// FUNCTION: SHH 0x102ae850 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x102acc70 ??_GTRndVisualHint_Lerp@@UAEPAXI@Z
