#include <standard\TPropertySystem.h>
#include <InstanceManager.h>
#include "SHV_IVerminSystem.h"
#include "StdFileName.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "PC/StdMathMatrix_pc.hpp"
#include "SHV_IPointSpline.h"
struct IPointSpline;
#include "SHV_IBound.h"
#include "XMLDataLoader.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdTimer.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "TInstRenderData.h"
#include "StdMathBound.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }


// include: c:\slayer\PC\Slayer
static inline TResourceManager* IResource()
{
	return IEngine()->pRes;
}

// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "SHV_TGSilentHillInterface.h"
#include "SHV_TSilentHillOptions.h"
#include "../../SrcCore/GMesh/GMAnimMesh.h"
static TMatrix4 s_playerMat;
static TMatrix4 s_cameraMat;
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdMathTrig.h"
#include "StdTime.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "StdMathQuat.h"

























IVerminManager::TVermin::TMesh::TMesh() // FUNCTION: SHH 0x10ec1830
: m_bPreChached(false), m_bInited(false)
{
}
void IVerminManager::TVermin::TMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ec18a0 // The XML attribute calls leave a larger inliner frame.
{




	f.XML_Attr("Name", m_idsName);
	f.XML_Attr("MeshFile", meshfile);
	if (f.XML_IsReading())
	{
		TFileName verminfile(*meshfile, LOWERCASE);
		m_meshSpec.m_file = verminfile;
	}
}


void IVerminManager::TVermin::TMesh::PreCache() // FUNCTION: SHH 0x10ec1930
{
	if (m_bPreChached)
		return;
	m_bPreChached = true;

	TFileName xmlFile(m_meshSpec.m_file.GetFile(REMOVE_EXT), LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_MODEL, 0);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_GAT))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_GAT, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_GAT, 0);

	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL))
		IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL, 0);
}


void IVerminManager::TVermin::TMesh::Reset() // FUNCTION: SHH 0x10ec1ad0
{
	m_bPreChached = false;
}

bool IVerminManager::TVermin::TMesh::Init() // FUNCTION: SHH 0x10ec1af0
{

	if (m_bInited)
		return true;
	m_bInited = true;

	bool bResult = true;

	return bResult;
}



















IVerminManager::TVermin::TState::TState() // FUNCTION: SHH 0x10ec1b20
: m_animationLength(0.0f), m_speed(0.0f), m_repeat(0.0f), m_reset(0.0f), m_pathMultiplier(1.0f), m_animationMultiplier(1.0f), m_animationDistanceSq(1.0e19f), m_time(0.0f), m_frames(0), m_bInited(false), m_bPreCached(false), animationDistance(0.0f)
{
}

void IVerminManager::TVermin::TState::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ec1c50 // The XML reads and time calculation leave different temporary slots.
{
	f.XML_Attr("Name", m_idsName);
	f.XML_Attr("MeshName", m_idsMeshName);
	f.XML_Attr("AnimationName", m_idsAnimationName);
	f.XML_Attr("Speed", m_speed);
	f.XML_Attr("Repeat", m_repeat);
	f.XML_Attr("Reset", m_reset);
	f.XML_Attr("PathMultiplier", m_pathMultiplier);
	f.XML_Attr("AnimationMultiplier", m_animationMultiplier);
	f.XML_Attr("AnimationDistance", animationDistance);
	if (f.XML_IsReading())
	{
		m_animationDistanceSq = animationDistance * animationDistance;
	}
	f.XML_Attr("Frames", m_frames);
	f.XML_ChildValueList("NextState", m_dNextState);
	if (f.XML_IsReading())
		m_time = (m_frames * (1.0f / 60.0f) + m_reset) * m_repeat - m_reset;
}





void IVerminManager::TVermin::TState::PreCache() // FUNCTION: SHH 0x10ec1de0
{
	m_bPreCached = true;

	if (!m_idsAnimationName.IsEmpty())
		IResource()->PreCache(m_idsAnimationName, RESOURCETYPE_SKELETON_ANIM, 0);
}

void IVerminManager::TVermin::TState::Reset() // FUNCTION: SHH 0x10ec1e50
{
	m_bPreCached = false;
	m_bInited = false;
}

bool IVerminManager::TVermin::TState::Init() // FUNCTION: SHH 0x10ec1e70
{
	if (m_bInited)
		return true;

	m_bInited = true;
	bool bSuccess = true;

	if (!m_idsAnimationName.IsEmpty())
	{
		m_AnimationHandle = IResource()->GetResource(m_idsAnimationName, RESOURCETYPE_SKELETON_ANIM);

		IResource()->Lock(m_AnimationHandle.m_pResBase, 0);
		if (!m_AnimationHandle.IsPtrValid())
		{
			Warning(WARNING_Scripting, TString("IVerminManager: State Animation '%s' Failed Init", m_idsAnimationName.ToCharPtr()));
			bSuccess = false;
		}
		else
			m_animationLength = TAnimationAPI::Anim_GetLength(m_AnimationHandle);
	}

	return bSuccess;
}











IVerminManager::TVermin::TVermin() // FUNCTION: SHH 0x10ec2050
: m_idleState(0), m_reactState(0), m_AIClass(0), m_reactRadiusSq(0.0f), reactRadius(0.0f)
{
}


void IVerminManager::TVermin::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ec2130 // Verify formatter and ID-string inline expansions.
{
	f.XML_Attr("Name", m_idsName);
	f.XML_Attr("ReactRadius", reactRadius);
	if (f.XML_IsReading())
		m_reactRadiusSq = static_cast<double>(reactRadius) * static_cast<double>(reactRadius);

	f.XML_Attr("IdleState", m_idsIdleState);
	f.XML_Attr("ReactState", m_idsReactState);
	f.XML_Attr("DefaultState", m_idsDefaultState);
	f.XML_Attr("AIClass", m_idsAIClass);
	if (f.XML_IsReading())
	{
		// The class names come from the XML IDs.
		enum { VERMIN_AI_GROUND, VERMIN_AI_FLYING };
		if (m_idsAIClass == TIDStringLiteral("GroundAI"))
			m_AIClass = VERMIN_AI_GROUND;
		else if (m_idsAIClass == TIDStringLiteral("FlyingAI"))
			m_AIClass = VERMIN_AI_FLYING;
	}
	f.XML_ElementList("Mesh", m_dMesh, INT_MAX);
	f.XML_ElementList("State", m_dState, INT_MAX);
}



void IVerminManager::TVermin::Reset() // FUNCTION: SHH 0x10ec23d0
{
	for (unsigned int i = 0, numi = m_dMesh.Length(); i < numi; i++)
		m_dMesh.At(i).Reset();

	for (unsigned int i = 0, numi = m_dState.Length(); i < numi; i++)
		m_dState.At(i).Reset();
}

void IVerminManager::TVermin::PreCache() // FUNCTION: SHH 0x10ec2470
{
	for (unsigned int i = 0, numi = m_dMesh.Length(); i < numi; i++)
		m_dMesh.At(i).PreCache();

	for (unsigned int i = 0, numi = m_dState.Length(); i < numi; i++)
		m_dState.At(i).PreCache();
}


bool IVerminManager::TVermin::Init() // FUNCTION: SHH 0x10ec2510
{
	bool bInited = true;

	for (unsigned int i = 0, numi = m_dMesh.Length(); i < numi; i++)
	{
		if (!m_dMesh[i].Init())
			bInited = false;
	}

	for (unsigned int i = 0, numi = m_dState.Length(); i < numi; i++)
	{
		if (!m_dState[i].Init())
			bInited = false;
		else if (m_dState[i].m_idsName == m_idsIdleState)
			m_idleState = i;
		else if (m_dState[i].m_idsName == m_idsReactState)
			m_reactState = i;

		if (m_dState[i].m_idsName == m_idsDefaultState)
			m_defaultState = i;
	}

	return bInited;
}



INSTANCE_IMPLEMENT(IVerminManager, IEntity) // FUNCTION: SHH 0x10ec2680 // FUNCTION: SHH 0x10ec2690 // FUNCTION: SHH 0x10ec26a0 // FUNCTION: SHH 0x10ec26b0 // FUNCTION: SHH 0x10ec26c0


IVerminManager::IVerminManager() // FUNCTION: SHH 0x10ec2700
: m_bInited(false)
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= 0x800;
	m_timerGroup = TIMERCAT_DEBUG;
}

void IVerminManager::PreCache() // FUNCTION: SHH 0x10ec2790
{
	TFileName xmlFile("gameinfo\\VerminSystem.xml", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
}
bool IVerminManager::Init() // FUNCTION: SHH 0x10ec2850
{
	if (!m_bInited && !InitXML())
		return false;
	return Parent::Init();
}




bool IVerminManager::InitXML() // FUNCTION: SHH 0x10ec2890 // The resource-loading and XML-validity branches still differ.
{
	m_bInited = true;
	TFileName fileName("gameinfo\\VerminSystem.xml", LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize("VerminSystem", *this, fileName, true))
	{
		Warning(WARNING_Scripting, "Parse failed for VerminSystem.xml file");
		return false;
	}
	return true;
}




void IVerminManager::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ec2970
{
	f.XML_ElementList("Vermin", m_dVermin, INT_MAX);
}



IVerminManager::TVermin* IVerminManager::FindVermin(TIDString idsName) // FUNCTION: SHH 0x10ec29b0
{
	for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; i++)
	{
		TVermin& vermin = m_dVermin.At(i);
		if (vermin.m_idsName == idsName)
			return &vermin;
	}
	return 0;
}


IVerminManager::TVermin::TMesh* IVerminManager::FindMesh(TVermin* pVermin, TIDString idsName) // FUNCTION: SHH 0x10ec2ae0
{
	if (!pVermin)
		return 0;

	if (!m_bInited && !InitXML())
		return 0;

	for (unsigned int i = 0, numi = pVermin->m_dMesh.Length(); i < numi; i++)
	{
		TVermin::TMesh& mesh = pVermin->m_dMesh.At(i);
		if (mesh.m_idsName == idsName)
			return &mesh;
	}
	return 0;
}



