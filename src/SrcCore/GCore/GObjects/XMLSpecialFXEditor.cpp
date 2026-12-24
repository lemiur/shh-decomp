// include: c:\slayer\PC
#include "SrcCore\GCore\InteractiveConsoleDebugDisplay.h"
#include "RenderAPI.h"
#include "XMLHeader.h"
#include "XMLSpecialFXObjects.h"







#include "XMLSpecialFXEditor.h"
#include "XMLSpecialFXManager.h"

#include "InteractiveConsoleDebugDisplay.hpp"
#include "../../Slayer/Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../../Slayer/Standard/StdFileName.h"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.hpp"
TDbgXmlPropertyReader::TDbgField::TDbgField(const char* fieldName) : m_name(fieldName) // FUNCTION: SHH 0x1080afa0
{

}
// Compares only the names of the fields, not their values.
bool TDbgXmlPropertyReader::TDbgField::operator==(const TDbgXmlPropertyReader::TDbgField& other) // FUNCTION: SHH 0x1080afd0
{
	return m_name == other.m_name;
}

// Accepts any value; field types with limits override this.
bool TDbgXmlPropertyReader::TDbgField::VerifyData() // FUNCTION: SHH 0x1080b020
{
	return true;
}
// Returns the name of the setting, which is also its XML attribute name.
TString TDbgXmlPropertyReader::TDbgField::GetName() // FUNCTION: SHH 0x1080b030
{
	return m_name;
}





