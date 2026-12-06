#include "XMLSpecialFXEditor.h"
#include "XMLSpecialFXManager.h"
#include "XMLSpecialFXObjects.h"
#include "../InteractiveConsoleDebugDisplay.hpp"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../Slayer/Standard/StdFileName.h"
#include "../../Slayer/Standard/StdSimple.h"
#include "../../Slayer/Standard/TXMLPropertyFormatter.hpp"
#include "../../Slayer/Standard/XMLDataLoader.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/Standard/StdSequenceOptimizers.hpp"
#include "../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
static const char* s_validCreateFX[] = { "SFX_DepthOfField", "SFX_Fog", "SFX_WeatherTextures", "SFX_WeatherRain", "SFX_WeatherSnow", "SFX_WeatherFog", "SFX_WeatherParticleFog", "SFX_CinemaFilterTint", "SFX_CinemaFilterBrightness", "SFX_CinemaFilterToneMap", "SFX_CinemaFilterBloom", "SFX_CinemaFilterGrain", "SFX_CinemaFilterDepthOfField", "SFX_MotionBlur", "SFX_HeatHaze", 0 };






TDbgXmlPropertyReader::TDbgField::TDbgField(const char* fieldName) : m_name(fieldName) // FUNCTION: SHH 0x1080afa0
{

}

bool TDbgXmlPropertyReader::TDbgField::operator==(const TDbgXmlPropertyReader::TDbgField& other) // FUNCTION: SHH 0x1080afd0
{
	return m_name == other.m_name;
}


bool TDbgXmlPropertyReader::TDbgField::VerifyData() // FUNCTION: SHH 0x1080b020
{
	return true;
}

TString TDbgXmlPropertyReader::TDbgField::GetName() // FUNCTION: SHH 0x1080b030
{
	return m_name;
}