IVerminManager::TVermin::TMesh* IVerminManager::FindMesh(TIDString idsVerminName, TIDString idsMeshName) // FUNCTION: SHH 0x10ec2c70
{
	if (!m_bInited)
		if (!InitXML())
			return 0;
	for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; i++)
	{
		TVermin& vermin = m_dVermin.At(i);
		if (vermin.m_idsName == idsVerminName)
		{
			for (unsigned int j = 0, numj = vermin.m_dMesh.Length(); j < numj; j++)
			{
				TVermin::TMesh& mesh = vermin.m_dMesh.At(j);
				if (mesh.m_idsName == idsMeshName)
					return &mesh;
			}
		}
	}

	return 0;
}


IVerminManager::TVermin::TState* IVerminManager::FindState(TVermin* pVermin, TIDString idsName) // FUNCTION: SHH 0x10ec2ec0
{
	if (!pVermin)
		return 0;

	if (!m_bInited && !InitXML())
		return 0;

	for (unsigned int i = 0, numi = pVermin->m_dState.Length(); i < numi; i++)
	{
		TVermin::TState& state = pVermin->m_dState.At(i);
		if (state.m_idsName == idsName)
			return &state;
	}
	return 0;
}



IVerminManager::TVermin::TState* IVerminManager::FindState(TIDString idsVerminName, TIDString idsStateName) // FUNCTION: SHH 0x10ec3050
{
	if (!m_bInited)
		if (!InitXML())
			return 0;
	for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; i++)
	{
		TVermin& vermin = m_dVermin.At(i);
		if (vermin.m_idsName == idsVerminName)
		{
			for (unsigned int j = 0, numj = vermin.m_dState.Length(); j < numj; j++)
			{
				TVermin::TState& state = vermin.m_dState.At(j);
				if (state.m_idsName == idsStateName)
					return &state;
			}
		}
	}

	return 0;
}

TArray<IVerminManager::TVermin>& IVerminManager::GetVermin() // FUNCTION: SHH 0x10ec32a0
{
	if (!m_bInited)
		InitXML();
	return m_dVermin;
}



void IVerminManager::PreCacheVerminTemplate(TIDString idsName) // FUNCTION: SHH 0x10ec32d0
{
	TVermin* pVermin = FindVermin(idsName);
	if (pVermin)
		pVermin->PreCache();
}

bool IVerminManager::InitVerminTemplate(TIDString idsName) // FUNCTION: SHH 0x10ec3350
{
	TVermin* pVermin = FindVermin(idsName);
	if (pVermin)
		return pVermin->Init();
	return false;
}

void IVerminManager::CleanupSingleton() // FUNCTION: SHH 0x10ec33f0
{
}


void IVerminManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10ec3400
{
	if (eEvent == MAPEVENT_Unload)
	{

		for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; i++)
			m_dVermin.At(i).Reset();
	}
}




























IVerminSystem::TVermin::TVermin() : m_pVerminSystem(0), m_pXMLVermin(0), m_pXMLState(0), m_pTemplate(0), m_pPathSpline(0), m_pNextBound(0), m_pathTimer(0.0f), m_pMesh(0), m_matWorld(true), m_boundRadius(0.0f), m_realScale(1.0f), m_realInverseScale(1.0f), m_scale(1.0f), m_animTimer(0.0f), m_speed(1.0f), m_state(0), m_rand(0.0f), m_timer(0.0f), m_bReact(false), m_bStayInStateUntilReact(false), m_bSkip(false) // FUNCTION: SHH 0x10ec3460
{
}

IVerminSystem::TVermin::~TVermin() // STUB: SHH 0x10ec3640 // The spline-release loop reserves eight extra bytes, shifting the deleting destructor temporaries. X360 iSpline and every []/At spelling at the three sites keep it (0x80 vs 0x78). // /Ob1 probe: frame 0x80 vs retail 0x78; no single budget step gives it (first-site charge 1-64: 80,80,80,80,80,7c,68; caller IL 1-64: 80,80,80,80,80,80,80; extra later site: 80,80,80,80,80,80,58) // /Ob1 tree: sig probe A4 B1 (four At trials, 4 bytes each), retail two; an inline call of K probe stores before the spline loop steps 0x80 to 0x7c (K=32) and 0x68 (K=64), never 0x78; X360 body-scope i/numi with iSpline changes nothing
{
	for (unsigned int i = 0, numi = m_dpMesh.Length(); i < numi; ++i)
	{
		delete m_dpMesh.At(i);
		m_dpMesh.At(i) = 0;
	}

	for (unsigned int iSpline = 0; iSpline < static_cast<unsigned int>(m_dAllocatedSplines.Length()); ++iSpline)
	{
		if (ISplineManager::s_pSplineManager)
			ISplineManager::s_pSplineManager->ReleaseSpline(m_dAllocatedSplines[iSpline]);
		else
			delete m_dAllocatedSplines.At(iSpline);
	}
	m_dAllocatedSplines.Reset();
}

bool IVerminSystem::TVermin::Init(IVerminSystem* pVerminSystem, IVerminSystem::TVerminTemplate* pVerminTemplate) // FUNCTION: SHH 0x10ec37f0
{
	if (!pVerminSystem || !pVerminTemplate)
		return false;

	m_pVerminSystem = pVerminSystem;
	m_pTemplate = pVerminTemplate;
	m_pXMLVermin = static_cast<IVerminManager*>(IVerminManager::GetSingleton())->FindVermin(pVerminTemplate->m_idsVerminName);
	if (!m_pXMLVermin)
		return false;

	for (unsigned int i = 0, numi = m_pXMLVermin->m_dMesh.Length(); i < numi; ++i)
	{
		m_dpMesh.Add(0);
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_pXMLVermin->m_dMesh[i].m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL))
			m_dpMesh.At(i) = new TGMAnimMesh;
		else
			m_dpMesh.At(i) = new TGMMesh;

		if (!m_dpMesh[i]->Load(m_pXMLVermin->m_dMesh[i].m_meshSpec))
		{

			ASSERTMSG(FALSE, TString("Failed to load Vermin mesh:%s\\%s", m_pXMLVermin->m_dMesh[i].m_meshSpec.m_file.GetPath(), m_pXMLVermin->m_dMesh[i].m_meshSpec.m_file.GetFile(REMOVE_EXT)));
			return false;
		}
	}

	m_scale = m_pTemplate->m_minScale + TGO::Rand(m_pTemplate->m_maxScale - m_pTemplate->m_minScale);
	m_realScale = m_scale;
	m_realInverseScale = 1.0 / m_realScale;

	for (unsigned int i = 0, numi = m_dpMesh.Length(); i < numi; ++i)
	{
		TGMAnimMesh* pMesh = rtti_cast<TGMAnimMesh>(m_dpMesh[i]);
		if (pMesh)
		{
			pMesh->SetScaleFactor(m_scale);
			m_scale = 1.0f;
		}
	}

	if (!SetState(m_pXMLVermin->m_idsDefaultState))
		return false;

	if (m_pXMLState->m_animationLength > 0.0)
		m_pMesh->UpdateSlotAnimTime(0, 0.0f, false, 1.0f, 0.001f);

	m_speed = m_pTemplate->m_minSpeed + TGO::Rand(m_pTemplate->m_maxSpeed - m_pTemplate->m_minSpeed);

	if (!m_pMesh->m_pModel.CanBeStreamed())
	{
		TBoundBox box;
		m_pMesh->GetLocalBounds(0, box);
		m_boundRadius = box.GetMaxRadius() * m_realScale;
	}

	if (m_pTemplate->m_dpSplineCR.Length())
	{
		m_pPathSpline = m_pTemplate->m_dpSplineCR[TGO::RandInt(m_pTemplate->m_dpSplineCR.Length())];
		m_pPathSpline = m_pPathSpline->GenerateRandomSpline();
		m_dAllocatedSplines.Add(m_pPathSpline);
		if (m_pTemplate->m_splineStart == 0)
			m_rand = TGO::Rand(m_pTemplate->m_spawnTime);
		else
			m_pathTimer = TGO::Rand(static_cast<float>(m_pPathSpline->NumCombinedSegments()));
	}
	else if (m_pTemplate->m_dpBounds.Length())
	{
		m_pBound = m_pTemplate->m_dpBounds[TGO::RandInt(m_pTemplate->m_dpBounds.Length())];
		if (m_pTemplate->m_splineStart == 0)
			m_rand = TGO::Rand(m_pTemplate->m_spawnTime);

		TMatrix4 BoundMatrix = m_pBound->Mtx_GetWorld();
		TVector offset = BoundMatrix.ry * 0.001f;
		TPlane groundPlane(BoundMatrix.ry, BoundMatrix.rl);
		m_matWorld.rl = m_pBound->GetRandomPointInBound();
		m_path[0] = m_matWorld.rl;
		m_path[1] = m_matWorld.rl;
		TVector dir = m_matWorld.rl + m_matWorld.rz;
		groundPlane.ProjectPoint(dir);
		dir.Normalize();
		m_path[2] = m_matWorld.rl + dir * m_speed * m_pXMLState->m_pathMultiplier;
		m_path[3] = m_path[2] + dir * m_speed * m_pXMLState->m_pathMultiplier;
		m_up[3] = m_pBound->Mtx_GetWorld().ry;
		m_up[2] = m_up[3];
		m_up[1] = m_up[2];
		m_up[0] = m_up[1];
		groundPlane.ProjectPoint(m_path[0]);
		groundPlane.ProjectPoint(m_path[1]);
		groundPlane.ProjectPoint(m_path[2]);
		groundPlane.ProjectPoint(m_path[3]);
		m_path[0] += offset;
		m_path[1] += offset;
		m_path[2] += offset;
		m_path[3] += offset;
	}

	return true;
}





















bool IVerminSystem::TVermin::SetState(TIDString stateName) // FUNCTION: SHH 0x10ec4b60
{
	m_timer = 0.0f;

	IVerminManager::TVermin::TState* pXMLState = static_cast<IVerminManager*>(IVerminManager::GetSingleton())->FindState(m_pXMLVermin, stateName);
	if (!pXMLState)
		return false;

	IVerminManager::TVermin::TMesh* pXMLMesh = static_cast<IVerminManager*>(IVerminManager::GetSingleton())->FindMesh(m_pXMLVermin, pXMLState->m_idsMeshName);
	if (!pXMLMesh)
		return false;

	m_pXMLState = pXMLState;

	TGMMesh* pMesh = 0;
	for (unsigned int i = 0, numi = m_dpMesh.Length(); i < numi; i++)
	{
		if (!StrICmp(m_dpMesh[i]->GetName(), pXMLMesh->m_meshSpec.m_file.GetFile(REMOVE_EXT)))
		{
			pMesh = m_dpMesh[i];
			i = numi;
		}
	}

	m_pMesh = pMesh;
	m_pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);

	if (!m_pXMLState->m_idsAnimationName.IsEmpty())
		m_pMesh->TweenToAnimation(0, m_pXMLState->m_AnimationHandle, 1.0f, 0.0f, 0.0f, -1.0f, true, 1.0f);

	return true;
}

