#ifndef INSTANCEPROPERTIES_H
#define INSTANCEPROPERTIES_H

#include "../../../Slayer/Standard/StdDynArray.hpp"

struct IInstance;
struct TIDString;
struct TXMLPropertyFormatter;
namespace InstanceTemplates
{
struct TXMLPropertyTemplate;
struct TXMLPropertyTemplateContainer {
	TXMLPropertyTemplateContainer(); // instanceproperties.h:100
	void SetInstance(IInstance* inst); // instanceproperties.h:101
	const InstanceTemplates::TXMLPropertyTemplate* FindTemplate(const TIDString& name) const; // instanceproperties.h:103
	void SetDefaults(void* const dataPtr, void* const defaultPtr) const; // instanceproperties.cpp:46
	void XML_Serialize(TXMLPropertyFormatter& f); // instanceproperties.cpp:52
	void XML_PostSerialize(); // instanceproperties.cpp:57
	IInstance* m_instance; /* +0x000 */
	TArray<InstanceTemplates::TXMLPropertyTemplate> m_templates; /* +0x004 */
}; // sizeof 0x24
}

#endif