TDbgXmlPropertyReader::TDbgFieldBool::TDbgFieldBool(bool& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b070
{

}
void TDbgXmlPropertyReader::TDbgFieldBool::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b0b0
{
	TI_C_D_D_FieldBool* newField = new TI_C_D_D_FieldBool(field->GetMasterDisplay(), m_name, m_data);
	field->AddField(newField);
}

bool TDbgXmlPropertyReader::TDbgFieldBool::GetUpdated() // FUNCTION: SHH 0x1080b150
{
	return m_data != m_oldValue;
}

void TDbgXmlPropertyReader::TDbgFieldBool::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b180 // Verify the bool attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}





TDbgXmlPropertyReader::TDbgFieldInt::TDbgFieldInt(int& data, const char* fieldName, int min, int max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b1c0
{

}
void TDbgXmlPropertyReader::TDbgFieldInt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b210
{
	TI_C_D_D_FieldSlong* newField = new TI_C_D_D_FieldSlong(field->GetMasterDisplay(), m_name, m_data, 1);
	field->AddField(newField);
}

bool TDbgXmlPropertyReader::TDbgFieldInt::VerifyData() // FUNCTION: SHH 0x1080b2c0
{
	return (m_data <= m_max && m_data >= m_min);
}

bool TDbgXmlPropertyReader::TDbgFieldInt::GetUpdated() // FUNCTION: SHH 0x1080b300
{
	return m_data != m_oldValue;
}

void TDbgXmlPropertyReader::TDbgFieldInt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b320
{ f.XML_Attr(*m_name, m_data);
}





TDbgXmlPropertyReader::TDbgFieldUInt::TDbgFieldUInt(unsigned int& data, const char* fieldName, unsigned int min, unsigned int max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b360
{

}
void TDbgXmlPropertyReader::TDbgFieldUInt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b3b0
{
	TI_C_D_D_FieldUlong* newField = new TI_C_D_D_FieldUlong(field->GetMasterDisplay(), m_name, m_data, 1);
	field->AddField(newField);
}

bool TDbgXmlPropertyReader::TDbgFieldUInt::VerifyData() // FUNCTION: SHH 0x1080b460
{
	return (m_data <= m_max && m_data >= m_min);
}

bool TDbgXmlPropertyReader::TDbgFieldUInt::GetUpdated() // FUNCTION: SHH 0x1080b4a0
{
	return m_data != m_oldValue;
}

void TDbgXmlPropertyReader::TDbgFieldUInt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b4c0
{ f.XML_Attr(*m_name, m_data);
}





TDbgXmlPropertyReader::TDbgFieldFlt::TDbgFieldFlt(float& data, const char* fieldName, float min, float max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b500
{

}

void TDbgXmlPropertyReader::TDbgFieldFlt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b560
{
	TI_C_D_D_FieldFloat* newField = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name, m_data, 0.1f);
	field->AddField(newField);
}

bool TDbgXmlPropertyReader::TDbgFieldFlt::GetUpdated() // FUNCTION: SHH 0x1080b610
{
	return m_data != m_oldValue;
}

bool TDbgXmlPropertyReader::TDbgFieldFlt::VerifyData() // FUNCTION: SHH 0x1080b650
{
	return true;
}

void TDbgXmlPropertyReader::TDbgFieldFlt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b660 // Verify the float attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}





TDbgXmlPropertyReader::TDbgFieldStr::TDbgFieldStr(TString& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b6a0
{

}

void TDbgXmlPropertyReader::TDbgFieldStr::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b710
{
	TI_C_D_D_FieldTString* newField = new TI_C_D_D_FieldTString(field->GetMasterDisplay(), m_name, m_data);
	field->AddField(newField);
}

bool TDbgXmlPropertyReader::TDbgFieldStr::GetUpdated() // FUNCTION: SHH 0x1080b7b0
{
	return m_data != m_oldValue;
}

void TDbgXmlPropertyReader::TDbgFieldStr::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b810 // Verify the string attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}





TDbgXmlPropertyReader::TDbgFieldClr::TDbgFieldClr(TRGB& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b850
{

}

void TDbgXmlPropertyReader::TDbgFieldClr::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b8b0
{
	TI_C_D_D_FieldFloat* red = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Red"), m_data.r, 0.1f);
	TI_C_D_D_FieldFloat* green = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Green"), m_data.g, 0.1f);
	TI_C_D_D_FieldFloat* blue = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Blue"), m_data.b, 0.1f);
	field->AddField(red);
	field->AddField(green);
	field->AddField(blue);
}

bool TDbgXmlPropertyReader::TDbgFieldClr::GetUpdated() // FUNCTION: SHH 0x1080bc30
{
	return m_data != m_oldValue;
}

void TDbgXmlPropertyReader::TDbgFieldClr::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080bcb0
{ f.XML_Element(*m_name, m_data, 0, "id");
}






TDbgXmlPropertyReader::TDbgSpecialFX::TDbgSpecialFX(const char* FXname) : m_name(FXname), m_bActive(false), m_bOutput(false), m_bCreatedFX(false), m_outputCount(0) // FUNCTION: SHH 0x1080bcf0
{

}

TDbgXmlPropertyReader::TDbgSpecialFX::~TDbgSpecialFX() // FUNCTION: SHH 0x1080bd70
{

}
void TDbgXmlPropertyReader::TDbgSpecialFX::Clear() // FUNCTION: SHH 0x1080bdd0
{
	for (int i = m_dFields.Length() - 1; i >= 0; i--)
	{
		delete m_dFields[i];
	}
	m_dFields.Clear();
	m_dFields.Shrink();
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddBool(const char* fieldName, bool& data) // FUNCTION: SHH 0x1080be80
{
	TDbgFieldBool* newField = new TDbgFieldBool(data, fieldName);
	if (m_bCreatedFX)
	{
		newField->m_data = false;
	}
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddInt(const char* fieldName, int& data, int min, int max) // FUNCTION: SHH 0x1080bf30
{
	TDbgFieldInt* newField = new TDbgFieldInt(data, fieldName, min, max);
	if (m_bCreatedFX)
	{
		newField->m_data = 0;
	}
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddUInt(const char* fieldName, unsigned int& data, unsigned int min, unsigned int max) // FUNCTION: SHH 0x1080bff0
{
	TDbgFieldUInt* newField = new TDbgFieldUInt(data, fieldName, min, max);
	if (m_bCreatedFX)
	{
		newField->m_data = 0;
	}
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddFlt(const char* fieldName, float& data, float min, float max) // FUNCTION: SHH 0x1080c0b0
{
	TDbgFieldFlt* newField = new TDbgFieldFlt(data, fieldName, min, max);
	if (m_bCreatedFX)
	{
		newField->m_data = 0.0f;
	}
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddStr(const char* fieldName, TString& data) // FUNCTION: SHH 0x1080c170
{
	TDbgFieldStr* newField = new TDbgFieldStr(data, fieldName);
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::AddClr(const char* fieldName, TRGB& data) // FUNCTION: SHH 0x1080c210
{
	TDbgFieldClr* newField = new TDbgFieldClr(data, fieldName);
	if (m_bCreatedFX)
	{
		newField->m_data.r = 0.0f;
		newField->m_data.g = 0.0f;
		newField->m_data.b = 0.0f;
	}
	m_dFields.Add(newField);
}
void TDbgXmlPropertyReader::TDbgSpecialFX::SetDbgFieldValues(TSpecialFXDbgDisplay* fx) // FUNCTION: SHH 0x1080c2f0
{

	TString excludedField("Name");
	for (int i = m_dFields.Length() - 1; i >= 0 && m_dFields[i]->GetName() != excludedField; i--)
	{
		TSpecialFXFieldDbgDisplay* newField = new TSpecialFXFieldDbgDisplay(fx->GetMasterDisplay());
		m_dFields[i]->SetDbgFieldValues(newField);
		fx->AddElement(newField);
	}
}

TString TDbgXmlPropertyReader::TDbgSpecialFX::GetName() // FUNCTION: SHH 0x1080c4c0
{
	return m_name;
}

void TDbgXmlPropertyReader::TDbgSpecialFX::SetActive(bool active) // FUNCTION: SHH 0x1080c500
{
	m_bActive = active;
}

bool TDbgXmlPropertyReader::TDbgSpecialFX::IsActive() // FUNCTION: SHH 0x1080c520
{
	return m_bActive;
}

void TDbgXmlPropertyReader::TDbgSpecialFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080c540
{
	if (GetUpdated() || m_bOutput)
	{
		for (int i = m_dFields.Length() - 1; i >= 0; i--)
		{
			m_dFields[i]->XML_Serialize(f);
		}
		m_bOutput = false;
	}
}

bool TDbgXmlPropertyReader::TDbgSpecialFX::GetUpdated() // FUNCTION: SHH 0x1080c5c0
{
	for (int i = m_dFields.Length() - 1; i >= 0; i--)
	{
		if (m_dFields[i]->GetUpdated())
		{
			return true;
		}
	}
	return false;
}






TDbgXmlPropertyReader::TDbgSpecialFXGroup::TDbgSpecialFXGroup(const char* grpName) : m_name(grpName) // FUNCTION: SHH 0x1080c630
{

}
TDbgXmlPropertyReader::TDbgSpecialFXGroup::~TDbgSpecialFXGroup() // FUNCTION: SHH 0x1080c690
{

}

void TDbgXmlPropertyReader::TDbgSpecialFXGroup::AddEffect(TDbgXmlPropertyReader::TDbgSpecialFX& newFX) // FUNCTION: SHH 0x1080c6f0
{ m_dEffects.Add(newFX);
}


void TDbgXmlPropertyReader::TDbgSpecialFXGroup::SetDbgFieldValues(TSpecialFXGroupDbgDisplay* grp) // FUNCTION: SHH 0x1080c710
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		TSpecialFXDbgDisplay* newFX = new TSpecialFXDbgDisplay(grp->GetMasterDisplay(), m_dEffects[i].GetName());
		m_dEffects[i].SetDbgFieldValues(newFX);
		if (m_dEffects[i].IsActive())
		{
			newFX->SetColorForAllElement(TColor(255, 255, 255, 0));
		}
		grp->AddElement(newFX);
	}
}

TString TDbgXmlPropertyReader::TDbgSpecialFXGroup::GetName() // FUNCTION: SHH 0x1080c890
{
	return m_name;
}

void TDbgXmlPropertyReader::TDbgSpecialFXGroup::Clear() // FUNCTION: SHH 0x1080c8d0
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		m_dEffects[i].Clear();
	}
	m_dEffects.Clear();
	m_dEffects.Shrink();
}

void TDbgXmlPropertyReader::TDbgSpecialFXGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080c950
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		if (m_dEffects[i].GetUpdated())
		{
			m_dEffects[i].XML_Serialize(f);
		}
	}
}

bool TDbgXmlPropertyReader::TDbgSpecialFXGroup::GetUpdated() // FUNCTION: SHH 0x1080c9d0
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		if (m_dEffects[i].GetUpdated())
		{
			return true;
		}
	}
	return false;
}






TDbgXmlPropertyReader::TDbgSpecialFXGroupList::TDbgSpecialFXGroupList(const char* grpName) : m_name(grpName), m_pCurrentFX(0) // FUNCTION: SHH 0x1080ca30
{
	for (int i = 0; i < XML_SFX_COUNT; i++)
	{
		TDbgSpecialFXGroup newGrp(XMLSpecialFXStrings[i]);
		m_dEffectsGroups.Add(newGrp);
	}
}
TDbgXmlPropertyReader::TDbgSpecialFXGroupList::~TDbgSpecialFXGroupList() // FUNCTION: SHH 0x1080caf0
{

}


void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::SerializeGrpLst(TXMLEffectsGroup* grpLst, TDbgXmlPropertyReader& reader) // FUNCTION: SHH 0x1080cb50
{
	for (int i = grpLst->m_effects.Length() - 1; i >= 0; i--)
	{
		TDbgSpecialFX newFX(*grpLst->m_effects[i]->m_name);
		m_pCurrentFX = &newFX;
		grpLst->m_effects[i]->Dbg_Serialize(reader);
		if (m_name == TString("Global"))
		{
			newFX.SetActive(grpLst->m_effects[i]->m_enable);
		}
		m_dEffectsGroups[grpLst->m_effects[i]->GetType()].AddEffect(newFX);
		m_pCurrentFX = 0;
	}
}

void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::SetDbgFieldValues(TSpecialFXGroupListDbgDisplay* grpList) // FUNCTION: SHH 0x1080cd00
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		TSpecialFXGroupDbgDisplay* newGrp = new TSpecialFXGroupDbgDisplay(grpList->GetMasterDisplay(), m_dEffectsGroups[i].GetName());
		m_dEffectsGroups[i].SetDbgFieldValues(newGrp);
		grpList->AddElement(newGrp);
	}
}

TDbgXmlPropertyReader::TDbgSpecialFX* TDbgXmlPropertyReader::TDbgSpecialFXGroupList::GetCurrentFX() // FUNCTION: SHH 0x1080ce40
{
	return m_pCurrentFX;
}

TString TDbgXmlPropertyReader::TDbgSpecialFXGroupList::GetName() // FUNCTION: SHH 0x1080ce60
{
	return m_name;
}

void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::Clear() // FUNCTION: SHH 0x1080cea0
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		m_dEffectsGroups[i].Clear();
	}
	m_dEffectsGroups.Clear();
	m_dEffectsGroups.Shrink();
}

