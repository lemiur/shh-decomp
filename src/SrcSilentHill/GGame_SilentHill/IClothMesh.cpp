#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "IClothMesh.h"
#include "InstanceManager.h"
#include "GO.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/Engine/eGraphics/Geometry/RndClothMeshInterface.h"
#include "RndModel.hpp"
#include "SHV_CharClassNames.h"
INSTANCE_IMPLEMENT(IClothMesh, IMesh) // FUNCTION: SHH 0x10ed9b50 // FUNCTION: SHH 0x10ed9b60 // FUNCTION: SHH 0x10ed9b70 // FUNCTION: SHH 0x10ed9b80 // FUNCTION: SHH 0x10ed9b90







































































// Starts untriggered, with the cloth enabled. By default, triggering lets go of all attachment points at once
// and untriggering attaches them again. In the editor, the list of cloth parts starts with "None".
IClothMesh::IClothMesh() // FUNCTION: SHH 0x10ed9bd0
	: m_bReleaseVertsRandomly(false), m_bAttachVertsRamdomly(false),
	  m_releaseTime(0.00001f), m_attachTime(0.0f), m_bTriggered(false), m_pLinkedObject(0),
	  m_bEnableAtStartup(true), m_bEnableWhenTriggered(false), m_bDisableWhenUntriggered(false), m_bAttachVertsOnUntrigger(true), m_bReleaseVertsOnTrigger(true)
{
	m_dClothMeshes.Reset();
	m_dSubMeshNames.Reset();
	m_timerGroup = 7;
	unk40C.Reset();
	if (TGO::RunningEditor())
	{
		TString none("None");
		unk40C.Add(none);
	}
}

#include "../../Slayer/StdGlobal/EGInterface.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