// Remembers a reference to the setting and its value now, so that later changes can be noticed.
TDbgXmlPropertyReader::TDbgFieldBool::TDbgFieldBool(bool& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b070
{

}
void TDbgXmlPropertyReader::TDbgFieldBool::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b0b0
{
	TI_C_D_D_FieldBool* newField = new TI_C_D_D_FieldBool(field->GetMasterDisplay(), m_name, m_data);
	field->AddField(newField);
}
// Returns true if the setting has changed since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldBool::GetUpdated() // FUNCTION: SHH 0x1080b150
{
	return m_data != m_oldValue;
}
// Transfers the on/off setting to or from an XML attribute with the field's name.
void TDbgXmlPropertyReader::TDbgFieldBool::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b180 // Verify the bool attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}



// Keeps a reference to the setting, its value now and its limits, which go unchecked: nothing calls
// VerifyData().
TDbgXmlPropertyReader::TDbgFieldInt::TDbgFieldInt(int& data, const char* fieldName, int min, int max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b1c0
{

}
void TDbgXmlPropertyReader::TDbgFieldInt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b210
{
	TI_C_D_D_FieldSlong* newField = new TI_C_D_D_FieldSlong(field->GetMasterDisplay(), m_name, m_data, 1);
	field->AddField(newField);
}
// Returns true if the number lies within its limits.
bool TDbgXmlPropertyReader::TDbgFieldInt::VerifyData() // FUNCTION: SHH 0x1080b2c0
{
	return (m_data <= m_max && m_data >= m_min);
}
// Returns true if the number has changed since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldInt::GetUpdated() // FUNCTION: SHH 0x1080b300
{
	return m_data != m_oldValue;
}
// Transfers the number to or from an XML attribute with the field's name.
void TDbgXmlPropertyReader::TDbgFieldInt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b320
{ f.XML_Attr(*m_name, m_data);
}




// Remembers a reference to the unsigned setting and its value now. The limits are kept but never checked.
TDbgXmlPropertyReader::TDbgFieldUInt::TDbgFieldUInt(unsigned int& data, const char* fieldName, unsigned int min, unsigned int max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b360
{

}
void TDbgXmlPropertyReader::TDbgFieldUInt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b3b0
{
	TI_C_D_D_FieldUlong* newField = new TI_C_D_D_FieldUlong(field->GetMasterDisplay(), m_name, m_data, 1);
	field->AddField(newField);
}
// Returns true if the unsigned number lies within its limits.
bool TDbgXmlPropertyReader::TDbgFieldUInt::VerifyData() // FUNCTION: SHH 0x1080b460
{
	return (m_data <= m_max && m_data >= m_min);
}
// Returns true if the unsigned number has changed since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldUInt::GetUpdated() // FUNCTION: SHH 0x1080b4a0
{
	return m_data != m_oldValue;
}
// Transfers the unsigned number to or from an XML attribute with the field's name.
void TDbgXmlPropertyReader::TDbgFieldUInt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b4c0
{ f.XML_Attr(*m_name, m_data);
}




// Remembers a reference to the setting and its value now. The limits are kept but never checked.
TDbgXmlPropertyReader::TDbgFieldFlt::TDbgFieldFlt(float& data, const char* fieldName, float min, float max) : TDbgField(fieldName), m_data(data), m_oldValue(data), m_min(min), m_max(max) // FUNCTION: SHH 0x1080b500
{

}
// Adds a line to the editor where the number can be changed in steps of 0.1.
void TDbgXmlPropertyReader::TDbgFieldFlt::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b560
{
	TI_C_D_D_FieldFloat* newField = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name, m_data, 0.1f);
	field->AddField(newField);
}
// Returns true if the number has changed at all since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldFlt::GetUpdated() // FUNCTION: SHH 0x1080b610
{
	return m_data != m_oldValue;
}
// Always returns true, even for a number outside the limits.
bool TDbgXmlPropertyReader::TDbgFieldFlt::VerifyData() // FUNCTION: SHH 0x1080b650
{
	return true;
}
// Transfers the floating point number to or from an XML attribute with the field's name.
void TDbgXmlPropertyReader::TDbgFieldFlt::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b660 // Verify the float attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}




// Remembers a reference to the text and a copy of it as it is now.
TDbgXmlPropertyReader::TDbgFieldStr::TDbgFieldStr(TString& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b6a0
{

}
// Adds a line to the editor where the text can be changed.
void TDbgXmlPropertyReader::TDbgFieldStr::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b710
{
	TI_C_D_D_FieldTString* newField = new TI_C_D_D_FieldTString(field->GetMasterDisplay(), m_name, m_data);
	field->AddField(newField);
}
// Returns true if the text has changed since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldStr::GetUpdated() // FUNCTION: SHH 0x1080b7b0
{
	return m_data != m_oldValue;
}
// Transfers the text to or from an XML attribute with the field's name.
void TDbgXmlPropertyReader::TDbgFieldStr::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080b810 // Verify the string attribute formatter and name conversion.
{ f.XML_Attr(*m_name, m_data);
}




// Remembers a reference to the color and a copy of it as it is now.
TDbgXmlPropertyReader::TDbgFieldClr::TDbgFieldClr(TRGB& data, const char* fieldName) : TDbgField(fieldName), m_data(data), m_oldValue(data) // FUNCTION: SHH 0x1080b850
{

}
// Adds three lines to the editor, for red, green and blue, each changed in steps of 0.1.
void TDbgXmlPropertyReader::TDbgFieldClr::SetDbgFieldValues(TSpecialFXFieldDbgDisplay* field) // FUNCTION: SHH 0x1080b8b0
{
	TI_C_D_D_FieldFloat* red = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Red"), m_data.r, 0.1f);
	TI_C_D_D_FieldFloat* green = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Green"), m_data.g, 0.1f);
	TI_C_D_D_FieldFloat* blue = new TI_C_D_D_FieldFloat(field->GetMasterDisplay(), m_name + TString(" Blue"), m_data.b, 0.1f);
	field->AddField(red);
	field->AddField(green);
	field->AddField(blue);
}
// Returns true if the color has changed since the editor read it.
bool TDbgXmlPropertyReader::TDbgFieldClr::GetUpdated() // FUNCTION: SHH 0x1080bc30
{
	return m_data != m_oldValue;
}
// Transfers the color to or from an XML element with the field's name.
void TDbgXmlPropertyReader::TDbgFieldClr::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1080bcb0
{ f.XML_Element(*m_name, m_data, 0, "id");
}





// Starts without fields: an existing effect that is not active and not due to be written.
TDbgXmlPropertyReader::TDbgSpecialFX::TDbgSpecialFX(const char* FXname) : m_name(FXname), m_bActive(false), m_bOutput(false), m_bCreatedFX(false), m_outputCount(0) // FUNCTION: SHH 0x1080bcf0
{

}
// Leaves the fields alive, because copies of this object share them. Clear() deletes them.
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
// Returns the name of the effect.
TString TDbgXmlPropertyReader::TDbgSpecialFX::GetName() // FUNCTION: SHH 0x1080c4c0
{
	return m_name;
}
// Marks the effect as the one that is shown now, or not. The editor draws active effects in yellow.
void TDbgXmlPropertyReader::TDbgSpecialFX::SetActive(bool active) // FUNCTION: SHH 0x1080c500
{
	m_bActive = active;
}
// Returns true if the effect is marked as the one that is shown now.
bool TDbgXmlPropertyReader::TDbgSpecialFX::IsActive() // FUNCTION: SHH 0x1080c520
{
	return m_bActive;
}
// Writes all fields if one of them has changed or if output was requested, and clears the request.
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
// Returns true if any field of the effect has changed since the editor read it.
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





// Starts an empty group for the effects of one type, named after the type, such as "SFX_Fog".
TDbgXmlPropertyReader::TDbgSpecialFXGroup::TDbgSpecialFXGroup(const char* grpName) : m_name(grpName) // FUNCTION: SHH 0x1080c630
{

}
TDbgXmlPropertyReader::TDbgSpecialFXGroup::~TDbgSpecialFXGroup() // FUNCTION: SHH 0x1080c690
{

}
// Adds a copy of the effect to the group. The copy shares the fields of the original.
void TDbgXmlPropertyReader::TDbgSpecialFXGroup::AddEffect(TDbgXmlPropertyReader::TDbgSpecialFX& newFX) // FUNCTION: SHH 0x1080c6f0
{ m_dEffects.Add(newFX);
}

// Adds an entry to the editor for each effect in the group, in yellow for active ones.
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
// Returns the name of the effect type, such as "SFX_Fog".
TString TDbgXmlPropertyReader::TDbgSpecialFXGroup::GetName() // FUNCTION: SHH 0x1080c890
{
	return m_name;
}
// Deletes the fields of all effects in the group and empties it.
void TDbgXmlPropertyReader::TDbgSpecialFXGroup::Clear() // FUNCTION: SHH 0x1080c8d0
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		m_dEffects[i].Clear();
	}
	m_dEffects.Clear();
	m_dEffects.Shrink();
}
// Writes the effects of this type that have changed.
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
// Returns true if any effect of this type has changed.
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





// Creates an empty group for each type of effect. The name is "Global" or "Triggerable".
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

// Reads the fields of all effects in the list, sorted by type. Global effects that are on count as active.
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
// Adds an entry to the editor for each type of effect, including types without effects.
void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::SetDbgFieldValues(TSpecialFXGroupListDbgDisplay* grpList) // FUNCTION: SHH 0x1080cd00
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		TSpecialFXGroupDbgDisplay* newGrp = new TSpecialFXGroupDbgDisplay(grpList->GetMasterDisplay(), m_dEffectsGroups[i].GetName());
		m_dEffectsGroups[i].SetDbgFieldValues(newGrp);
		grpList->AddElement(newGrp);
	}
}
// Returns the effect whose fields are being read, or null when none is.
TDbgXmlPropertyReader::TDbgSpecialFX* TDbgXmlPropertyReader::TDbgSpecialFXGroupList::GetCurrentFX() // FUNCTION: SHH 0x1080ce40
{
	return m_pCurrentFX;
}
// Returns the name of the list, "Global" or "Triggerable".
TString TDbgXmlPropertyReader::TDbgSpecialFXGroupList::GetName() // FUNCTION: SHH 0x1080ce60
{
	return m_name;
}
// Deletes the fields of all effects in the list, and the groups themselves.
void TDbgXmlPropertyReader::TDbgSpecialFXGroupList::Clear() // FUNCTION: SHH 0x1080cea0
{
	for (int i = m_dEffectsGroups.Length() - 1; i >= 0; i--)
	{
		m_dEffectsGroups[i].Clear();
	}
	m_dEffectsGroups.Clear();
	m_dEffectsGroups.Shrink();
}
// Writes the effect types that contain changes, each as an element named without the "SFX_" prefix.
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
// Returns true if any effect in the list has changed.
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