void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080cf20
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		if (m_dEffectsGroups[i].GetUpdated())
		{
			TString elementName = m_dEffectsGroups[i].GetName();
			elementName.Remove(0, 4);
			f.XML_Element(*elementName, m_dEffectsGroups[i], 0, "id");
		}
	}
}

bool TDbgXmlPropertyReader::TDbgSpecialFXGroupList::GetUpdated() // FUNCTION: SHH 0x1080d010
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		if (m_dEffectsGroups[i].GetUpdated())
		{
			return true;
		}
	}
	return false;
}




TDbgXmlPropertyReader::TDbgSpecialFXGroupList* TDbgXmlPropertyReader::GetCurrentGroup() // FUNCTION: SHH 0x1080d070
{
	return m_pCurrentGrp;
}

TDbgXmlPropertyReader::TDbgXmlPropertyReader() : m_pCurrentGrp(0), m_pMasterDisplay(0), m_isCreating(false) // FUNCTION: SHH 0x1080d090
{

}

TDbgXmlPropertyReader::~TDbgXmlPropertyReader() // FUNCTION: SHH 0x1080d0d0
{
	Clear();
}

bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, bool& field) // FUNCTION: SHH 0x1080d120
{
	GetCurrentGroup()->GetCurrentFX()->AddBool(attrName, field);
	return true;
}

bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, int& field, int min, int max) // FUNCTION: SHH 0x1080d150
{
	GetCurrentGroup()->GetCurrentFX()->AddInt(attrName, field, min, max);
	return true;
}

bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, unsigned int& field, unsigned int min, unsigned int max) // FUNCTION: SHH 0x1080d190
{
	GetCurrentGroup()->GetCurrentFX()->AddUInt(attrName, field, min, max);
	return true;
}

bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, float& field, float min, float max) // FUNCTION: SHH 0x1080d1d0
{
	GetCurrentGroup()->GetCurrentFX()->AddFlt(attrName, field, min, max);
	return true;
}

bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, TString& field) // FUNCTION: SHH 0x1080d210
{
	GetCurrentGroup()->GetCurrentFX()->AddStr(attrName, field);
	return true;
}

void TDbgXmlPropertyReader::XML_Element(const char* elementName, TRGB& field) // FUNCTION: SHH 0x1080d240
{ GetCurrentGroup()->GetCurrentFX()->AddClr(elementName, field);
}



void TDbgXmlPropertyReader::SerializeFXGroup(TXMLEffectsGroupManager* groupManager) // FUNCTION: SHH 0x1080d270
{
	for (int i = groupManager->m_effectsGroup.Length() - 1; i >= 0; i--)
	{
		TDbgSpecialFXGroupList newGrpLst(*groupManager->m_effectsGroup[i]->m_name);
		m_pCurrentGrp = &newGrpLst;
		newGrpLst.SerializeGrpLst(groupManager->m_effectsGroup[i], *this);
		m_dEffects.Add(newGrpLst);
		m_pCurrentGrp = 0;
	}
}

void TDbgXmlPropertyReader::GetDbgInfo() // FUNCTION: SHH 0x1080d350
{
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SerializeConsoleDbgInfo(*this);
}


void TDbgXmlPropertyReader::SetDbgFieldValues(TSpecialFXMainGroupDbgDisplay* grpList) // FUNCTION: SHH 0x1080d370
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		TSpecialFXGroupListDbgDisplay* newGrpLst = new TSpecialFXGroupListDbgDisplay(grpList->GetMasterDisplay(), m_dEffects[i].GetName());
		m_dEffects[i].SetDbgFieldValues(newGrpLst);
		grpList->AddElement(newGrpLst);
	}
}

void TDbgXmlPropertyReader::Clear() // FUNCTION: SHH 0x1080d4b0
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		m_dEffects[i].Clear();
	}
	m_dEffects.Clear();
	m_dEffects.Shrink();
}


bool TDbgXmlPropertyReader::SetActiveFX(const TString& group, const TString& name, bool triggerable) // FUNCTION: SHH 0x1080d520
{
	TDbgSpecialFXGroup* grp = 0;
	TDbgSpecialFXGroup* otherGrp = 0;
	int trig;
	int otherTrig;
	if (triggerable)
	{
		trig = 0;
		otherTrig = 1;
	}
	else
	{
		trig = 1;
		otherTrig = 0;
	}
	for (int i = m_dEffects[trig].m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		if (group == m_dEffects[trig].m_dEffectsGroups[i].m_name)
		{
			grp = &m_dEffects[trig].m_dEffectsGroups[i];
		}
		if (group == m_dEffects[otherTrig].m_dEffectsGroups[i].m_name)
		{
			otherGrp = &m_dEffects[otherTrig].m_dEffectsGroups[i];
		}
		if (grp && otherGrp)
		{
			break;
		}
	}
	if (!grp || !otherGrp)
	{
		m_pMasterDisplay->ErrorMessage(TString("UNKNOWN GROUP: TELL NEAL"), 180);
		return false;
	}
	TDbgSpecialFX* fx = 0;
	for (int i = grp->m_dEffects.Length() - 1; i >= 0; i--)
	{
		if (grp->m_dEffects[i].m_name == name)
		{
			fx = &grp->m_dEffects[i];
		}
		else
		{
			grp->m_dEffects[i].m_bActive = false;
		}
	}
	for (int i = otherGrp->m_dEffects.Length() - 1; i >= 0; i--)
	{
		otherGrp->m_dEffects[i].m_bActive = false;
	}
	if (fx)
	{
		fx->m_bActive = static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetEditorEffect(triggerable, *group, *name);
		return fx->m_bActive;
	}
	m_pMasterDisplay->ErrorMessage(TString("UNKNOWN FX: TELL NEAL"), 180);
	return false;
}
















bool TDbgXmlPropertyReader::CreateFX(const TString& group, const TString& name, bool triggerable, TSpecialFXGroupDbgDisplay* consoleGrp) // FUNCTION: SHH 0x1080d8f0
{
	int trig;
	if (triggerable)
	{
		trig = 0;
	}
	else
	{
		trig = 1;
	}
	TDbgSpecialFXGroup* grp = 0;
	for (int i = m_dEffects[trig].m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		if (group == m_dEffects[trig].m_dEffectsGroups[i].m_name)
		{
			grp = &m_dEffects[trig].m_dEffectsGroups[i];
			break;
		}
	}
	if (!grp)
	{
		m_pMasterDisplay->ErrorMessage(TString("UNKNOWN GROUP: TELL NEAL"), 180);
		return false;
	}
	for (int i = grp->m_dEffects.Length() - 1; i >= 0; i--)
	{
		if (grp->m_dEffects[i].m_name == name)
		{
			return false;
		}
	}
	TXMLSpecialFX* fx = static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->CreateNewFX(triggerable, *group, *name);
	if (!fx)
	{
		m_pMasterDisplay->ErrorMessage(TString("UNKNOWN GROUP: TELL NEAL"), 180);
		return false;
	}
	m_isCreating = true;
	TDbgSpecialFX newFX(*name);
	m_pCurrentGrp = &m_dEffects[trig];
	m_pCurrentGrp->m_pCurrentFX = &newFX;
	newFX.m_bCreatedFX = true;
	fx->Dbg_Serialize(*this);
	m_pCurrentGrp->m_dEffectsGroups[fx->GetType()].AddEffect(newFX);
	TSpecialFXDbgDisplay* newFXDsp = new TSpecialFXDbgDisplay(consoleGrp->GetMasterDisplay(), name);
	newFX.SetDbgFieldValues(newFXDsp);
	consoleGrp->AddElement(newFXDsp);
	m_pCurrentGrp->m_pCurrentFX = 0;
	m_pCurrentGrp = 0;
	m_isCreating = false;
	return true;
}





