// Tells every cloth part that the object was triggered. Switches the cloth on if the settings ask for it.
void IClothMesh::Trigger() // FUNCTION: SHH 0x10ed9d70
{
	Parent::Trigger();
	m_bTriggered = true;
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Trigger(m_bEnableWhenTriggered);

	}
}
// Tells every cloth part that the trigger ended. Switches the cloth off if the settings ask for it.
void IClothMesh::UnTrigger() // FUNCTION: SHH 0x10ed9de0
{
	Parent::UnTrigger();
	m_bTriggered = false;
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Untrigger(m_bDisableWhenUntriggered);

	}
}
// Lets each cloth part continue its gradual release or reattachment.
void IClothMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ed9e50
{
	Parent::Tick(params);
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Tick(params.elapsed);
	}
}
// Exposes the release and attach options, the linked object, the enable options and the cloth part names.
void IClothMesh::Prop_Serialize() // FUNCTION: SHH 0x10ed9ec0
{
	GetClassScriptDef()->Prop_AddBool("Release Random Vertices", m_bReleaseVertsRandomly, 0);
	GetClassScriptDef()->Prop_AddBool("Attach Random Vertices", m_bAttachVertsRamdomly, 0);
	GetClassScriptDef()->Prop_AddFlt("Release Time", m_releaseTime, 0, 0.00001f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Attach Time", m_attachTime, 0, 0.00001f, 1.0e38f);
	GetClassScriptDef()->Prop_AddInstPtr("Linked Object", m_pLinkedObject, 0);
	GetClassScriptDef()->Prop_AddBool("Enable when triggered", m_bEnableWhenTriggered, 0);
	GetClassScriptDef()->Prop_AddBool("Release vertices when triggered", m_bReleaseVertsOnTrigger, 0);
	GetClassScriptDef()->Prop_AddBool("Disable when untriggered", m_bDisableWhenUntriggered, 0);
	GetClassScriptDef()->Prop_AddBool("Attach vertices when untriggered", m_bAttachVertsOnUntrigger, 0);
	GetClassScriptDef()->Prop_AddBool("Enable at startup", m_bEnableAtStartup, 0);






	if (TGO::RunningEditor())
	{
		GetClassScriptDef()->Prop_AddDataDrpStrList("Sub Mesh Names", m_dSubMeshNames, 256, 0, unk40C);
	}

	else
		GetClassScriptDef()->Prop_AddStrList("Sub Mesh Names", m_dSubMeshNames, 256, 0);
	Parent::Prop_Serialize();
}
// Lets the object tick. With a linked object, it skips the mesh setup and so loads no model of its own.
bool IClothMesh::Init() // FUNCTION: SHH 0x10eda0e0
{
	if (m_pLinkedObject.GetPtr())
	{
		if (!IObject::Init())
			return false;
	}
	else if (!Parent::Init())
		return false;
	SetManagerFlags(MANAGERFLAG_UNK8);
	return true;
}
// Returns true if this part of a model is simulated as cloth.
bool IClothMesh::IsClothMesh(TRndMeshStatic* pRndMesh) // FUNCTION: SHH 0x10eda140
{
	return pRndMesh->GetClothMeshInterface() != 0;
}
// Fills the editor's list of cloth part names from the model file, or with "None" if it has no cloth.
void IClothMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10eda160
{
	Parent::SlayEd_QueryDrawInfo(dList);
	TRndModel* pModel = (TRndModel*)IEngine()->Res()->Lock(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	if (pModel)
	{
		unk40C.Clear();
		bool bFound = false;
		for (int i = pModel->GetNumMeshes() - 1; i >= 0; --i)
		{
			TRndMeshStatic* pRndMesh = pModel->GetMesh(i);
			if (IsClothMesh(pRndMesh))
			{
				bFound = true;
				unk40C.Add(pRndMesh->GetName());
			}
		}
		if (!bFound)
		{
			unk40C.Add(TString("None"));
		}
	}
}
// Returns the model's first cloth part with this name, or null. Parts that are not cloth are skipped.
TRndMeshStatic* IClothMesh::FindRndClothMeshByName(const TRndModel* pRndModel, const TString& meshName) // FUNCTION: SHH 0x10eda300
{
	for (int i = 0, count = pRndModel->GetNumMeshes(); i < count; ++i)
	{
		TRndMeshStatic* pMesh = pRndModel->GetMesh(i);
		if (TString(pMesh->GetName()) == meshName && IsClothMesh(pMesh))
			return pMesh;
	}
	return 0;
}
// Deletes the mesh, even one that SetupMeshes() took from the linked object.
IClothMesh::~IClothMesh() // FUNCTION: SHH 0x10eda440
{
	delete m_pMesh;
	m_pMesh = 0;
}
// Creates a TClothMesh for each named cloth part, or for all cloth parts of the model if none is named.
void IClothMesh::SetupMeshes() // FUNCTION: SHH 0x10eda520
{
	Parent::SetupMeshes();

	if (m_pLinkedObject.GetPtr())
	{

		ASSERTMSG(m_pLinkedObject->Mesh(), TString("IClothMesh cannot link to object %s that object has no mesh", m_pLinkedObject->m_instanceName.ToCharPtr()));



		m_pMesh = m_pLinkedObject->Mesh();
	}

	if (m_dSubMeshNames.Length())
	{


		for (int i = 0, subMeshCount = m_dSubMeshNames.Length(); i < subMeshCount; ++i)
		{
			TRndMeshStatic* pRndMesh = FindRndClothMeshByName(m_pMesh->m_pModel.GetPtr(), m_dSubMeshNames[i]);
			if (pRndMesh)
			{
				TClothMesh& newClothMesh = m_dClothMeshes.AddAndGet(TClothMesh());
				TClothMeshInitInfo initInfo;
				initInfo.m_pParent = this;
				initInfo.m_pRndMesh = pRndMesh;
				initInfo.m_bEnable = m_bEnableAtStartup;
				newClothMesh.Init(initInfo);
			}
		}
	}
	else
	{


		for (int i = 0, subMeshCount = m_pMesh->m_pModel->GetNumMeshes(); i < subMeshCount; ++i)
		{
			TRndMeshStatic* pRndMesh = m_pMesh->m_pModel->GetMesh(i);
			if (IsClothMesh(pRndMesh))
			{
				TClothMesh& newClothMesh = m_dClothMeshes.AddAndGet(TClothMesh());
				TClothMeshInitInfo initInfo;
				initInfo.m_pParent = this;
				initInfo.m_pRndMesh = pRndMesh;
				initInfo.m_bEnable = m_bEnableAtStartup;
				newClothMesh.Init(initInfo);
			}
		}
	}


	if (!m_dClothMeshes.Length())
	{
		Warning(WARNING_LevelDesign, TString("Trying To Create an IClothMesh with a model that has no cloth meshes"));
	}
}
void IClothMesh::DeleteMeshes() // FUNCTION: SHH 0x10edaa80
{
	m_dClothMeshes.Clear();
}


// Starts without a parent or a model part. Init() supplies both.
TClothMesh::TClothMesh() // FUNCTION: SHH 0x10edaaa0
	: m_pParent(0), m_pRndMesh(0), m_numberOfVerticesReleased(0), m_numberOfVerticesToAlterPerSecond(0.0f)
{}

// Copies everything but the list of released attachment points, which stays empty.
TClothMesh::TClothMesh(const TClothMesh& other) // FUNCTION: SHH 0x10edaaf0
{
	m_pParent = other.m_pParent;
	m_pRndMesh = other.m_pRndMesh;
	m_numberOfVerticesReleased = other.m_numberOfVerticesReleased;
	m_numberOfVerticesToAlterPerSecond = other.m_numberOfVerticesToAlterPerSecond;
}
// Binds to a cloth part of the model and works out how many points to release per second. Returns true.
bool TClothMesh::Init(const TClothMeshInitInfo& initInfo) // FUNCTION: SHH 0x10edab40
{
	m_pRndMesh = initInfo.m_pRndMesh;

	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pParent = initInfo.m_pParent;
	m_numberOfVerticesReleased = 0;
	m_dbReleasedVertexList.SetLength(GetNumberOfVertices(), false);
	m_numberOfVerticesToAlterPerSecond =
		static_cast<float>(m_dbReleasedVertexList.Length()) / m_pParent->GetReleaseTime();
	Enable(initInfo.m_bEnable);
	return true;
}

// If the settings allow it, lets go of attachment points in random order while triggered, and attaches them
// again afterwards. The release time sets the speed of both; the attach time has no effect.
void TClothMesh::Tick(float elapsed) // FUNCTION: SHH 0x10edac20
{
	if ((!m_pParent->Triggered() && m_numberOfVerticesReleased == 0) ||
		(m_pParent->Triggered() && m_numberOfVerticesReleased >= m_dbReleasedVertexList.Length()))
		return;

	if (m_pParent->Triggered() && m_pParent->ReleaseVerts())
	{
		int numberOfVerticesToAlter = MMin(Ceil(elapsed * m_numberOfVerticesToAlterPerSecond), m_dbReleasedVertexList.Length() - m_numberOfVerticesReleased);
		while (numberOfVerticesToAlter > 0)
		{
			int vertex = TGO::RandInt(m_dbReleasedVertexList.Length());
			if (m_dbReleasedVertexList[vertex])
			{
				bool bLookForward = TGO::RandInt(2) == 1;
				int startVertex = vertex;
				while (m_dbReleasedVertexList[vertex])
				{
					if (bLookForward)
					{
						++vertex;
						if (vertex >= m_dbReleasedVertexList.Length())
						{
							bLookForward = false;
							vertex = startVertex;
						}
					}
					else
					{
						--vertex;
						if (vertex < 0)
						{
							bLookForward = true;
							vertex = startVertex;
						}
					}
				}
			}

			m_dbReleasedVertexList.At(vertex) = true;
			++m_numberOfVerticesReleased;
			ReleaseVertex(vertex);
			--numberOfVerticesToAlter;
		}
	}


	else if (!m_pParent->Triggered() && m_pParent->AttachVerts())
	{
		int numberOfVerticesToAlter = MMin(Ceil(elapsed * m_numberOfVerticesToAlterPerSecond), m_numberOfVerticesReleased);
		while (numberOfVerticesToAlter > 0)
		{
			int vertex = TGO::RandInt(m_dbReleasedVertexList.Length());
			if (!m_dbReleasedVertexList[vertex])
			{
				bool bLookForward = TGO::RandInt(2) == 1;
				int startVertex = vertex;
				while (!m_dbReleasedVertexList[vertex])
				{
					if (bLookForward)
					{
						++vertex;
						if (vertex >= m_dbReleasedVertexList.Length())
						{
							bLookForward = false;
							vertex = startVertex;
						}
					}
					else
					{
						--vertex;
						if (vertex < 0)
						{
							bLookForward = true;
							vertex = startVertex;
						}
					}
				}
			}

			m_dbReleasedVertexList.At(vertex) = false;
			--m_numberOfVerticesReleased;
			BindVertex(vertex);
			--numberOfVerticesToAlter;
		}
	}
}

// Switches the cloth on if bEnable is set. If points are to be released on trigger, but not randomly, lets go
// of all of them at once; the random release happens in Tick().
void TClothMesh::Trigger(bool bEnable) // FUNCTION: SHH 0x10edb020
{
	if (bEnable)
	{
		Enable(true);
	}

	if (!m_pParent->GetReleaseVertsRandomly() &&
		m_numberOfVerticesReleased != m_dbReleasedVertexList.Length() && m_pParent->ReleaseVerts())
	{
		for (int i = 0, nVertices = m_dbReleasedVertexList.Length(); i < nVertices; ++i)
		{
			if (!m_dbReleasedVertexList[i])
			{
				ReleaseVertex(i);
				m_dbReleasedVertexList.At(i) = true;
				++m_numberOfVerticesReleased;
			}
		}
	}
}
void TClothMesh::Untrigger(bool bDisable) // FUNCTION: SHH 0x10edb100
{
	if (!m_pParent->GetAttachVertsRandomly() && m_numberOfVerticesReleased && m_pParent->AttachVerts())
	{
		Reset();
	}
	if (bDisable)
	{
		Enable(false);
	}
}

// Marks all points as attached and asks the cloth to return to its bind pose.
void TClothMesh::Reset() // FUNCTION: SHH 0x10edb160
{
	m_numberOfVerticesReleased = 0;

	for (int i = 0, count = m_dbReleasedVertexList.Length(); i < count; ++i)
	{
		m_dbReleasedVertexList.At(i) = false;
	}
	ResetVertices();
}

// Returns the number of attachment points that pin the cloth, not the number of vertices in the mesh.
unsigned int TClothMesh::GetNumberOfVertices() // FUNCTION: SHH 0x10edb1c0
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	return m_pRndMesh->GetClothMeshInterface()->GetNumberOfAttachmentBindings();

}
void TClothMesh::ReleaseVertex(unsigned int vertex) // FUNCTION: SHH 0x10edb230
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->SetEnableAttachmentBinding(vertex, false);

}
void TClothMesh::BindVertex(unsigned int vertex) // FUNCTION: SHH 0x10edb2a0
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->SetEnableAttachmentBinding(vertex, true);

}
void TClothMesh::ResetVertices() // FUNCTION: SHH 0x10edb310
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->Reset();

}
void TClothMesh::Enable(bool bEnable) // FUNCTION: SHH 0x10edb380
{
	m_pRndMesh->GetClothMeshInterface()->SetEnabled(bEnable);

}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10edbb00 ??_EIClothMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10edbb40 ??1TClothMesh@@QAE@XZ

