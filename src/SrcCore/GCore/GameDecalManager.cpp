#include "StdGlobalResource.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "ILightEffectsManager.h"
#include "GameDecalManager.h"
#include "StdSequenceOptimizers.hpp"
#include "InstanceManager.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "IFXHandleManager.h"
#include "StdMem_Track.h"
#include <limits.h>
#include "XMLDataLoader.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndDecalInterface.h"
#include "StdTimer.h"
#include "../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "StdMathMatrix.h"
#include "StdMathTrig.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GO.h"
#include "StdMathTransform.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"





TDecalSurfaceParams::TDecalSurfaceParams() : m_bLeaveNoDecal(false), m_minWidth(0.0f), m_maxWidth(0.0f), m_minHeight(0.0f), m_maxHeight(0.0f), m_bWidthMustEqualHeight(true), m_bRandomRotation(true) // FUNCTION: SHH 0x101ac3e0
{
	m_type = TIDString("default");
}








// BUG: original copy constructor copies only the scalar members; m_type, m_materials, m_impactParticleFXId and m_materialFilenames stay default-constructed.
TDecalSurfaceParams::TDecalSurfaceParams(const TDecalSurfaceParams& DecalSurfaceParams) : m_bLeaveNoDecal(DecalSurfaceParams.m_bLeaveNoDecal), m_minWidth(DecalSurfaceParams.m_minWidth), m_maxWidth(DecalSurfaceParams.m_maxWidth), m_minHeight(DecalSurfaceParams.m_minHeight), m_maxHeight(DecalSurfaceParams.m_maxHeight), m_bWidthMustEqualHeight(DecalSurfaceParams.m_bWidthMustEqualHeight), m_bRandomRotation(DecalSurfaceParams.m_bRandomRotation) // FUNCTION: SHH 0x101ac4e0
{
}


TDecalSurfaceParams::~TDecalSurfaceParams() // FUNCTION: SHH 0x101ac5b0
{
	for (TResource<TRndMaterial>* pMaterial = m_materials.Begin(); pMaterial != m_materials.End(); ++pMaterial)
	{
		if (pMaterial->IsPtrValid() && IStandard->base.pIF->pRes)
			IStandard->base.pIF->Res()->Unlock(pMaterial->m_pResBase, false, false);
	}
	m_materials.Clear();
}




void TDecalSurfaceParams::Precache() // FUNCTION: SHH 0x101ac6d0
{
	for (TString* iter = m_materialFilenames.Begin(); iter != m_materialFilenames.End(); ++iter)
	{
		iter->Path_GetFullName();

		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(*iter), RESOURCETYPE_MATERIAL, 0);
	}

	if (!m_impactParticleFXId.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_impactParticleFXId);
}
void TDecalSurfaceParams::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x101ac7c0
{
	f.XML_Attr("type", m_type);
	f.XML_Attr("LeaveNoDecal", m_bLeaveNoDecal);
	f.XML_ChildValue("minWidth", m_minWidth);
	f.XML_ChildValue("minHeight", m_minHeight);
	f.XML_ChildValue("maxWidth", m_maxWidth);
	f.XML_ChildValue("maxHeight", m_maxHeight);
	f.XML_ChildValue("widthMustEqualHeight", m_bWidthMustEqualHeight);
	f.XML_ChildValue("randomRotation", m_bRandomRotation);
	f.XML_ChildValue("ImpactParticleFXID", m_impactParticleFXId);
	f.XML_ChildValueList("Material", m_materialFilenames);
	// statement
}
bool TDecalSurfaceParams::Init() // FUNCTION: SHH 0x101ac8a0
{
	if (m_materialFilenames.Length())
		m_materials.Clear();

	for (TString* pFilename = m_materialFilenames.Begin(); pFilename != m_materialFilenames.End(); ++pFilename)
	{
		pFilename->Path_GetFullName();
		TResource<TRndMaterial> material = TRndMaterial::CreateFromAsset(**pFilename);
		if (!material.IsPtrValid())
			Warning(WARNING_EnvironmentalArt, TString("Couldn't load decal material %s", **pFilename));
		else
			m_materials.Add(material);
	}
	return true;
}












TDecalTemplate::TDecalTemplate() // FUNCTION: SHH 0x101aca30
{
}

TDecalTemplate::~TDecalTemplate() // FUNCTION: SHH 0x101acaa0
{
	for (unsigned int i = 0, numi = m_SurfaceParams.Length(); i < numi; ++i)
	{
		TDecalSurfaceParams* p = m_SurfaceParams.At(i);
		if (p && p != &m_DefaultSurfaceParams)
			delete p;
	}
}



inline TDecalSurfaceParamsController::TDecalSurfaceParamsController(TDecalTemplate* pDecalTemplate) : m_pDecalTemplate(pDecalTemplate) {}
inline TDecalSurfaceParams* TDecalSurfaceParamsController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x101b60a0
{
	if (StrICmp(name, TDecalSurfaceParams::XML_GetName()) == 0)
	{
		TDecalSurfaceParams* pParams = new TDecalSurfaceParams(m_pDecalTemplate->m_DefaultSurfaceParams);
		pParams->XML_Serialize(f);
		return pParams;
	}

	if (StrICmp(name, "Defaults") == 0)
	{
		m_pDecalTemplate->m_DefaultSurfaceParams.XML_Serialize(f);
		return &m_pDecalTemplate->m_DefaultSurfaceParams;
	}


	return 0;
}


void TDecalTemplate::PreCache() // FUNCTION: SHH 0x101acbb0
{
	m_DefaultSurfaceParams.Precache();

	for (unsigned int i = 0, numi = m_SurfaceParams.Length(); i < numi; ++i)
	{
		if (m_SurfaceParams[i])
			m_SurfaceParams[i]->Precache();

	}
}
void TDecalTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x101acc30
{
	f.XML_Attr("name", m_templateName);
	f.XML_ElementInstanceList(TDecalSurfaceParamsController(this), m_SurfaceParams, INT_MAX);
}

const TDecalSurfaceParams* TDecalTemplate::GetDecalSurfaceParamsBasedOnMaterial(unsigned int surfaceMaterialId) // FUNCTION: SHH 0x101acc90
{
	const TBaseProperty* pProperty = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(surfaceMaterialId);

	for (TDecalSurfaceParams** pParams = m_SurfaceParams.Begin(); pParams != m_SurfaceParams.End(); ++pParams)
	{
		if ((*pParams)->m_type == pProperty->m_name)

			return *pParams;

	}

	return &m_DefaultSurfaceParams;
}
bool TDecalTemplate::Init() // FUNCTION: SHH 0x101acd20
{
	m_DefaultSurfaceParams.Init();

	for (unsigned int i = 0, numi = m_SurfaceParams.Length(); i < numi; i++)
	{
		if (m_SurfaceParams[i])
			m_SurfaceParams[i]->Init();

	}

	return true;
}






TDecal::TDecal() : m_pDecalGeom(0), m_bIsAlive(false) // FUNCTION: SHH 0x101acda0
{
	m_bReadyToBeRendered = false;
}

TDecal::~TDecal() // FUNCTION: SHH 0x101acdf0
{
	if (m_pDecalGeom)
	{
		m_pDecalGeom->MarkForDeletion();
		m_pDecalGeom = 0;
	}
}

