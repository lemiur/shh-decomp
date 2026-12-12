#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComCombatSHV.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
#include "../GScript_SilentHill/SHV_SequenceCategories.h"
#include "StdMathInclude.h"
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#undef GetObject
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include <Slayer\standard\StdBitField.h>
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "StdMathTrig.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "TMeshInfo.h"
#include "GameCharState.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#define EPSILON 0.01f
#include "StdMathLineSeg.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "CharacterInventory.h"
#include "ICameraControl.h"
#include "CameraTools.h"
#include "StdCollision.h"
#include "IPickup.h"















void TCamComCombatSHV::TSHVCamComCombatWaypoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d0f0
{
	f.XML_Attr("Name", m_name);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Element("TargetOffset", m_targetOffset, 0, "id");
}


TCamComCombatSHV::TSHVCamComCombatWaypoint::TSHVCamComCombatWaypoint() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_offset(0.0f, 0.0f, 0.0f), m_targetOffset(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10d0d160
{
}



void TCamComCombatSHV::TSHVCamComCombatWaypoint::SetTargetOffsetDistance() // FUNCTION: SHH 0x10d0d200
{


	TVector direction = m_targetOffset - m_offset;
	direction.Normalize();
	m_targetOffset = m_offset + direction * 150.0f;
}
void TCamComCombatSHV::TSHVCamComCombatPathPoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d280
{
	f.XML_Attr("WaypointName", m_waypointName);
	f.XML_Attr("LoacationInRange", m_locationInRange);
}

bool TCamComCombatSHV::TSHVCamComCombatPathPoint::CheckPathPoint(TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d2c0
{
	for (int i = dWaypoints.Length() - 1; i >= 0; --i)
	{
		if (m_waypointName == dWaypoints[i].m_name)
		{
			m_waypointIndex = i;
			return true;
		}
	}
	return false;
}


TCamComCombatSHV::TSHVCamComCombatPathPoint::TSHVCamComCombatPathPoint() : m_waypointName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_locationInRange(-1.0f), m_waypointIndex(-1) // FUNCTION: SHH 0x10d0d330
{
}



int TCamComCombatSHV::TSHVCamComCombatPathPoint::ComparePathPoints(const TSHVCamComCombatPathPoint* p1, const TSHVCamComCombatPathPoint* p2) // FUNCTION: SHH 0x10d0d370
{
	if (p1->m_locationInRange < p2->m_locationInRange)
	{
		return -1;
	}
	else if (p1->m_locationInRange > p2->m_locationInRange)
	{
		return 1;
	}
	return 0;
}
void TCamComCombatSHV::TSHVCamComCombatPath::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0d3c0
{
	f.XML_ElementList("PathPoint", m_dPath, INT_MAX);
	f.XML_Attr("Name", m_name);
	f.XML_Attr("RangeMin", m_rangeMin);
	f.XML_Attr("RangeMax", m_rangeMax);
	if (f.XML_IsReading())
		m_dPath.Sort(TSHVCamComCombatPathPoint::ComparePathPoints);
}

bool TCamComCombatSHV::TSHVCamComCombatPath::CheckPath(TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d460
{
	for (int i = m_dPath.Length() - 1; i >= 0; --i)
	{
		if (m_dPath[i].m_locationInRange < m_rangeMin || m_dPath[i].m_locationInRange > m_rangeMax || !m_dPath[i].CheckPathPoint(dWaypoints))
		{
			Warning(WARNING_Scripting, TString("Ivalid Path Specified in CamComCombat"));
			return false;
		}
	}

	TSHVCamComCombatPathPoint& pathPoint = m_dPath[m_dPath.Length() - 1];
	TSHVCamComCombatWaypoint& waypoint = dWaypoints[pathPoint.m_waypointIndex];

	ASSERTMSG(MathIsEqual(pathPoint.m_locationInRange,m_rangeMax,EPSILON), TErrorString("Ivalid Path Specified in CamComCombat path locations must occupy the entire path"));
	ASSERTMSG(MathIsEqual(m_dPath[0].m_locationInRange,m_rangeMin,EPSILON), TErrorString("Ivalid Path Specified in CamComCombat path locations must occupy the entire path"));
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	ASSERT(pCharacter);
	float playerRadiusSquared = pCharacter->GetPrimaryBoundRadius();
	playerRadiusSquared *= playerRadiusSquared;
	float xzDistanceSquared = waypoint.m_offset.x * waypoint.m_offset.x + waypoint.m_offset.z * waypoint.m_offset.z;
	if (xzDistanceSquared > playerRadiusSquared)
	{
		Warning(WARNING_Scripting, TErrorString("CamComCombat path %s does not meet the restriction that all the last path point must be in the players world collision", m_name.ToCharPtr()));
	}
	m_bPathValid = true;
	return true;
}





TCamComCombatSHV::TSHVCamComCombatPath::TSHVCamComCombatPath() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_rangeMin(0.0f), m_rangeMax(0.0f), m_bPathValid(false) // FUNCTION: SHH 0x10d0d940
{
}


TVector TCamComCombatSHV::TSHVCamComCombatPath::GetTargetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0d9c0
{
	if (t * GetPathLength() < m_dPath[0].m_locationInRange)
		return dWaypoints[m_dPath[0].m_waypointIndex].m_targetOffset;

	int index = GetStartPointIndexByTValue(t);
	if (index >= 0)
	{
		float localT = (t * GetPathLength() - m_dPath[index].m_locationInRange) / (m_dPath[index + 1].m_locationInRange - m_dPath[index].m_locationInRange);
		return TGO::Interpolate(dWaypoints[m_dPath[index].m_waypointIndex].m_targetOffset, dWaypoints[m_dPath[index + 1].m_waypointIndex].m_targetOffset, localT);
	}

	return dWaypoints[m_dPath[m_dPath.Length() - 1].m_waypointIndex].m_targetOffset;
}





TVector TCamComCombatSHV::TSHVCamComCombatPath::GetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoints) // FUNCTION: SHH 0x10d0dc90
{
	if (t * GetPathLength() < m_dPath[0].m_locationInRange)
		return dWaypoints[m_dPath[0].m_waypointIndex].m_offset;

	int index = GetStartPointIndexByTValue(t);
	if (index >= 0)
	{
		float localT = (t * GetPathLength() - m_dPath[index].m_locationInRange) / (m_dPath[index + 1].m_locationInRange - m_dPath[index].m_locationInRange);
		return TGO::Interpolate(dWaypoints[m_dPath[index].m_waypointIndex].m_offset, dWaypoints[m_dPath[index + 1].m_waypointIndex].m_offset, localT);
	}

	return dWaypoints[m_dPath[m_dPath.Length() - 1].m_waypointIndex].m_offset;
}





int TCamComCombatSHV::TSHVCamComCombatPath::GetNumberOfPathPoints() // FUNCTION: SHH 0x10d0df60
{
	return m_dPath.Length();
}

TVector TCamComCombatSHV::TSHVCamComCombatPath::GetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint) // FUNCTION: SHH 0x10d0df80
{
	return dWaypoint[m_dPath[index].m_waypointIndex].m_offset;
}

TVector TCamComCombatSHV::TSHVCamComCombatPath::GetTargetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint) // FUNCTION: SHH 0x10d0dff0
{
	return dWaypoint[m_dPath[index].m_waypointIndex].m_targetOffset;
}

float TCamComCombatSHV::TSHVCamComCombatPath::GetLocationInRangeByPathPointIndex(int index) // FUNCTION: SHH 0x10d0e060
{
	return m_dPath.At(index).m_locationInRange;
}