// FUNCTION: SHH 0x10edc730 ??4TClothMesh@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10edce10 ??_G?$TScriptDefTemplate@UIClothMesh@@@@UAEPAXI@Z

struct TClothMesh;

// FUNCTION: SHH 0x10edc940 ?Reset@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x10edca80 ??$Add@PB_N@?$TArray@_N@@QAEXPB_N0@Z



// FUNCTION: SHH 0x10edbb60 ??0?$TArray@UTClothMesh@@@@QAE@XZ

// FUNCTION: SHH 0x10edbbe0 ??1?$TArray@UTClothMesh@@@@UAE@XZ

// FUNCTION: SHH 0x10edbce0 ?Clear@?$TArray@UTClothMesh@@@@QAEXXZ

// FUNCTION: SHH 0x10edbd70 ?Reset@?$TArray@UTClothMesh@@@@QAEXXZ

// FUNCTION: SHH 0x10edbe30 ?OnHeapSwitch@?$TArray@UTClothMesh@@@@UAEXXZ

// FUNCTION: SHH 0x10edbe70 ?OnHeapReset@?$TArray@UTClothMesh@@@@UAEXXZ

// FUNCTION: SHH 0x10edbf80 ?At@?$TArray@UTClothMesh@@@@QAEAAUTClothMesh@@H@Z