void TDbgXmlPropertyReader::XML_Serialize() // STUB: SHH 0x1080dd30 // Verify the XML serialization dispatch and file arguments.
{
	TXMLDataLoader::XML_Serialize("Temp_Global_FXData", m_dEffects[1], TFileName("Temp_Global_FX_Data.xml", LOWERCASE));
	TXMLDataLoader::XML_Serialize("Temp_Triggerable_FX_Data", m_dEffects[0], TFileName("Temp_Triggerable_FX_Data.xml", LOWERCASE));
}

void TDbgXmlPropertyReader::XML_SerializeByName(const TString& group, const TString& name, bool triggerable) // STUB: SHH 0x1080de10 // Verify named-effect selection and XML file arguments.
{
	TDbgSpecialFXGroup* grp; // Retail leaves grp uninitialized when no group name matches.
	int idx;
	if (triggerable)
	{
		idx = 0;
	}
	else
	{
		idx = 1;
	}
	for (int i = m_dEffects[idx].m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		if (group == m_dEffects[idx].m_dEffectsGroups[i].m_name)
		{
			grp = &m_dEffects[idx].m_dEffectsGroups[i];
			break;
		}
	}
	if (!grp)
	{
		m_pMasterDisplay->ErrorMessage(TString("GROUP NOT SELECTED"), 180);
		return;
	}
	TDbgSpecialFX* fx = 0;
	for (int i = grp->m_dEffects.Length() - 1; i >= 0; i--)
	{
		if (grp->m_dEffects[i].m_name == name)
		{
			fx = &grp->m_dEffects[i];
			break;
		}
	}
	if (fx)
	{
		bool oldOutput = fx->m_bOutput;
		fx->m_bOutput = true;
		TString fileName("%s%d.xml", *fx->m_name, fx->m_outputCount);
		if (fileName.Length() > 48)
		{
			fileName.Remove(44, fileName.Length() - 44);
			fileName.Append(".xml");
		}
		TXMLDataLoader::XML_Serialize(*grp->m_name, *fx, TFileName(fileName, LOWERCASE));
		fx->m_bOutput = oldOutput;
		fx->m_outputCount++;
	}
	else
	{
		m_pMasterDisplay->ErrorMessage(TString("FX NOT SELECTED"), 180);
	}
}











void TDbgXmlPropertyReader::Dbg_LockResources() // FUNCTION: SHH 0x1080e1f0 // Verify the resource locking sequence.
{
	StdGetInterface()->base.pIF->pRes->BeginDebugLock();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->BeginSerialization();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->EndSerialization();
	StdGetInterface()->base.pIF->pRes->EndDebugLock();
}

void TDbgXmlPropertyReader::SetMasterDisplay(TSpecialFXConsoleDisplay* pMasterDisplay) // FUNCTION: SHH 0x1080e240
{
	m_pMasterDisplay = pMasterDisplay;
}















TSpecialFXConsoleDisplay::TSpecialFXConsoleDisplay() : m_eUserInputState(INVALID), m_bXMLInfoObtained(false), m_userInputDisplay(0, TString("")), m_userInput(""), m_bCreateFX(false), m_clearEditorEffectsCommands(0), m_triggerCommands(0), m_ouputAllCommands(0), m_outputSelectedCommands(0), m_createFXCommands(0) // FUNCTION: SHH 0x1080e260
{
	SetLockInput(true);
}

void TSpecialFXConsoleDisplay::CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup) // FUNCTION: SHH 0x1080e3a0
{
	TSpecialFXMainGroupDbgDisplay* pMasterDisplay = new TSpecialFXMainGroupDbgDisplay(this, TString(""));
	TInteractiveConsoleDebugDisplay::CreateMainGroup(pMasterDisplay);
	SetLockInput(true);
	TSpecialFXUserInputElement* userEditText = new TSpecialFXUserInputElement(this);
	TI_C_D_D_FieldTString* m_userText = new TI_C_D_D_FieldTString(this, TString("USER INPUT"), m_userInput);
	TI_C_D_D_ElementEdit::SetStandard(userEditText, false);
	TI_C_D_D_ElementGroup::SetStandard(&m_userInputDisplay, false);
	userEditText->AddField(m_userText);
	m_userInputDisplay.AddElement(userEditText);
	m_userInputDisplay.SetMasterDisplay(this);
	m_triggerCommands.AddCommand(0x14);
	m_clearEditorEffectsCommands.AddCommand(0x10);
	m_outputSelectedCommands.AddCommand(0x1f);
	m_ouputAllCommands.AddCommand(0x18);
	m_createFXCommands.AddCommand(0x2e);
	m_clearEditorEffectsCommands.SetMasterDisplay(this);
	m_triggerCommands.SetMasterDisplay(this);
	m_outputSelectedCommands.SetMasterDisplay(this);
	m_ouputAllCommands.SetMasterDisplay(this);
	m_createFXCommands.SetMasterDisplay(this);
	m_reader.SetMasterDisplay(this);
	m_userInputDisplay.SetFocus(true);
}

void TSpecialFXConsoleDisplay::Show() // FUNCTION: SHH 0x1080e820
{
	TInteractiveConsoleDebugDisplay::Show();
	if (!m_bXMLInfoObtained)
	{
		m_reader.GetDbgInfo();
		TSpecialFXMainGroupDbgDisplay* pMainGroup = rtti_cast<TSpecialFXMainGroupDbgDisplay>(m_pMainGroup);
		ASSERT(pMainGroup);
		m_reader.SetDbgFieldValues(pMainGroup);
		m_bXMLInfoObtained = true;
	}
}

void TSpecialFXConsoleDisplay::Hide() // FUNCTION: SHH 0x1080e8b0
{ TInteractiveConsoleDebugDisplay::Hide();
}