int TCamComCombatSHV::TSHVCamComCombatPath::GetStartPointIndexByTValue(float t) // FUNCTION: SHH 0x10d0e090
{

	float pathLocation = t * GetPathLength();
	if (pathLocation < m_dPath[0].m_locationInRange)
		return 0;


	for (int i = 1, pathPointCount = m_dPath.Length(); i < pathPointCount; ++i)
	{
		if (pathLocation < m_dPath[i].m_locationInRange)
		{
			return i - 1;
		}
	}

	return -1;
}

void TCamComCombatSHV::TSHVCamComPathSetEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0e150
{
	f.XML_Attr("StartDistance", m_startDistanceToTarget);
	f.XML_Attr("PathName", m_pathName);
}


TCamComCombatSHV::TSHVCamComPathSetEntry::TSHVCamComPathSetEntry() : m_startDistanceToTarget(0.0f), m_pathName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_pathIndex(-1) // FUNCTION: SHH 0x10d0e190
{
}


bool TCamComCombatSHV::TSHVCamComPathSetEntry::CheckPath(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e1d0
{
	for (int i = 0, nPaths = dPaths.Length(); i < nPaths; ++i)
	{
		if (m_pathName == dPaths[i].m_name)
		{
			m_pathIndex = i;
			return true;
		}
	}
	return false;
}


int TCamComCombatSHV::TSHVCamComPathSetEntry::ComparePaths(const TSHVCamComPathSetEntry* p1, const TSHVCamComPathSetEntry* p2) // FUNCTION: SHH 0x10d0e240
{
	if (p1->m_startDistanceToTarget < p2->m_startDistanceToTarget)
	{
		return -1;
	}
	else if (p1->m_startDistanceToTarget > p2->m_startDistanceToTarget)
	{
		return 1;
	}
	return 0;
}
void TCamComCombatSHV::TSHVCamComCombatPathSet::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0e280
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	if (f.XML_IsReading())
	{
		m_dPaths.Sort(TSHVCamComPathSetEntry::ComparePaths);
	}
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e300
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPositionByTValue(t, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPositionByTValue(t, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetTargetPositionByTValue(float t, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e490
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetTargetPositionByTValue(t, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetTargetPositionByTValue(t, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e620
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPositionByPathPointIndex(index, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPositionByPathPointIndex(index, dWaypoint), m_t);
}

TVector TCamComCombatSHV::TSHVCamComCombatPathSet::GetTargetPositionByPathPointIndex(int index, TArray<TSHVCamComCombatWaypoint>& dWaypoint, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e7a0
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetTargetPositionByPathPointIndex(index, dWaypoint), dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetTargetPositionByPathPointIndex(index, dWaypoint), m_t);
}

int TCamComCombatSHV::TSHVCamComCombatPathSet::GetNearPathIndexByDistance(float distance, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0e920 // Verify interval comparison order and the path-set assertion.
{


	ASSERT(m_bPathSetValid);
	if (distance < m_dPaths[0].m_startDistanceToTarget)
	{
		return 0;
	}

	for (int i = 0, end = m_dPaths.Length() - 1; i < end; ++i)
	{
		if (distance < m_dPaths[i + 1].m_startDistanceToTarget && distance > m_dPaths[i].m_startDistanceToTarget)
		{
			return i;
		}
	}


	return m_dPaths.Length() - 1;
}
int TCamComCombatSHV::TSHVCamComCombatPathSet::GetFarPathIndexByDistance(float distance, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ea20
{


	ASSERT(m_bPathSetValid);
	if (m_dPaths.Length() == 1 || distance >= m_dPaths[m_dPaths.Length() - 1].m_startDistanceToTarget)
	{
		return m_dPaths.Length() - 1;
	}

	for (int i = 0, end = m_dPaths.Length() - 1; i < end; ++i)
	{
		if (distance < m_dPaths[i + 1].m_startDistanceToTarget)
		{
			return i + 1;
		}
	}



	ASSERT(FALSE);
	return m_dPaths.Length() - 1;
}




TCamComCombatSHV::TSHVCamComCombatPathSet::TSHVCamComCombatPathSet() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_nearPathIndex(0), m_farPathIndex(0), m_t(0.0f), m_bPathSetValid(false) // FUNCTION: SHH 0x10d0eb50
{
}


bool TCamComCombatSHV::TSHVCamComCombatPathSet::CheckPathSet(TArray<TSHVCamComCombatWaypoint>& dWaypoints, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ebe0
{
	bool bValid = true;

	ASSERTMSG(m_dPaths.Length() > 0, TErrorString("Combat Camera Path Set With no paths this is illegal"));
	for (int i = 0, nPaths = m_dPaths.Length(); i < nPaths; ++i)
	{
		if (!m_dPaths[i].CheckPath(dPaths))
		{
			bValid = false;
		}
		else if (i > 0 && bValid)
		{
			ASSERTMSG(dPaths[m_dPaths[i-1].m_pathIndex].GetNumberOfPathPoints() == dPaths[m_dPaths[i].m_pathIndex].GetNumberOfPathPoints(), TErrorString("Combat Camera Path set number of path points differs for paths this is illegal"));
		}
	}
	m_bPathSetValid = bValid;
	return bValid;
}


float TCamComCombatSHV::TSHVCamComCombatPathSet::GetPathLength(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0edf0
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetPathLength(),
		dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetPathLength(), m_t);
}
float TCamComCombatSHV::TSHVCamComCombatPathSet::GetLocationInRangeByPathPointIndex(int index, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0ef00
{


	ASSERT(m_bPathSetValid);
	return TGO::Interpolate(dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetLocationInRangeByPathPointIndex(index),
		dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetLocationInRangeByPathPointIndex(index), m_t);
}
int TCamComCombatSHV::TSHVCamComCombatPathSet::GetStartPointIndexByTValue(float t, TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0eff0
{


	ASSERT(m_bPathSetValid);
	return (int)TGO::Interpolate((float)dPaths[m_dPaths[m_nearPathIndex].m_pathIndex].GetStartPointIndexByTValue(t),
		(float)dPaths[m_dPaths[m_farPathIndex].m_pathIndex].GetStartPointIndexByTValue(t), m_t);
}
void TCamComCombatSHV::TSHVCamComCombatPathSet::UpdateSetTAndIndices(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0f110
{


	ASSERT(m_bPathSetValid);
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
	{
		m_t = 0.0f;
		m_nearPathIndex = m_dPaths.Length() - 1;
		m_farPathIndex = m_dPaths.Length() - 1;
		return;
	}
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
	if (!pTarget)
	{
		m_t = 0.0f;
		m_nearPathIndex = m_dPaths.Length() - 1;
		m_farPathIndex = m_dPaths.Length() - 1;
		return;
	}
	TVector toTarget = pTarget->Mtx_GetWorld().rl - pPlayer->Mtx_GetWorld().rl;
	toTarget.y = 0.0f;
	float dist = toTarget.Normalize();
	m_nearPathIndex = GetNearPathIndexByDistance(dist, dPaths);
	m_farPathIndex = GetFarPathIndexByDistance(dist, dPaths);
	m_t = MClamp((dist - m_dPaths[m_nearPathIndex].m_startDistanceToTarget) / (m_dPaths[m_farPathIndex].m_startDistanceToTarget - m_dPaths[m_nearPathIndex].m_startDistanceToTarget), 0.0f, 1.0f);
}



int TCamComCombatSHV::TSHVCamComCombatPathSet::GetNumberOfPathPoints(TArray<TSHVCamComCombatPath>& dPaths) // FUNCTION: SHH 0x10d0f3b0
{


	ASSERT(m_bPathSetValid);
	return dPaths[m_dPaths[0].m_pathIndex].GetNumberOfPathPoints();
}

TCamComCombatSHV::TCombatTargetSequenceCategory::TCombatTargetSequenceCategory() : m_pathSetName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_pathSetIndex(-1), m_collisionTraceRadius(-1.0f) // FUNCTION: SHH 0x10d0f430
{
	m_playerCategory.Set(_SQCAT_SHV_MAX);
	m_targetCategory.Set(_SQCAT_SHV_MAX);
}

void TCamComCombatSHV::TCombatTargetSequenceCategory::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0f500
{
	f.XML_Attr("PlayerCategories", PlayerCategories);
	f.XML_Attr("CollisionTraceRadius", m_collisionTraceRadius);
	if (f.XML_IsReading() && !PlayerCategories.IsEmpty())
	{
		MemSet(&m_playerCategory, 0, sizeof(m_playerCategory));
		char buffer[256];
		StrCpy(buffer, *PlayerCategories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
				m_playerCategory.Set(value);
		}
	}
	f.XML_Attr("TargetCategories", TargetCategories);
	if (f.XML_IsReading() && !TargetCategories.IsEmpty())
	{
		MemSet(&m_targetCategory, 0, sizeof(m_targetCategory));
		char buffer[256];
		StrCpy(buffer, *TargetCategories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
				m_targetCategory.Set(value);
		}
	}
	f.XML_Attr("PathName", m_pathSetName);
}










bool TCamComCombatSHV::TCombatTargetSequenceCategory::CheckCombatTargetSeqCat(const TArray<TSHVCamComCombatPathSet>& dPaths) // FUNCTION: SHH 0x10d0f8a0
{
	for (int i = dPaths.Length() - 1; i >= 0; --i)
	{
		if (dPaths[i].m_name == m_pathSetName)
		{
			m_pathSetIndex = i;
			return true;
		}
	}
	return false;
}

TCamComCombatSHV::SEQUENCE_CATEGORY_PRIORITY TCamComCombatSHV::TCombatTargetSequenceCategory::CheckCategories(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory) // FUNCTION: SHH 0x10d0f910 // Verify bitfield intersection and wildcard priority.
{
	if (m_playerCategory.IsSet(playerCategory))
	{
		if (m_targetCategory.IsSet(targetCategory))
		{
			return MATCHED_BOTH;
		}
		else if (m_targetCategory.IsSet(_SQCAT_SHV_MAX))
		{
			return MATCHED_PLAYER_CATEGORY;
		}
	}

	if (m_playerCategory.IsSet(_SQCAT_SHV_MAX))
	{
		if (m_targetCategory.IsSet(targetCategory))
		{
			return MATCHED_TARGET_CATEGORY;
		}
		else if (m_targetCategory.IsSet(_SQCAT_SHV_MAX))
		{
			return MATCHED_NONE;
		}
	}
	return NO_MATCH;
}

TCamComCombatSHV::TCombatTarget::TCombatTarget() : m_name(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_defaultPathSetName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_defaultCollisionTraceRadius(6.0f), m_currentCategoryIndex(-1) // FUNCTION: SHH 0x10d0fa50
{
}


void TCamComCombatSHV::TCombatTarget::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d0fae0
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("CategoryOffset", m_dCategoryOffsets, INT_MAX);
	f.XML_Attr("DefaultPathName", m_defaultPathSetName);
	f.XML_Attr("DefaultCollisionTraceRadius", m_defaultCollisionTraceRadius);
}

bool TCamComCombatSHV::TCombatTarget::CheckCombatTarget(const TArray<TSHVCamComCombatPathSet>& dPaths) // FUNCTION: SHH 0x10d0fb60 // Verify reverse traversal of default and category path sets.
{
	int pathIndex = -1;
	for (int i = dPaths.Length() - 1; i >= 0; --i)
	{
		if (dPaths[i].m_name == m_defaultPathSetName)
		{
			pathIndex = i;
			break;
		}
	}


	if (pathIndex < 0)
		return false;


	for (int i = m_dCategoryOffsets.Length() - 1; i >= 0; --i)
	{
		if (!m_dCategoryOffsets[i].CheckCombatTargetSeqCat(dPaths))
			return false;
	}




	return true;
}

bool TCamComCombatSHV::TCombatTarget::GetCurrentPath(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory, TIDString& pathName) // FUNCTION: SHH 0x10d0fc30
{
	if (m_currentCategoryIndex >= 0 && m_dCategoryOffsets[m_currentCategoryIndex].CheckCategories(playerCategory, targetCategory) == MATCHED_BOTH)
	{
		pathName = m_dCategoryOffsets[m_currentCategoryIndex].m_pathSetName;
		return true;
	}
	m_currentCategoryIndex = -1;
	pathName = m_defaultPathSetName;
	SEQUENCE_CATEGORY_PRIORITY eMaxPriority = NO_MATCH;
	SEQUENCE_CATEGORY_PRIORITY ePriority;
	for (int i = m_dCategoryOffsets.Length() - 1; i >= 0; --i)
	{
		ePriority = m_dCategoryOffsets[i].CheckCategories(playerCategory, targetCategory);
		if (ePriority > eMaxPriority)
		{
			m_currentCategoryIndex = i;
			pathName = m_dCategoryOffsets[i].m_pathSetName;
			eMaxPriority = ePriority;
		}
		if (eMaxPriority == MATCHED_BOTH)
			return true;
	}
	return eMaxPriority != NO_MATCH || m_defaultPathSetName != TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS");
}








TVector TCamComCombatSHV::TCombatTarget::GetCurrentTargetOffset() // FUNCTION: SHH 0x10d0fe30
{
	return TVector::ZERO;
}

float TCamComCombatSHV::TCombatTarget::GetCollisionTraceRadius() // FUNCTION: SHH 0x10d0fe70
{
	if (m_currentCategoryIndex >= 0 && m_dCategoryOffsets[m_currentCategoryIndex].m_collisionTraceRadius >= 0.0)
	{
		return m_dCategoryOffsets[m_currentCategoryIndex].m_collisionTraceRadius;
	}

	return m_defaultCollisionTraceRadius;
}





TCamComCombatSHV::TCamComCombatSHV() // FUNCTION: SHH 0x10d0fee0
	: m_pathInterpolationTime(0.0f), m_oldPathLocation(0.0f, 0.0f, 0.0f), m_pathInterpolationTimer(0.0f), m_currentTargetIndex(-1), m_offsetSmoothingTime(0.0f), m_targetOffsetSmoothingTime(0.0f), m_defualtPath(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_collisionCoolDownTime(0.0f), m_collisionCoolDownTimer(0.0f), m_playerZSmoothing(0.0f), m_playerZSmoothingVelocity(0.0f, 0.0f, 0.0f), m_bCalculatePlayerZ(true), m_bInterpolateOverTime(false), m_bDoFollowBone(true), m_boneFollowSmoothing(0.0f), m_boneName(TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS")), m_boneIndex(-1)
{
}

TCamComCombatSHV::~TCamComCombatSHV() // FUNCTION: SHH 0x10d101a0
{
}



void TCamComCombatSHV::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d10250
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	enum { MESSAGE_CALCULATE_PLAYER_Z = 7 }; // Name inferred from the field updated by this message.
	switch (MessageId)
	{
		case MESSAGE_CALCULATE_PLAYER_Z:
			TBoolMessage* pBoolMessage = static_cast<TBoolMessage*>(pScriptMessage);
			m_bCalculatePlayerZ = pBoolMessage->m_Value;
			break;
	}
}

void TCamComCombatSHV::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d10290
{
	f.XML_ElementList("Waypoint", m_dWaypoints, INT_MAX);
	f.XML_ElementList("Path", m_dPaths, INT_MAX);
	f.XML_ElementList("PathSet", m_dPathSets, INT_MAX);
	f.XML_ElementList("Targets", m_dTargets, INT_MAX);
	f.XML_Attr("OffsetSmoothing", m_offsetSmoothingTime);
	f.XML_Attr("TargetOffsetSmoothing", m_targetOffsetSmoothingTime);
	f.XML_Attr("DefaultPath", m_defualtPath);
	f.XML_Attr("CollisionCoolDownTimer", m_collisionCoolDownTime);
	f.XML_Attr("PlayerZSmoothing", m_playerZSmoothing);
	f.XML_Attr("CalculatePlayerZ", m_bCalculatePlayerZ);
	f.XML_Attr("FollowBoneName", m_boneName);
	f.XML_Attr("FollowSmoothing", m_boneFollowSmoothing);
	f.XML_Attr("InterpolateOverTime", m_bInterpolateOverTime);
	f.XML_Attr("FollowBone", m_bDoFollowBone);
	f.XML_Attr("PathInterpolationTme", m_pathInterpolationTime);
	if (f.XML_IsReading())
	{
		m_collisionCoolDownTime = MMax(0.0f, m_collisionCoolDownTime);
		for (int i = m_dWaypoints.Length() - 1; i >= 0; --i)
		{
			m_dWaypoints[i].SetTargetOffsetDistance();
		}
		for (int i = m_dPaths.Length() - 1; i >= 0; --i)
		{
			m_dPaths[i].CheckPath(m_dWaypoints);
		}
		for (int i = m_dPathSets.Length() - 1; i >= 0; --i)
		{
			m_dPathSets[i].CheckPathSet(m_dWaypoints, m_dPaths);
		}
		for (int i = m_dTargets.Length() - 1; i >= 0; --i)
		{
			m_dTargets[i].CheckCombatTarget(m_dPathSets);
		}
	}
}
void TCamComCombatSHV::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // STUB: SHH 0x10d10590 // R17 limit (owner ruling 2026-12-11): matched only with three code-free statements (line 709) at X360 _d lines 711-712; parked, since R17 allows one code-free statement per X360 code-less line; X360 _d 708-711 brace the early return, but braces (alone or with 1-3 code-free statements) give frame 0x570 against 0x580
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	TMatrix4 playerMat = pPlayer->Mtx_GetWorld();
	if (m_bCalculatePlayerZ)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
		if (pTarget)
		{
			const TMatrix4& targetMat = pTarget->Mtx_GetWorld();
			playerMat.rz = targetMat.rl - playerMat.rl;
			playerMat.rz.Normalize();
			m_smoothedPlayerZ = Smooth(m_smoothedPlayerZ, playerMat.rz, m_playerZSmoothingVelocity, m_playerZSmoothing, modified.m_elapsed);
			m_smoothedPlayerZ.Normalize();
			playerMat.rz = m_smoothedPlayerZ;
			playerMat.rx = playerMat.ry % playerMat.rz;
			playerMat.rx.Normalize();
		}
	}
	else
	{
		m_smoothedPlayerZ = Smooth(m_smoothedPlayerZ, playerMat.rz, m_playerZSmoothingVelocity, m_playerZSmoothing, modified.m_elapsed);
		m_smoothedPlayerZ.Normalize();
		playerMat.rz = m_smoothedPlayerZ;
		playerMat.rx = playerMat.ry % playerMat.rz;
		playerMat.rx.Normalize();
	}

	if (m_bDoFollowBone && m_boneIndex >= 0)
	{
		TMatrix4 followBoneMat;
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pPlayer->m_pMesh->GetSkelInst(), m_boneIndex, followBoneMat);
		TVector boneOffsetDelta = followBoneMat.rl - m_followBoneOffset;
		m_followBoneDeltaSmoothed = Smooth(m_followBoneDeltaSmoothed, boneOffsetDelta, m_followBoneDeltaVelocity, m_boneFollowSmoothing, modified.m_elapsed);
	}

	UpdateTargetAndPathInfo();

	TArray<IObject*> dIgnoreArray;
	dIgnoreArray.Add(pPlayer);
	IObject* pHeldItem = pPlayer->Inventory()->HeldItem();
	if (pHeldItem)
	{
		dIgnoreArray.Add(pHeldItem);
	}
	IObject* pStalkTarget = TGO::GetObject(pPlayer->m_script->stalkTarget, false);
	if (pStalkTarget)
	{
		dIgnoreArray.Add(pStalkTarget);
	}

	TVector currentPosition;
	TVector currentTargetPosition;
	if (m_bInterpolateOverTime)
	{
		currentPosition = GetCurrentPosition();
		currentTargetPosition = GetCurrentTargetPosition();
		if (m_bColliding)
		{
			TCollision collision;
			if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
			{
				UpdatePathLocation(modified.m_elapsed);
				m_collisionCoolDownTimer = m_collisionCoolDownTime;
			}
			else
			{
				UpdatePathLocation(-modified.m_elapsed);
				TVector newPosition = GetCurrentPosition();
				TVector newTargetPosition = GetCurrentTargetPosition();
				if (TGO::TestCollision_LineTrace(collision, playerMat * newPosition, playerMat * newTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
				{
					UpdatePathLocation(modified.m_elapsed);
					m_collisionCoolDownTimer = m_collisionCoolDownTime;
				}
				else
				{
					m_collisionCoolDownTimer -= modified.m_elapsed;
					if (m_collisionCoolDownTimer <= 0.0f)
					{
						m_bColliding = false;
					}
				}
			}
			currentPosition = GetCurrentPosition();
			currentTargetPosition = GetCurrentTargetPosition();
		}
		else
		{
			TCollision collision;
			if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
			{
				m_bColliding = true;
				m_collisionCoolDownTimer = m_collisionCoolDownTime;
				UpdatePathLocation(modified.m_elapsed);
			}
			else
			{
				UpdatePathLocation(-modified.m_elapsed);
			}
		}
	}
	else
	{
		if (m_collisionCoolDownTimer <= 0.0f || m_pathInterpolationTimer > 0.0f)
		{
			m_t = 0.0f;
		}
		else
		{
			m_collisionCoolDownTimer -= modified.m_elapsed;
		}
		int currentStartIndex = GetCurrentStartPointIndex();
		currentPosition = GetCurrentPosition();
		currentTargetPosition = GetCurrentTargetPosition();
		TCollision collision;
		if (TGO::TestCollision_LineTrace(collision, playerMat * currentPosition, playerMat * currentTargetPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
		{
			TVector collisionPosition = GetCurrentPosition();
			bool bFoundAnotherCollision = false;
			for (int i = GetNumberOfPathPoints() - 2; i >= 0; --i)
			{
				TVector startPosition = GetPathPointPositionByIndex(i);
				TVector endPosition = GetPathPointPositionByIndex(i + 1);
				TCollision pathCollision;
				if (TGO::TestCollision_LineTrace(pathCollision, playerMat * endPosition, playerMat * startPosition, GetCollisionTraceRadius(), 0x2081c, 0, &dIgnoreArray))
				{
					bFoundAnotherCollision = true;
					collisionPosition = pathCollision.contactPoint;
					break;
				}
			}
			if (bFoundAnotherCollision)
			{
				TMatrix4 playerMatInv;
				Matrix4Inverse(&playerMatInv, &playerMat);
				FindClosestPointOnPathAndSetT(playerMatInv * collisionPosition);
				AddToT(0.1f);
			}
			else
			{
				AddToT(0.1f);
			}
			currentPosition = GetCurrentPosition();
			currentTargetPosition = GetCurrentTargetPosition();
		}
	}

	m_position = Smooth(m_position, currentPosition, m_positionSmoothingVelocity, m_offsetSmoothingTime, modified.m_elapsed);
	m_targetPosition = Smooth(m_targetPosition, currentTargetPosition, m_targetPositionSmoothingVelocity, m_targetOffsetSmoothingTime, modified.m_elapsed);
	modified.m_pos = playerMat * m_position + m_followBoneDeltaSmoothed;
	modified.m_foc = playerMat * m_targetPosition + m_followBoneDeltaSmoothed;
	if (m_pathInterpolationTimer > 0.0f)
	{
		m_pathInterpolationTimer -= modified.m_elapsed;
	}
}































void TCamComCombatSHV::Trigger() // FUNCTION: SHH 0x10d11730
{
	ResetVariables();
}


void TCamComCombatSHV::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d11750
{
	TCameraControlComponentBase::GetDebugStrings(dStrings);

	if (TGO::InTimeFreezeMode())
	{
		TMatrix4 cameraMat = TGO::GetCamera()->Mtx_GetWorld();
		TMatrix4 playerMat = TGO::GetPlayer()->Mtx_GetWorld();
		TMatrix4 playerMatInverse;
		Matrix4Inverse(&playerMatInverse, &playerMat);
		TVector camFoc = cameraMat.rl + cameraMat.rz * 10.0f;
		TVector dist;
		Matrix4Transform(&dist, &playerMatInverse, &camFoc);
		TString str("  Focus point distance from player: <%.3f %.3f %.3f>", dist.x, dist.y, dist.z);
		dStrings.Add(TColorString(g_colorGreen, str));
	}

	dStrings.Add(TColorString(g_colorCyan, "  << COMBAT >>"));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Path Set Name %s", m_dPathSets[m_currentPathIndex].m_name.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Position in Path%f", m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths) * m_t)));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Near Path %s", m_dPathSets[m_currentPathIndex].m_dPaths[m_dPathSets[m_currentPathIndex].m_nearPathIndex].m_pathName.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Far Path %s", m_dPathSets[m_currentPathIndex].m_dPaths[m_dPathSets[m_currentPathIndex].m_farPathIndex].m_pathName.ToCharPtr())));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Position in Path Set%f", m_dPathSets[m_currentPathIndex].m_t)));

	TVector currentPosition = GetCurrentPosition();
	TVector currentTargetPosition = GetCurrentTargetPosition();
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Offset x=%f y=%f z=%f", currentPosition.x, currentPosition.y, currentPosition.z)));
	dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Target Offset x=%f y=%f z=%f", currentTargetPosition.x, currentTargetPosition.y, currentTargetPosition.z)));

	if (m_currentTargetIndex >= 0)
	{
		dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Current Target %s", m_dTargets[m_currentTargetIndex].m_name.ToCharPtr())));
		if (m_dTargets[m_currentTargetIndex].m_currentCategoryIndex >= 0)
		{
			TString playerCategory = TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(m_dTargets[m_currentTargetIndex].m_dCategoryOffsets[m_dTargets[m_currentTargetIndex].m_currentCategoryIndex].m_playerCategory);
			TString targetCategory = TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(m_dTargets[m_currentTargetIndex].m_dCategoryOffsets[m_dTargets[m_currentTargetIndex].m_currentCategoryIndex].m_targetCategory);
			if (!playerCategory.IsEmpty())
			{
				dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Player Current Seq Cat %s", *playerCategory)));
			}
			if (!targetCategory.IsEmpty())
			{
				dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Target Current Seq Cat %s", *targetCategory)));
			}
		}
		else
		{
			dStrings.Add(TColorString(TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("Using Target Default Path")));
		}
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	TMatrix4 playerMat = pPlayer->Mtx_GetWorld();
	playerMat.rz = m_smoothedPlayerZ;
	playerMat.rx = playerMat.ry % playerMat.rz;
	playerMat.rx.Normalize();

	for (int i = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1; i >= 0; --i)
	{
		TRnd3DPrim::Sphere(playerMat * m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i, m_dWaypoints, m_dPaths), 2.5f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 6, 6, false, false, -1);
	}

	TRnd3DPrim::Sphere(playerMat * currentPosition, 2.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(playerMat * currentTargetPosition, 2.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
}




void TCamComCombatSHV::UpdateTargetAndPathInfo() // FUNCTION: SHH 0x10d12ff0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return;

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->stalkTarget, false));
	if (!pTarget)
		SetUsePath(m_defualtPath);
	else
	{
		SetTarget(pPlayer, pTarget);
		if (m_currentPathIndex >= 0)
			m_dPathSets[m_currentPathIndex].UpdateSetTAndIndices(m_dPaths);
	}
}







TVector TCamComCombatSHV::GetCurrentPosition() // FUNCTION: SHH 0x10d130a0
{
	if (m_pathInterpolationTimer > 0.0f)
	{
		float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
		t = MClamp(t, 0.0f, 1.0f);
		return TGO::Interpolate(m_oldPathLocation, m_dPathSets[m_currentPathIndex].GetPositionByTValue(m_t, m_dWaypoints, m_dPaths), t);
	}
	return m_dPathSets[m_currentPathIndex].GetPositionByTValue(m_t, m_dWaypoints, m_dPaths);
}

TVector TCamComCombatSHV::GetCurrentTargetPosition() // FUNCTION: SHH 0x10d13270
{
	if (m_currentTargetIndex >= 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths) + m_dTargets[m_currentTargetIndex].GetCurrentTargetOffset(), t);
		}
		return m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths) + m_dTargets[m_currentTargetIndex].GetCurrentTargetOffset();
	}
	if (m_pathInterpolationTimer > 0.0f)
	{
		float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
		t = MClamp(t, 0.0f, 1.0f);
		return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths), t);
	}
	return m_dPathSets[m_currentPathIndex].GetTargetPositionByTValue(m_t, m_dWaypoints, m_dPaths);
}
void TCamComCombatSHV::UpdatePathLocation(float pathDelta) // FUNCTION: SHH 0x10d13760
{
	m_t += pathDelta / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
	m_t = MathRange(m_t, 0.0f, 1.0f);
}

