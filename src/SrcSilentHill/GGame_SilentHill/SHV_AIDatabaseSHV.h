#ifndef SHV_AIDATABASESHV_H
#define SHV_AIDATABASESHV_H

#include "SHV_AIAttributesSHV.h"
#include "../../SrcCore/GCore/AIDatabase.h"

struct TAIDB_AttributeSetRecordSHV : public TAIDB_AttributeSetRecord
{
	typedef TAIDB_AttributeSetRecord Parent;

	TAIAttributesSHV::TAIAttributeDataSHV m_DataSHV;

	TAIDB_AttributeSetRecordSHV() {} // FUNCTION: SHH 0x10dee6c0

	virtual void CopyFrom(const TAIDB_AttributeSetRecord& record) // FUNCTION: SHH 0x10dee740
	{
		Parent::CopyFrom(record);
		m_DataSHV = static_cast<const TAIDB_AttributeSetRecordSHV&>(record).m_DataSHV;
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10dee7a0
	{
		Parent::XML_Serialize(f);
		f.XML_ChildValue("FlyingCharacter", m_DataSHV.m_bFlyingCharacter);
		f.XML_ChildValue("UnawareSightRadius", m_DataSHV.m_fUnawareSightRadius);
		f.XML_ChildValue("UnawareHearingRadius", m_DataSHV.m_fUnawareHearingRadius);
	}
};

struct TAIXMLAttributeSetListSHV : public TAIXMLAttributeSetListBase<TAIDB_AttributeSetRecordSHV>
{
};

struct TAIDB_ConstantsRecordSHV : public TAIDB_ConstantsRecord
{
	typedef TAIDB_ConstantsRecord Parent;

	unsigned int m_nIterationsForEnemyVisiblePosition;
	float m_fDodgeStrafeDistanceMin;
	float m_fDodgeStrafeDistanceMax;
	float m_fCharacterInteractDistance;

	TAIDB_ConstantsRecordSHV()
		: m_nIterationsForEnemyVisiblePosition(3), m_fDodgeStrafeDistanceMin(36.0f),
		  m_fDodgeStrafeDistanceMax(80.0f), m_fCharacterInteractDistance(80.0f)
	{
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10dee840
	{
		Parent::XML_Serialize(f);
		f.XML_ChildValue("EnemyVisiblePositionIterations", m_nIterationsForEnemyVisiblePosition);
		f.XML_ChildValue("DodgeStrafeDistanceMin", m_fDodgeStrafeDistanceMin);
		f.XML_ChildValue("DodgeStrafeDistanceMax", m_fDodgeStrafeDistanceMax);
		f.XML_ChildValue("CharacterInteractDistance", m_fCharacterInteractDistance);
	}
};

#endif
