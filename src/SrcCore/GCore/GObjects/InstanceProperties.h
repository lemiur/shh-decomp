#ifndef INSTANCEPROPERTIES_H
#define INSTANCEPROPERTIES_H

#include "../../../Slayer/Standard/StdDynArray.hpp"
#include "../../../Slayer/Standard/StdIDString.hpp"

struct IInstance;
struct TIDString;
struct TProperty;
struct TXMLPropertyFormatter;
namespace InstanceTemplates
{
struct TXMLPropertyBase;
struct TXMLPropertyTemplate {
	TXMLPropertyTemplate(IInstance* inst); // instanceproperties.h:66
	void XML_Serialize(TXMLPropertyFormatter& f); // instanceproperties.cpp:11
	void SetData(void* const dataPtr) const; // instanceproperties.cpp:20
	void SetDefault(void* const dataPtr, void* const defaultPtr) const; // instanceproperties.cpp:28
	bool IsDefaultProperty(const TProperty* prop, void* const dataPtr) const; // instanceproperties.cpp:36
	TXMLPropertyFormatter& GetFormattter(); // instanceproperties.h:79
	const TIDString& GetName() const; // instanceproperties.h:81
	const TIDString& GetParentName() const; // instanceproperties.h:82
	void SetParent(const InstanceTemplates::TXMLPropertyTemplate* parent); // instanceproperties.h:84
	IInstance* GetInstance() const; // instanceproperties.h:85
private:
	IInstance* m_instance; /* +0x000 */
	TIDString m_name; /* +0x004 */
	TIDString m_inherits; /* +0x010 */
	const InstanceTemplates::TXMLPropertyTemplate* m_parent; /* +0x01C */
	TArray<InstanceTemplates::TXMLPropertyBase *> m_props; /* +0x020 */
	static TXMLPropertyFormatter* m_formatter;
}; // sizeof 0x40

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