void TCamComCombatSHV::ResetVariables() // FUNCTION: SHH 0x10d13830
{
	m_currentPathIndex = -1;
	m_targetPositionSmoothingVelocity = TVector::ZERO;
	m_positionSmoothingVelocity = TVector::ZERO;
	m_t = 0.0f;
	m_bColliding = false;
	UpdateTargetAndPathInfo();
	IObject* pCamera = TGO::GetCamera();
	if (pCamera)
	{
		FindClosestPointOnPathAndSetT(pCamera->Mtx_GetWorld().rl);
	}
	m_position = GetCurrentPosition();
	m_targetPosition = GetCurrentTargetPosition();
	m_smoothedPlayerZ = TVector::ZERO;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		m_smoothedPlayerZ = pPlayer->Mtx_GetWorld().rz;
	}
	m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(pPlayer->m_pMesh->GetSkelInst(), m_boneName);
	TMatrix4 boneTransform;
	TAnimationAPI::Skel_GetBoneTransformInModelSpace(pPlayer->m_pMesh->GetSkelInst(), m_boneIndex, boneTransform);
	m_followBoneOffset = boneTransform.rl;
	m_followBoneDeltaVelocity = TVector::ZERO;
	m_followBoneDeltaSmoothed = TVector::ZERO;
	m_pathInterpolationTimer = 0.0f;
}

