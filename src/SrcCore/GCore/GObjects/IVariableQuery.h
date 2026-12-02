#ifndef IVARIABLEQUERY_H
#define IVARIABLEQUERY_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdString.h"

struct IVariableQuery : public IEntity
{
	INSTANCE_DECLARE(IVariableQuery, IEntity, true) // FUNCTION: SHH 0x10851a20 // FUNCTION: SHH 0x10851a50 // FUNCTION: SHH 0x10851ae0 // FUNCTION: SHH 0x10851b10 // FUNCTION: SHH 0x10851b30

	struct TVariableQuery
	{
	protected:
		IVariableQuery* m_pOwner;
		int m_VariableQueryType;
		int m_OperationType;
		int m_VariableType;
		bool m_BoolConstant;
		int m_IntConstant;
		float m_FloatConstant;
		float m_FloatConstant2;
		TString m_Variable1;
		TString m_Variable2;
		TIDString m_Variable1ID;
		TIDString m_Variable2ID;
		TString m_OperationTypeString;
		TArray<TString> m_dVariable2Array;
		TArray<TString> m_dOperationArray;
		TArray<IInstancePtr<IObject> > m_dTriggerListOnTrue;
		TArray<IInstancePtr<IObject> > m_dTriggerListOnFalse;

	public:
		TVariableQuery();
		~TVariableQuery();
		void SlayEd_QueryDrawInfo(IVariableQuery* pVariableQuery, TArray<TInstRenderData*>& dList);
		void Prop_Serialize(TScriptDef* pScriptDef);
		void Init(IVariableQuery* pOwner);
		void Trigger();
		void Prop_Serialize_SetToConstant(TScriptDef* pScriptDef);
		void Prop_Serialize_SetToVariable(TScriptDef* pScriptDef);
		void Prop_Serialize_TestAgainstConstant(TScriptDef* pScriptDef);
		void Prop_Serialize_TestAgainstVariable(TScriptDef* pScriptDef);
		void Prop_Serialize_MathWithConstant(TScriptDef* pScriptDef);
		void Prop_Serialize_MathWithVariable(TScriptDef* pScriptDef);
		void Prop_Serialize_Random(TScriptDef* pScriptDef);
		bool GetBoolConstant() const { return m_BoolConstant; }
		int GetIntConstant() const { return m_IntConstant; }
		float GetFloatConstant() const { return m_FloatConstant; }
		float GetFloatConstant2() const { return m_FloatConstant2; }
	};

protected:
	static TArray<TString> s_dVariable1Array;
	TArray<TVariableQuery> m_dQueries;

public:
	IVariableQuery();
	virtual ~IVariableQuery();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
};

extern const char* g_QueryTypeString[];

#endif