// FUNCTION: SHH 0x10edc070 ?Add@?$TArray@UTClothMesh@@@@QAEHABUTClothMesh@@@Z

// FUNCTION: SHH 0x10edc230 ??$Destroy@PAUTClothMesh@@@opt@@YAXPAUTClothMesh@@0@Z

// FUNCTION: SHH 0x10edc2a0 ?Expand@?$TArray@UTClothMesh@@@@AAEXH@Z

// FUNCTION: SHH 0x10edc340 ?MoveToNewBuffer@?$TArray@UTClothMesh@@@@AAEXXZ

// FUNCTION: SHH 0x10edc3c0 ?SetAllocLength@?$TArray@UTClothMesh@@@@QAEXH@Z

// FUNCTION: SHH 0x10edc530 ?Allocate@?$TArray@UTClothMesh@@@@CAPAUTClothMesh@@H@Z

// FUNCTION: SHH 0x10edc640 ?Erase@?$TArray@UTClothMesh@@@@QAEXPAUTClothMesh@@0@Z

// FUNCTION: SHH 0x10edbf40 ??_E?$TArray@UTClothMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10edc9f0 ?Add@?$TArray@_N@@QAEXABU1@@Z

// FUNCTION: SHH 0x10edc870 ??4?$TArray@_N@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10edb9d0 ?GetTypeInfo@IClothMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10edba00 ?IsTypeOf@IClothMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10edbaa0 ?GetParentTypeInfo@IClothMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10edbad0 ?GetTypeName@IClothMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10edbaf0 ?IsEditorType@IClothMesh@@UBE_NXZ
// FUNCTION: SHH 0x10edcac0 ?CreateInstance@?$TScriptDefTemplate@UIClothMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10edcc40 ?GetTypeInfo@?$TScriptDefTemplate@UIClothMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10edcc70 ?CreateDefaultInstance@?$TScriptDefTemplate@UIClothMesh@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10edc580 ??$UninitializedCopy@PAUTClothMesh@@PAU1@@opt@@YAXPAUTClothMesh@@00@Z

// FUNCTION: SHH 0x10edc7a0 ??$MoveOpt@PAUTClothMesh@@PAU1@@detail@opt@@YAXPAUTClothMesh@@00U?$IsPODTag@$0A@@01@@Z