bool TCamComCombatSHV::SetUsePath(const TIDString& pathName) // FUNCTION: SHH 0x10d13ad0
{
	for (int i = m_dPathSets.Length() - 1; i >= 0; --i)
	{
		if (m_dPathSets[i].m_name == pathName)
		{












			ASSERTMSG(m_dPathSets[i].m_bPathSetValid, TString("Invalid Path Being used"));
			if (m_currentPathIndex >= 0 && m_currentPathIndex != i)
			{
				m_oldPathLocation = GetCurrentPosition();
				m_oldPathTarget = GetCurrentTargetPosition();
				m_pathInterpolationTimer = m_pathInterpolationTime;
			}
			m_currentPathIndex = i;
			return true;
		}
	}
	m_currentPathIndex = -1;
	return false;
}

void TCamComCombatSHV::SetTarget(ICharacter* pPlayer, ICharacter* pTarget) // FUNCTION: SHH 0x10d13d60
{
	TBitField<96> playerCategory = pPlayer->pState->CurCategoryWithOverrides();
	TBitField<96> targetCategory = pTarget->pState->CurCategoryWithOverrides();
	TIDString currentPath = TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS");
	if (m_currentTargetIndex >= 0)
	{
		if (m_dTargets[m_currentTargetIndex].m_name == TIDString(pTarget->pBaseInformation->m_ScriptName))
		{
			m_dTargets[m_currentTargetIndex].GetCurrentPath(playerCategory, targetCategory, currentPath);
		}
	}
	if (currentPath == TIDStringLiteral("INVALIDIDSNAMEADDSOMEEXTRACHARS"))
	{
		m_currentTargetIndex = -1;
		currentPath = m_defualtPath;
	}
	for (int i = m_dTargets.Length() - 1; i >= 0 && m_currentTargetIndex < 0; --i)
	{
		if (m_dTargets[i].m_name == TIDString(pTarget->pBaseInformation->m_ScriptName))
		{
			if (m_dTargets[i].GetCurrentPath(playerCategory, targetCategory, currentPath))
			{
				m_currentTargetIndex = i;
			}
			else
			{
				currentPath = m_defualtPath;
				break;
			}
		}
	}
	if (!SetUsePath(currentPath))
	{



		ASSERT(FALSE);
	}
}
TVector TCamComCombatSHV::GetPathBasePosition() // FUNCTION: SHH 0x10d14250
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathLocation, m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

