#ifndef MESHPROPERTIES_H
#define MESHPROPERTIES_H

#include "../../../Slayer/Standard/StdString.h"

struct TXMLPropertyFormatter;
struct TScriptDef;
namespace mesh
{
struct TPropertiesBaseContainer;
struct TPropertyList;
struct TPropertiesBase {
	TPropertiesBase(); // meshproperties.cpp:286
	void XML_Serialize(TXMLPropertyFormatter& f); // meshproperties.cpp:290
	void Prop_Serialize(TScriptDef* scriptDef); // meshproperties.cpp:295
	TString m_path; /* +0x000 */
}; // sizeof 0x4
}

#endif