void IVerminSystem::TVermin::Tick(float elapsed) // FUNCTION: SHH 0x10ec4da0
{
	static bool bUpdateBase = true;
	static bool bUpdateSlotAnimTime = true;
	static bool bInterpRot = true;
	static bool bInterpPos = true;

	if (m_bSkip)
		return;

	m_pVerminSystem->m_bDone = false;

	if (m_rand > 0.0)
	{
		m_rand -= elapsed;
		return;
	}

	m_timer += elapsed;

	if (m_pPathSpline)
	{
		m_pathTimer += elapsed * m_speed * m_pXMLState->m_speed;

		float numSeg = static_cast<float>(m_pPathSpline->NumCombinedSegments());
		bool bEndPath = false;
		while (numSeg != 0.0 && m_pathTimer > numSeg)
		{
			bEndPath = true;
			m_pathTimer -= numSeg;
		}

		if (bEndPath)
		{
			if (m_pTemplate->m_splineBehavior == 2)
			{ // RULE-EXCEPTION: R17, Restart until Untrigger already wrapped m_pathTimer above.
			}
			else if (m_pTemplate->m_splineBehavior == 3)
			{
				m_pPathSpline = m_pPathSpline->Reverse();
			}
			else if (m_pTemplate->m_splineBehavior == 0)
			{
				m_bSkip = true;
				return;
			}
			else if (m_pTemplate->m_splineBehavior == 1)
			{
				m_pPathSpline = m_pPathSpline->Reverse();
				m_bSkip = true;
				return;
			}
		}

		if (bInterpPos)
			m_matWorld.rl = m_pPathSpline->InterpVector(m_pathTimer);

		if (TGO::InViewFrustum(m_matWorld.rl, m_boundRadius))
		{
			float velocity = 0.0f;
			if (bInterpRot)
				m_matWorld.Set(m_pPathSpline->InterpMatrix3(m_pathTimer, velocity), m_matWorld.rl);

			m_pMesh->AddToDefaultWorldRenderList(1);

			TVector sub = m_matWorld.rl - s_cameraMat.rl;
			float distSq = sub.LengthSquared();

			if (distSq < m_pXMLState->m_animationDistanceSq * m_realScale)
			{
				if (!m_pXMLState->m_idsAnimationName.IsEmpty())
				{
					m_animTimer += elapsed * velocity * m_speed * m_pXMLState->m_animationMultiplier * m_realInverseScale;
					while (m_pXMLState->m_animationLength > 0.0 && m_animTimer > m_pXMLState->m_animationLength)
						m_animTimer -= m_pXMLState->m_animationLength;

					if (m_pXMLState->m_animationLength > 0.0 && bUpdateSlotAnimTime)
						m_pMesh->UpdateSlotAnimTime(0, m_animTimer * TTickTime::m_tps, false, 1.0f, elapsed);
				}

				if (m_pXMLState->m_animationLength > 0.0 && bUpdateBase)
					m_pMesh->Update_Base(m_matWorld, elapsed, m_scale, TVector::ZERO);
			}
			else if (bUpdateBase)
			{
				if (bInterpRot)
				{
					m_matWorld.rx *= m_realScale;
					m_matWorld.ry *= m_realScale;
					m_matWorld.rz *= m_realScale;
				}
				if (m_pAnimMesh)
					TAnimationAPI::Skel_UpdateMatrixArray(m_pAnimMesh->GetSkelState()->GetInstanceData(), m_matWorld, m_pAnimMesh->m_pModel->GetBoneMatrices());
				m_pMesh->m_pModel->SetWorldTransform(m_matWorld, TVector::ZERO);
				m_pMesh->m_pModel->Update();
			}
		}
	}
	else if (m_pBound)
	{
		if (m_pXMLVermin->m_AIClass == 0)
		{
			IBound* pBound = m_pTemplate->InBound(m_matWorld.rl);
			if (m_bReact)
			{ // RULE-EXCEPTION: R17, skip selecting a roaming path while a ground reaction is pending.
			}
			else if (!pBound && m_pathTimer > 0.2f)
			{
				m_path[0] = m_path[1];
				m_path[1] = m_matWorld.rl;

				TMatrix4 BoundMatrix = m_pBound->Mtx_GetWorld();
				TVector offset = BoundMatrix.ry * 0.001f;
				TPlane groundPlane(BoundMatrix.ry, BoundMatrix.rl + offset);

				if (m_pNextBound)
				{
					m_pBound = m_pNextBound;
					m_pNextBound = 0;
				}

				TVector n = m_pBound->GetRandomPointInBound() - m_matWorld.rl;
				n.Normalize();
				n *= m_speed * m_pXMLState->m_pathMultiplier;
				m_path[2] = m_path[1] + n;
				m_path[3] = m_path[2] + n;
				groundPlane.ProjectPoint(m_path[2]);
				groundPlane.ProjectPoint(m_path[3]);
				m_pathTimer = elapsed;
			}
			else
			{
				if ((m_state != m_pXMLVermin->m_reactState || m_pathTimer > 0.5) && (s_playerMat.rl - m_matWorld.rl).LengthSquared() < m_pXMLVermin->m_reactRadiusSq)
				{
					m_bReact = true;
				}
				else
				{
					TArray<IInstancePtr<IObject> >& dpReactTo = m_pTemplate->m_dpReactTo;
					for (unsigned int i = 0, num = dpReactTo.Length(); i < num; ++i)
					{
						IObject* pObject = dpReactTo[i];
						if (pObject && (pObject->WaitingForDeletion() || pObject->m_health.current <= 0.0))
						{
							dpReactTo[i] = 0;
						}
						else if (pObject)
						{
							if ((pObject->Mtx_GetPosition() - m_matWorld.rl).LengthSquared() < m_pXMLVermin->m_reactRadiusSq)
							{
								m_bReact = true;
							}
						}
					}
				}



			}

			if (m_bReact && m_pathTimer > 0.2f)
				GroundReact();

			m_pathTimer += elapsed * m_speed * m_pXMLState->m_speed;

			bool bEndPath = false;
			while (m_pathTimer > 1.0)
			{
				bEndPath = true;
				m_pathTimer -= 1.0;
			}

			if (bEndPath)
			{
				m_path[0] = m_path[1];
				m_up[0] = m_up[1];
				m_path[1] = m_path[2];
				m_up[1] = m_up[2];
				m_path[2] = m_path[3];
				m_up[2] = m_up[3];

				TVector dir = m_path[3] - m_path[2];
				if (dir.LengthSquared() < 0.001f)
					dir = m_matWorld.rz * m_speed * m_pXMLState->m_pathMultiplier;

				TVector n;
				TQuat rot;
				TMatrix4 BoundMatrix = m_pBound->Mtx_GetWorld();
				bool bFound = false;
				for (unsigned int i = 0; !bFound && i < 5; ++i)
				{
					rot.Set(TAxisAngle(BoundMatrix.ry, TGO::Rand(3.1415927f) - 1.57079637f));
					n = MQuatRotate(rot, dir);
					m_path[3] = m_path[2] + n;
					m_up[3] = BoundMatrix.ry;

					TArray<IInstancePtr<IBound> > dpBounds;
					m_pTemplate->InBound(m_path[3], dpBounds);
					if (dpBounds.Length())
					{
						m_pNextBound = dpBounds[TGO::RandInt(dpBounds.Length())];
						if (m_pBound != m_pNextBound)
							m_up[3] = m_pNextBound->Mtx_GetWorld().ry;
						else
							m_pNextBound = 0;
						bFound = true;
					}
				}

				if (!bFound)
				{
					dir = m_pBound->GetRandomPointInBound() - m_path[2];
					dir.Normalize();
					dir *= m_speed * m_pXMLState->m_pathMultiplier;
					m_path[3] = m_path[2] + dir;
					m_up[3] = BoundMatrix.ry;
				}

				TVector offset = BoundMatrix.ry * 0.001f;
				TPlane groundPlane(BoundMatrix.ry, BoundMatrix.rl + offset);
				groundPlane.ProjectPoint(m_path[3]);

				m_pathTimer = MClamp(m_pathTimer, 0.0f, 1.0f);
			}

			if (bInterpPos)
				m_matWorld.rl = SplineCRInterp(m_pathTimer, m_path[0], m_path[1], m_path[2], m_path[3]);

			if (TGO::InViewFrustum(m_matWorld.rl, m_boundRadius))
			{
				float velocity = 0.0f;
				TMatrix4 BoundMatrix = m_pBound->Mtx_GetWorld();
				if (bInterpRot)
					m_matWorld.Set(SplineCRMatrix3(m_pathTimer, m_path[0], m_path[1], m_path[2], m_path[3], m_up[0], m_up[1], m_up[2], m_up[3], velocity), m_matWorld.rl);

				m_pMesh->AddToDefaultWorldRenderList(1);

				TVector sub = m_matWorld.rl - s_cameraMat.rl;
				float distSq = sub.LengthSquared();

				if (distSq < m_pXMLState->m_animationDistanceSq * m_realScale)
				{
					if (!m_pXMLState->m_idsAnimationName.IsEmpty())
					{
						m_animTimer += elapsed * velocity * m_speed * m_pXMLState->m_animationMultiplier * m_realInverseScale;
						while (m_pXMLState->m_animationLength > 0.0 && m_animTimer > m_pXMLState->m_animationLength)
							m_animTimer -= m_pXMLState->m_animationLength;

						if (m_pXMLState->m_animationLength > 0.0 && bUpdateSlotAnimTime)
							m_pMesh->UpdateSlotAnimTime(0, m_animTimer * TTickTime::m_tps, false, 1.0f, elapsed);
					}

					if (m_pXMLState->m_animationLength > 0.0 && bUpdateBase)
						m_pMesh->Update_Base(m_matWorld, elapsed, m_scale, TVector::ZERO);
				}
				else if (bUpdateBase)
				{
					if (bInterpRot)
					{
						m_matWorld.rx *= m_realScale;
						m_matWorld.ry *= m_realScale;
						m_matWorld.rz *= m_realScale;
					}
					if (m_pAnimMesh)
						TAnimationAPI::Skel_UpdateMatrixArray(m_pAnimMesh->GetSkelState()->GetInstanceData(), m_matWorld, m_pAnimMesh->m_pModel->GetBoneMatrices());
					m_pMesh->m_pModel->SetWorldTransform(m_matWorld, TVector::ZERO);
					m_pMesh->m_pModel->Update();
				}
			}
		}
		else if (m_pXMLVermin->m_AIClass == 1)
		{
			if (m_bReact)
			{ // RULE-EXCEPTION: R17, a pending flying reaction needs no new proximity check.
			}
			else if ((s_playerMat.rl - m_matWorld.rl).LengthSquared() < m_pXMLVermin->m_reactRadiusSq)
				m_bReact = true;
			if (m_bReact)
				FlyingReact();
		}
	}

	m_pMesh->ClearAccumulatedMatrixDelta();

	if (m_timer >= m_pXMLState->m_time && !m_bStayInStateUntilReact)
		SetState(m_pXMLState->m_dNextState[TGO::RandInt(m_pXMLState->m_dNextState.Length())]);

	if (TGSilentHillInterface::GetInterface()->GetOptions().m_bVerminDebug)
	{
		TRnd3DPrim::Matrix(m_matWorld, m_boundRadius, 0.1f);
		if (m_pBound)
			SplineCRRender(TGSilentHillInterface::GetInterface()->GetOptions().m_SplineIncrement, m_path[0], m_path[1], m_path[2], m_path[3], m_up[0], m_up[1], m_up[2], m_up[3], true);
	}































}
void IVerminSystem::TVermin::GroundReact() // STUB: SHH 0x10ec7a20 // Retail inlines TVectorP construction in the second ground-plane update. // body equals the X360 _d lines; X360 _d calls TPlane::Set at 1064 and 1072, PC retail expands both
{
	m_bReact = false;
	m_bStayInStateUntilReact = false;

	SetState(m_pXMLVermin->m_idsReactState);

	TMatrix4 BoundMatrix = m_pBound->Mtx_GetWorld();
	TVector offset = BoundMatrix.ry * 0.001f;
	TPlane groundPlane(BoundMatrix.ry, BoundMatrix.rl + offset);

	TVector path0;
	path0 = s_playerMat.rl;
	groundPlane.ProjectPoint(path0);

	TVector path1;
	path1 = m_matWorld.rl;

	TVector dir = path1 - path0;
	dir.y = 0.0f;
	dir.Normalize();
	dir *= m_speed * m_pXMLState->m_pathMultiplier;

	TVector path2;
	path2 = path1 + dir;
	IBound* pBound = m_pTemplate->InBound(path2);
	if (!pBound)
	{
		TVector pos = m_pBound->GetRandomPointInBound();
		groundPlane.ProjectPoint(pos);
		dir = pos - path1;
		dir.Normalize();
		dir *= m_speed * m_pXMLState->m_pathMultiplier;
		path2 = path1 + dir;
		pBound = m_pTemplate->InBound(path2);
		if (!pBound)
		{
			return;
		}
		else
		{
			m_pBound = pBound;
			BoundMatrix = m_pBound->Mtx_GetWorld();
			offset = BoundMatrix.ry * 0.001f;
			groundPlane.Set(BoundMatrix.ry, BoundMatrix.rl + offset);
		}
	}
	else
	{
		m_pBound = pBound;
		BoundMatrix = m_pBound->Mtx_GetWorld();
		offset = BoundMatrix.ry * 0.001f;
		groundPlane.Set(BoundMatrix.ry, BoundMatrix.rl + offset);
	}

	TVector up2;
	up2 = m_pBound->Mtx_GetWorld().ry;
	TVector path3;
	path3 = path2 + dir;
	pBound = m_pTemplate->InBound(path3);
	if (!pBound)
	{
		TVector pos = m_pBound->GetRandomPointInBound();
		groundPlane.ProjectPoint(pos);
		dir = pos - path2;
		dir.Normalize();
		dir *= m_speed * m_pXMLState->m_pathMultiplier;
		path3 = path2 + dir;
		pBound = m_pTemplate->InBound(path3);
		if (!pBound)
		{
			return;
		}
		else
		{
			m_pBound = pBound;
		}
	}
	else
	{
		m_pBound = pBound;
	}

	m_path[0] = path0;
	m_path[1] = path1;
	m_path[2] = path2;
	m_path[3] = path3;

	m_up[2] = up2;
	m_up[3] = m_pBound->Mtx_GetWorld().ry;

	m_pathTimer = 0.0f;
}