TVector TCamComCombatSHV::GetPathBaseTargetPosition() // FUNCTION: SHH 0x10d14480
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetTargetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetTargetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}
void TCamComCombatSHV::FindClosestPointOnPathAndSetT(const TVector& position) // FUNCTION: SHH 0x10d146b0
{
	int numberOfPathPoints = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);
	if (numberOfPathPoints <= 1)
		return;

	int closestIndex = 1;
	TVector closestPoint = m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(0, m_dWaypoints, m_dPaths);

	for (int i = 1; i < numberOfPathPoints; ++i)
	{
		TLineSegment lineSegment(m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i - 1, m_dWaypoints, m_dPaths),
			m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(i, m_dWaypoints, m_dPaths));
		TVector pos = position;
		TVector closestPointToLineSegment = lineSegment.ClosestPoint(pos);
		float distance = (closestPointToLineSegment - position).LengthSquared();
		float minDistance = (closestPoint - position).LengthSquared();
		if (minDistance > distance)
		{
			closestIndex = i;
			closestPoint = closestPointToLineSegment;
		}
	}

	float distanceFromPathPoint = (m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex - 1, m_dWaypoints, m_dPaths) - closestPoint).LengthSquared();
	float pathLineSegmentDistance = (m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex, m_dWaypoints, m_dPaths) - m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(closestIndex - 1, m_dWaypoints, m_dPaths)).LengthSquared();
	float pathDistanceMultiplier = MSqrt(distanceFromPathPoint / pathLineSegmentDistance);
	float distanceAlongPath = (m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex, m_dPaths) - m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex - 1, m_dPaths)) * pathDistanceMultiplier;
	float oldT = m_t;
	m_t = (m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(closestIndex - 1, m_dPaths) + distanceAlongPath) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
	m_t = MClamp(m_t, oldT, 1.0f);
}