void TSpecialFXConsoleDisplay::TriggerCurrentFX() // FUNCTION: SHH 0x1080e8d0
{
	TSpecialFXGroupListDbgDisplay* grpList = rtti_cast<TSpecialFXGroupListDbgDisplay>(m_pMainGroup->GetFocusElement());
	ASSERT(grpList);
	TSpecialFXGroupDbgDisplay* grp = rtti_cast<TSpecialFXGroupDbgDisplay>(grpList->GetFocusElement());
	if (grp)
	{
		bool bTriggerable = grpList->GetText() == TString("Triggerable");
		TSpecialFXDbgDisplay* fx = rtti_cast<TSpecialFXDbgDisplay>(grp->GetFocusElement());
		if (fx)
		{
			if (m_bCreateFX)
			{
				m_reader.Dbg_LockResources();
				m_bCreateFX = false;
			}
			if (!m_reader.SetActiveFX(grp->GetText(), fx->GetText(), bTriggerable))
			{
				ErrorMessage(TString("CANNOT ACTIVATE FX: UNKNOWN GROUP OR NAME"), 180);
			}
			else
			{
				grp->SetColorForAllElement(TColor(255, 255, 255, 255));
				fx->SetColorForAllElement(TColor(255, 255, 255, 0));
				rtti_cast<TSpecialFXMainGroupDbgDisplay>(m_pMainGroup)->SetColorForOtherGroup(!bTriggerable, grp->GetText(), TColor(255, 255, 255, 255));
			}
		}
		else
		{
			ErrorMessage(TString("NO FX SELECTED"), 180);
		}
	}
	else
	{
		ErrorMessage(TString("GROUP NOT SELECTED"), 180);
	}
}




void TSpecialFXConsoleDisplay::DrawDebugInfo(const TRectangle& rec, const TVector2& vec) // FUNCTION: SHH 0x1080eb70
{
	switch (m_eUserInputState)
	{
	case NEWFX:
		{

			TSpecialFXUserInputElement* editElement = rtti_cast<TSpecialFXUserInputElement>(m_userInputDisplay.GetFocusElement());
			ASSERT(editElement);
			bool oldEditing = editElement->Editing();
			DrawDebugInfoResizeThis(rec, vec);
			DrawDebugInfoResetParams();
			m_userInputDisplay.Tick();
			DrawDebugInfoLines(rec, vec);
			DrawDebugInfoErrorMessages(rec, vec);
			if (!editElement->Editing())
			{
				if (editElement->WasCanceled())
					m_eUserInputState = INVALID;
				else
					m_eUserInputState = NEWFXDONE;
			}
		}
		break;







	case NEWFXDONE:
		{
			TSpecialFXGroupListDbgDisplay* grpList = rtti_cast<TSpecialFXGroupListDbgDisplay>(m_pMainGroup->GetFocusElement());
			ASSERT(grpList);
			TSpecialFXGroupDbgDisplay* grp = rtti_cast<TSpecialFXGroupDbgDisplay>(grpList->GetFocusElement());
			ASSERT(grp);

			bool triggerable = grpList->GetText() == TString("Triggerable");
			if (!m_reader.CreateFX(grp->GetText(), m_userInput, triggerable, grp))
			{

				ErrorMessage(TString("FX CREATION FAILED: CANNOT FIND GROUP OR DUPLICATE FX NAME IN GROUP"), 180);
				return;
			}

			m_bCreateFX = true;

			m_eUserInputState = INVALID;
		}
		break;

	default:
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rec, vec);
		if (m_createFXCommands.On(true))
		{
			TSpecialFXGroupListDbgDisplay* grpList = rtti_cast<TSpecialFXGroupListDbgDisplay>(m_pMainGroup->GetFocusElement());
			ASSERT(grpList);
			TSpecialFXGroupDbgDisplay* grp = rtti_cast<TSpecialFXGroupDbgDisplay>(grpList->GetFocusElement());
			if (grp)
			{
				bool triggerable = grpList->GetText() == TString("Triggerable");
				if (!triggerable)
				{
					ErrorMessage(TString("CREATION OF GLOBAL FX NOT SUPPORTED"), 180);
					return;
				}
				bool createFX = false;

				for (int i = 0; s_validCreateFX[i]; i++)
				{
					if (grp->GetText() == TString(s_validCreateFX[i]))
					{
						createFX = true;
						break;
					}
				}
				if (createFX)
				{

					m_eUserInputState = NEWFX;
					TSpecialFXUserInputElement* editElement = rtti_cast<TSpecialFXUserInputElement>(m_userInputDisplay.GetFocusElement());
					ASSERT(editElement);
					editElement->SetStartEditing();
				}
				else
				{
					ErrorMessage(TString("CANNOT CREATE FX: creation of %s not supported", *grp->GetText()), 180);
				}
			}
			else
			{
				ErrorMessage(TString("GROUP NOT SELECTED"), 180);
			}
		}
		else if (m_triggerCommands.On(true))
		{
			TriggerCurrentFX();
		}
		else if (m_ouputAllCommands.On(true))
		{
			m_reader.XML_Serialize();
		}
		else if (m_outputSelectedCommands.On(true))
		{
			TSpecialFXGroupListDbgDisplay* grpList = rtti_cast<TSpecialFXGroupListDbgDisplay>(m_pMainGroup->GetFocusElement());
			ASSERT(grpList);
			TSpecialFXGroupDbgDisplay* grp = rtti_cast<TSpecialFXGroupDbgDisplay>(grpList->GetFocusElement());
			if (grp)
			{
				bool triggerable = grpList->GetText() == TString("Triggerable");
				TSpecialFXDbgDisplay* fx = rtti_cast<TSpecialFXDbgDisplay>(grp->GetFocusElement());
				if (fx)
				{
					m_reader.XML_SerializeByName(grp->GetText(), fx->GetText(), triggerable);
				}
				else
				{
					ErrorMessage(TString("NO FX SELECTED"), 180);
				}
			}
			else
			{
				ErrorMessage(TString("GROUP NOT SELECTED"), 180);
			}
		}
		else if (m_clearEditorEffectsCommands.On(true))
		{
			static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(XMLSpecialFXConstants::EDITOR_CHANNEL);
		}
		break;
	}
	if (TI_C_D_D_Base::sm_fieldUpdated)
	{
		TI_C_D_D_Base::sm_fieldUpdated = false;
		TriggerCurrentFX();
		TSpecialFXGroupListDbgDisplay* grpList = rtti_cast<TSpecialFXGroupListDbgDisplay>(m_pMainGroup->GetFocusElement());
		if (grpList)
		{
			TSpecialFXGroupDbgDisplay* grp = rtti_cast<TSpecialFXGroupDbgDisplay>(grpList->GetFocusElement());
			if (grp)
			{
				TSpecialFXDbgDisplay* fx = rtti_cast<TSpecialFXDbgDisplay>(grp->GetFocusElement());
				if (fx)
				{
					bool triggerable = grpList->GetText() == TString("Triggerable");
					m_reader.SetActiveFX(grp->GetText(), fx->GetText(), triggerable);
				}
			}
		}
		g_pRndWeatherMgr->GetParticleFogManager().Reset(0);
	}



}

void TSpecialFXConsoleDisplay::SetEditing(bool bEditing) // FUNCTION: SHH 0x1080f5b0
{
	ASSERT((bEditing && m_eUserInputState==INVALID) || (!bEditing && m_eUserInputState == VARIABLE_EDIT));
	if (bEditing)
	{
		m_eUserInputState = VARIABLE_EDIT;
	}
	else
	{
		m_eUserInputState = INVALID;
	}
}

bool TSpecialFXConsoleDisplay::Editing() const // FUNCTION: SHH 0x1080f640
{
	return m_eUserInputState == VARIABLE_EDIT;
}

