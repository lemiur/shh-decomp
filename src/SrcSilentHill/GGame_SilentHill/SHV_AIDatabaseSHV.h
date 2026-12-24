#ifndef SHV_AIDATABASESHV_H
#define SHV_AIDATABASESHV_H

#include "SHV_AIAttributesSHV.h"
#include "AIDatabase.h"
// Database record with a character's AI attributes, extended by the settings that only this game has.
struct TAIDB_AttributeSetRecordSHV : public TAIDB_AttributeSetRecord
{
	typedef TAIDB_AttributeSetRecord Parent;

	TAIAttributesSHV::TAIAttributeDataSHV m_DataSHV;
	// Starts with the default settings: not flying, and a sight and hearing radius of 400 while unaware.
	TAIDB_AttributeSetRecordSHV() {} // FUNCTION: SHH 0x10dee6c0
	// Copies the record. The source must also be a record of this game's type; this is not checked.
	virtual void CopyFrom(const TAIDB_AttributeSetRecord& record) // FUNCTION: SHH 0x10dee740
	{
		Parent::CopyFrom(record);
		m_DataSHV = static_cast<const TAIDB_AttributeSetRecordSHV&>(record).m_DataSHV;
	}
	// Reads or writes the flying option and an unaware AI's sight and hearing radius, after the base settings.
	virtual void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10dee7a0
	{
		Parent::XML_Serialize(f);
		f.XML_ChildValue("FlyingCharacter", m_DataSHV.m_bFlyingCharacter);
		f.XML_ChildValue("UnawareSightRadius", m_DataSHV.m_fUnawareSightRadius);
		f.XML_ChildValue("UnawareHearingRadius", m_DataSHV.m_fUnawareHearingRadius);
	}
};
// List of attribute records in the XML file, using this game's record type.
struct TAIXMLAttributeSetListSHV : public TAIXMLAttributeSetListBase<TAIDB_AttributeSetRecordSHV>
{
};
// Global AI constants, extended by the values for dodging, for finding a view of the enemy and for interaction.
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
	// Reads or writes the search steps for a view of the enemy, the dodge range and the interaction distance.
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