void TDecal::Render() // FUNCTION: SHH 0x101ace70
{
	if (!m_bIsAlive) return;
	if (!IsMaterialValid()) return;

	if (m_pDecalGeom) m_pDecalGeom->AddToRenderList(TRndScene::GetDefaultWorldListID(), -1);

}




























































bool TDecalTemplate::SetupDecal(TDecal& theDecal, int sequenceNumber, const TVector& worldPos, const TVector& normal, unsigned int surfaceMaterialId, const TVector& ownerFacing) // FUNCTION: SHH 0x101acee0
{



	const TDecalSurfaceParams* pParams = GetDecalSurfaceParamsBasedOnMaterial(surfaceMaterialId);

	if (pParams->m_bLeaveNoDecal)
		return false;

	if (pParams->m_materials.Length())
	{
		int materialIndex = TGO::RandInt(pParams->m_materials.Length());
		theDecal.m_material = pParams->m_materials[materialIndex];
	}
	else
	{
		theDecal.m_material = TResource<TRndMaterial>::Null;
		return false;
	}

	if (!theDecal.m_material.IsPtrValid())
		return false;

	theDecal.m_Width = TGO::RandInRange(pParams->m_minWidth, pParams->m_maxWidth);
	theDecal.m_Height = TGO::RandInRange(pParams->m_minHeight, pParams->m_maxHeight);

	if (pParams->m_bWidthMustEqualHeight)
	{
		theDecal.m_Width = theDecal.m_Height;
	}

	theDecal.m_bReadyToBeRendered = true;
	theDecal.m_worldPos = worldPos;
	theDecal.m_normal = normal;




	TTimerManager::PushTimer(__FILE__, __LINE__, "NewDecalSystem");

	if (theDecal.m_material != TResource<TRndMaterial>::Null)
	{








		float surfaceNormalACosTolerance = 0.5f; bool includeNegativeTolerance = false;
		TVector up(1.0f, 0.0f, 0.0f);

		if (pParams->m_bRandomRotation)
		{
			float angle = TGO::RandInRange(0.0f, 360.0f); TRotation rot(normal, angle); TMatrix3 rotMtx = rot.ToMatrix(); up = rotMtx * up;
		}








		float depth = 36.0f; float lifetimeMS = 60000.0f; float fadeTimeMS = 1000.0f; bool allowMerge = true;

		if (MAbs(theDecal.m_normal ^ up) > 0.99f)
		{
			if (MAbs((ownerFacing ^ up) > 0.99f)) // R36: retail applies the integer absolute value to the comparison result.
				up.Set(1.0f, 0.0f, 0.0f);
			else
				up.Set(ownerFacing);
		}

		TRndDecalInterface::AddDecal(theDecal.m_worldPos + theDecal.m_normal * (depth / (double)1.2f), theDecal.m_normal * -1.0f, up, depth * 2.0, theDecal.m_Width, theDecal.m_Height, surfaceNormalACosTolerance, includeNegativeTolerance, theDecal.m_material, lifetimeMS, fadeTimeMS, allowMerge);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);


















	TFXHandle* pFX = IFXHandleManager::SpawnTransientEffect(pParams->m_impactParticleFXId);
	if (pFX)
	{


		TVector v(normal);
		if (v.x == 0.0f && v.y == 0.0f)
			v.Set(1.0f, 0.0f, 0.0f);
		else
			v.Set(0.0f, 0.0f, 1.0f);

		const TVector perpendicular = v % normal;
		TVector X;
		X = perpendicular;
		X.Normalize();

		const TVector tangent = normal % X;
		TVector Y;
		Y = tangent;
		TMatrix4 impactMat(true);
		impactMat.rx = X;
		impactMat.ry = Y;
		impactMat.rz = normal;
		impactMat.rl = worldPos;
		impactMat.Normalize();
		pFX->SetPosition(impactMat);
		pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
	}

	return true;
}

bool TDecal::Init() // FUNCTION: SHH 0x101ad730
{
	m_bIsAlive = true;
	return true;
}

void TDecal::Reset() // FUNCTION: SHH 0x101ad750
{
	if (m_pDecalGeom)
	{
		m_pDecalGeom->MarkForDeletion();
		m_pDecalGeom = 0;
	}
	m_bIsAlive = false; m_bReadyToBeRendered = false; m_material = TResource<TRndMaterial>::Null;
}

void TDecal::Kill() // FUNCTION: SHH 0x101ad7a0
{
	m_bIsAlive = false;
}

void TDecal::CreateDecalGeom(const TDecalSurfaceParams* pParams, int sequenceNumber) // STUB: SHH 0x101ad7c0 // Code-exact once StdMathVector.h has the inline Cross (X360 stdmathvector.h:250) and lines 458 and 460 call Cross(T, m_normal) and Cross(m_normal, X).
{

	TQuat q;
	TMatrix4 Mat;
	TAxisAngle axisAngle;
	TVector T, X, Z;
	TVector V0, V1, V2, V3;

	T.x = m_normal.x;
	T.y = m_normal.y;
	T.z = m_normal.z;

	if (T.x == 0.0f && T.y == 0.0f)
		T.Set(1.0f, 0.0f, 0.0f);
	else
		T.Set(0.0f, 0.0f, 1.0f);

	X = Cross(T, m_normal);
	X.Normalize();
	Z = Cross(m_normal, X);

	axisAngle.x = m_normal.x;
	axisAngle.y = m_normal.y;
	axisAngle.z = m_normal.z;
	axisAngle.w = pParams->m_bRandomRotation ? TGO::Rand(6.28318530717958647692f) : 0.0f;
	q = MQuatFromAxisAng(axisAngle);
	Mat = MMatrixFromQuat(q);

	float offset = 0.1f;
	offset += sequenceNumber * (1.0f / 30.0f);

	Mat.rl = m_worldPos + m_normal * offset;

	V0 = X * (m_Width / 2.0) + Z * (m_Height / 2.0);
	V1 = X * (m_Width / 2.0) - Z * (m_Height / 2.0);
	V2 = -(X * (m_Width / 2.0)) - Z * (m_Height / 2.0);
	V3 = -(X * (m_Width / 2.0)) + Z * (m_Height / 2.0);





















	const int totalpoints = 4;
	TColor color(255, 100, 100, 100);

	if (m_pDecalGeom)
	{
		m_pDecalGeom->MarkForDeletion();
		m_pDecalGeom = 0;
	}

	m_pDecalGeom = TRndImmGeometry::Create(0x81, totalpoints, 0, 3, static_cast<eRndCoordSystem>(0));
	ASSERT(m_pDecalGeom);

	TRndImmStream& s = m_pDecalGeom->GetStream(IMMSTREAM_VERTEX);

	m_pDecalGeom->SetMaterial(m_material);
	m_pDecalGeom->SetVertexFormat(m_material->GetVtxFormat());
	m_pDecalGeom->SetWorldMtx(&Mat);
	m_pDecalGeom->SetBound(TBoundSphere(Mat.rl, MathMax(m_Width, m_Height)));

	bool bSendBiNrm = m_material->GetVtxFormat()->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0) != -1;
	bool bSendNorms = m_material->GetVtxFormat()->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0) != -1;
	bool bSendTangt = m_material->GetVtxFormat()->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0) != -1;

	if (s.Lock(0, -1))
	{

		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, V0, 0);
		if (bSendNorms) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, TRndImmPByte(TVector4(0.0f, 1.0f, 0.0f, 1.0f)), 0);
		if (bSendBiNrm) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_BINORMAL, TRndImmPByte(TVector4(0.0f, 0.0f, -1.0f, 1.0f)), 0);
		if (bSendTangt) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TANGENT, TRndImmPByte(TVector4(1.0f, 0.0f, 0.0f, 1.0f)), 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, color, 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(0.0f, 0.0f), 0);




		s.Next();

		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, V1, 0);
		if (bSendNorms) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, TRndImmPByte(TVector4(0.0f, 1.0f, 0.0f, 1.0f)), 0);
		if (bSendBiNrm) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_BINORMAL, TRndImmPByte(TVector4(0.0f, 0.0f, -1.0f, 1.0f)), 0);
		if (bSendTangt) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TANGENT, TRndImmPByte(TVector4(1.0f, 0.0f, 0.0f, 1.0f)), 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, color, 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(1.0f, 0.0f), 0);




		s.Next();

		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, V3, 0);
		if (bSendNorms) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, TRndImmPByte(TVector4(0.0f, 1.0f, 0.0f, 1.0f)), 0);
		if (bSendBiNrm) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_BINORMAL, TRndImmPByte(TVector4(0.0f, 0.0f, -1.0f, 1.0f)), 0);
		if (bSendTangt) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TANGENT, TRndImmPByte(TVector4(1.0f, 0.0f, 0.0f, 1.0f)), 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, color, 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(0.0f, 1.0f), 0);




		s.Next();

		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, V2, 0);
		if (bSendNorms) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, TRndImmPByte(TVector4(0.0f, 1.0f, 0.0f, 1.0f)), 0);
		if (bSendBiNrm) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_BINORMAL, TRndImmPByte(TVector4(0.0f, 0.0f, -1.0f, 1.0f)), 0);
		if (bSendTangt) s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TANGENT, TRndImmPByte(TVector4(1.0f, 0.0f, 0.0f, 1.0f)), 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, color, 0);
		s.SetAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, TVector2(1.0f, 1.0f), 0);




		s.Next();


		s.Unlock();
	}
	else
	{
		ASSERTMSG(FALSE, "Failed to lock vertex buffer for decal.");
	}
}