// Returns the list of effects that is being read, or null when none is.
TDbgXmlPropertyReader::TDbgSpecialFXGroupList* TDbgXmlPropertyReader::GetCurrentGroup() // FUNCTION: SHH 0x1080d070
{
	return m_pCurrentGrp;
}
// Starts empty; GetDbgInfo() reads the effects and SetMasterDisplay() sets where errors are shown.
TDbgXmlPropertyReader::TDbgXmlPropertyReader() : m_pCurrentGrp(0), m_pMasterDisplay(0), m_isCreating(false) // FUNCTION: SHH 0x1080d090
{

}
// Deletes the fields that were made for the editor. The effects themselves stay.
TDbgXmlPropertyReader::~TDbgXmlPropertyReader() // FUNCTION: SHH 0x1080d0d0
{
	Clear();
}
// Adds an on/off setting to the effect that is being read. In a newly created effect, also switches it off.
bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, bool& field) // FUNCTION: SHH 0x1080d120
{
	GetCurrentGroup()->GetCurrentFX()->AddBool(attrName, field);
	return true;
}
// Adds a whole number with its limits to the effect that is being read.
bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, int& field, int min, int max) // FUNCTION: SHH 0x1080d150
{
	GetCurrentGroup()->GetCurrentFX()->AddInt(attrName, field, min, max);
	return true;
}
// Adds an unsigned number with its limits to the effect that is being read.
bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, unsigned int& field, unsigned int min, unsigned int max) // FUNCTION: SHH 0x1080d190
{
	GetCurrentGroup()->GetCurrentFX()->AddUInt(attrName, field, min, max);
	return true;
}
// Adds a floating point number with its limits to the effect that is being read.
bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, float& field, float min, float max) // FUNCTION: SHH 0x1080d1d0
{
	GetCurrentGroup()->GetCurrentFX()->AddFlt(attrName, field, min, max);
	return true;
}
// Adds a text to the effect that is being read.
bool TDbgXmlPropertyReader::XML_Attr(const char* attrName, TString& field) // FUNCTION: SHH 0x1080d210
{
	GetCurrentGroup()->GetCurrentFX()->AddStr(attrName, field);
	return true;
}
// Adds a color to the effect that is being read.
void TDbgXmlPropertyReader::XML_Element(const char* elementName, TRGB& field) // FUNCTION: SHH 0x1080d240
{ GetCurrentGroup()->GetCurrentFX()->AddClr(elementName, field);
}

