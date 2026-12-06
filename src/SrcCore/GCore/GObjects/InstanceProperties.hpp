#ifndef INSTANCEPROPERTIES_HPP
#define INSTANCEPROPERTIES_HPP

#include "InstanceProperties.h"
#include "InstanceManager.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "TXMLPropertyFormatter.hpp"
template <class T> inline void InstanceTemplates::TXMLPropertyTemplate::AddProp(const char* name, T& data) {
	ASSERT(m_formatter);
	if (m_formatter->XML_ChildValueExists(name))
	{
		TXMLPropertyBase* link = new TXMLPropertyChildValue<T>(name, IInstance::GetClassScriptDef()->Prop_GetOffset(&data));
		link->XML_Serialize(*m_formatter);
		m_props.Add(link);
	}
}

#endif
