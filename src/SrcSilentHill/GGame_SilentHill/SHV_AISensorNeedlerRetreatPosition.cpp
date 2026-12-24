// include: c:\slayer\pc\srccore\gcore
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "SHV_AISensorNeedlerRetreatPosition.h"
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "SHV_AIBrainSHV.h"
#include "AI.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "ScriptCharacter.h"
#include "StdCollision.h"





















// Sets the default retreat distance of 240 units and then reads the value from the AI database.
void TAISensorNeedlerRetreatPosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfc720
{
	Parent::InitSensor(eSensorType, pAI);
	m_fDesiredRetreatDistance = 240.0f;
	NotifyDatabaseRefreshed();

}







// When the target character is within 96 units, looks for a retreat position on the Needler's side of it:
// reachable without passing the target, and below a ceiling of suitable height to jump to. Otherwise, or if
// there is none, the Needler has no retreat position.
bool TAISensorNeedlerRetreatPosition::UpdateSensor() // FUNCTION: SHH 0x10dfc760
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

	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();
	const TVector& vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
	TVector vTargetDir = (vTargetPos - m_pAI->GetPosition()).Normal();



	TScriptData_ValidCeilingInfo ceilingInfo;
	if (!m_pAI->GetCharacter()->m_script->Script_ExecuteScript(TIDStringLiteral("GetCeilingRequirements"), &ceilingInfo))

		return false;





	static const float aAnglesFromTarget[] = { 240.0f, 210.0f, 180.0f, 150.0f, 120.0f };

	unsigned short nNumAngles = sizeof(aAnglesFromTarget) / sizeof(aAnglesFromTarget[0]);
	unsigned short iStart = static_cast<unsigned short>(TGO::RandInt(nNumAngles));
	unsigned short iAngle = iStart;
	bool bContinue = true;
	while (bContinue)
	{


		TVector vRetreatDir = vTargetDir;
		vRetreatDir.RotateAroundVector(TVector(m_pAI->GetOrientationPlane().n), aAnglesFromTarget[iAngle] * (3.14159265f / 180.0f));



		iAngle = (iAngle + 1) % nNumAngles;
		if (iAngle == iStart)
			bContinue = false;



		TVector vRetreatPos = vTargetPos + vRetreatDir * m_fDesiredRetreatDistance;



		if (!TAIMgr::GetPathFinder()->HasSafePath(m_pAI, vRetreatPos))

			continue;




		TVector vCastFrom = vRetreatPos; vCastFrom += m_pAI->GetOrientationPlane().n * m_pAI->GetCharacter()->GetPrimaryBoundRadius();
		TVector vCastTo = vCastFrom + m_pAI->GetOrientationPlane().n * (ceilingInfo.fMaxCeilingHeight - m_pAI->GetCharacter()->GetPrimaryBoundRadius());

		IObject* pHitObject = 0;
		TCollision coll;
		if (!TGO::TestCollision_LineTrace(coll, vCastFrom, vCastTo, m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 0.9f, 0xc, &pHitObject, 0))


			continue;




		if (pHitObject)

			continue;




		float fDistToCollSq = (coll.contactPoint - vRetreatPos).LengthSquared();
		if (fDistToCollSq < ceilingInfo.fMinCeilingHeight * ceilingInfo.fMinCeilingHeight)

			continue;




		static_cast<TAIBrainSHV*>(m_pAI->GetBrain())->Set_RetreatPosition(vRetreatPos);
		break;
	}

	return true;
}








// Reads the retreat distance from the sensor's database record. Keeps the present value if the field is
// missing.
void TAISensorNeedlerRetreatPosition::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10dfd260
{
	Parent::NotifyDatabaseRefreshed();



	if (m_pSensorRecord)
	{
		const TXMLCustomField* pField = m_pSensorRecord->GetCustomField(TIDStringLiteral("RetreatDistance"));
		if (pField)
			m_fDesiredRetreatDistance = pField->GetAsFloat();
	}
}
