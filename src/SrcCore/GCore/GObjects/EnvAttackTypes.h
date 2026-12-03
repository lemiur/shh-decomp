#ifndef ENVATTACKTYPES_H
#define ENVATTACKTYPES_H

struct TScriptDef;

struct TEnvironmentalAttackProperty
{
	static const char* GetEnvAttackTypeName(unsigned int nType);
	TEnvironmentalAttackProperty() : m_nType(0) {}
	void Prop_Serialize(TScriptDef* pDef);
	unsigned int m_nType;
};

#endif