void IVerminSystem::TVermin::FlyingReact() // FUNCTION: SHH 0x10ec82e0
{
}


void IVerminSystem::TVermin::StreamingCallbackLoad() // FUNCTION: SHH 0x10ec82f0
{
	TBoundBox box;
	m_pMesh->GetLocalBounds(0, box);
	m_boundRadius = box.GetMaxRadius() * m_realScale;
}



INSTANCE_IMPLEMENT(IVerminSystem, IEntity) // FUNCTION: SHH 0x10ec8340 // FUNCTION: SHH 0x10ec8350 // FUNCTION: SHH 0x10ec8360 // FUNCTION: SHH 0x10ec8370 // FUNCTION: SHH 0x10ec8380


IVerminSystem::IVerminSystem() // FUNCTION: SHH 0x10ec83c0
: m_bDone(false)
{
	managerFlags |= 0x80000;
	managerFlags &= ~MANAGERFLAG_UNK8;
	m_timerGroup = TIMERCAT_DEBUG;
}

IVerminSystem::~IVerminSystem() // FUNCTION: SHH 0x10ec8480
{
}

























int IVerminSystem::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x10ec8710
{
	bool bDirty = false;
	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; i++)
	{
		TVerminTemplate& verminTemplate = m_dVerminTemplate.At(i);
		for (unsigned int j = 0, numj = verminTemplate.m_dpSplines.Length(); j < numj; j++)
		{
			IPointSpline* pSpline = verminTemplate.m_dpSplines.At(j);
			while (pSpline)
			{
				if (pSpline->unk231)
					bDirty = true;
				pSpline->unk231 = false;
				pSpline = pSpline->m_pNextPoint;
			}
		}
	}
	if (bDirty)
		return Parent::SlayEd_Tick(fElapsed) | 2;
	return Parent::SlayEd_Tick(fElapsed);
}

void IVerminSystem::Prop_Serialize() // FUNCTION: SHH 0x10ec8820
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("Vermin Templates", m_dVerminTemplate, 16, 0, __FILE__, __LINE__)->SetHelpText("The type of vermin this system controls")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtrList("ReactTo", m_dpReactTo, 64, 0)->SetHelpText("Link to any IObject that the vermin should react to.")->nSlayEdPropType = 2;
}

void IVerminSystem::PreCache() // FUNCTION: SHH 0x10ec88d0
{
	IStandard->base.pIF->pRes->BeginStreamGroup(-1);


	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; i++)
		m_dVerminTemplate.At(i).PreCache();

	IStandard->base.pIF->pRes->EndStreamGroup();
}

void IVerminSystem::InitInLevel() // FUNCTION: SHH 0x10ec8950
{
	if (!ISplineManager::s_pSplineManager)
		TGO::Object_Spawn(ISplineManager::GetClassScriptDef(), 0, m4Identity);

	IStandard->base.pIF->pRes->BeginStreamGroup(-1);
	Parent::InitInLevel();

	unsigned int size = 0;
	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; i++)
		size += m_dVerminTemplate[i].m_numVermin;

	m_dVermin.SetAllocLength(size);

	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; i++)
	{
		if (m_dVerminTemplate[i].InitInLevel())
		{
			for (unsigned int j = 0; j < static_cast<unsigned int>(m_dVerminTemplate[i].m_numVermin); j++)
			{
				TVermin& vermin = m_dVermin.AddAndGet(TVermin());
				vermin.Init(this, &m_dVerminTemplate[i]);
				if (j < static_cast<unsigned int>(m_dVerminTemplate[i].m_dpSpawnPoint.Length()))
				{
					vermin.m_matWorld = m_dVerminTemplate[i].m_dpSpawnPoint[j]->Mtx_GetWorld();
					vermin.m_bStayInStateUntilReact = true;
				}
			}
		}
	}

	IStandard->base.pIF->pRes->EndStreamGroup();
}



void IVerminSystem::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ec8cd0
{
	Parent::Tick(params);

	TTimerManager::PushTimer(__FILE__, __LINE__, "VerminSystemTick");

	s_cameraMat = TGO::GetCamera()->Mtx_GetWorld();
	s_playerMat = TGO::GetPlayer()->Mtx_GetWorld();

	m_bDone = true;
	for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; i++)
		m_dVermin[i].Tick(params.elapsed);

	if (m_bDone)
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	if (TGSilentHillInterface::GetInterface()->GetOptions().m_bVerminSystemDebug)
	{
		for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; i++)
		{
			TVerminTemplate& verminTemplate = m_dVerminTemplate[i];
			for (unsigned int j = 0, numj = verminTemplate.m_dpSplineCR.Length(); j < numj; j++)
			{
				verminTemplate.m_dpSplineCR[j]->RenderSpline(TGSilentHillInterface::GetInterface()->GetOptions().m_SplineIncrement, true);
				verminTemplate.m_dpSplineCR[j]->RenderVolume(TGSilentHillInterface::GetInterface()->GetOptions().m_SplineIncrement, true);
			}
		}
	}



	TTimerManager::PopTimer(__FILE__, __LINE__);
}

void IVerminSystem::Trigger() // FUNCTION: SHH 0x10ec8f70
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (unsigned int i = 0, numi = m_dVermin.Length(); i < numi; ++i)
	{
		TVermin& vermin = m_dVermin.At(i);
		vermin.m_bSkip = false;

		if (vermin.m_pTemplate->m_dpSplineCR.Length())
		{
			if (vermin.m_pTemplate->m_splineStart == 0)
			{
				vermin.m_rand = TGO::Rand(vermin.m_pTemplate->m_spawnTime);
			}
			else if (vermin.m_pTemplate->m_splineStart == 1)
			{
				vermin.m_pathTimer = TGO::Rand(static_cast<float>(vermin.m_pPathSpline->NumCombinedSegments()));
			}
		}
	}
}


