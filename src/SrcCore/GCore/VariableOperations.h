#ifndef VARIABLEOPERATIONS_H
#define VARIABLEOPERATIONS_H

#include "TProperty.h"
#include "StdIDString.hpp"

struct TTestVariableController;
struct TScriptDef;
struct ICharacter;

struct TTestVariable : public TControllerInterface<unsigned int, TTestVariableController> {
	TTestVariable(); // variableoperations.cpp:314
	~TTestVariable(); // variableoperations.cpp:319
	void Prop_Serialize(TScriptDef* pScriptDef); // variableoperations.cpp:350
	bool DoTest(ICharacter* pOverrideSubject); // variableoperations.cpp:467
	void UpdateProps(); // variableoperations.cpp:376
protected:
	TIDString m_varName; /* +0x008 */
}; // sizeof 0x14

#endif
