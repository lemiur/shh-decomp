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
	RTTI_DECLARE_NO_ID(TPropertiesBaseContainer, TRTTI) // FUNCTION: SHH 0x10308ed0 // FUNCTION: SHH 0x10308f00 // FUNCTION: SHH 0x10308fa0 // FUNCTION: SHH 0x10308fd0
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10308ff0
	static const char* XML_GetName() { return "MeshInfo"; }
	TPropertiesBaseContainer() : m_parent(0) {} // FUNCTION: SHH 0x10308e30
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:299
	virtual void Prop_Serialize(TScriptDef* scriptDef); // meshproperties.cpp:306
	void Inherit() { if (m_parent) { m_parent->Inherit(); Copy(m_parent); } } // FUNCTION: SHH 0x103089e0
	virtual void Copy(mesh::TPropertiesBaseContainer* container) { m_props = container->m_props; } // FUNCTION: SHH 0x10309010
	mesh::TPropertiesBase m_props; /* +0x004 */
	mesh::TPropertiesBaseContainer* m_parent; /* +0x008 */
	TString m_name; /* +0x00C */
	TString m_inherits; /* +0x010 */
}; // sizeof 0x14

struct TPropertyController {
	mesh::TPropertiesBaseContainer* operator()(TXMLPropertyFormatter& f, const char* name) const; // meshproperties.cpp:279
}; // sizeof 0x1

struct TPropertyList {
	void PostSerialize(); // meshproperties.cpp:318
	void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:313
	TArray<mesh::TPropertiesBaseContainer *> m_propList; /* +0x000 */
}; // sizeof 0x20
}

struct TTextReader;
struct TQuat;
struct TResourceManager;
struct TGEntityProperties;

struct TGPropertyReader : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TGPropertyReader, TRTTI)
	virtual void Init(TResourceManager*); // vtbl slot 5
	virtual void Term(TResourceManager*); // vtbl slot 6
	virtual bool LoadPropertiesTable(TResourceManager*, TString&); // vtbl slot 7
	virtual bool ReadPropertiesTable(const TString&, TGEntityProperties*); // vtbl slot 8
protected:
	bool L_Read(TTextReader& reader, unsigned int& stringIndex, const char* pCompare); // meshproperties.cpp:155
	bool L_Get(TTextReader& reader, unsigned int& stringIndex, const char* pCompare); // meshproperties.cpp:169
	float L_ReadFloat(TTextReader& reader, unsigned int& stringIndex); // meshproperties.cpp:182
	bool L_ToFloat(float& out, const char* pString); // meshproperties.cpp:146
	TQuat L_ReadQuat(TTextReader& reader, unsigned int& stringIndex); // meshproperties.cpp:195
	TQuat L_ReadSlayerQuat(TTextReader& reader, unsigned int& stringIndex); // meshproperties.cpp:212
	bool L_ReadBool(TTextReader& reader, unsigned int& stringIndex); // meshproperties.cpp:237
	TString L_ReadString(TTextReader& reader, unsigned int& stringIndex); // meshproperties.cpp:227
}; // sizeof 0x4

#endif