void TSpecialFXDbgDisplay::Tick() // FUNCTION: SHH 0x1080f660
{
	TSpecialFXConsoleDisplay* pMaster = rtti_cast<TSpecialFXConsoleDisplay>(m_pMaster);
	ASSERT(pMaster);
	if (!pMaster->Editing() && m_startEditCommands.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		pMaster->SetEditing(true);
		for (int i = m_dpElements.Length() - 1; i >= 0; i--)
		{
			m_dpElements[i]->SetCanHaveFocus(true);
		}
		m_dpElements[m_focus]->Tick();
		ASSERT(rtti_cast<TI_C_D_D_ElementEdit>(m_dpElements[m_focus]));
		m_oldIndent = m_indent;
		SetIndent(0);
		m_focus = 0;
	}
	else if (pMaster->Editing())
	{
		TI_C_D_D_ElementEdit* editElm = rtti_cast<TI_C_D_D_ElementEdit>(m_dpElements[m_focus]);
		if (editElm->Editing())
		{
			TI_C_D_D_ElementGroup::Tick();
		}
		else
		{
			if (m_endEditCommands.On(true))
			{
				pMaster->SetEditing(false);
				SetIndent(m_oldIndent);
				for (int i = m_dpElements.Length() - 1; i >= 0; i--)
				{
					m_dpElements[i]->SetCanHaveFocus(false);
				}
				editElm->Tick();
			}
			else
			{
				if (m_valueTickDownCommands.Held(true))
				{
					editElm->ValueTickDownFocusElement();
				}
				else if (m_valueTickUpCommands.Held(true))
				{
					editElm->ValueTickUpFocusElement();
				}
				TI_C_D_D_ElementGroup::Tick();
			}
			SetGoToPreviousElement(false);
			SetGoToNextElement(false);
		}
	}
	else
	{
		TI_C_D_D_ElementGroup::Tick();
	}



}



TSpecialFXDbgDisplay::TSpecialFXDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title), m_bEditing(false), m_startEditCommands(pMaster), m_endEditCommands(pMaster), m_valueTickUpCommands(pMaster), m_valueTickDownCommands(pMaster) // FUNCTION: SHH 0x1080fa50
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
	m_startEditCommands.AddCommand(0x1c);
	m_endEditCommands.AddCommand(0x01);
	m_valueTickDownCommands.AddCommand(0xcb);
	m_valueTickUpCommands.AddCommand(0xcd);
	SetCollapsable(true);
	m_oldIndent = m_indent;
}
void TSpecialFXDbgDisplay::AddElement(TI_C_D_D_Element* element) // FUNCTION: SHH 0x1080fc40
{
	element->SetCanHaveFocus(false);
	TI_C_D_D_ElementGroup::AddElement(element);
}


void TSpecialFXGroupDbgDisplay::Tick() // FUNCTION: SHH 0x1080fc70 // Verify group command handling and inherited tick order.
{
	TSpecialFXConsoleDisplay* pMaster = rtti_cast<TSpecialFXConsoleDisplay>(m_pMaster);
	ASSERT(pMaster);
	if (pMaster->Editing() && m_bFocus)
	{
		m_dpElements[m_focus]->Tick();
	}
	else if (!pMaster->Editing())
	{
		TI_C_D_D_ElementGroup::Tick();
	}
}


TSpecialFXGroupDbgDisplay::TSpecialFXGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x1080fd30
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
	SetCollapsable(true);
}

void TSpecialFXMainGroupDbgDisplay::SetColorForOtherGroup(bool triggerable, const TString& groupName, const TColor& color) // FUNCTION: SHH 0x1080fdb0
{
	if (m_dpElements[0]->GetText() == TString("Triggerable"))
	{
		if (triggerable)
		{
			rtti_cast<TSpecialFXGroupListDbgDisplay>(m_dpElements[0])->SetColorForXMLGroupByName(groupName, color);
		}
		else
		{
			rtti_cast<TSpecialFXGroupListDbgDisplay>(m_dpElements[1])->SetColorForXMLGroupByName(groupName, color);
		}
	}
	else
	{
		if (triggerable)
		{
			rtti_cast<TSpecialFXGroupListDbgDisplay>(m_dpElements[1])->SetColorForXMLGroupByName(groupName, color);
		}
		else
		{
			rtti_cast<TSpecialFXGroupListDbgDisplay>(m_dpElements[0])->SetColorForXMLGroupByName(groupName, color);
		}
	}
}


TSpecialFXMainGroupDbgDisplay::TSpecialFXMainGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x1080ff40
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
}

void TSpecialFXMainGroupDbgDisplay::Tick() // FUNCTION: SHH 0x1080ffb0 // Verify main-group input and tick order.
{
	TSpecialFXConsoleDisplay* pMaster = rtti_cast<TSpecialFXConsoleDisplay>(m_pMaster);
	ASSERT(pMaster);
	if (pMaster->Editing() && m_bFocus)
	{
		m_dpElements[m_focus]->Tick();
	}
	else if (!pMaster->Editing())
	{
		TI_C_D_D_ElementGroup::Tick();
	}
}

void TSpecialFXGroupListDbgDisplay::SetColorForXMLGroupByName(const TString& groupName, const TColor& color) // FUNCTION: SHH 0x10810070
{
	for (int i = m_dpElements.Length() - 1; i >= 0; i--)
	{
		if (m_dpElements[i]->GetText() == groupName)
		{
			rtti_cast<TSpecialFXGroupDbgDisplay>(m_dpElements[i])->SetColorForAllElement(color);
		}
	}
}


TSpecialFXGroupListDbgDisplay::TSpecialFXGroupListDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x10810140
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
	SetCollapsable(true);
}

void TSpecialFXGroupListDbgDisplay::Tick() // FUNCTION: SHH 0x108101c0 // Verify group-list input and inherited tick order.
{
	TSpecialFXConsoleDisplay* pMaster = rtti_cast<TSpecialFXConsoleDisplay>(m_pMaster);
	ASSERT(pMaster);
	if (pMaster->Editing() && m_bFocus)
	{
		m_dpElements[m_focus]->Tick();
	}
	else if (!pMaster->Editing())
	{
		TI_C_D_D_ElementGroup::Tick();
	}
}


TSpecialFXFieldDbgDisplay::TSpecialFXFieldDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_ElementEdit(pMaster) // FUNCTION: SHH 0x10810280
{
	TI_C_D_D_ElementEdit::SetStandard(this, false);
	DrawTitle(false);
}

void TSpecialFXUserInputElement::SetStartEditing() // FUNCTION: SHH 0x108102f0
{
	m_bEditing = true;
	m_bWasCanceled = false;
}

bool TSpecialFXUserInputElement::WasCanceled() // FUNCTION: SHH 0x10810310
{
	return m_bWasCanceled;
}

void TSpecialFXUserInputElement::Tick() // FUNCTION: SHH 0x10810330
{
	m_bWasCanceled = m_cancelEditCommands.On(false);
	TI_C_D_D_ElementEdit::Tick();
}