float TCamComCombatSHV::GetCollisionTraceRadius() // FUNCTION: SHH 0x10d14d00
{

	if (m_currentTargetIndex >= 0)
	{
		return m_dTargets[m_currentTargetIndex].GetCollisionTraceRadius();
	}

	return 6.0f;
}

TVector TCamComCombatSHV::GetCurrentStartPathPointPosition() // FUNCTION: SHH 0x10d14d50
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);

		if (index >= 0)
			return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths);

		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

TVector TCamComCombatSHV::GetCurrentEndPathPointPosition() // FUNCTION: SHH 0x10d14ed0
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);

		if (index >= 0)
			return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index + 1, m_dWaypoints, m_dPaths);

		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) - 1, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}

void TCamComCombatSHV::GoToNextPathPosition() // FUNCTION: SHH 0x10d15050
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
		if (index >= 0)
		{
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(index + 1, m_dPaths);
			m_t /= m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
		else
		{
			m_t = 1.0f;
		}
		while ((index + 1 != m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths) || m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths) == -1) && m_t < 1.0f)
		{
			m_t += EPSILON;
		}
		m_t = MClamp(m_t, 0.0f, 1.0f);
	}
}




void TCamComCombatSHV::GoToPreviousPathPosition() // FUNCTION: SHH 0x10d152c0
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		int index = m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
		if (index > 0)
		{
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(index - 1, m_dPaths) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
		else if (index == 0)
		{
			m_t = 0.0f;
		}
		else
		{
			int numberOfPathPoints = m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);



			ASSERT(numberOfPathPoints != 0);
			if (numberOfPathPoints == 1)
				m_t = 0.0f;
			m_t = m_dPathSets[m_currentPathIndex].GetLocationInRangeByPathPointIndex(numberOfPathPoints - 2, m_dPaths) / m_dPathSets[m_currentPathIndex].GetPathLength(m_dPaths);
		}
	}
}

TVector TCamComCombatSHV::GetPathPointPositionByIndex(int index) // FUNCTION: SHH 0x10d154d0
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		if (m_pathInterpolationTimer > 0.0f)
		{
			float t = 1.0f - m_pathInterpolationTimer / m_pathInterpolationTime;
			t = MClamp(t, 0.0f, 1.0f);
			return TGO::Interpolate(m_oldPathTarget, m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths), t);
		}
		return m_dPathSets[m_currentPathIndex].GetPositionByPathPointIndex(index, m_dWaypoints, m_dPaths);
	}
	return TVector::ZERO;
}
int TCamComCombatSHV::GetCurrentStartPointIndex() // FUNCTION: SHH 0x10d15700
{
	if (m_currentPathIndex >= 0 && m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths) > 0)
	{
		return m_dPathSets[m_currentPathIndex].GetStartPointIndexByTValue(m_t, m_dPaths);
	}
	return -1;
}

void TCamComCombatSHV::AddToT(float t) // FUNCTION: SHH 0x10d15790
{
	m_t += t;
	m_t = MathRange(m_t, 0.0f, 1.0f);
}

int TCamComCombatSHV::GetNumberOfPathPoints() // FUNCTION: SHH 0x10d15840
{
	if (m_currentPathIndex >= 0)
	{
		return m_dPathSets[m_currentPathIndex].GetNumberOfPathPoints(m_dPaths);
	}
	return 0;
}



