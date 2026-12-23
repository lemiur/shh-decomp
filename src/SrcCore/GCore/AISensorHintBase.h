#ifndef AISENSORHINTBASE_H
#define AISENSORHINTBASE_H
#include "VariableOperationNames.h"
#include "AISensorBase.h"
#include "StdDynArray.h"
#include "IInstancePtr.hpp"

template <class T> struct IInstancePtr;
struct IAIHint;
struct TAISensorHintBase;
struct TAIHintValidatorStruct
{
	TAI* pAI;
	bool (*validatorCallback)(TAI*, TAISensorHintBase*, IAIHint*);
	TAISensorHintBase* pSensor;
};
struct TAI;
struct TAISensorHintBase : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorHintBase(); // aisensorhintbase.cpp:39
	virtual ~TAISensorHintBase(); // override, aisensorhintbase.cpp:44
	virtual void Load(); // override, aisensorhintbase.cpp:57
	virtual void Save(); // override, aisensorhintbase.cpp:62
	virtual bool UpdateSensor(); // override, aisensorhintbase.cpp:75
protected:
	virtual void CreateHintMemories(TArray<IInstancePtr<IAIHint> >& dValidNodes); // vtbl slot 10, aisensorhintbase.cpp:154
	virtual bool SetupValidator(TAIHintValidatorStruct& validator); // vtbl slot 11, aisensorhintbase.cpp:120
	static bool HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint); // aisensorhintbase.cpp:129
	unsigned int m_nKnownNodes; /* +0x020 */
	TArray<IInstancePtr<IAIHint> > m_dHints; /* +0x024 */
}; // sizeof 0x48

#endif
