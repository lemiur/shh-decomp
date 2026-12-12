// include: c:\slayer\pc\srccore\gcore
#include "SHV_AISensorNeedlerRetreatPosition.h"
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "SHV_AIBrainSHV.h"
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "GObjects/ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "StdCollision.h"
























void TAISensorNeedlerRetreatPosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfc720
{
	Parent::InitSensor(eSensorType, pAI);
	m_fDesiredRetreatDistance = 240.0f;
	NotifyDatabaseRefreshed();

}










bool TAISensorNeedlerRetreatPosition::UpdateSensor() // STUB: SHH 0x10dfc760 // Only call-set difference: retail calls TVector::Normal() out of line at line 82 (/Ob1 budget, frame 0x260); ours expands it (Set, Normalize, Set; frame 0x270).
{


	static_cast<TAIBrainSHV*>(m_pAI->GetBrain())->Set_RetreatPosition(TVector::ZERO);




	if (m_pAI->GetBrain()->Get_TargetType() != TARGET_Character || !m_pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}



	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > 96.0)
	{
		return false;
	}

	// The original also reads the target handle here.
	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();
	const TVector& vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();




	TVector vRetreatDir = (vTargetPos - m_pAI->GetPosition()).Normal();


	TScriptData_ValidCeilingInfo ceilingInfo;
	if (!m_pAI->GetCharacter()->m_script->Script_ExecuteScript(TIDStringLiteral("GetCeilingRequirements"), &ceilingInfo))
		return false;





	static const float aAnglesFromTarget[] = { 240.0f, 210.0f, 180.0f, 150.0f, 120.0f };
	unsigned short nAngles = sizeof(aAnglesFromTarget) / sizeof(aAnglesFromTarget[0]);

	unsigned short iFirstAngle = static_cast<unsigned short>(TGO::RandInt(nAngles));
	unsigned short iAngle = iFirstAngle;
	bool bTryPosition = true;



	while (bTryPosition)
	{


		TVector vTryDir = vRetreatDir;
		vTryDir.RotateAroundVector(TVector(m_pAI->GetOrientationPlane().n), aAnglesFromTarget[iAngle] * (3.14159265f / 180.0f));
		iAngle = (iAngle + 1) % nAngles;
		if (iAngle == iFirstAngle)
			bTryPosition = false;

		TVector vRetreatPos = vTargetPos + vTryDir * m_fDesiredRetreatDistance;



		if (!TAIMgr::GetPathFinder()->HasSafePath(m_pAI, vRetreatPos))
			continue;




		TVector vCastFrom = vRetreatPos;
		vCastFrom += m_pAI->GetOrientationPlane().n * m_pAI->GetCharacter()->GetPrimaryBoundRadius();
		TVector vCastTo = vCastFrom + m_pAI->GetOrientationPlane().n * (ceilingInfo.fMaxCeilingHeight - m_pAI->GetCharacter()->GetPrimaryBoundRadius());

		IObject* pHitObject = 0;
		TCollision coll;
		if (!TGO::TestCollision_LineTrace(coll, vCastFrom, vCastTo, m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 0.9f, 0xc, &pHitObject, 0))







			continue;


		if (pHitObject)
			continue;


		if ((coll.contactPoint - vRetreatPos).LengthSquared() < ceilingInfo.fMinCeilingHeight * ceilingInfo.fMinCeilingHeight)
			continue;






		static_cast<TAIBrainSHV*>(m_pAI->GetBrain())->Set_RetreatPosition(vRetreatPos);
		break;
	}

	return true;
}









void TAISensorNeedlerRetreatPosition::NotifyDatabaseRefreshed() // STUB: SHH 0x10dfd260 // The 4 bytes are the TErrorString temp of TArray::At, tried three levels down (GetCustomField > GetAsRef > At) where the site has one later first-level site (GetAsFloat); retail does not try it. GCF/Contains X360 forms, implicit key conversion and caller-side IL change nothing; GetAsRef +12 neutral IL fixes 0x10dff2e0 only and breaks 0x10dfa780/0x10e02ed0/0x10e07190.
{
	Parent::NotifyDatabaseRefreshed();



	if (m_pSensorRecord)
	{
		const TXMLCustomField* pField = m_pSensorRecord->GetCustomField(TIDStringLiteral("RetreatDistance"));
		if (pField)
			m_fDesiredRetreatDistance = pField->GetAsFloat();
	}
}
