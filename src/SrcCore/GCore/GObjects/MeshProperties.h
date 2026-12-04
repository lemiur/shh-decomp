#ifndef MESHPROPERTIES_H
#define MESHPROPERTIES_H

#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdRTTI.h"

struct TXMLPropertyFormatter;
struct TScriptDef;
namespace mesh
{
struct TPropertyList;
struct TPropertiesBase {
	TPropertiesBase(); // meshproperties.cpp:286
	void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:290
	void Prop_Serialize(TScriptDef* scriptDef); // meshproperties.cpp:295
	TString m_path; /* +0x000 */
}; // sizeof 0x4

struct TPropertiesBaseContainer : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TPropertiesBaseContainer, TRTTI)
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	static const char* XML_GetName() { return "Base"; }
	TPropertiesBaseContainer() : m_parent(0) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:299
	virtual void Prop_Serialize(TScriptDef* scriptDef); // meshproperties.cpp:306
	void Inherit(); // meshproperties.h:131
	virtual void Copy(mesh::TPropertiesBaseContainer* container); // meshproperties.h:138
	mesh::TPropertiesBase m_props; /* +0x004 */
	mesh::TPropertiesBaseContainer* m_parent; /* +0x008 */
	TString m_name; /* +0x00C */
	TString m_inherits; /* +0x010 */
}; // sizeof 0x14

struct TPropertyList {
	void PostSerialize(); // meshproperties.cpp:318
	void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:313
	TArray<mesh::TPropertiesBaseContainer *> m_propList; /* +0x000 */
}; // sizeof 0x20
}

#endif
