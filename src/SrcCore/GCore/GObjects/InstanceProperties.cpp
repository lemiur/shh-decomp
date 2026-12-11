// include: c:\slayer\PC\Slayer\standard
// include: c:\slayer\pc
#include "InstanceProperties.h"
#include <slayer/standard/TXMLPropertyFormatter.hpp>
#include "IInstance.h"
#include "TProperty.h"
#include "InstanceManager.h"
namespace InstanceTemplates {
TXMLPropertyFormatter* TXMLPropertyTemplate::m_formatter; // GLOBAL: SHH 0x11a93294
void TXMLPropertyTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102b1100
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Inherits", m_inherits);
	m_formatter = &f;
	m_instance->XML_Serialize(*this);
	m_formatter = 0;
}

void TXMLPropertyTemplate::SetData(void* const dataPtr) const // FUNCTION: SHH 0x102b1170
{
	if (m_parent)
		m_parent->SetData(dataPtr);
	for (int i = 0; i < m_props.Length(); ++i)
		m_props[i]->SetData(dataPtr);
}

void TXMLPropertyTemplate::SetDefault(void* const dataPtr, void* const defaultPtr) const // FUNCTION: SHH 0x102b11f0
{
	if (m_parent)
		m_parent->SetDefault(dataPtr, defaultPtr);
	for (int i = 0; i < m_props.Length(); ++i)
		m_props[i]->SetDefault(dataPtr, defaultPtr);
}

bool TXMLPropertyTemplate::IsDefaultProperty(const TProperty* prop, void* const dataPtr) const // FUNCTION: SHH 0x102b1270
{
	short offset = prop->offset;
	for (int i = 0; i < m_props.Length(); ++i)
		if (m_props[i]->GetOffset() == offset)
			return m_props[i]->IsEqual(dataPtr);

	return false;
}

void TXMLPropertyTemplateContainer::SetDefaults(void* const dataPtr, void* const defaultPtr) const // FUNCTION: SHH 0x102b1310
{
	for (int i = 0; i < m_templates.Length(); ++i)
		m_templates.At(i).SetDefault(dataPtr, defaultPtr);
}

void TXMLPropertyTemplateContainer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102b1370
{
	f.XML_ElementList("Template", m_templates, TXMLPropertyTemplate(m_instance));
}

void TXMLPropertyTemplateContainer::XML_PostSerialize() // FUNCTION: SHH 0x102b1450
{
	TScriptDef* scriptDef = m_instance->GetScriptDef();

	for (int i = 0; i < m_templates.Length(); ++i)
	{
		TXMLPropertyTemplate& t = m_templates[i];
		if (!t.GetParentName().IsEmpty() && t.GetParentName() != t.GetName())
		{
			ASSERTMSG(t.GetParentName() != t.GetName(), TString("Template %s inherits from itself!", t.GetParentName().ToString()));
			for (TScriptDef* parentScript = scriptDef; parentScript; parentScript = parentScript->m_pScriptDefParent)
			{
				const TXMLPropertyTemplate* p = parentScript->GetPropertyTemplateContainer().FindTemplate(t.GetParentName());
				if (p)
				{
					t.SetParent(p);
					break;
				}
			}
		}
	}
}
}
#include <slayer/standard/StdDynArray.hpp>

// FUNCTION: SHH 0x102b1ba0 ??0?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAE@XZ
// FUNCTION: SHH 0x102b1c20 ??1?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAE@XZ
// FUNCTION: SHH 0x102b1d10 ?OnHeapSwitch@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x102b1d50 ?OnHeapReset@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x102b2030 ?At@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBEABQAUTXMLPropertyBase@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b2120 ?At@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEAAUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b2210 ?At@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QBEABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b26e0 ?SetLength@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXHABUTXMLPropertyTemplate@InstanceTemplates@@@Z
// FUNCTION: SHH 0x102b2820 ?Add@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEHABUTXMLPropertyTemplate@InstanceTemplates@@@Z
// FUNCTION: SHH 0x102b2b30 ?Erase@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXPAUTXMLPropertyTemplate@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x102b2ce0 ?SetAllocLength@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXH@Z
// FUNCTION: SHH 0x102b2e40 ?Expand@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@AAEXH@Z
// FUNCTION: SHH 0x102b2ee0 ?MoveToNewBuffer@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@AAEXXZ
// FUNCTION: SHH 0x102b2f60 ??0?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102b30b0 ?Allocate@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@CAPAUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b3400 ?Reset@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXXZ
// FUNCTION: SHH 0x102b34b0 ?Add@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEHABQAUTXMLPropertyBase@InstanceTemplates@@@Z
// FUNCTION: SHH 0x102b3610 ?Erase@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXPAPAUTXMLPropertyBase@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x102b36f0 ??$Add@PBQAUTXMLPropertyBase@InstanceTemplates@@@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXPBQAUTXMLPropertyBase@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x102b3730 ?SetAllocLength@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXH@Z
// FUNCTION: SHH 0x102b38e0 ?Expand@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@AAEXH@Z
// FUNCTION: SHH 0x102b3980 ?MoveToNewBuffer@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@AAEXXZ
// FUNCTION: SHH 0x102b3a30 ?Allocate@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@CAPAPAUTXMLPropertyBase@InstanceTemplates@@H@Z