// Reads the fields of all effect lists, last list first. The rest of the class expects the triggerable effects
// at index 0 and the global ones at index 1.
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
// Reads the fields of all effects that the effects manager has loaded.
void TDbgXmlPropertyReader::GetDbgInfo() // FUNCTION: SHH 0x1080d350
{
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SerializeConsoleDbgInfo(*this);
}

// Adds an entry to the editor for each list of effects.
void TDbgXmlPropertyReader::SetDbgFieldValues(TSpecialFXMainGroupDbgDisplay* grpList) // FUNCTION: SHH 0x1080d370
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		TSpecialFXGroupListDbgDisplay* newGrpLst = new TSpecialFXGroupListDbgDisplay(grpList->GetMasterDisplay(), m_dEffects[i].GetName());
		m_dEffects[i].SetDbgFieldValues(newGrpLst);
		grpList->AddElement(newGrpLst);
	}
}
// Deletes everything that was read from the effects.
void TDbgXmlPropertyReader::Clear() // FUNCTION: SHH 0x1080d4b0
{
	for (int i = m_dEffects.Length() - 1; i >= 0; i--)
	{
		m_dEffects[i].Clear();
	}
	m_dEffects.Clear();
	m_dEffects.Shrink();
}

// Shows one effect and marks it as the only active one of its type. False if it can't be found.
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














