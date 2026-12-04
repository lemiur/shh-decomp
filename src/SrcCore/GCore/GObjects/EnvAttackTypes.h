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

enum TDamageMode {
	DAMAGEMODE_STEADY = 0,
	DAMAGEMODE_ATTACK = 1,
	DAMAGEMODE_INSTANTKILL = 2,
	DAMAGEMODE_THREAT = 3,
	DAMAGEMODE_INSTANTATTACK = 4
}; // sizeof 0x4

#endif