template TArray<InstanceTemplates::TXMLPropertyBase*>::TArray();
template TArray<InstanceTemplates::TXMLPropertyBase*>::~TArray();
template void TArray<InstanceTemplates::TXMLPropertyBase*>::OnHeapSwitch();
template void TArray<InstanceTemplates::TXMLPropertyBase*>::OnHeapReset();
template InstanceTemplates::TXMLPropertyBase* const& TArray<InstanceTemplates::TXMLPropertyBase*>::At(int)const ;
template InstanceTemplates::TXMLPropertyTemplate& TArray<InstanceTemplates::TXMLPropertyTemplate>::At(int);
template InstanceTemplates::TXMLPropertyTemplate const& TArray<InstanceTemplates::TXMLPropertyTemplate>::At(int)const ;
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::SetLength(int, InstanceTemplates::TXMLPropertyTemplate const&);
template int TArray<InstanceTemplates::TXMLPropertyTemplate>::Add(InstanceTemplates::TXMLPropertyTemplate const&);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Erase(InstanceTemplates::TXMLPropertyTemplate*, InstanceTemplates::TXMLPropertyTemplate*);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::SetAllocLength(int);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Expand(int);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::MoveToNewBuffer();
template TArray<InstanceTemplates::TXMLPropertyBase*>::TArray(TArray<InstanceTemplates::TXMLPropertyBase*> const&);
template InstanceTemplates::TXMLPropertyTemplate* TArray<InstanceTemplates::TXMLPropertyTemplate>::Allocate(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Reset();
template int TArray<InstanceTemplates::TXMLPropertyBase*>::Add(InstanceTemplates::TXMLPropertyBase* const&);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Erase(InstanceTemplates::TXMLPropertyBase**, InstanceTemplates::TXMLPropertyBase**);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Add<InstanceTemplates::TXMLPropertyBase* const*>(InstanceTemplates::TXMLPropertyBase* const*, InstanceTemplates::TXMLPropertyBase* const*);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::SetAllocLength(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Expand(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::MoveToNewBuffer();
template InstanceTemplates::TXMLPropertyBase** TArray<InstanceTemplates::TXMLPropertyBase*>::Allocate(int);
// FUNCTION: SHH 0x102b1ff0 ??_E?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102b3370 ?Add@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXABU1@@Z
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Add(TArray<InstanceTemplates::TXMLPropertyBase*> const&);
// FUNCTION: SHH 0x102b3290 ??4?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEAAU0@ABU0@@Z
template TArray<InstanceTemplates::TXMLPropertyBase*>& TArray<InstanceTemplates::TXMLPropertyBase*>::operator=(TArray<InstanceTemplates::TXMLPropertyBase*> const&);

// FUNCTION: SHH 0x102b1a90 ??1TXMLPropertyTemplate@InstanceTemplates@@QAE@XZ
// FUNCTION: SHH 0x102b2a60 ??0TXMLPropertyTemplate@InstanceTemplates@@QAE@ABU01@@Z
// FUNCTION: SHH 0x102b2c40 ??_GTXMLPropertyTemplate@InstanceTemplates@@QAEPAXI@Z
// FUNCTION: SHH 0x102b3030 ??4TXMLPropertyTemplate@InstanceTemplates@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x102b3100 ??$UninitializedCopy@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00@Z
// FUNCTION: SHH 0x102b31c0 ??$Move@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00@Z
// FUNCTION: SHH 0x102b1e10 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b2300 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b2440 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b2510 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH 0x102b1780 static ValidateName
#include "XMLDataLoader.hpp"