// Creates a new effect of the type given by group, with most settings at 0, and adds it to the console. Returns
// false if the type is unknown, the type can't be created or the name is already taken.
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




















// Writes the changed effects to two XML files, one for the global effects and one for the triggerable ones.
void TDbgXmlPropertyReader::XML_Serialize() // FUNCTION: SHH 0x1080dd30
{
	TXMLDataLoader::XML_Serialize("Temp_Global_FXData", m_dEffects[1], TFileName("Temp_Global_FX_Data.xml", LOWERCASE));
	TXMLDataLoader::XML_Serialize("Temp_Triggerable_FX_Data", m_dEffects[0], TFileName("Temp_Triggerable_FX_Data.xml", LOWERCASE));
}
// Writes one effect to its own numbered XML file, even if it has not changed.
void TDbgXmlPropertyReader::XML_SerializeByName(const TString& group, const TString& name, bool triggerable) // FUNCTION: SHH 0x1080de10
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
			fileName.Append(TString(".xml"));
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









// Meant to load the resources of effects that were created in the editor. In fact BeginSerialization() empties
// the manager's list of effects, so nothing is loaded and no effect can be activated any more.
void TDbgXmlPropertyReader::Dbg_LockResources() // FUNCTION: SHH 0x1080e1f0 // Verify the resource locking sequence.
{
	StdGetInterface()->base.pIF->pRes->BeginDebugLock();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->BeginSerialization();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->EndSerialization();
	StdGetInterface()->base.pIF->pRes->EndDebugLock();
}
// Sets the console display that shows the error messages.
void TDbgXmlPropertyReader::SetMasterDisplay(TSpecialFXConsoleDisplay* pMasterDisplay) // FUNCTION: SHH 0x1080e240
{
	m_pMasterDisplay = pMasterDisplay;
}














// Starts with no effects read and nothing being edited. They are read when the display is shown.
TSpecialFXConsoleDisplay::TSpecialFXConsoleDisplay() : m_eUserInputState(INVALID), m_bXMLInfoObtained(false), m_userInputDisplay(0, TString("")), m_userInput(""), m_bCreateFX(false), m_clearEditorEffectsCommands(0), m_triggerCommands(0), m_ouputAllCommands(0), m_outputSelectedCommands(0), m_createFXCommands(0) // FUNCTION: SHH 0x1080e260
{
	SetLockInput(true);
}
// Sets up the line for typing names and the keys: T show, Q clear, S write one, O write all, C create.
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
// Shows the effects editor. The first time, it also reads all effects and builds the list.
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
// Hides the effects editor. Its list is read only once, so effects that are loaded later don't appear in it.
void TSpecialFXConsoleDisplay::Hide() // FUNCTION: SHH 0x1080e8b0
{ TInteractiveConsoleDebugDisplay::Hide();
}

// Shows the selected effect in the game and colors it yellow, or displays an error if none is selected.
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

// Draws the editor and runs its keys, or the line for typing the name of a new effect. Shows the selected
// effect again after a float was typed in; other changes need the show key. If creating a new effect fails,
// tries again on every frame.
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
// Starts or ends the editing of a value. Must not be called while a new effect is being named.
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
// Returns true while the fields of an effect are being edited.
bool TSpecialFXConsoleDisplay::Editing() const // FUNCTION: SHH 0x1080f640
{
	return m_eUserInputState == VARIABLE_EDIT;
}
// Starts and ends the editing of the effect's fields, and changes the selected value.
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

