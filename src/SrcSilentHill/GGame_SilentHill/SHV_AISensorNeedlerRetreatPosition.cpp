// include: c:\slayer\pc\srccore\gcore
#include "SHV_AISensorNeedlerRetreatPosition.h"
#include "AIDatabase.h"
































void TAISensorNeedlerRetreatPosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfc720
{
	Parent::InitSensor(eSensorType, pAI);
	m_fDesiredRetreatDistance = 240.0f;
	NotifyDatabaseRefreshed();

}










bool TAISensorNeedlerRetreatPosition::UpdateSensor() // STUB: SHH 0x10dfc760
{
	// Pending the retreat position search and navigation checks.
	return false;

































































































}









void TAISensorNeedlerRetreatPosition::NotifyDatabaseRefreshed() // STUB: SHH 0x10dfd260 // -4 bytes in retail (sub esp 0x48 vs 0x44)
{
	Parent::NotifyDatabaseRefreshed();



	if (m_pSensorRecord)
	{
		const TXMLCustomField* pField = m_pSensorRecord->GetCustomField(TIDStringLiteral("RetreatDistance"));
		if (pField)
			m_fDesiredRetreatDistance = pField->GetAsFloat();
	}
}