void IVerminSystem::UnTrigger() // FUNCTION: SHH 0x10ec9070
{
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}










const char* g_verminSplineStart[2] = { "Start Spawning", "Start Dispersed" };
const char* g_vemrinSplineBehavior[5] = { "Trigger to Restart", "Trigger to Reverse", "Restart until Untrigger", "Reverse until Untrigger", "Roam" };

IVerminSystem::TVerminTemplate::TVerminTemplate() // FUNCTION: SHH 0x10ec9090
: m_splineBehavior(2), m_splineStart(0), m_bStayAtSpawnPointUntilReact(false), m_numVermin(1), m_spawnTime(0.0f), m_minScale(1.0f), m_maxScale(1.0f), m_minSpeed(1.0f), m_maxSpeed(1.0f)
{
}
void IVerminSystem::TVerminTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10ec91e0
{
	if (!unk000.Length())
		unk000.Add(TIDStringLiteral("None"));

	pScriptDef->Prop_AddDataDrpIDStr("Vermin", m_idsVerminName, 0, unk000)->SetHelpText("Select the vermin");
	pScriptDef->Prop_AddInt("Number of Vermin", m_numVermin, 0, 1, 0x7fffffff)->SetHelpText("How many vermin of this type should the system have");
	pScriptDef->Prop_AddFlt("Spawn Time", m_spawnTime, 0, 0.0f, 1e38f)->SetHelpText("Over how much time shoud these randomly spawn");
	pScriptDef->Prop_AddInstPtrList("Splines", m_dpSplines, 64, 0)->SetHelpText("Spline the vermin should path on")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddIntList("SplineID", m_dSplineID, 64, 6, 0x80000000, 0x7fffffff);
	pScriptDef->Prop_AddDrp("Spline Behavior", m_splineBehavior, 0, g_vemrinSplineBehavior, 5)->SetHelpText("Determines the behavior of the spline.");
	pScriptDef->Prop_AddDrp("Spline Start", m_splineStart, 0, g_verminSplineStart, 2)->SetHelpText("Determines if the vermin should start already dispersed or start normaly.");
	pScriptDef->Prop_AddInstPtrList("SpawnPoint", m_dpSpawnPoint, 64, 0)->SetHelpText("Link to any IObject that the vermin should spawn at.");
	pScriptDef->Prop_AddBool("StayAtSpawnPointUntilReact", m_bStayAtSpawnPointUntilReact, 0)->SetHelpText("This will not let the vermin change state until they go into reaction.");
	pScriptDef->Prop_AddInstPtrList("Bounds", m_dpBounds, 64, 0)->SetHelpText("Link to any IBound.");
	pScriptDef->Prop_AddFlt("Min Scale", m_minScale, 0, 0.01f, 1e38f)->SetHelpText("The minmum scale to randomly apply to each vermin");
	pScriptDef->Prop_AddFlt("Max Scale", m_maxScale, 0, 0.01f, 1e38f)->SetHelpText("The maximum scale to randomly apply to each vermin");
	pScriptDef->Prop_AddFlt("Min Speed", m_minSpeed, 0, 0.01f, 1e38f)->SetHelpText("The minmum speed scale to randomly apply to each vermin");
	pScriptDef->Prop_AddFlt("Max Speed", m_maxSpeed, 0, 0.01f, 1e38f)->SetHelpText("The maximum speed scale to randomly apply to each vermin");
	pScriptDef->Prop_AddInstPtrList("ReactTo", m_dpReactTo, 64, 0)->SetHelpText("Link to any IObject that the vermin should react to.");
}