INSTANCE_IMPLEMENT(IGameDecalManager, IEntity) // FUNCTION: SHH 0x101af060 // FUNCTION: SHH 0x101af070 // FUNCTION: SHH 0x101af080 // FUNCTION: SHH 0x101af090 // FUNCTION: SHH 0x101af0a0

IGameDecalManager::IGameDecalManager() // FUNCTION: SHH 0x101af0e0
{
	managerFlags |= MANAGERFLAG_UNK8 | 0x800;
	managerFlags |= MANAGERFLAG_SINGLETON;


	managerSortOrder = 6;
}

IGameDecalManager::~IGameDecalManager() // FUNCTION: SHH 0x101af180
{
}

void IGameDecalManager::PreCache() // FUNCTION: SHH 0x101af1f0
{



	TString path("%s/%s", "GameInfo", "GameDecals.xml");
	TFileName XMLFile(path, LOWERCASE);


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(XMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(XMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else
	{
		IStandard->base.pIF->pRes->PreCache(XMLFile, RESOURCETYPE_XML, 0);
	}



	if (!TXMLDataLoader::XML_Deserialize("GameDecalDefinitions", *this, XMLFile, true))
	{
		Warning(WARNING_Scripting, TString("Parse failed for decal XML file %s", *path));
		return;
	}



	for (unsigned int i = 0, nTemplates = m_Templates.Length(); i < nTemplates; ++i)
	{
		if (m_Templates[i])
			m_Templates[i]->PreCache();
	}


	ClearAndDelete(m_Templates);
	m_Decals.Clear();
}

bool IGameDecalManager::Init() // FUNCTION: SHH 0x101af460
{


	m_ndxCurrentDecal = 0;

	Mem_PushCategory("Decal", MEMORYGROUP_ENVIRONMENT_ART);


	IObject::Init();


	if (!LoadXML())
	{
		Mem_PopCategory("Decal");
		return false;
	}


	for (unsigned int i = 0, nTemplates = m_Templates.Length(); i < nTemplates; ++i)
	{
		if (m_Templates[i])
			m_Templates[i]->Init();
	}

	m_Decals.Reserve(150);
	m_Decals.SetLength(150, TDecal());

	Mem_PopCategory("Decal");

	return true;
}

bool IGameDecalManager::LoadXML() // FUNCTION: SHH 0x101af630
{
	ClearAndDelete(m_Templates);
	m_Decals.Clear();

	TString path("%s/%s", "GameInfo", "GameDecals.xml");
	TFileName XMLFile(path, LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize("GameDecalDefinitions", *this, XMLFile, true))
	{
		Warning(WARNING_Scripting, TString("Parse failed for decal XML file %s", *path));
		return false;
	}

	return true;
}

inline TDecalController::TDecalController(IGameDecalManager* pManager) : m_pManager(pManager) {}
inline TDecalTemplate* TDecalController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x101b70f0
{
	if (StrICmp(name, TDecalTemplate::XML_GetName()) == 0)
	{
		TDecalTemplate* pTemplate = new TDecalTemplate;
		pTemplate->XML_Serialize(f);
		return pTemplate;
	}

	return 0;
}

void IGameDecalManager::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x101af7c0
{
	f.XML_ElementInstanceList(TDecalController(this), m_Templates, INT_MAX);
}

void IGameDecalManager::RemoveDecalsFromObject(IObject* pObject) // FUNCTION: SHH 0x101af810
{
	for (unsigned int i = 0; i < m_Decals.Length(); i++)
	{
		if (pObject == m_Decals[i].pOwner)
			DestroyDecal((unsigned int)&m_Decals[i]);
	}
}

void IGameDecalManager::RepositionDecalsOnObject(IObject* pObject) // FUNCTION: SHH 0x101af890
{


}


unsigned int IGameDecalManager::CreateDecal(TIDString templateName, const TVector& worldPos, const TVector& normal, unsigned int surfaceMaterialId, IObject* owner, const TVector& bulletTrajectory) // FUNCTION: SHH 0x101af8a0
{
	TScopeTimer scopeTimer(__FILE__, __LINE__, "CreateDecal");

	for (TDecalTemplate** pTemplate = m_Templates.Begin(); pTemplate != m_Templates.End(); ++pTemplate)
	{
		if ((*pTemplate)->GetTemplateName() == templateName)
		{
			TDecal& theDecal = m_Decals[m_ndxCurrentDecal];

			if (!theDecal.m_bReadyToBeRendered)
			{
				TDecal* pDecal = &theDecal;












				TVector decalNormal;
				if (bulletTrajectory.IsZero())
					decalNormal = normal;
				else
					decalNormal = -bulletTrajectory;

				if (!(*pTemplate)->SetupDecal(theDecal, m_ndxCurrentDecal, worldPos, decalNormal, surfaceMaterialId,
					owner ? owner->Mtx_GetWorld().rz : static_cast<const TVector&>(TVector(0.0f, 0.0f, 1.0f))))
					return 0;

				theDecal.Init();
				m_ndxCurrentDecal++;

				if (static_cast<float>(m_ndxCurrentDecal) >= 150.0)
					m_ndxCurrentDecal = 0;




				theDecal.pOwner = owner;






				return (unsigned int)pDecal;
			}
			return 0;
		}
	}
	Warning(WARNING_Programming, *TString("Couldn't create a decal of type \"%s\" because that type is not in the XML...", *templateName.ToString()));

	return 0;
}













void IGameDecalManager::DestroyDecal(const unsigned int decal) // FUNCTION: SHH 0x101aff00
{

	TDecal* pDecal = (TDecal*)decal; if (pDecal) pDecal->Kill();

}



void IGameDecalManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x101aff30
{
	for (TDecal* pDecal = m_Decals.Begin(); pDecal != m_Decals.End(); pDecal++)
	{
		if (pDecal->IsAlive())
			pDecal->Render();

		pDecal->m_bReadyToBeRendered = false;
	}
}

void IGameDecalManager::CleanupSingleton() // FUNCTION: SHH 0x101affb0
{
	for (unsigned int i = 0; i < m_Decals.Length(); ++i)
	{
		m_Decals[i].Reset();
	}
}

// FUNCTION: SHH 0x101b17b0 (no PDB evidence: ?SlayEd_QueryDrawSpriteID@IEntity@@UAEPBDXZ)

// FUNCTION: SHH 0x101b1ab0 (no PDB evidence: ??$XML_Attr@UTIDString@@@TXMLPropertyFormatter@@QAE_NPBDAAUTIDString@@@Z)



// FUNCTION: SHH 0x101b5260 (no PDB evidence: ??0TXMLPropNodeLink@@QAE@ABUTString@@@Z)

// FUNCTION: SHH 0x101b76e0 (no PDB evidence: ??4IGameDecalManager@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x101b7760 (no PDB evidence: ??4IObject@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x101b7f10 (no PDB evidence: ??4IInstance@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x101b88e0 (no PDB evidence: ??$DeserializeAttribute@UTIDString@@@TXMLPropNodeLink@@QBE_NPBDAAUTIDString@@@Z)

// FUNCTION: SHH 0x101b8980 (no PDB evidence: ??$SerializeAttribute@UTIDString@@@TXMLPropNodeLink@@QAEXPBDABUTIDString@@@Z)

// FUNCTION: SHH 0x101b8b40 (no PDB evidence: ??1TXMLPropDataLink@@QAE@XZ)

// FUNCTION: SHH 0x101b9620 (no PDB evidence: ??4?$TArray@UTDecal@@@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x101bb9b0 (no PDB evidence: ?Reset@?$TArray@UTDecal@@@@QAEXXZ)

// FUNCTION: SHH 0x101bbaa0 (no PDB evidence: ?Add@?$TArray@UTDecal@@@@QAEXABU1@@Z)

// FUNCTION: SHH 0x101bbb30 (no PDB evidence: ?Add@?$TArray@UTDecal@@@@QAEHABUTDecal@@@Z)

// FUNCTION: SHH 0x101bc940 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTDecal@@@@AAEXXZ)

// FUNCTION: SHH 0x101bc9c0 (no PDB evidence: ??$Add@PBUTDecal@@@?$TArray@UTDecal@@@@QAEXPBUTDecal@@0@Z)


// Compiler-generated in this object:
// FUNCTION: SHH 0x101b1080
// FUNCTION: SHH 0x101b10d0
// FUNCTION: SHH 0x101b1140 ??_ETDecalTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x101b1180 ??_GTDecal@@UAEPAXI@Z
// FUNCTION: SHH 0x101b18e0 ??_EIGameDecalManager@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4450 ??_G?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4490 ??_G?$TArray@PAUTDecalSurfaceParams@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b44d0 ??_G?$TArray@PAUTDecalTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4510 ??_E?$TArray@UTDecal@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4550 ??0TDecal@@QAE@ABU0@@Z
// FUNCTION: SHH 0x101b5330 ??_ETXMLPropNodeLink@@UAEPAXI@Z
// FUNCTION: SHH 0x101b55e0 ??_G?$TArray@PAUTXMLPropAttrLink@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b75d0 ??4TDecal@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x101bade0 ??_GTLightEffectInfo@@QAEPAXI@Z
// FUNCTION: SHH 0x101bb180 ??1TLightEffectInfo@@QAE@XZ
// FUNCTION: SHH 0x101bbfa0 ??0TLightEffectInfo@@QAE@ABU0@@Z
// FUNCTION: SHH 0x101bc0e0 ??4TLightEffectInfo@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x101bd740 ??_E?$TScriptDefTemplate@UIGameDecalManager@@@@UAEPAXI@Z

struct TXMLPropAttrLink;
struct TOverlapData;
struct TLightEffectInfo;

// FUNCTION: SHH 0x101b1c70 ??0?$TArray@U?$TResource@UTRndMaterial@@@@@@QAE@XZ
template TArray<TResource<TRndMaterial> >::TArray();
// FUNCTION: SHH 0x101b1cf0 ??1?$TArray@U?$TResource@UTRndMaterial@@@@@@UAE@XZ
template TArray<TResource<TRndMaterial> >::~TArray();
// FUNCTION: SHH 0x101b1e00 ?Clear@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXXZ
template void TArray<TResource<TRndMaterial> >::Clear();
// FUNCTION: SHH 0x101b1ea0 ?OnHeapSwitch@?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEXXZ
template void TArray<TResource<TRndMaterial> >::OnHeapSwitch();
// FUNCTION: SHH 0x101b1ee0 ?OnHeapReset@?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEXXZ
template void TArray<TResource<TRndMaterial> >::OnHeapReset();
// FUNCTION: SHH 0x101b1fc0 ?Add@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEHABU?$TResource@UTRndMaterial@@@@@Z
template int TArray<TResource<TRndMaterial> >::Add(TResource<TRndMaterial> const&);
// FUNCTION: SHH 0x101b2110 ??0?$TArray@PAUTDecalSurfaceParams@@@@QAE@XZ
template TArray<TDecalSurfaceParams*>::TArray();
// FUNCTION: SHH 0x101b2190 ??1?$TArray@PAUTDecalSurfaceParams@@@@UAE@XZ
template TArray<TDecalSurfaceParams*>::~TArray();
// FUNCTION: SHH 0x101b2280 ?OnHeapSwitch@?$TArray@PAUTDecalSurfaceParams@@@@UAEXXZ
template void TArray<TDecalSurfaceParams*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b22c0 ?OnHeapReset@?$TArray@PAUTDecalSurfaceParams@@@@UAEXXZ
template void TArray<TDecalSurfaceParams*>::OnHeapReset();
// FUNCTION: SHH 0x101b2380 ??0?$TArray@PAUTDecalTemplate@@@@QAE@XZ
template TArray<TDecalTemplate*>::TArray();
// FUNCTION: SHH 0x101b2400 ??1?$TArray@PAUTDecalTemplate@@@@UAE@XZ
template TArray<TDecalTemplate*>::~TArray();
// FUNCTION: SHH 0x101b24f0 ?OnHeapSwitch@?$TArray@PAUTDecalTemplate@@@@UAEXXZ
template void TArray<TDecalTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b2530 ?OnHeapReset@?$TArray@PAUTDecalTemplate@@@@UAEXXZ
template void TArray<TDecalTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101b4800 ?At@?$TArray@U?$TResource@UTRndMaterial@@@@@@QBEABU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial> const& TArray<TResource<TRndMaterial> >::At(int)const ;
// FUNCTION: SHH 0x101b48f0 ?Expand@?$TArray@U?$TResource@UTRndMaterial@@@@@@AAEXH@Z
template void TArray<TResource<TRndMaterial> >::Expand(int);
// FUNCTION: SHH 0x101b4990 ?MoveToNewBuffer@?$TArray@U?$TResource@UTRndMaterial@@@@@@AAEXXZ
template void TArray<TResource<TRndMaterial> >::MoveToNewBuffer();
// FUNCTION: SHH 0x101b4a60 ?At@?$TArray@PAUTDecalSurfaceParams@@@@QAEAAPAUTDecalSurfaceParams@@H@Z
template TDecalSurfaceParams*& TArray<TDecalSurfaceParams*>::At(int);
// FUNCTION: SHH 0x101b4b50 ?Clear@?$TArray@PAUTDecalTemplate@@@@QAEXXZ
template void TArray<TDecalTemplate*>::Clear();
// FUNCTION: SHH 0x101b4bd0 ?At@?$TArray@PAUTDecalTemplate@@@@QAEAAPAUTDecalTemplate@@H@Z
template TDecalTemplate*& TArray<TDecalTemplate*>::At(int);
// FUNCTION: SHH 0x101b5370 ??0?$TArray@PAUTXMLPropAttrLink@@@@QAE@XZ
template TArray<TXMLPropAttrLink*>::TArray();
// FUNCTION: SHH 0x101b53f0 ??1?$TArray@PAUTXMLPropAttrLink@@@@UAE@XZ
template TArray<TXMLPropAttrLink*>::~TArray();
// FUNCTION: SHH 0x101b54e0 ?OnHeapSwitch@?$TArray@PAUTXMLPropAttrLink@@@@UAEXXZ
template void TArray<TXMLPropAttrLink*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b5520 ?OnHeapReset@?$TArray@PAUTXMLPropAttrLink@@@@UAEXXZ
template void TArray<TXMLPropAttrLink*>::OnHeapReset();
// FUNCTION: SHH 0x101b8230 ??$Add@PBU?$IInstancePtr@UIObject@@@@@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXPBU?$IInstancePtr@UIObject@@@@0@Z
template void TArray<IInstancePtr<IObject> >::Add<IInstancePtr<IObject> const*>(IInstancePtr<IObject> const*, IInstancePtr<IObject> const*);
// FUNCTION: SHH 0x101b8410 ??1?$IInstancePtr@UIObject@@@@QAE@XZ
template IInstancePtr<IObject>::~IInstancePtr();
// FUNCTION: SHH 0x101b8b60 ?Add@?$TArray@PAUTXMLPropAttrLink@@@@QAEHABQAUTXMLPropAttrLink@@@Z
template int TArray<TXMLPropAttrLink*>::Add(TXMLPropAttrLink* const&);
// FUNCTION: SHH 0x101b8cc0 ?Expand@?$TArray@PAUTXMLPropAttrLink@@@@AAEXH@Z
template void TArray<TXMLPropAttrLink*>::Expand(int);
// FUNCTION: SHH 0x101b8d60 ?MoveToNewBuffer@?$TArray@PAUTXMLPropAttrLink@@@@AAEXXZ
template void TArray<TXMLPropAttrLink*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101b8e10 ?SetAllocLength@?$TArray@PAUTXMLPropAttrLink@@@@QAEXH@Z
template void TArray<TXMLPropAttrLink*>::SetAllocLength(int);
// FUNCTION: SHH 0x101b8fc0 ?Allocate@?$TArray@PAUTXMLPropAttrLink@@@@CAPAPAUTXMLPropAttrLink@@H@Z
template TXMLPropAttrLink** TArray<TXMLPropAttrLink*>::Allocate(int);
// FUNCTION: SHH 0x101b9010 ?SetAllocLength@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXH@Z
template void TArray<TResource<TRndMaterial> >::SetAllocLength(int);
// FUNCTION: SHH 0x101b9230 ?Allocate@?$TArray@U?$TResource@UTRndMaterial@@@@@@CAPAU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial>* TArray<TResource<TRndMaterial> >::Allocate(int);
// FUNCTION: SHH 0x101b9280 ?Add@?$TArray@PAUTDecalSurfaceParams@@@@QAEHABQAUTDecalSurfaceParams@@@Z
template int TArray<TDecalSurfaceParams*>::Add(TDecalSurfaceParams* const&);
// FUNCTION: SHH 0x101b94c0 ?Add@?$TArray@PAUTDecalTemplate@@@@QAEHABQAUTDecalTemplate@@@Z
template int TArray<TDecalTemplate*>::Add(TDecalTemplate* const&);
// FUNCTION: SHH 0x101ba4a0 ?Reset@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXXZ
template void TArray<IInstancePtr<IObject> >::Reset();
// FUNCTION: SHH 0x101ba590 ?Erase@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXPAU?$IInstancePtr@UIObject@@@@0@Z
template void TArray<IInstancePtr<IObject> >::Erase(IInstancePtr<IObject>*, IInstancePtr<IObject>*);
// FUNCTION: SHH 0x101ba6b0 ?Expand@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IObject> >::Expand(int);
// FUNCTION: SHH 0x101ba750 ?Allocate@?$TArray@U?$IInstancePtr@UIObject@@@@@@CAPAU?$IInstancePtr@UIObject@@@@H@Z
template IInstancePtr<IObject>* TArray<IInstancePtr<IObject> >::Allocate(int);
// FUNCTION: SHH 0x101ba920 ?Reset@?$TArray@UTOverlapData@@@@QAEXXZ
template void TArray<TOverlapData>::Reset();
// FUNCTION: SHH 0x101baa80 ?Add@?$TArray@UTOverlapData@@@@QAEHABUTOverlapData@@@Z
template int TArray<TOverlapData>::Add(TOverlapData const&);
// FUNCTION: SHH 0x101babf0 ?Erase@?$TArray@UTOverlapData@@@@QAEXPAUTOverlapData@@0@Z
template void TArray<TOverlapData>::Erase(TOverlapData*, TOverlapData*);
// FUNCTION: SHH 0x101bad00 ?Reset@?$TArray@UTLightEffectInfo@@@@QAEXXZ
template void TArray<TLightEffectInfo>::Reset();
// FUNCTION: SHH 0x101baf00 ?Add@?$TArray@UTLightEffectInfo@@@@QAEHABUTLightEffectInfo@@@Z
template int TArray<TLightEffectInfo>::Add(TLightEffectInfo const&);
// FUNCTION: SHH 0x101bb1f0 ?Erase@?$TArray@UTLightEffectInfo@@@@QAEXPAUTLightEffectInfo@@0@Z
template void TArray<TLightEffectInfo>::Erase(TLightEffectInfo*, TLightEffectInfo*);
// FUNCTION: SHH 0x101bb310 ?Erase@?$TArray@PAUTXMLPropAttrLink@@@@QAEXPAPAUTXMLPropAttrLink@@0@Z
template void TArray<TXMLPropAttrLink*>::Erase(TXMLPropAttrLink**, TXMLPropAttrLink**);
// FUNCTION: SHH 0x101bb3f0 ?Erase@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXPAU?$TResource@UTRndMaterial@@@@0@Z
template void TArray<TResource<TRndMaterial> >::Erase(TResource<TRndMaterial>*, TResource<TRndMaterial>*);
// FUNCTION: SHH 0x101bb4f0 ?Expand@?$TArray@PAUTDecalSurfaceParams@@@@AAEXH@Z
template void TArray<TDecalSurfaceParams*>::Expand(int);
// FUNCTION: SHH 0x101bb590 ?MoveToNewBuffer@?$TArray@PAUTDecalSurfaceParams@@@@AAEXXZ
template void TArray<TDecalSurfaceParams*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bb640 ?Reset@?$TArray@PAUTDecalTemplate@@@@QAEXXZ
template void TArray<TDecalTemplate*>::Reset();
// FUNCTION: SHH 0x101bb780 ?Erase@?$TArray@PAUTDecalTemplate@@@@QAEXPAPAUTDecalTemplate@@0@Z
template void TArray<TDecalTemplate*>::Erase(TDecalTemplate**, TDecalTemplate**);
// FUNCTION: SHH 0x101bb860 ?Expand@?$TArray@PAUTDecalTemplate@@@@AAEXH@Z
template void TArray<TDecalTemplate*>::Expand(int);
// FUNCTION: SHH 0x101bb900 ?MoveToNewBuffer@?$TArray@PAUTDecalTemplate@@@@AAEXXZ
template void TArray<TDecalTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bc1e0 ?Expand@?$TArray@UTOverlapData@@@@AAEXH@Z
template void TArray<TOverlapData>::Expand(int);
// FUNCTION: SHH 0x101bc280 ?MoveToNewBuffer@?$TArray@UTOverlapData@@@@AAEXXZ
template void TArray<TOverlapData>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bc360 ??$Add@PBUTOverlapData@@@?$TArray@UTOverlapData@@@@QAEXPBUTOverlapData@@0@Z
template void TArray<TOverlapData>::Add<TOverlapData const*>(TOverlapData const*, TOverlapData const*);
// FUNCTION: SHH 0x101bc3a0 ?Expand@?$TArray@UTLightEffectInfo@@@@AAEXH@Z
template void TArray<TLightEffectInfo>::Expand(int);
// FUNCTION: SHH 0x101bc4c0 ??$Add@PBUTLightEffectInfo@@@?$TArray@UTLightEffectInfo@@@@QAEXPBUTLightEffectInfo@@0@Z
template void TArray<TLightEffectInfo>::Add<TLightEffectInfo const*>(TLightEffectInfo const*, TLightEffectInfo const*);
// FUNCTION: SHH 0x101bc500 ?SetAllocLength@?$TArray@PAUTDecalSurfaceParams@@@@QAEXH@Z
template void TArray<TDecalSurfaceParams*>::SetAllocLength(int);
// FUNCTION: SHH 0x101bc6b0 ?Allocate@?$TArray@PAUTDecalSurfaceParams@@@@CAPAPAUTDecalSurfaceParams@@H@Z
template TDecalSurfaceParams** TArray<TDecalSurfaceParams*>::Allocate(int);
// FUNCTION: SHH 0x101bc700 ?SetAllocLength@?$TArray@PAUTDecalTemplate@@@@QAEXH@Z
template void TArray<TDecalTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x101bc8b0 ?Allocate@?$TArray@PAUTDecalTemplate@@@@CAPAPAUTDecalTemplate@@H@Z
template TDecalTemplate** TArray<TDecalTemplate*>::Allocate(int);
// FUNCTION: SHH 0x101bc900 ??$Add@PBQAUTDecalTemplate@@@?$TArray@PAUTDecalTemplate@@@@QAEXPBQAUTDecalTemplate@@0@Z
template void TArray<TDecalTemplate*>::Add<TDecalTemplate* const*>(TDecalTemplate* const*, TDecalTemplate* const*);
// FUNCTION: SHH 0x101bcd40 ?SetAllocLength@?$TArray@UTOverlapData@@@@QAEXH@Z
template void TArray<TOverlapData>::SetAllocLength(int);
// FUNCTION: SHH 0x101bcf80 ?Allocate@?$TArray@UTOverlapData@@@@CAPAUTOverlapData@@H@Z
template TOverlapData* TArray<TOverlapData>::Allocate(int);
// FUNCTION: SHH 0x101bd130 ?Allocate@?$TArray@UTLightEffectInfo@@@@CAPAUTLightEffectInfo@@H@Z
template TLightEffectInfo* TArray<TLightEffectInfo>::Allocate(int);
// FUNCTION: SHH 0x101bd240 ?Erase@?$TArray@PAUTDecalSurfaceParams@@@@QAEXPAPAUTDecalSurfaceParams@@0@Z
template void TArray<TDecalSurfaceParams*>::Erase(TDecalSurfaceParams**, TDecalSurfaceParams**);
// FUNCTION: SHH 0x101b4230 ??$ClearAndDelete@U?$TArray@PAUTDecalTemplate@@@@@@YAXAAU?$TArray@PAUTDecalTemplate@@@@@Z
template void ClearAndDelete<TArray<TDecalTemplate*> >(TArray<TDecalTemplate*>&);
// FUNCTION: SHH 0x101b81a0 ?Add@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IObject> >::Add(TArray<IInstancePtr<IObject> > const&);
// FUNCTION: SHH 0x101ba9f0 ?Add@?$TArray@UTOverlapData@@@@QAEXABU1@@Z
template void TArray<TOverlapData>::Add(TArray<TOverlapData> const&);
// FUNCTION: SHH 0x101bae70 ?Add@?$TArray@UTLightEffectInfo@@@@QAEXABU1@@Z
template void TArray<TLightEffectInfo>::Add(TArray<TLightEffectInfo> const&);
// FUNCTION: SHH 0x101bb6f0 ?Add@?$TArray@PAUTDecalTemplate@@@@QAEXABU1@@Z
template void TArray<TDecalTemplate*>::Add(TArray<TDecalTemplate*> const&);
// FUNCTION: SHH 0x101b80c0 ??4?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IObject> >& TArray<IInstancePtr<IObject> >::operator=(TArray<IInstancePtr<IObject> > const&);
// FUNCTION: SHH 0x101b85f0 ??4?$TArray@UTOverlapData@@@@QAEAAU0@ABU0@@Z
template TArray<TOverlapData>& TArray<TOverlapData>::operator=(TArray<TOverlapData> const&);
// FUNCTION: SHH 0x101b86d0 ??4?$TArray@UTLightEffectInfo@@@@QAEAAU0@ABU0@@Z
template TArray<TLightEffectInfo>& TArray<TLightEffectInfo>::operator=(TArray<TLightEffectInfo> const&);
// FUNCTION: SHH 0x101b93e0 ??4?$TArray@PAUTDecalTemplate@@@@QAEAAU0@ABU0@@Z
template TArray<TDecalTemplate*>& TArray<TDecalTemplate*>::operator=(TArray<TDecalTemplate*> const&);

// FUNCTION: SHH 0x101b8270 ?Add@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEHABU?$IInstancePtr@UIObject@@@@@Z
template int TArray<IInstancePtr<IObject> >::Add(IInstancePtr<IObject> const&);
// FUNCTION: SHH 0x101b8420 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IObject> >::SetAllocLength(int);
// FUNCTION: SHH 0x101ba7a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAEXXZ
template void TArray<IInstancePtr<IObject> >::MoveToNewBuffer();
// FUNCTION: SHH 0x101ba880 ??$Move@PAU?$IInstancePtr@UIObject@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00@Z
template void opt::Move<IInstancePtr<IObject>*, IInstancePtr<IObject>*>(IInstancePtr<IObject>*, IInstancePtr<IObject>*, IInstancePtr<IObject>*);
// FUNCTION: SHH 0x101bc440 ?MoveToNewBuffer@?$TArray@UTLightEffectInfo@@@@AAEXXZ
template void TArray<TLightEffectInfo>::MoveToNewBuffer();

// FUNCTION: SHH 0x101b25f0 ??0?$TArray@UTDecal@@@@QAE@XZ
template TArray<TDecal>::TArray();
// FUNCTION: SHH 0x101b2670 ??1?$TArray@UTDecal@@@@UAE@XZ
template TArray<TDecal>::~TArray();
// FUNCTION: SHH 0x101b27a0 ?Clear@?$TArray@UTDecal@@@@QAEXXZ
template void TArray<TDecal>::Clear();
// FUNCTION: SHH 0x101b2860 ?OnHeapSwitch@?$TArray@UTDecal@@@@UAEXXZ
template void TArray<TDecal>::OnHeapSwitch();
// FUNCTION: SHH 0x101b28a0 ?OnHeapReset@?$TArray@UTDecal@@@@UAEXXZ
template void TArray<TDecal>::OnHeapReset();
// FUNCTION: SHH 0x101b29a0 ?SetLength@?$TArray@UTDecal@@@@QAEXHABUTDecal@@@Z
template void TArray<TDecal>::SetLength(int, TDecal const&);
// FUNCTION: SHH 0x101b4cc0 ?At@?$TArray@UTDecal@@@@QAEAAUTDecal@@H@Z
template TDecal& TArray<TDecal>::At(int);
// FUNCTION: SHH 0x101b4db0 ?Erase@?$TArray@UTDecal@@@@QAEXPAUTDecal@@0@Z
template void TArray<TDecal>::Erase(TDecal*, TDecal*);
// FUNCTION: SHH 0x101b4ed0 ?SetAllocLength@?$TArray@UTDecal@@@@QAEXH@Z
template void TArray<TDecal>::SetAllocLength(int);
// FUNCTION: SHH 0x101b5030 ?Expand@?$TArray@UTDecal@@@@AAEXH@Z
template void TArray<TDecal>::Expand(int);
// FUNCTION: SHH 0x101b9700 ?Allocate@?$TArray@UTDecal@@@@CAPAUTDecal@@H@Z
template TDecal* TArray<TDecal>::Allocate(int);
// FUNCTION: SHH 0x101bcfd0 ?SetAllocLength@?$TArray@UTLightEffectInfo@@@@QAEXH@Z
template void TArray<TLightEffectInfo>::SetAllocLength(int);

// FUNCTION: SHH 0x101b46a0
template TArray<TVector>::TArray(const TArray<TVector>&);
// FUNCTION: SHH 0x101b4770
template void TArray<TVector>::Add(const TArray<TVector>&);
// FUNCTION: SHH 0x101b7fa0
template TArray<TVector>& TArray<TVector>::operator=(const TArray<TVector>&);
// FUNCTION: SHH 0x101b8080
template void TArray<TVector>::Add<const TVector*>(const TVector*, const TVector*);
// FUNCTION: SHH 0x101ba3f0
template void TArray<TVector>::Reset();

template TArray<TDecal>& TArray<TDecal>::operator=(const TArray<TDecal>&);
template void TArray<TDecal>::Reset();
template void TArray<TDecal>::Add(const TArray<TDecal>&);
template int TArray<TDecal>::Add(const TDecal&);
template void TArray<TDecal>::MoveToNewBuffer();
template void TArray<TDecal>::Add<const TDecal*>(const TDecal*, const TDecal*);
// FUNCTION: SHH 0x101bd3f0 ?CreateInstance@?$TScriptDefTemplate@UIGameDecalManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IGameDecalManager>::CreateInstance();
// FUNCTION: SHH 0x101bd570 ?GetTypeInfo@?$TScriptDefTemplate@UIGameDecalManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IGameDecalManager>::GetTypeInfo();
// FUNCTION: SHH 0x101bd5a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIGameDecalManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IGameDecalManager>::CreateDefaultInstance();

// Emitted template and inline instances in GameDecalManager.obj:
// FUNCTION: SHH 0x101b11c0 ?Normalize@TMatrix4@@QAEXXZ
// FUNCTION: SHH 0x101b1920 ??1TScopeTimer@@QAE@XZ
// FUNCTION: SHH 0x101b2ae0 ??$XML_Attr@_N@TXMLPropertyFormatter@@QAE_NPBDAA_N@Z
// FUNCTION: SHH 0x101b2cc0 ??$XML_ChildValue@M@TXMLPropertyFormatter@@QAEXPBDAAM@Z
// FUNCTION: SHH 0x101b2f00 ??$XML_ChildValue@_N@TXMLPropertyFormatter@@QAEXPBDAA_N@Z
// FUNCTION: SHH 0x101b3080 ??$XML_ChildValue@UTIDString@@@TXMLPropertyFormatter@@QAEXPBDAAUTIDString@@@Z
// FUNCTION: SHH 0x101b31c0 ??$XML_ChildValueList@UTString@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101b3310 ??$XML_ElementInstanceList@UTDecalSurfaceParams@@UTDecalSurfaceParamsController@@@TXMLPropertyFormatter@@QAEXABUTDecalSurfaceParamsController@@AAU?$TArray@PAUTDecalSurfaceParams@@@@H@Z
// FUNCTION: SHH 0x101b3470 ??$XML_Deserialize@UIGameDecalManager@@@TXMLDataLoader@@SA_NPBDAAUIGameDecalManager@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x101b42f0 ??$XML_ElementInstanceList@UTDecalTemplate@@UTDecalController@@@TXMLPropertyFormatter@@QAEXABUTDecalController@@AAU?$TArray@PAUTDecalTemplate@@@@H@Z
// FUNCTION: SHH 0x101b50d0 ??$XML_ChildValue@M@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAM@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValue(TXMLPropertyFormatter&, const char*, float&);
// FUNCTION: SHH 0x101b5620 ??$XML_ChildValue@_N@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAA_N@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValue(TXMLPropertyFormatter&, const char*, bool&);
// FUNCTION: SHH 0x101b57b0 ??$XML_ChildValue@UTIDString@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
template void TXMLPropertyTextStreamReader::XML_ChildValue(TXMLPropertyFormatter&, const char*, TIDString&);
// FUNCTION: SHH 0x101b5870 ??$XML_ChildValue@UTIDString@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTIDString@@@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValue(TXMLPropertyFormatter&, const char*, TIDString&);
// FUNCTION: SHH 0x101b5a00 ??$XML_ChildValueList@UTString@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101b5c50 ??$XML_ChildValueList@UTString@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101b5d50 ??$XML_ChildValueList@UTString@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101b5f20 ??$XML_ChildValueList@UTString@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101b5fb0 ??$XML_ElementInstanceList@UTDecalSurfaceParams@@UTDecalSurfaceParamsController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalSurfaceParamsController@@AAU?$TArray@PAUTDecalSurfaceParams@@@@H@Z
// FUNCTION: SHH 0x101b61b0 ??$XML_ElementInstanceList@UTDecalSurfaceParams@@UTDecalSurfaceParamsController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalSurfaceParamsController@@AAU?$TArray@PAUTDecalSurfaceParams@@@@H@Z
// FUNCTION: SHH 0x101b62d0 ??$XML_ElementInstanceList@UTDecalSurfaceParams@@UTDecalSurfaceParamsController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalSurfaceParamsController@@AAU?$TArray@PAUTDecalSurfaceParams@@@@H@Z
// FUNCTION: SHH 0x101b64b0 ??$XML_ElementInstanceList@UTDecalSurfaceParams@@UTDecalSurfaceParamsController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalSurfaceParamsController@@AAU?$TArray@PAUTDecalSurfaceParams@@@@H@Z
// FUNCTION: SHH 0x101b65c0 ??$Res_DeserializeBinary@UIGameDecalManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<IGameDecalManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101b6760 ??$XML_DeserializeDelegate@UIGameDecalManager@@@TXMLDataLoader@@SA_NPBDAAUIGameDecalManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x101b6ad0 ??$Res_DeserializeText@UIGameDecalManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<IGameDecalManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101b6c90 ??$XML_SerializeBinaryOnlyIfNeeded@UIGameDecalManager@@@TXMLDataLoader@@SAXAAUIGameDecalManager@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x101b7000 ??$XML_ElementInstanceList@UTDecalTemplate@@UTDecalController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalController@@AAU?$TArray@PAUTDecalTemplate@@@@H@Z
// FUNCTION: SHH 0x101b71c0 ??$XML_ElementInstanceList@UTDecalTemplate@@UTDecalController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalController@@AAU?$TArray@PAUTDecalTemplate@@@@H@Z
// FUNCTION: SHH 0x101b72e0 ??$XML_ElementInstanceList@UTDecalTemplate@@UTDecalController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalController@@AAU?$TArray@PAUTDecalTemplate@@@@H@Z
// FUNCTION: SHH 0x101b74c0 ??$XML_ElementInstanceList@UTDecalTemplate@@UTDecalController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDecalController@@AAU?$TArray@PAUTDecalTemplate@@@@H@Z
// FUNCTION: SHH 0x101b87b0 ??$SerializeValue@M@TXMLPropNodeLink@@QAEXABM@Z
template void TXMLPropNodeLink::SerializeValue(const float&);
// FUNCTION: SHH 0x101b9750 ??$UninitializedCopy@PAUTDecal@@PAU1@@opt@@YAXPAUTDecal@@00@Z
// FUNCTION: SHH 0x101b9820 ??$Move@PAUTDecal@@PAU1@@opt@@YAXPAUTDecal@@00@Z
// FUNCTION: SHH 0x101b9900 ??$DeserializeAttribute@_N@TXMLPropNodeLink@@QBE_NPBDAA_N@Z
template bool TXMLPropNodeLink::DeserializeAttribute(const char*, bool&) const;
// FUNCTION: SHH 0x101b99a0 ??$SerializeAttribute@_N@TXMLPropNodeLink@@QAEXPBDAB_N@Z
// FUNCTION: SHH 0x101b9b50 ??$DeserializeValue@_N@TXMLPropNodeLink@@QBE_NAA_N@Z
template bool TXMLPropNodeLink::DeserializeValue(bool&) const;
// FUNCTION: SHH 0x101b9bf0 ??$SerializeValue@_N@TXMLPropNodeLink@@QAEXAB_N@Z
template void TXMLPropNodeLink::SerializeValue(const bool&);
// FUNCTION: SHH 0x101b9d20 ??$SerializeValue@UTIDString@@@TXMLPropNodeLink@@QAEXABUTIDString@@@Z
template void TXMLPropNodeLink::SerializeValue(const TIDString&);
// FUNCTION: SHH 0x101b9e60 ??$SerializeValue@UTString@@@TXMLPropNodeLink@@QAEXABUTString@@@Z
template void TXMLPropNodeLink::SerializeValue(const TString&);
// FUNCTION: SHH 0x101b9f70 ??$XML_DeserializeBinary@UIGameDecalManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUIGameDecalManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<IGameDecalManager>(IGameDecalManager&, TArchive&);
// FUNCTION: SHH 0x101ba1c0 ??$XML_DeserializeText@UIGameDecalManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIGameDecalManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IGameDecalManager>(char const*, IGameDecalManager&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101ba2f0 ??$XML_SerializeBinary@UIGameDecalManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUIGameDecalManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<IGameDecalManager>(IGameDecalManager&, TArchive&);
// FUNCTION: SHH 0x101bbd80 ??$Serialize@UIGameDecalManager@@@TXMLPropertyFormatter@@AAEXPBDAAUIGameDecalManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<IGameDecalManager>(char const*, IGameDecalManager&, TArchive&);
// FUNCTION: SHH 0x101bbeb0 ??$XML_DeserializeText@UIGameDecalManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIGameDecalManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IGameDecalManager>(char const*, IGameDecalManager&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x101bca00 ??$Serialize@UIGameDecalManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUIGameDecalManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<IGameDecalManager>(TXMLPropertyFormatter&, char const*, IGameDecalManager&, TArchive&);
// FUNCTION: SHH 0x101bcb60 ??$Deserialize@UIGameDecalManager@@@TXMLPropertyFormatter@@AAEXPBDAAUIGameDecalManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<IGameDecalManager>(char const*, IGameDecalManager&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x101b0000 static ValidateName
// FUNCTION: SHH 0x101bd180 ??$UninitializedCopy@PAUTLightEffectInfo@@PAU1@@opt@@YAXPAUTLightEffectInfo@@00@Z
// FUNCTION: SHH 0x101bd320 ??$Move@PAUTLightEffectInfo@@PAU1@@opt@@YAXPAUTLightEffectInfo@@00@Z

// FUNCTION: SHH 0x101b1950 ??C?$TResource@UTRndMaterial@@@@QAEPAUTRndMaterial@@XZ
template TRndMaterial* TResource<TRndMaterial>::operator->();
