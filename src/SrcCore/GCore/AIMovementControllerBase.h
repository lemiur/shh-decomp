#ifndef AIMOVEMENTCONTROLLERBASE_H
#define AIMOVEMENTCONTROLLERBASE_H
#include "AIDebug.h"
#include "AIXML.h"
#include "StdDynArray.h"
#include "AIDebug.h"
struct TXMLPropertyFormatter;
struct TMovementControllerEntry : public TXMLCustomFieldContainer
{
	TMovementControllerEntry() : m_eController(MOVEMENTCONTROLLER_INVALID), m_eBehavior(CONTROLLERBEHAVIOR_INVALID), m_nBypassWeight(0) {} // FUNCTION: SHH 0x1069ec60
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	EAIMovementController m_eController;
	EAIMovementControllerBehavior m_eBehavior;
	int m_nBypassWeight;
	TString controllerName;
	TString controllerBehavior;
};
struct TMovementControllerEntryList {
	// vfptr /* +0x000 */, 1-slot vtable
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aimovementcontrollerbase.cpp:69
	TArray<TMovementControllerEntry> m_dEntries; /* +0x004 */
}; // sizeof 0x24

struct TAI;
struct TAIMovement;

struct TAIMovement;
struct TAIMovementControllerBase : public TAIObjectBase
{
	TAIMovementControllerBase();
	virtual ~TAIMovementControllerBase();

	TMovementControllerEntry& GetXmlData() { return m_xmlData; }
	EAIMovementControllerBehavior GetBehavior();
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed) = 0;
	virtual void NotifyBypassed();
	TMovementControllerEntry& GetXmlData() { return m_xmlData; }
	EAIMovementControllerBehavior GetBehavior() { return m_eControllerBehavior; }
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed) = 0;
	virtual void NotifyBypassed() {}

protected:
	EAIMovementControllerBehavior m_eControllerBehavior;
	TAI* m_pAI;
	TAIMovement* m_pMovement;
	TMovementControllerEntry m_xmlData;

public:
	EAIMovementController m_eController;
};

#endif