void IVerminSystem::TVerminTemplate::SlayEd_QueryDrawInfo(IVerminSystem* pSystem, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10ec9590
{
	unk000.Clear();
	TArray<IVerminManager::TVermin>& dVermin = static_cast<IVerminManager*>(IVerminManager::GetSingleton())->GetVermin();
	for (unsigned int i = 0, num = dVermin.Length(); i < num; i++)
	{
		unk000.Add(dVermin[i].m_idsName);
	}
	if (!unk000.Length())
		unk000.Add(TIDStringLiteral("None"));
	if (!unk000.Contains(m_idsVerminName))
		m_idsVerminName = TIDStringLiteral("None");

	m_dSplineID.Clear();
	for (int i = m_dpSplines.Length() - 1; i > -1; i--)
	{
		if (m_dpSplines[i])
		{
			dList.Add(new TInstRenderDataLink(pSystem, m_dpSplines[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
			m_dSplineID.Add(m_dpSplines[i]->GetID());
			m_dpSplines[i]->SlayEd_DrawSpline(dList);
		}
		else
		{
			m_dpSplines.Remove(i);
		}
	}

	for (unsigned int i = 0, num = m_dpBounds.Length(); i < num; i++)
	{
		dList.Add(new TInstRenderDataLink(pSystem, m_dpBounds[i], TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	}

	for (unsigned int i = 0, num = m_dpReactTo.Length(); i < num; i++)
	{
		dList.Add(new TInstRenderDataLink(pSystem, m_dpReactTo[i], TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	}

	for (unsigned int i = 0, num = m_dpSpawnPoint.Length(); i < num; i++)
	{
		dList.Add(new TInstRenderDataLink(pSystem, m_dpSpawnPoint[i], TRGB(0.0f, 0.0f, 0.0f), true, 1.0f, false));
	}
}











void IVerminSystem::TVerminTemplate::PreCache() // FUNCTION: SHH 0x10ec9ef0
{
	static_cast<IVerminManager*>(IVerminManager::GetSingleton())->PreCacheVerminTemplate(m_idsVerminName);
}

bool IVerminSystem::TVerminTemplate::InitInLevel() // FUNCTION: SHH 0x10ec9f30
{
	if (!static_cast<IVerminManager*>(IVerminManager::GetSingleton())->InitVerminTemplate(m_idsVerminName))
		return false;

	for (unsigned int i = 0, num = m_dSplineID.Length(); i < num; i++)
	{
		TSplineCR* pSpline = ISplineManager::GetSplineManager()->GetSpline(m_dSplineID[i]);
		if (pSpline)
			m_dpSplineCR.Add(pSpline);
	}

	if (!m_dpSplineCR.Length() && !m_dpBounds.Length())
		return false;

	return true;
}



void IVerminSystem::TVerminTemplate::InBound(const TVector& position, TArray<IInstancePtr<IBound> >& dpBounds) // FUNCTION: SHH 0x10eca010
{
	dpBounds.Clear();
	for (unsigned int i = 0, num = m_dpBounds.Length(); i < num; i++)
	{
		if (m_dpBounds.At(i)->InBound(position))
			dpBounds.Add(m_dpBounds.At(i));
	}
}

IBound* IVerminSystem::TVerminTemplate::InBound(const TVector& position) // FUNCTION: SHH 0x10eca0c0
{
	for (unsigned int i = 0, num = m_dpBounds.Length(); i < num; i++)
	{
		if (m_dpBounds.At(i)->InBound(position))
			return m_dpBounds.At(i);
	}
	return 0;
}
void IVerminSystem::RegisterStreamingCallbacks() // FUNCTION: SHH 0x10eca170
{
	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; ++i)
	{
		IVerminManager::TVermin* pVermin = static_cast<IVerminManager*>(IVerminManager::GetSingleton())->FindVermin(m_dVerminTemplate[i].m_idsVerminName);
		if (pVermin)
		{
			for (unsigned int iMesh = 0, nMesh = pVermin->m_dMesh.Length(); iMesh < nMesh; ++iMesh)
			{
				TResource<TRndModel> pTemplate;
				TFileName fileName;
				pVermin->m_dMesh.At(iMesh).m_meshSpec.GetResourceLockName(fileName);
				IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
				if (pTemplate.CanBeStreamed())
					IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pTemplate.GetResourceBase(), this, 0, StreamingCallbackLoad, 0, 0, 0);
			}
		}
	}
}














void IVerminSystem::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10eca3a0
{
	IVerminSystem* pSystem = static_cast<IVerminSystem*>(pThisInstance);
	if (pSystem)
	{
		for (unsigned int iVermin = 0, nVermin = pSystem->m_dVermin.Length(); iVermin < nVermin; iVermin++)
		{
			TVermin& vermin = pSystem->m_dVermin.At(iVermin);
			vermin.StreamingCallbackLoad();
		}
	}
}







void IVerminSystem::SlayEd_Init() // FUNCTION: SHH 0x10ec8500
{
}

void IVerminSystem::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10ec8510
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0, numi = m_dVerminTemplate.Length(); i < numi; ++i)
		m_dVerminTemplate[i].SlayEd_QueryDrawInfo(this, dList);
	for (unsigned int i = 0, numi = m_dpReactTo.Length(); i < numi; ++i)
		dList.Add(new TInstRenderDataLink(this, m_dpReactTo.At(i), TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}

const char* IVerminSystem::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10ec8700
{
	return "verminsystem";
}

// FUNCTION: SHH 0x10ecc9a0 ??_EIVerminManager@@UAEPAXI@Z // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10eccb50 ??_EIVerminSystem@@UAEPAXI@Z // Compiler-generated deleting destructor.

// Retail template instances.
// FUNCTION: SHH 0x10eccb90 ?Reset@?$TArray@PAUTSplineCR@@@@QAEXXZ
template void TArray<TSplineCR*>::Reset();

// FUNCTION: SHH 0x10ed3d70 ??0?$TArray@PAUTSplineCR@@@@QAE@ABU0@@Z
template TArray<TSplineCR*>::TArray(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed7be0 ??$Add@PBQAUTSplineCR@@@?$TArray@PAUTSplineCR@@@@QAEXPBQAUTSplineCR@@0@Z
template void TArray<TSplineCR*>::Add<TSplineCR* const*>(TSplineCR* const*, TSplineCR* const*);


// FUNCTION: SHH 0x10ecd2f0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@XZ
template TArray<IInstancePtr<IPointSpline> >::TArray();
// FUNCTION: SHH 0x10ecd370 ??1?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAE@XZ
template TArray<IInstancePtr<IPointSpline> >::~TArray();
// FUNCTION: SHH 0x10ecd4a0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd4e0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapReset();
// FUNCTION: SHH 0x10ecd5e0 ?Remove@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IPointSpline> >::Remove(int);
// FUNCTION: SHH 0x10ecd650 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@XZ
template TArray<IInstancePtr<IBound> >::TArray();
// FUNCTION: SHH 0x10ecd6d0 ??1?$TArray@U?$IInstancePtr@UIBound@@@@@@UAE@XZ
template TArray<IInstancePtr<IBound> >::~TArray();
// FUNCTION: SHH 0x10ecd800 ?Clear@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Clear();
// FUNCTION: SHH 0x10ecd8c0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd900 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapReset();
// FUNCTION: SHH 0x10ecfe40 ?At@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>& TArray<IInstancePtr<IPointSpline> >::At(int);
// FUNCTION: SHH 0x10ecff30 ?Erase@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPAU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Erase(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);
// FUNCTION: SHH 0x10ed0050 ?At@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>& TArray<IInstancePtr<IBound> >::At(int);
// FUNCTION: SHH 0x10ed0140 ?Expand@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IBound> >::Expand(int);
// FUNCTION: SHH 0x10ed02c0 ??1?$IInstancePtr@UIBound@@@@QAE@XZ
template IInstancePtr<IBound>::~IInstancePtr();
// FUNCTION: SHH 0x10ed4760 ?Allocate@?$TArray@U?$IInstancePtr@UIBound@@@@@@CAPAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>* TArray<IInstancePtr<IBound> >::Allocate(int);
// FUNCTION: SHH 0x10ed6ce0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >::TArray(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed6db0 ?Reset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::Reset();
// FUNCTION: SHH 0x10ed70d0 ??1?$IInstancePtr@UIPointSpline@@@@QAE@XZ
template IInstancePtr<IPointSpline>::~IInstancePtr();
// FUNCTION: SHH 0x10ed70e0 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IBound> >::TArray(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed71b0 ?Reset@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Reset();
// FUNCTION: SHH 0x10ed7330 ?Erase@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPAU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Erase(IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed8400 ?Expand@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::Expand(int);
// FUNCTION: SHH 0x10ed8580 ??$Add@PBU?$IInstancePtr@UIPointSpline@@@@@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPBU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Add<IInstancePtr<IPointSpline> const*>(IInstancePtr<IPointSpline> const*, IInstancePtr<IPointSpline> const*);
// FUNCTION: SHH 0x10ed85c0 ??$Add@PBU?$IInstancePtr@UIBound@@@@@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPBU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Add<IInstancePtr<IBound> const*>(IInstancePtr<IBound> const*, IInstancePtr<IBound> const*);
// FUNCTION: SHH 0x10ed9240 ?Allocate@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@CAPAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>* TArray<IInstancePtr<IPointSpline> >::Allocate(int);
// FUNCTION: SHH 0x10ecf940 ??_E?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf980 ??_E?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed58d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEXABU1@@Z
template void TArray<TSplineCR*>::Add(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed6ea0 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IPointSpline> >::Add(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed72a0 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IBound> >::Add(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed3e40 ??4?$TArray@PAUTSplineCR@@@@QAEAAU0@ABU0@@Z
template TArray<TSplineCR*>& TArray<TSplineCR*>::operator=(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed43d0 ??4?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >& TArray<IInstancePtr<IPointSpline> >::operator=(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed44b0 ??4?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IBound> >& TArray<IInstancePtr<IBound> >::operator=(TArray<IInstancePtr<IBound> > const&);

// FUNCTION: SHH 0x10ecda00 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEHABU?$IInstancePtr@UIBound@@@@@Z
template int TArray<IInstancePtr<IBound> >::Add(IInstancePtr<IBound> const&);
// FUNCTION: SHH 0x10ed01e0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXXZ
template void TArray<IInstancePtr<IBound> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed4590 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IBound> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6f30 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEHABU?$IInstancePtr@UIPointSpline@@@@@Z
template int TArray<IInstancePtr<IPointSpline> >::Add(IInstancePtr<IPointSpline> const&);
// FUNCTION: SHH 0x10ed7450 ??$Move@PAU?$IInstancePtr@UIBound@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIBound@@@@00@Z
template void opt::Move<IInstancePtr<IBound>*, IInstancePtr<IBound>*>(IInstancePtr<IBound>*, IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed84a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed9070 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed9290 ??$Move@PAU?$IInstancePtr@UIPointSpline@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPointSpline@@@@00@Z
template void opt::Move<IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*>(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);

// FUNCTION: SHH 0x10eccc40 ??0?$TArray@UTMesh@TVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin::TMesh>::TArray();
// FUNCTION: SHH 0x10ecccc0 ??1?$TArray@UTMesh@TVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin::TMesh>::~TArray();
// FUNCTION: SHH 0x10eccdc0 ?OnHeapSwitch@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecce00 ?OnHeapReset@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::OnHeapReset();
// FUNCTION: SHH 0x10ecced0 ??0?$TArray@UTState@TVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin::TState>::TArray();
// FUNCTION: SHH 0x10eccf50 ?OnHeapSwitch@?$TArray@UTState@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TState>::OnHeapSwitch();
// FUNCTION: SHH 0x10eccf90 ?OnHeapReset@?$TArray@UTState@TVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin::TState>::OnHeapReset();
// FUNCTION: SHH 0x10ecd060 ??0?$TArray@UTVermin@IVerminManager@@@@QAE@XZ
template TArray<IVerminManager::TVermin>::TArray();
// FUNCTION: SHH 0x10ecd0e0 ??1?$TArray@UTVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin>::~TArray();
// FUNCTION: SHH 0x10ecd1e0 ?OnHeapSwitch@?$TArray@UTVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd220 ?OnHeapReset@?$TArray@UTVermin@IVerminManager@@@@UAEXXZ
template void TArray<IVerminManager::TVermin>::OnHeapReset();
// FUNCTION: SHH 0x10ecdba0 ??0?$TArray@UTVerminTemplate@IVerminSystem@@@@QAE@XZ
template TArray<IVerminSystem::TVerminTemplate>::TArray();
// FUNCTION: SHH 0x10ecdc20 ??1?$TArray@UTVerminTemplate@IVerminSystem@@@@UAE@XZ
template TArray<IVerminSystem::TVerminTemplate>::~TArray();
// FUNCTION: SHH 0x10ecdd20 ?OnHeapSwitch@?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecdd60 ?OnHeapReset@?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::OnHeapReset();
// FUNCTION: SHH 0x10ecde30 ??0?$TArray@UTVermin@IVerminSystem@@@@QAE@XZ
template TArray<IVerminSystem::TVermin>::TArray();
// FUNCTION: SHH 0x10ecdeb0 ??1?$TArray@UTVermin@IVerminSystem@@@@UAE@XZ
template TArray<IVerminSystem::TVermin>::~TArray();
// FUNCTION: SHH 0x10ecdfb0 ?OnHeapSwitch@?$TArray@UTVermin@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVermin>::OnHeapSwitch();
// FUNCTION: SHH 0x10ecdff0 ?OnHeapReset@?$TArray@UTVermin@IVerminSystem@@@@UAEXXZ
template void TArray<IVerminSystem::TVermin>::OnHeapReset();
// FUNCTION: SHH 0x10ece0c0 ?SetAllocLength@?$TArray@UTVermin@IVerminSystem@@@@QAEXH@Z
template void TArray<IVerminSystem::TVermin>::SetAllocLength(int);
// FUNCTION: SHH 0x10ecf800 ??1?$TArray@UTState@TVermin@IVerminManager@@@@UAE@XZ
template TArray<IVerminManager::TVermin::TState>::~TArray();
// FUNCTION: SHH 0x10ecfa40 ?At@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEAAUTMesh@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TMesh& TArray<IVerminManager::TVermin::TMesh>::At(int);
// FUNCTION: SHH 0x10ecfb30 ??$Destroy@PAUTMesh@TVermin@IVerminManager@@@opt@@YAXPAUTMesh@TVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin::TMesh*>(IVerminManager::TVermin::TMesh*, IVerminManager::TVermin::TMesh*);
// FUNCTION: SHH 0x10ecfb90 ?At@?$TArray@UTState@TVermin@IVerminManager@@@@QAEAAUTState@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TState& TArray<IVerminManager::TVermin::TState>::At(int);
// FUNCTION: SHH 0x10ecfc80 ??$Destroy@PAUTState@TVermin@IVerminManager@@@opt@@YAXPAUTState@TVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin::TState*>(IVerminManager::TVermin::TState*, IVerminManager::TVermin::TState*);
// FUNCTION: SHH 0x10ecfce0 ?At@?$TArray@UTVermin@IVerminManager@@@@QAEAAUTVermin@IVerminManager@@H@Z
template IVerminManager::TVermin& TArray<IVerminManager::TVermin>::At(int);
// FUNCTION: SHH 0x10ecfde0 ??$Destroy@PAUTVermin@IVerminManager@@@opt@@YAXPAUTVermin@IVerminManager@@0@Z
template void opt::Destroy<IVerminManager::TVermin*>(IVerminManager::TVermin*, IVerminManager::TVermin*);
// FUNCTION: SHH 0x10ed02d0 ?At@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEAAUTVerminTemplate@IVerminSystem@@H@Z
template IVerminSystem::TVerminTemplate& TArray<IVerminSystem::TVerminTemplate>::At(int);
// FUNCTION: SHH 0x10ed03d0 ??$Destroy@PAUTVerminTemplate@IVerminSystem@@@opt@@YAXPAUTVerminTemplate@IVerminSystem@@0@Z
template void opt::Destroy<IVerminSystem::TVerminTemplate*>(IVerminSystem::TVerminTemplate*, IVerminSystem::TVerminTemplate*);
// FUNCTION: SHH 0x10ed0450 ?At@?$TArray@UTVermin@IVerminSystem@@@@QAEAAUTVermin@IVerminSystem@@H@Z
template IVerminSystem::TVermin& TArray<IVerminSystem::TVermin>::At(int);
// FUNCTION: SHH 0x10ed0550 ?Add@?$TArray@UTVermin@IVerminSystem@@@@QAEHABUTVermin@IVerminSystem@@@Z
template int TArray<IVerminSystem::TVermin>::Add(IVerminSystem::TVermin const&);
// FUNCTION: SHH 0x10ed07b0 ?Erase@?$TArray@UTVermin@IVerminSystem@@@@QAEXPAUTVermin@IVerminSystem@@0@Z
template void TArray<IVerminSystem::TVermin>::Erase(IVerminSystem::TVermin*, IVerminSystem::TVermin*);
// FUNCTION: SHH 0x10ed08b0 ?Allocate@?$TArray@UTVermin@IVerminSystem@@@@CAPAUTVermin@IVerminSystem@@H@Z
template IVerminSystem::TVermin* TArray<IVerminSystem::TVermin>::Allocate(int);
// FUNCTION: SHH 0x10ed0900 ??$Destroy@PAUTVermin@IVerminSystem@@@opt@@YAXPAUTVermin@IVerminSystem@@0@Z
template void opt::Destroy<IVerminSystem::TVermin*>(IVerminSystem::TVermin*, IVerminSystem::TVermin*);
// FUNCTION: SHH 0x10ed0a30 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0c00 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0d60 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TMesh>&, int);
// FUNCTION: SHH 0x10ed0f30 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1100 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1260 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin::TState>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin::TState>&, int);
// FUNCTION: SHH 0x10ed1ec0 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed2090 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed21f0 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IVerminManager::TVermin>(TXMLPropertyFormatter&, char const*, TArray<IVerminManager::TVermin>&, int);
// FUNCTION: SHH 0x10ed2ee0 ??1?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAE@XZ
template TProperty_GroupList<IVerminSystem::TVerminTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x10ed3010 ?GetTypeInfo@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10ed3040 ?IsTypeOf@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<IVerminSystem::TVerminTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10ed30c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10ed30f0 ?GetTypeName@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetTypeName();
// FUNCTION: SHH 0x10ed3110 ?NewProperty@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<IVerminSystem::TVerminTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x10ed31f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10ed3220 ?GetValue@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UBEPAUTVerminTemplate@IVerminSystem@@QAXF@Z
template IVerminSystem::TVerminTemplate* TProperty_GroupList<IVerminSystem::TVerminTemplate>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10ed23c0 ??$Prop_AddGrpList__@UTVerminTemplate@IVerminSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTVerminTemplate@IVerminSystem@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<IVerminSystem::TVerminTemplate, TScriptDef>(const char*, TArray<IVerminSystem::TVerminTemplate>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10ed32c0 ?SetValue@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEXPAXABQAUTVerminTemplate@IVerminSystem@@F@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SetValue(void*, IVerminSystem::TVerminTemplate* const&, short);
// FUNCTION: SHH 0x10ed33f0 ?SerializeList@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10ed3550 ?SerializeItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ed35b0 ?ConstrainItem@?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<IVerminSystem::TVerminTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10ed35f0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::NewProperty()const ;
// FUNCTION: SHH 0x10ed36a0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10ed3790 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10ed37d0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10ed3810 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10ed3870 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10ed38f0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x10ed39a0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTVerminTemplate@IVerminSystem@@@@QAX@Z
template TArray<IVerminSystem::TVerminTemplate>& TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10ed3a00 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTVerminTemplate@IVerminSystem@@QAXF@Z
template IVerminSystem::TVerminTemplate& TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10ed3ac0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<IVerminSystem::TVerminTemplate>, IVerminSystem::TVerminTemplate, TProperty_GroupInterface, IVerminSystem::TVerminTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10ed3f20 ?SetLength@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXHABUTMesh@TVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin::TMesh>::SetLength(int, IVerminManager::TVermin::TMesh const&);
// FUNCTION: SHH 0x10ed4060 ?SetLength@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXHABUTState@TVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin::TState>::SetLength(int, IVerminManager::TVermin::TState const&);
// FUNCTION: SHH 0x10ed41a0 ??4?$TArray@UTVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin>& TArray<IVerminManager::TVermin>::operator=(TArray<IVerminManager::TVermin> const&);
// FUNCTION: SHH 0x10ed4280 ?SetLength@?$TArray@UTVermin@IVerminManager@@@@QAEXHABUTVermin@IVerminManager@@@Z
template void TArray<IVerminManager::TVermin>::SetLength(int, IVerminManager::TVermin const&);
// FUNCTION: SHH 0x10ed47b0 ?SetLength@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXHABUTVerminTemplate@IVerminSystem@@@Z
template void TArray<IVerminSystem::TVerminTemplate>::SetLength(int, IVerminSystem::TVerminTemplate const&);
// FUNCTION: SHH 0x10ed4900 ?Add@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEHABUTVerminTemplate@IVerminSystem@@@Z
template int TArray<IVerminSystem::TVerminTemplate>::Add(IVerminSystem::TVerminTemplate const&);
// FUNCTION: SHH 0x10ed4b70 ?Remove@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAE_NH@Z
template bool TArray<IVerminSystem::TVerminTemplate>::Remove(int);
// FUNCTION: SHH 0x10ed4be0 ?Expand@?$TArray@UTVermin@IVerminSystem@@@@AAEXH@Z
template void TArray<IVerminSystem::TVermin>::Expand(int);
// FUNCTION: SHH 0x10ed4c80 ?MoveToNewBuffer@?$TArray@UTVermin@IVerminSystem@@@@AAEXXZ
template void TArray<IVerminSystem::TVermin>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed5250 ??$rtti_cast@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@@@YAPAU?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<IVerminSystem::TVerminTemplate>* rtti_cast<TProperty_GroupList<IVerminSystem::TVerminTemplate> >(TRTTI*);
// FUNCTION: SHH 0x10ed5960 ??0?$TArray@UTMesh@TVermin@IVerminManager@@@@QAE@ABU0@@Z
template TArray<IVerminManager::TVermin::TMesh>::TArray(TArray<IVerminManager::TVermin::TMesh> const&);
// FUNCTION: SHH 0x10ed5a30 ?Add@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEHABUTMesh@TVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin::TMesh>::Add(IVerminManager::TVermin::TMesh const&);
// FUNCTION: SHH 0x10ed5c80 ?Erase@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXPAUTMesh@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TMesh>::Erase(IVerminManager::TVermin::TMesh*, IVerminManager::TVermin::TMesh*);
// FUNCTION: SHH 0x10ed5d70 ?SetAllocLength@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin::TMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed5ee0 ?Expand@?$TArray@UTMesh@TVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin::TMesh>::Expand(int);
// FUNCTION: SHH 0x10ed5f80 ??0?$TArray@UTState@TVermin@IVerminManager@@@@QAE@ABU0@@Z
template TArray<IVerminManager::TVermin::TState>::TArray(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed6050 ?Add@?$TArray@UTState@TVermin@IVerminManager@@@@QAEHABUTState@TVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin::TState>::Add(IVerminManager::TVermin::TState const&);
// FUNCTION: SHH 0x10ed62b0 ?Erase@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXPAUTState@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TState>::Erase(IVerminManager::TVermin::TState*, IVerminManager::TVermin::TState*);
// FUNCTION: SHH 0x10ed63a0 ?SetAllocLength@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin::TState>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6510 ?Expand@?$TArray@UTState@TVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin::TState>::Expand(int);
// FUNCTION: SHH 0x10ed65b0 ?Reset@?$TArray@UTVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin>::Reset();
// FUNCTION: SHH 0x10ed6670 ?Add@?$TArray@UTVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin>::Add(TArray<IVerminManager::TVermin> const&);
// FUNCTION: SHH 0x10ed6710 ?Add@?$TArray@UTVermin@IVerminManager@@@@QAEHABUTVermin@IVerminManager@@@Z
template int TArray<IVerminManager::TVermin>::Add(IVerminManager::TVermin const&);
// FUNCTION: SHH 0x10ed6980 ?Erase@?$TArray@UTVermin@IVerminManager@@@@QAEXPAUTVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin>::Erase(IVerminManager::TVermin*, IVerminManager::TVermin*);
// FUNCTION: SHH 0x10ed6a80 ?SetAllocLength@?$TArray@UTVermin@IVerminManager@@@@QAEXH@Z
template void TArray<IVerminManager::TVermin>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6c40 ?Expand@?$TArray@UTVermin@IVerminManager@@@@AAEXH@Z
template void TArray<IVerminManager::TVermin>::Expand(int);
// FUNCTION: SHH 0x10ed74f0 ?Erase@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXPAUTVerminTemplate@IVerminSystem@@0@Z
template void TArray<IVerminSystem::TVerminTemplate>::Erase(IVerminSystem::TVerminTemplate*, IVerminSystem::TVerminTemplate*);
// FUNCTION: SHH 0x10ed75f0 ?Expand@?$TArray@UTVerminTemplate@IVerminSystem@@@@AAEXH@Z
template void TArray<IVerminSystem::TVerminTemplate>::Expand(int);
// FUNCTION: SHH 0x10ed7690 ?MoveToNewBuffer@?$TArray@UTVerminTemplate@IVerminSystem@@@@AAEXXZ
template void TArray<IVerminSystem::TVerminTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed7c20 ??4?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin::TMesh>& TArray<IVerminManager::TVermin::TMesh>::operator=(TArray<IVerminManager::TVermin::TMesh> const&);
// FUNCTION: SHH 0x10ed7d00 ?Add@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin::TMesh>::Add(TArray<IVerminManager::TVermin::TMesh> const&);
// FUNCTION: SHH 0x10ed7d90 ?Allocate@?$TArray@UTMesh@TVermin@IVerminManager@@@@CAPAUTMesh@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TMesh* TArray<IVerminManager::TVermin::TMesh>::Allocate(int);
// FUNCTION: SHH 0x10ed7de0 ?MoveToNewBuffer@?$TArray@UTMesh@TVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed7f20 ??4?$TArray@UTState@TVermin@IVerminManager@@@@QAEAAU0@ABU0@@Z
template TArray<IVerminManager::TVermin::TState>& TArray<IVerminManager::TVermin::TState>::operator=(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed8000 ?Add@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXABU1@@Z
template void TArray<IVerminManager::TVermin::TState>::Add(TArray<IVerminManager::TVermin::TState> const&);
// FUNCTION: SHH 0x10ed8090 ?Allocate@?$TArray@UTState@TVermin@IVerminManager@@@@CAPAUTState@TVermin@IVerminManager@@H@Z
template IVerminManager::TVermin::TState* TArray<IVerminManager::TVermin::TState>::Allocate(int);
// FUNCTION: SHH 0x10ed80e0 ?MoveToNewBuffer@?$TArray@UTState@TVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin::TState>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed8220 ?Allocate@?$TArray@UTVermin@IVerminManager@@@@CAPAUTVermin@IVerminManager@@H@Z
template IVerminManager::TVermin* TArray<IVerminManager::TVermin>::Allocate(int);
// FUNCTION: SHH 0x10ed8270 ?MoveToNewBuffer@?$TArray@UTVermin@IVerminManager@@@@AAEXXZ
template void TArray<IVerminManager::TVermin>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed82f0 ??$Add@PBUTVermin@IVerminManager@@@?$TArray@UTVermin@IVerminManager@@@@QAEXPBUTVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin>::Add<IVerminManager::TVermin const*>(IVerminManager::TVermin const*, IVerminManager::TVermin const*);
// FUNCTION: SHH 0x10ed8600 ?SetAllocLength@?$TArray@UTVerminTemplate@IVerminSystem@@@@QAEXH@Z
template void TArray<IVerminSystem::TVerminTemplate>::SetAllocLength(int);
// FUNCTION: SHH 0x10ed87c0 ?Allocate@?$TArray@UTVerminTemplate@IVerminSystem@@@@CAPAUTVerminTemplate@IVerminSystem@@H@Z
template IVerminSystem::TVerminTemplate* TArray<IVerminSystem::TVerminTemplate>::Allocate(int);
// FUNCTION: SHH 0x10ed8c20 ?Reset@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin::TMesh>::Reset();
// FUNCTION: SHH 0x10ed8ce0 ??$Add@PBUTMesh@TVermin@IVerminManager@@@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAEXPBUTMesh@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TMesh>::Add<IVerminManager::TVermin::TMesh const*>(IVerminManager::TVermin::TMesh const*, IVerminManager::TVermin::TMesh const*);
// FUNCTION: SHH 0x10ed8de0 ?Reset@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXXZ
template void TArray<IVerminManager::TVermin::TState>::Reset();
// FUNCTION: SHH 0x10ed8ea0 ??$Add@PBUTState@TVermin@IVerminManager@@@?$TArray@UTState@TVermin@IVerminManager@@@@QAEXPBUTState@TVermin@IVerminManager@@0@Z
template void TArray<IVerminManager::TVermin::TState>::Add<IVerminManager::TVermin::TState const*>(IVerminManager::TVermin::TState const*, IVerminManager::TVermin::TState const*);
// FUNCTION: SHH 0x10ed9400 ?CreateInstance@?$TScriptDefTemplate@UIVerminManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminManager>::CreateInstance();
// FUNCTION: SHH 0x10ed9580 ?GetTypeInfo@?$TScriptDefTemplate@UIVerminManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IVerminManager>::GetTypeInfo();
// FUNCTION: SHH 0x10ed95b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVerminManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10ed9750 ??_E?$TScriptDefTemplate@UIVerminManager@@@@UAEPAXI@Z // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10ed97a0 ?CreateInstance@?$TScriptDefTemplate@UIVerminSystem@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminSystem>::CreateInstance();
// FUNCTION: SHH 0x10ed9920 ?GetTypeInfo@?$TScriptDefTemplate@UIVerminSystem@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IVerminSystem>::GetTypeInfo();
// FUNCTION: SHH 0x10ed9950 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVerminSystem@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IVerminSystem>::CreateDefaultInstance();
// FUNCTION: SHH 0x10ecf600 ??$Prop_AddInstPtrList@UIPointSpline@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@FG@Z // Needs the PC IPointSpline declaration with its RTTI accessor.
// FUNCTION: SHH 0x10ecf6c0 ??$Prop_AddInstPtrList@UIBound@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIBound@@@@@@FG@Z // Verify the bound property instance.
template TProperty* TScriptDef::Prop_AddInstPtrList<IBound>(const char*, TArray<IInstancePtr<IBound> >&, short, unsigned short);
// FUNCTION: SHH 0x10ecf780 ??_G?$TArray@UTMesh@TVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf7c0 ??_G?$TArray@UTState@TVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf900 ??_G?$TArray@UTVermin@IVerminManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf9c0 ??_G?$TArray@UTVerminTemplate@IVerminSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecfa00 ??_G?$TArray@UTVermin@IVerminSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed3b40 ??_E?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed9af0 ??_G?$TScriptDefTemplate@UIVerminSystem@@@@UAEPAXI@Z // Compiler-generated deleting destructor.

// FUNCTION: SHH 0x10ece240 ??$XML_ElementList@UTMesh@TVermin@IVerminManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMesh@TVermin@IVerminManager@@@@H@Z
// FUNCTION: SHH 0x10ece440 ??$XML_ElementList@UTState@TVermin@IVerminManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTState@TVermin@IVerminManager@@@@H@Z
// FUNCTION: SHH 0x10ecf400 ??$XML_ElementList@UTVermin@IVerminManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVermin@IVerminManager@@@@H@Z
// FUNCTION: SHH 0x10ed0960 ??$UninitializedCopy@PAUTVermin@IVerminSystem@@PAU12@@opt@@YAXPAUTVermin@IVerminSystem@@00@Z
// FUNCTION: SHH 0x10ed26e0 ??0TVermin@IVerminSystem@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10ed2a20 ??4TVermin@IVerminSystem@@QAEAAU01@ABU01@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed2d00 ??1TMesh@TVermin@IVerminManager@@QAE@XZ // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed2d90 ??1TState@TVermin@IVerminManager@@QAE@XZ // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed2e20 ??1TVermin@IVerminManager@@QAE@XZ // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed2f00 ??1TVerminTemplate@IVerminSystem@@QAE@XZ // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed3b80 ??4TVerminTemplate@IVerminSystem@@QAEAAU01@ABU01@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed3d30 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVerminTemplate@IVerminSystem@@@@UTVerminTemplate@IVerminSystem@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed4d00 ??$MoveOpt@PAUTVermin@IVerminSystem@@PAU12@@detail@opt@@YAXPAUTVermin@IVerminSystem@@00U?$IsPODTag@$0A@@01@@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed52c0 ??0TMesh@TVermin@IVerminManager@@QAE@ABU012@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed5380 ??0TState@TVermin@IVerminManager@@QAE@ABU012@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed5520 ??0TVermin@IVerminManager@@QAE@ABU01@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed56c0 ??0TVerminTemplate@IVerminSystem@@QAE@ABU01@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed7910 ??4TMesh@TVermin@IVerminManager@@QAEAAU012@ABU012@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed79a0 ??4TState@TVermin@IVerminManager@@QAEAAU012@ABU012@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed7ad0 ??4TVermin@IVerminManager@@QAEAAU01@ABU01@@Z // Verify the compiler-generated body and its member lifetimes.
// FUNCTION: SHH 0x10ed7e60 ??$UninitializedCopy@PAUTMesh@TVermin@IVerminManager@@PAU123@@opt@@YAXPAUTMesh@TVermin@IVerminManager@@00@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8160 ??$UninitializedCopy@PAUTState@TVermin@IVerminManager@@PAU123@@opt@@YAXPAUTState@TVermin@IVerminManager@@00@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8330 ??$UninitializedCopy@PAUTVermin@IVerminManager@@PAU12@@opt@@YAXPAUTVermin@IVerminManager@@00@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8810 ??$UninitializedCopy@PAUTVerminTemplate@IVerminSystem@@PAU12@@opt@@YAXPAUTVerminTemplate@IVerminSystem@@00@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8d20 ??$MoveOpt@PAUTMesh@TVermin@IVerminManager@@PAU123@@detail@opt@@YAXPAUTMesh@TVermin@IVerminManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8ee0 ??$MoveOpt@PAUTState@TVermin@IVerminManager@@PAU123@@detail@opt@@YAXPAUTState@TVermin@IVerminManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed8fa0 ??$MoveOpt@PAUTVermin@IVerminManager@@PAU12@@detail@opt@@YAXPAUTVermin@IVerminManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the typed container copy or move.
// FUNCTION: SHH 0x10ed9330 ??$MoveOpt@PAUTVerminTemplate@IVerminSystem@@PAU12@@detail@opt@@YAXPAUTVerminTemplate@IVerminSystem@@00U?$IsPODTag@$0A@@01@@Z // Verify the typed container copy or move.

// FUNCTION: SHH 0x10ed88e0 ??$Serialize@UIVerminManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUIVerminManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<IVerminManager>(TXMLPropertyFormatter&, char const*, IVerminManager&, TArchive&);
// FUNCTION: SHH 0x10ed1430 ??$Res_DeserializeBinary@UIVerminManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<IVerminManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ed1990 ??$Res_DeserializeText@UIVerminManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<IVerminManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ed4dd0 ??$XML_DeserializeBinary@UIVerminManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUIVerminManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<IVerminManager>(IVerminManager&, TArchive&);
// FUNCTION: SHH 0x10ed5020 ??$XML_DeserializeText@UIVerminManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIVerminManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IVerminManager>(char const*, IVerminManager&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10ed5150 ??$XML_SerializeBinary@UIVerminManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUIVerminManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<IVerminManager>(IVerminManager&, TArchive&);
// FUNCTION: SHH 0x10ed7710 ??$Serialize@UIVerminManager@@@TXMLPropertyFormatter@@AAEXPBDAAUIVerminManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<IVerminManager>(char const*, IVerminManager&, TArchive&);
// FUNCTION: SHH 0x10ed7820 ??$XML_DeserializeText@UIVerminManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIVerminManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IVerminManager>(char const*, IVerminManager&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10ed8a40 ??$Deserialize@UIVerminManager@@@TXMLPropertyFormatter@@AAEXPBDAAUIVerminManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<IVerminManager>(char const*, IVerminManager&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10ece640 ??$XML_Deserialize@UIVerminManager@@@TXMLDataLoader@@SA_NPBDAAUIVerminManager@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10ed15d0 ??$XML_DeserializeDelegate@UIVerminManager@@@TXMLDataLoader@@SA_NPBDAAUIVerminManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10ed1b50 ??$XML_SerializeBinaryOnlyIfNeeded@UIVerminManager@@@TXMLDataLoader@@SAXAAUIVerminManager@@ABUTFileName@@I@Z
