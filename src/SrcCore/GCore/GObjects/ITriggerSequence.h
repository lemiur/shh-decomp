#ifndef ITRIGGERSEQUENCE_H
#define ITRIGGERSEQUENCE_H

#include "StdString.h"
#include "TProperty.h"

struct TScriptDef;
struct TSequenceControllerItem;

























struct TSequenceController : public TControllerInterface<unsigned int, TSequenceControllerItem>
{
	TSequenceController() { m_nTrait = 0; m_LimitToSpecificCharacter.Set(""); m_LimitToSpecificAnimations.Set(""); }

	void LimitToSpecificCharacter(const char* pszCharName) { m_LimitToSpecificCharacter.Set(pszCharName); }
	void LimitToSpecificAnimations(const char* pszAnimName) { m_LimitToSpecificAnimations.Set(pszAnimName); }
	void Prop_SerializeSequenceController(TScriptDef* pScriptDef, const char* pszPropName, const char* pszHidden);
	void Serialize();
	void Update();
	TString GetSequence();

	TString m_stringName;
	TString m_LimitToSpecificCharacter;
	TString m_LimitToSpecificAnimations;
};

#endif