// FUNCTION: SHH 0x10d17d30 ??_ETCamComCombatSHV@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19a40 ??_G?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19b80 ??_E?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19cc0 ??_E?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19d00 ??_G?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19d40 ??_G?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19d80 ??_G?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d19dc0 ??_E?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cb80 ??1TSHVCamComCombatPathPoint@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cba0 ??1TSHVCamComPathSetEntry@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cbc0 ??1TCombatTargetSequenceCategory@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cc40 ??1TSHVCamComCombatWaypoint@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cc60 ??1TSHVCamComCombatPath@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1ccc0 ??1TSHVCamComCombatPathSet@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1cd20 ??1TCombatTarget@TCamComCombatSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1d730 ??0TCombatTargetSequenceCategory@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1d870 ??_GTCombatTargetSequenceCategory@TCamComCombatSHV@@QAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1d910 ??0TSHVCamComCombatWaypoint@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1d9d0 ??0TSHVCamComCombatPathSet@TCamComCombatSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d1da90 ??_GTCombatTarget@TCamComCombatSHV@@QAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d205b0 ??4TCombatTargetSequenceCategory@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d206b0 ??4TSHVCamComCombatPathSet@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d20730 ??4TSHVCamComCombatPath@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d207a0 ??4TCombatTarget@TCamComCombatSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d183c0 ??1?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::~TArray();
// FUNCTION: SHH 0x10d184c0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18500 ?OnHeapReset@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::OnHeapReset();
// FUNCTION: SHH 0x10d1a3c0 ?At@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatWaypoint& TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::At(int);
// FUNCTION: SHH 0x10d1d140 ?SetLength@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatWaypoint const&);
// FUNCTION: SHH 0x10d1edd0 ?Add@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add(TCamComCombatSHV::TSHVCamComCombatWaypoint const&);
// FUNCTION: SHH 0x10d1efe0 ?Erase@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Erase(TCamComCombatSHV::TSHVCamComCombatWaypoint*, TCamComCombatSHV::TSHVCamComCombatWaypoint*);
// FUNCTION: SHH 0x10d1f120 ?SetAllocLength@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1f2d0 ?Expand@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Expand(int);
// FUNCTION: SHH 0x10d212c0 ?Allocate@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatWaypoint* TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Allocate(int);
// FUNCTION: SHH 0x10d21310 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d17d70 ??0?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::TArray();
// FUNCTION: SHH 0x10d17df0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::OnHeapSwitch();
// FUNCTION: SHH 0x10d17e30 ?OnHeapReset@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::OnHeapReset();
// FUNCTION: SHH 0x10d17f00 ?Sort@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXP6AHPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Sort(int (*)(const TCamComCombatSHV::TSHVCamComCombatPathPoint*, const TCamComCombatSHV::TSHVCamComCombatPathPoint*));
// FUNCTION: SHH 0x10d19a80 ??1?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::~TArray();
// FUNCTION: SHH 0x10d19e00 ?At@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPathPoint& TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::At(int);
// FUNCTION: SHH 0x10d19ef0 ?Sort@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXHHP6AHPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Sort(int, int, int (*)(const TCamComCombatSHV::TSHVCamComCombatPathPoint*, const TCamComCombatSHV::TSHVCamComCombatPathPoint*));
// FUNCTION: SHH 0x10d1cda0 ?SetLength@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPathPoint const&);
// FUNCTION: SHH 0x10d1db30 ??0?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAE@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::TArray(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d1dc00 ?Add@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Add(TCamComCombatSHV::TSHVCamComCombatPathPoint const&);
// FUNCTION: SHH 0x10d1dde0 ?Erase@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Erase(TCamComCombatSHV::TSHVCamComCombatPathPoint*, TCamComCombatSHV::TSHVCamComCombatPathPoint*);
// FUNCTION: SHH 0x10d1dee0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1e0c0 ?Expand@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Expand(int);
// FUNCTION: SHH 0x10d20810 ??4?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>& TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d208f0 ?Add@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> const&);
// FUNCTION: SHH 0x10d20980 ?Allocate@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPathPoint* TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Allocate(int);
// FUNCTION: SHH 0x10d209d0 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d219b0 ?Reset@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint>::Reset();
// FUNCTION: SHH 0x10d187e0 ??1?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComCombatPath>::~TArray();
// FUNCTION: SHH 0x10d188e0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18920 ?OnHeapReset@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::OnHeapReset();
// FUNCTION: SHH 0x10d1a7a0 ?At@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPath@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPath& TArray<TCamComCombatSHV::TSHVCamComCombatPath>::At(int);
// FUNCTION: SHH 0x10d1d3c0 ?SetLength@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPath@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPath const&);
// FUNCTION: SHH 0x10d1f8b0 ?Add@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPath@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add(TCamComCombatSHV::TSHVCamComCombatPath const&);
// FUNCTION: SHH 0x10d1fbf0 ?Erase@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Erase(TCamComCombatSHV::TSHVCamComCombatPath*, TCamComCombatSHV::TSHVCamComCombatPath*);
// FUNCTION: SHH 0x10d1fce0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1fe80 ?Expand@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Expand(int);
// FUNCTION: SHH 0x10d215e0 ?Allocate@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPath@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPath* TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Allocate(int);
// FUNCTION: SHH 0x10d21630 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d17f30 ??0?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::TArray();
// FUNCTION: SHH 0x10d17fb0 ?OnHeapSwitch@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10d17ff0 ?OnHeapReset@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x10d180c0 ?Sort@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXP6AHPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Sort(int (*)(const TCamComCombatSHV::TSHVCamComPathSetEntry*, const TCamComCombatSHV::TSHVCamComPathSetEntry*));
// FUNCTION: SHH 0x10d19bc0 ??1?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::~TArray();
// FUNCTION: SHH 0x10d1a060 ?At@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEAAUTSHVCamComPathSetEntry@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComPathSetEntry& TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::At(int);
// FUNCTION: SHH 0x10d1a150 ?Sort@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXHHP6AHPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Sort(int, int, int (*)(const TCamComCombatSHV::TSHVCamComPathSetEntry*, const TCamComCombatSHV::TSHVCamComPathSetEntry*));
// FUNCTION: SHH 0x10d1ced0 ?SetLength@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXHABUTSHVCamComPathSetEntry@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::SetLength(int, TCamComCombatSHV::TSHVCamComPathSetEntry const&);
// FUNCTION: SHH 0x10d1e160 ??0?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAE@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::TArray(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d1e230 ?Add@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEHABUTSHVCamComPathSetEntry@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Add(TCamComCombatSHV::TSHVCamComPathSetEntry const&);
// FUNCTION: SHH 0x10d1e410 ?Erase@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Erase(TCamComCombatSHV::TSHVCamComPathSetEntry*, TCamComCombatSHV::TSHVCamComPathSetEntry*);
// FUNCTION: SHH 0x10d1e520 ?SetAllocLength@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1e700 ?Expand@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Expand(int);
// FUNCTION: SHH 0x10d20b80 ??4?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>& TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::operator=(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d20c60 ?Add@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Add(TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> const&);
// FUNCTION: SHH 0x10d20cf0 ?Allocate@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@CAPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComPathSetEntry* TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10d20d40 ?MoveToNewBuffer@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d21ab0 ?Reset@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComPathSetEntry>::Reset();
// FUNCTION: SHH 0x10d185d0 ??1?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::~TArray();
// FUNCTION: SHH 0x10d186d0 ?OnHeapSwitch@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18710 ?OnHeapReset@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::OnHeapReset();
// FUNCTION: SHH 0x10d1a510 ?At@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEAAUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPathSet& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::At(int);
// FUNCTION: SHH 0x10d1a600 ?At@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBEABUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPathSet const& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::At(int) const;
// FUNCTION: SHH 0x10d1d280 ?SetLength@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXHABUTSHVCamComCombatPathSet@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::SetLength(int, TCamComCombatSHV::TSHVCamComCombatPathSet const&);
// FUNCTION: SHH 0x10d1f370 ?Add@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEHABUTSHVCamComCombatPathSet@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add(TCamComCombatSHV::TSHVCamComCombatPathSet const&);
// FUNCTION: SHH 0x10d1f5b0 ?Erase@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Erase(TCamComCombatSHV::TSHVCamComCombatPathSet*, TCamComCombatSHV::TSHVCamComCombatPathSet*);
// FUNCTION: SHH 0x10d1f6a0 ?SetAllocLength@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1f810 ?Expand@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Expand(int);
// FUNCTION: SHH 0x10d21450 ?Allocate@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@CAPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TSHVCamComCombatPathSet* TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Allocate(int);
// FUNCTION: SHH 0x10d214a0 ?MoveToNewBuffer@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d180f0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAE@XZ
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::TArray();
// FUNCTION: SHH 0x10d18170 ??1?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::~TArray();
// FUNCTION: SHH 0x10d18290 ?OnHeapSwitch@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::OnHeapSwitch();
// FUNCTION: SHH 0x10d182d0 ?OnHeapReset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::OnHeapReset();
// FUNCTION: SHH 0x10d1a2d0 ?At@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEAAUTCombatTargetSequenceCategory@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TCombatTargetSequenceCategory& TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::At(int);
// FUNCTION: SHH 0x10d1d000 ?SetLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXHABUTCombatTargetSequenceCategory@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::SetLength(int, TCamComCombatSHV::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d1e7a0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAE@ABU0@@Z
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::TArray(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d1e870 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEHABUTCombatTargetSequenceCategory@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Add(TCamComCombatSHV::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d1eab0 ?Erase@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Erase(TCamComCombatSHV::TCombatTargetSequenceCategory*, TCamComCombatSHV::TCombatTargetSequenceCategory*);
// FUNCTION: SHH 0x10d1ebd0 ?SetAllocLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::SetAllocLength(int);
// FUNCTION: SHH 0x10d1ed30 ?Expand@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Expand(int);
// FUNCTION: SHH 0x10d20ef0 ??4?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z
template TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>& TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::operator=(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d20fd0 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXABU1@@Z
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Add(TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d21060 ?Allocate@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@CAPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TCombatTargetSequenceCategory* TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Allocate(int);
// FUNCTION: SHH 0x10d210b0 ?MoveToNewBuffer@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d21bb0 ?Reset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXXZ
template void TArray<TCamComCombatSHV::TCombatTargetSequenceCategory>::Reset();
// FUNCTION: SHH 0x10d189f0 ??1?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAE@XZ
template TArray<TCamComCombatSHV::TCombatTarget>::~TArray();
// FUNCTION: SHH 0x10d18b10 ?OnHeapSwitch@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TCombatTarget>::OnHeapSwitch();
// FUNCTION: SHH 0x10d18b50 ?OnHeapReset@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@UAEXXZ
template void TArray<TCamComCombatSHV::TCombatTarget>::OnHeapReset();
// FUNCTION: SHH 0x10d1a940 ?At@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEAAUTCombatTarget@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TCombatTarget& TArray<TCamComCombatSHV::TCombatTarget>::At(int);
// FUNCTION: SHH 0x10d1d570 ?SetLength@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXHABUTCombatTarget@TCamComCombatSHV@@@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::SetLength(int, TCamComCombatSHV::TCombatTarget const&);
// FUNCTION: SHH 0x10d1ff20 ?Add@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEHABUTCombatTarget@TCamComCombatSHV@@@Z
template int TArray<TCamComCombatSHV::TCombatTarget>::Add(TCamComCombatSHV::TCombatTarget const&);
// FUNCTION: SHH 0x10d202a0 ?Erase@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXPAUTCombatTarget@TCamComCombatSHV@@0@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::Erase(TCamComCombatSHV::TCombatTarget*, TCamComCombatSHV::TCombatTarget*);
// FUNCTION: SHH 0x10d203b0 ?SetAllocLength@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXH@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x10d20510 ?Expand@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@AAEXH@Z
template void TArray<TCamComCombatSHV::TCombatTarget>::Expand(int);
// FUNCTION: SHH 0x10d217c0 ?Allocate@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@CAPAUTCombatTarget@TCamComCombatSHV@@H@Z
template TCamComCombatSHV::TCombatTarget* TArray<TCamComCombatSHV::TCombatTarget>::Allocate(int);
// FUNCTION: SHH 0x10d21810 ?MoveToNewBuffer@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@AAEXXZ
template void TArray<TCamComCombatSHV::TCombatTarget>::MoveToNewBuffer();

// FUNCTION: SHH 0x10d18c40 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d18e40 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d19040 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d19240 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z // Waypoint list formatter dispatch reserves 96 fewer frame bytes than retail.
// FUNCTION: SHH 0x10d19440 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d19640 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d19840 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1a000 ??$Destroy@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d1a260 ??$Destroy@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d1a4b0 ??$Destroy@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d1a6f0 ??$Destroy@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d1a890 ??$Destroy@PAUTSHVCamComCombatPath@TCamComCombatSHV@@@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d1aa30 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1abc0 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1ace0 ??$XML_ElementList@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1aeb0 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b040 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b160 ??$XML_ElementList@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b330 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b4e0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b620 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b7f0 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1b9c0 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1bb10 ??$XML_ElementList@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1bce0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1bea0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1bfe0 ??$XML_ElementList@UTSHVCamComCombatPath@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c1b0 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c370 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c4b0 ??$XML_ElementList@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c680 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c850 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d1c9b0 ??$XML_ElementList@UTCombatTarget@TCamComCombatSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatSHV@@@@H@Z
// FUNCTION: SHH 0x10d20ac0 ??$Move@PAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathPoint@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d20e30 ??$Move@PAUTSHVCamComPathSetEntry@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComPathSetEntry@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21130 ??$UninitializedCopy@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d211f0 ??$Move@PAUTCombatTargetSequenceCategory@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21390 ??$UninitializedCopy@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21520 ??$UninitializedCopy@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d216f0 ??$Move@PAUTSHVCamComCombatPath@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTSHVCamComCombatPath@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d218d0 ??$UninitializedCopy@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21940 ??$Move@PAUTCombatTarget@TCamComCombatSHV@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21a70 ??$Add@PBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPathPoint@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPathPoint@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21b70 ??$Add@PBUTSHVCamComPathSetEntry@TCamComCombatSHV@@@?$TArray@UTSHVCamComPathSetEntry@TCamComCombatSHV@@@@QAEXPBUTSHVCamComPathSetEntry@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21c90 ??$Add@PBUTCombatTargetSequenceCategory@TCamComCombatSHV@@@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatSHV@@@@QAEXPBUTCombatTargetSequenceCategory@TCamComCombatSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21cd0 ??$MoveOpt@PAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21d90 ??$MoveOpt@PAUTSHVCamComCombatPathSet@TCamComCombatSHV@@PAU12@@detail@opt@@YAXPAUTSHVCamComCombatPathSet@TCamComCombatSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21e80 ??$placement_new@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatWaypoint@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21f00 ??$placement_new@UTSHVCamComCombatPath@TCamComCombatSHV@@U12@@@YAPAUTSHVCamComCombatPath@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d21fe0 ??$placement_new@UTCombatTarget@TCamComCombatSHV@@U12@@@YAPAUTCombatTarget@TCamComCombatSHV@@PAXABU01@@Z // Awaiting the owning inline or template body.

// FUNCTION: SHH 0x10d15890 static ValidateName