// Creates the entry for one effect. Enter starts editing its fields, Esc ends it, and the Left and Right keys
// lower and raise the selected value.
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

// Updates the effects of one type. While a value is being edited, only the selected effect is drawn.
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

// Creates the entry for one type of effect, which can be collapsed.
TSpecialFXGroupDbgDisplay::TSpecialFXGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x1080fd30
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
	SetCollapsable(true);
}
// Colors the effects of one type, in the triggerable or the global list. The lists can be in either order.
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

// Creates the top entry, which holds the global and the triggerable list and can't be collapsed.
TSpecialFXMainGroupDbgDisplay::TSpecialFXMainGroupDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x1080ff40
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
}
// Updates both lists. While a value is being edited, only the list that contains it is drawn.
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
// Colors all effects of the type with this name. Does nothing if there is no such type.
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

// Creates the entry for the global or the triggerable effects, which can be collapsed.
TSpecialFXGroupListDbgDisplay::TSpecialFXGroupListDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster, const TString& title) : TI_C_D_D_ElementGroup(pMaster, title) // FUNCTION: SHH 0x10810140
{
	TI_C_D_D_ElementGroup::SetStandard(this, false);
	SetCollapsable(true);
}
// Updates the effect types in this list. While a value is being edited, only its type is drawn.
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