TSpecialFXUserInputElement::TSpecialFXUserInputElement(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_ElementEdit(pMaster), m_bWasCanceled(false) // FUNCTION: SHH 0x10810360
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10811a00 ??1TDbgField@TDbgXmlPropertyReader@@QAE@XZ
// FUNCTION: SHH 0x10811b20 ??_ETSpecialFXConsoleDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10811b60 ??1TSpecialFXConsoleDisplay@@UAE@XZ
// FUNCTION: SHH 0x10811d60 ??_ETSpecialFXDbgDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10811da0 ??1TSpecialFXDbgDisplay@@UAE@XZ
// FUNCTION: SHH 0x10811f50 ??_GTSpecialFXGroupDbgDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10812090 ??_ETSpecialFXMainGroupDbgDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x108121d0 ??_GTSpecialFXGroupListDbgDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10812310 ??_GTSpecialFXFieldDbgDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10812450 ??_GTSpecialFXUserInputElement@@UAEPAXI@Z
// FUNCTION: SHH 0x10813d20 ??_G?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10813d60 ??_E?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10813da0 ??0TDbgSpecialFX@TDbgXmlPropertyReader@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10813e60 ??_G?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10813ea0 ??_E?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10813ee0 ??0TDbgSpecialFXGroupList@TDbgXmlPropertyReader@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10816850 ??4TDbgSpecialFX@TDbgXmlPropertyReader@@QAEAAU01@ABU01@@Z

// Harvested template instances:
// FUNCTION: SHH 0x10812490 ??0?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgField*>::TArray();
// FUNCTION: SHH 0x10812510 ??1?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgField*>::~TArray();
// FUNCTION: SHH 0x10812600 ?Clear@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Clear();
// FUNCTION: SHH 0x10812680 ?OnHeapSwitch@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgField*>::OnHeapSwitch();
// FUNCTION: SHH 0x108126c0 ?OnHeapReset@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgField*>::OnHeapReset();
// FUNCTION: SHH 0x10812780 ?Add@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEHABQAUTDbgField@TDbgXmlPropertyReader@@@Z
template int TArray<TDbgXmlPropertyReader::TDbgField*>::Add(TDbgXmlPropertyReader::TDbgField* const&);
// FUNCTION: SHH 0x108128e0 ??0?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::TArray();
// FUNCTION: SHH 0x10812960 ??1?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::~TArray();
// FUNCTION: SHH 0x10812a60 ?Clear@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Clear();
// FUNCTION: SHH 0x10812af0 ?OnHeapSwitch@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::OnHeapSwitch();
// FUNCTION: SHH 0x10812b30 ?OnHeapReset@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::OnHeapReset();
// FUNCTION: SHH 0x10812c00 ?Add@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFX@TDbgXmlPropertyReader@@@Z
template int TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Add(TDbgXmlPropertyReader::TDbgSpecialFX const&);
// FUNCTION: SHH 0x10812dc0 ??0?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::TArray();
// FUNCTION: SHH 0x10812e40 ??1?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::~TArray();
// FUNCTION: SHH 0x10812f40 ?Clear@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Clear();
// FUNCTION: SHH 0x10812fd0 ?OnHeapSwitch@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x10813010 ?OnHeapReset@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::OnHeapReset();
// FUNCTION: SHH 0x108130e0 ?Add@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@Z
template int TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Add(TDbgXmlPropertyReader::TDbgSpecialFXGroup const&);
// FUNCTION: SHH 0x10813330 ??0?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::TArray();
// FUNCTION: SHH 0x108133b0 ??1?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAE@XZ
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::~TArray();
// FUNCTION: SHH 0x108134b0 ?Clear@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::Clear();
// FUNCTION: SHH 0x10813540 ?OnHeapSwitch@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::OnHeapSwitch();
// FUNCTION: SHH 0x10813580 ?OnHeapReset@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::OnHeapReset();
// FUNCTION: SHH 0x10813650 ?Add@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@Z
template int TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::Add(TDbgXmlPropertyReader::TDbgSpecialFXGroupList const&);
// FUNCTION: SHH 0x10813a80 ??$rtti_cast@UTSpecialFXMainGroupDbgDisplay@@@@YAPAUTSpecialFXMainGroupDbgDisplay@@PAUTRTTI@@@Z
template TSpecialFXMainGroupDbgDisplay* rtti_cast<TSpecialFXMainGroupDbgDisplay>(TRTTI*);
// FUNCTION: SHH 0x10813af0 ??$rtti_cast@UTSpecialFXGroupListDbgDisplay@@@@YAPAUTSpecialFXGroupListDbgDisplay@@PAUTRTTI@@@Z
template TSpecialFXGroupListDbgDisplay* rtti_cast<TSpecialFXGroupListDbgDisplay>(TRTTI*);
// FUNCTION: SHH 0x10813b60 ??$rtti_cast@UTSpecialFXGroupDbgDisplay@@@@YAPAUTSpecialFXGroupDbgDisplay@@PAUTRTTI@@@Z
template TSpecialFXGroupDbgDisplay* rtti_cast<TSpecialFXGroupDbgDisplay>(TRTTI*);
// FUNCTION: SHH 0x10813bd0 ??$rtti_cast@UTSpecialFXDbgDisplay@@@@YAPAUTSpecialFXDbgDisplay@@PAUTRTTI@@@Z
template TSpecialFXDbgDisplay* rtti_cast<TSpecialFXDbgDisplay>(TRTTI*);
// FUNCTION: SHH 0x10813c40 ??$rtti_cast@UTSpecialFXUserInputElement@@@@YAPAUTSpecialFXUserInputElement@@PAUTRTTI@@@Z
template TSpecialFXUserInputElement* rtti_cast<TSpecialFXUserInputElement>(TRTTI*);
// FUNCTION: SHH 0x10813cb0 ??$rtti_cast@UTSpecialFXConsoleDisplay@@@@YAPAUTSpecialFXConsoleDisplay@@PAUTRTTI@@@Z
template TSpecialFXConsoleDisplay* rtti_cast<TSpecialFXConsoleDisplay>(TRTTI*);
// FUNCTION: SHH 0x10813f80 ??0?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgField*>::TArray(TArray<TDbgXmlPropertyReader::TDbgField*> const&);
// FUNCTION: SHH 0x10814050 ?At@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEAAPAUTDbgField@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgField*& TArray<TDbgXmlPropertyReader::TDbgField*>::At(int);
// FUNCTION: SHH 0x10814140 ?SetAllocLength@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgField*>::SetAllocLength(int);
// FUNCTION: SHH 0x108142f0 ?Expand@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@AAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Expand(int);
// FUNCTION: SHH 0x10814390 ?MoveToNewBuffer@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@AAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgField*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10814440 ??0?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::TArray(TArray<TDbgXmlPropertyReader::TDbgSpecialFX> const&);
// FUNCTION: SHH 0x10814510 ?At@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFX@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFX& TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::At(int);
// FUNCTION: SHH 0x10814600 ?SetAllocLength@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::SetAllocLength(int);
// FUNCTION: SHH 0x10814770 ?Expand@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@AAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Expand(int);
// FUNCTION: SHH 0x10814810 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@AAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::MoveToNewBuffer();
// FUNCTION: SHH 0x10814890 ??$Destroy@PAUTDbgSpecialFX@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z
template void opt::Destroy<TDbgXmlPropertyReader::TDbgSpecialFX*>(TDbgXmlPropertyReader::TDbgSpecialFX*, TDbgXmlPropertyReader::TDbgSpecialFX*);
// FUNCTION: SHH 0x108148f0 ??0?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::TArray(TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup> const&);
// FUNCTION: SHH 0x108149c0 ?At@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFXGroup& TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::At(int);
// FUNCTION: SHH 0x10814ab0 ?SetAllocLength@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10814c50 ?Expand@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@AAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Expand(int);
// FUNCTION: SHH 0x10814cf0 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@AAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10814db0 ??$Destroy@PAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z
template void opt::Destroy<TDbgXmlPropertyReader::TDbgSpecialFXGroup*>(TDbgXmlPropertyReader::TDbgSpecialFXGroup*, TDbgXmlPropertyReader::TDbgSpecialFXGroup*);
// FUNCTION: SHH 0x10814e10 ?At@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFXGroupList& TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::At(int);
// FUNCTION: SHH 0x10814f00 ?SetAllocLength@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::SetAllocLength(int);
// FUNCTION: SHH 0x10815070 ?Expand@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@AAEXH@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::Expand(int);
// FUNCTION: SHH 0x10815110 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@AAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::MoveToNewBuffer();
// FUNCTION: SHH 0x10815190 ??$Destroy@PAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@0@Z
template void opt::Destroy<TDbgXmlPropertyReader::TDbgSpecialFXGroupList*>(TDbgXmlPropertyReader::TDbgSpecialFXGroupList*, TDbgXmlPropertyReader::TDbgSpecialFXGroupList*);
// FUNCTION: SHH 0x10815d70 ?Add@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXABU1@@Z
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Add(TArray<TDbgXmlPropertyReader::TDbgField*> const&);
// FUNCTION: SHH 0x10815e00 ?Erase@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXPAPAUTDbgField@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Erase(TDbgXmlPropertyReader::TDbgField**, TDbgXmlPropertyReader::TDbgField**);
// FUNCTION: SHH 0x10815ee0 ?Allocate@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@CAPAPAUTDbgField@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgField** TArray<TDbgXmlPropertyReader::TDbgField*>::Allocate(int);
// FUNCTION: SHH 0x10815f30 ?Add@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXABU1@@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Add(TArray<TDbgXmlPropertyReader::TDbgSpecialFX> const&);
// FUNCTION: SHH 0x10815fc0 ?Erase@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Erase(TDbgXmlPropertyReader::TDbgSpecialFX*, TDbgXmlPropertyReader::TDbgSpecialFX*);
// FUNCTION: SHH 0x108160b0 ?Allocate@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFX@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFX* TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Allocate(int);
// FUNCTION: SHH 0x108161c0 ?Add@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXABU1@@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Add(TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup> const&);
// FUNCTION: SHH 0x10816250 ?Erase@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Erase(TDbgXmlPropertyReader::TDbgSpecialFXGroup*, TDbgXmlPropertyReader::TDbgSpecialFXGroup*);
// FUNCTION: SHH 0x10816350 ?Allocate@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFXGroup* TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Allocate(int);
// FUNCTION: SHH 0x10816430 ?Erase@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::Erase(TDbgXmlPropertyReader::TDbgSpecialFXGroupList*, TDbgXmlPropertyReader::TDbgSpecialFXGroupList*);
// FUNCTION: SHH 0x10816540 ?Allocate@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@H@Z
template TDbgXmlPropertyReader::TDbgSpecialFXGroupList* TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroupList>::Allocate(int);
// FUNCTION: SHH 0x108168d0 ??4?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgField*>& TArray<TDbgXmlPropertyReader::TDbgField*>::operator=(TArray<TDbgXmlPropertyReader::TDbgField*> const&);
// FUNCTION: SHH 0x108169b0 ??$Add@PBQAUTDbgField@TDbgXmlPropertyReader@@@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXPBQAUTDbgField@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Add<TDbgXmlPropertyReader::TDbgField* const*>(TDbgXmlPropertyReader::TDbgField* const*, TDbgXmlPropertyReader::TDbgField* const*);
// FUNCTION: SHH 0x108169f0 ??4?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgSpecialFX>& TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::operator=(TArray<TDbgXmlPropertyReader::TDbgSpecialFX> const&);
// FUNCTION: SHH 0x10816ad0 ??$Add@PBUTDbgSpecialFX@TDbgXmlPropertyReader@@@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXPBUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Add<TDbgXmlPropertyReader::TDbgSpecialFX const*>(TDbgXmlPropertyReader::TDbgSpecialFX const*, TDbgXmlPropertyReader::TDbgSpecialFX const*);
// FUNCTION: SHH 0x10816bd0 ??4?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z
template TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>& TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::operator=(TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup> const&);
// FUNCTION: SHH 0x10816cb0 ??$Add@PBUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXPBUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Add<TDbgXmlPropertyReader::TDbgSpecialFXGroup const*>(TDbgXmlPropertyReader::TDbgSpecialFXGroup const*, TDbgXmlPropertyReader::TDbgSpecialFXGroup const*);
// FUNCTION: SHH 0x108173f0 ?Reset@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgField*>::Reset();
// FUNCTION: SHH 0x108174a0 ?Reset@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFX>::Reset();
// FUNCTION: SHH 0x10817560 ?Reset@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXXZ
template void TArray<TDbgXmlPropertyReader::TDbgSpecialFXGroup>::Reset();
// FUNCTION: SHH 0x10816100 ??$UninitializedCopy@PAUTDbgSpecialFX@TDbgXmlPropertyReader@@PAU12@@opt@@YAXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@00@Z
// FUNCTION: SHH 0x108163a0 ??$Move@PAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@PAU12@@opt@@YAXPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@00@Z
// FUNCTION: SHH 0x10816590 ??$UninitializedCopy@PAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@PAU12@@opt@@YAXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@00@Z
// FUNCTION: SHH 0x10816b10 ??$MoveOpt@PAUTDbgSpecialFX@TDbgXmlPropertyReader@@PAU12@@detail@opt@@YAXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10816cf0 ??$MoveOpt@PAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@PAU12@@detail@opt@@YAXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10817620 ??$placement_new@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@U12@@@YAPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@PAXABU01@@Z
// FUNCTION: SHH 0x10813810 ??$XML_Element@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@TXMLPropertyFormatter@@QAEXPBDAAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@00@Z
// FUNCTION: SHH 0x108151f0 ??$XML_Element@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@11@Z
// FUNCTION: SHH 0x10813960 ??$XML_Serialize@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NPBDAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x108139f0 ??$XML_Serialize@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NPBDAAUTDbgSpecialFX@TDbgXmlPropertyReader@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10815490 ??$XML_SerializeBinary@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@ABUTFileName@@@Z
// FUNCTION: SHH 0x10815680 ??$XML_SerializeText@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NPBDAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10815900 ??$XML_SerializeBinary@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NAAUTDbgSpecialFX@TDbgXmlPropertyReader@@ABUTFileName@@@Z
// FUNCTION: SHH 0x10815af0 ??$XML_SerializeText@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLDataLoader@@SA_NPBDAAUTDbgSpecialFX@TDbgXmlPropertyReader@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10816650 ??$XML_SerializeBinary@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10816750 ??$XML_SerializeBinary@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDbgSpecialFX@TDbgXmlPropertyReader@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10816db0 ??$Serialize@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLPropertyFormatter@@AAEXPBDAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10816ed0 ??$SerializeMain@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x108170d0 ??$Serialize@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLPropertyFormatter@@AAEXPBDAAUTDbgSpecialFX@TDbgXmlPropertyReader@@AAUTArchive@@@Z
// FUNCTION: SHH 0x108171f0 ??$SerializeMain@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTDbgSpecialFX@TDbgXmlPropertyReader@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x108176e0 ??$Serialize@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10817840 ??$Serialize@UTDbgSpecialFX@TDbgXmlPropertyReader@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDbgSpecialFX@TDbgXmlPropertyReader@@AAUTArchive@@@Z
