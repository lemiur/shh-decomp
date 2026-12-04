#ifndef CHUNKPROPERTIES_H
#define CHUNKPROPERTIES_H
// home: c:\slayer\main\srccore\gcore\gobjects\chunkproperties.h
#include "StdColor.h"
#include "StdIDString.hpp"
#include "../IInstancePtr.hpp"

struct IObject;
struct TScriptDef;
struct TXMLPropertyFormatter;
namespace ChunkSystem { struct TChunk; }

namespace ChunkSystem
{

enum TPhysicsResponseType
{
	RESP_Ignore = 0,
	RESP_Stop = 1,
	RESP_Bounce = 2,
};

struct TPhysicsProperties
{
	TPhysicsProperties(); // chunkproperties.cpp:61
	void Reset(); // chunkproperties.cpp:66
	void Prop_Serialize(TScriptDef* pScriptDef); // chunkproperties.cpp:71
	float m_mass;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunkproperties.cpp:76
};

struct TSharedPhysicsProperties
{
	TSharedPhysicsProperties(); // chunkproperties.cpp:21
	void Prop_Serialize(TScriptDef* pScriptDef); // chunkproperties.cpp:33
	float m_gravityScale;
	float m_frictionFactor;
	unsigned int m_class;
	ChunkSystem::TPhysicsResponseType m_responseType;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunkproperties.cpp:41
	TIDString idsResp;
};

struct TChunkEffectProperties
{
	TChunkEffectProperties() : m_lifetime(0.0f) {} // chunkproperties.h:50
	void PreCache(); // chunkproperties.cpp:89
	void Prop_Serialize(TScriptDef* pScriptDef); // chunkproperties.cpp:83
	TIDString m_fxId;
	float m_lifetime;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunkproperties.cpp:104
};

struct TChunkSetupProperties
{
	TChunkSetupProperties(); // chunkproperties.cpp:121
	virtual void PreCache(); // vtbl slot 0, chunkproperties.cpp:208
	virtual bool Init(); // vtbl slot 1, chunkproperties.cpp:125
	void Prop_Serialize(TScriptDef* pScriptDef); // chunkproperties.cpp:130
	void SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const; // chunkproperties.cpp:154
	float m_angularVelocity;
	float m_angularVelocityDeviation;
	float m_speed;
	float m_speedDeviation;
	float m_lifespan;
	float m_lifespanDeviation;
	float m_fadeTime;
	float m_fadeDeviation;
	TRGB m_overrideColor;
	IInstancePtr<IObject> m_velocitySource;
	unsigned int m_chunkFlags;
	ChunkSystem::TChunkEffectProperties m_effectProps;
	ChunkSystem::TChunkEffectProperties m_collideEffectProps;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunkproperties.cpp:214
	bool bLandBeforeFade;
	bool bRandomOrientation;
	bool bAddBlendMode;
	bool bOverrideColor;
	bool bAutoVelocity;
	bool bFrozen;
};

}

#endif