// Creates the entry for the lines of one field, without a title of its own.
TSpecialFXFieldDbgDisplay::TSpecialFXFieldDbgDisplay(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_ElementEdit(pMaster) // FUNCTION: SHH 0x10810280
{
	TI_C_D_D_ElementEdit::SetStandard(this, false);
	DrawTitle(false);
}
// Puts the line into editing mode at once, without waiting for a key.
void TSpecialFXUserInputElement::SetStartEditing() // FUNCTION: SHH 0x108102f0
{
	m_bEditing = true;
	m_bWasCanceled = false;
}
// Returns true if the cancel key ended the typing in the last update.
bool TSpecialFXUserInputElement::WasCanceled() // FUNCTION: SHH 0x10810310
{
	return m_bWasCanceled;
}
// Remembers whether the cancel key was pressed, then updates the line as usual.
void TSpecialFXUserInputElement::Tick() // FUNCTION: SHH 0x10810330
{
	m_bWasCanceled = m_cancelEditCommands.On(false);
	TI_C_D_D_ElementEdit::Tick();
}

// Creates the line where the name of a new effect is typed.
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

// FUNCTION: SHH 0x10812510 ??1?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAE@XZ

// FUNCTION: SHH 0x10812600 ?Clear@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x10812680 ?OnHeapSwitch@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x108126c0 ?OnHeapReset@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10812780 ?Add@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEHABQAUTDbgField@TDbgXmlPropertyReader@@@Z

// FUNCTION: SHH 0x108128e0 ??0?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAE@XZ

// FUNCTION: SHH 0x10812960 ??1?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAE@XZ

// FUNCTION: SHH 0x10812a60 ?Clear@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x10812af0 ?OnHeapSwitch@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10812b30 ?OnHeapReset@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10812c00 ?Add@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFX@TDbgXmlPropertyReader@@@Z

// FUNCTION: SHH 0x10812dc0 ??0?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAE@XZ

// FUNCTION: SHH 0x10812e40 ??1?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAE@XZ

// FUNCTION: SHH 0x10812f40 ?Clear@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x10812fd0 ?OnHeapSwitch@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10813010 ?OnHeapReset@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x108130e0 ?Add@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@Z

// FUNCTION: SHH 0x10813330 ??0?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAE@XZ

// FUNCTION: SHH 0x108133b0 ??1?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAE@XZ

// FUNCTION: SHH 0x108134b0 ?Clear@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x10813540 ?OnHeapSwitch@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10813580 ?OnHeapReset@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@UAEXXZ

// FUNCTION: SHH 0x10813650 ?Add@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEHABUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@Z

// FUNCTION: SHH 0x10813a80 ??$rtti_cast@UTSpecialFXMainGroupDbgDisplay@@@@YAPAUTSpecialFXMainGroupDbgDisplay@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813af0 ??$rtti_cast@UTSpecialFXGroupListDbgDisplay@@@@YAPAUTSpecialFXGroupListDbgDisplay@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813b60 ??$rtti_cast@UTSpecialFXGroupDbgDisplay@@@@YAPAUTSpecialFXGroupDbgDisplay@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813bd0 ??$rtti_cast@UTSpecialFXDbgDisplay@@@@YAPAUTSpecialFXDbgDisplay@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813c40 ??$rtti_cast@UTSpecialFXUserInputElement@@@@YAPAUTSpecialFXUserInputElement@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813cb0 ??$rtti_cast@UTSpecialFXConsoleDisplay@@@@YAPAUTSpecialFXConsoleDisplay@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10813f80 ??0?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10814050 ?At@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEAAPAUTDbgField@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10814140 ?SetAllocLength@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXH@Z

// FUNCTION: SHH 0x108142f0 ?Expand@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@AAEXH@Z

// FUNCTION: SHH 0x10814390 ?MoveToNewBuffer@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@AAEXXZ

// FUNCTION: SHH 0x10814440 ??0?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10814510 ?At@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFX@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10814600 ?SetAllocLength@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXH@Z

// FUNCTION: SHH 0x10814770 ?Expand@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@AAEXH@Z

// FUNCTION: SHH 0x10814810 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@AAEXXZ

// FUNCTION: SHH 0x10814890 ??$Destroy@PAUTDbgSpecialFX@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x108148f0 ??0?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x108149c0 ?At@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10814ab0 ?SetAllocLength@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXH@Z

// FUNCTION: SHH 0x10814c50 ?Expand@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@AAEXH@Z

// FUNCTION: SHH 0x10814cf0 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@AAEXXZ

// FUNCTION: SHH 0x10814db0 ??$Destroy@PAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10814e10 ?At@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEAAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10814f00 ?SetAllocLength@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXH@Z

// FUNCTION: SHH 0x10815070 ?Expand@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@AAEXH@Z

// FUNCTION: SHH 0x10815110 ?MoveToNewBuffer@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@AAEXXZ

// FUNCTION: SHH 0x10815190 ??$Destroy@PAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@opt@@YAXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10815d70 ?Add@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10815e00 ?Erase@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXPAPAUTDbgField@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10815ee0 ?Allocate@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@CAPAPAUTDbgField@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10815f30 ?Add@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10815fc0 ?Erase@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x108160b0 ?Allocate@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFX@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x108161c0 ?Add@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10816250 ?Erase@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10816350 ?Allocate@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x10816430 ?Erase@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@QAEXPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10816540 ?Allocate@?$TArray@UTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@@@CAPAUTDbgSpecialFXGroupList@TDbgXmlPropertyReader@@H@Z

// FUNCTION: SHH 0x108168d0 ??4?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x108169b0 ??$Add@PBQAUTDbgField@TDbgXmlPropertyReader@@@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXPBQAUTDbgField@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x108169f0 ??4?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10816ad0 ??$Add@PBUTDbgSpecialFX@TDbgXmlPropertyReader@@@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXPBUTDbgSpecialFX@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x10816bd0 ??4?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10816cb0 ??$Add@PBUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXPBUTDbgSpecialFXGroup@TDbgXmlPropertyReader@@0@Z

// FUNCTION: SHH 0x108173f0 ?Reset@?$TArray@PAUTDbgField@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x108174a0 ?Reset@?$TArray@UTDbgSpecialFX@TDbgXmlPropertyReader@@@@QAEXXZ

// FUNCTION: SHH 0x10817560 ?Reset@?$TArray@UTDbgSpecialFXGroup@TDbgXmlPropertyReader@@@@QAEXXZ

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
