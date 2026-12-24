#include "ChunkProperties.h"
#include "Chunk.h"
#include "IObject.h"
#include "StdMathTransform.h"
#include "StdMathMatrix.h"
#include "GPhysicsData.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "TXMLPropertyFormatter.hpp"
#include "IFXHandleManager.h"
#include "GO.h"
#include "InstanceManager.h"
// include: c:\slayer\PC
#include "StdDynArray.hpp"




static const char* RESPONSE_TYPES[] = { "No Collision", "Stick", "Bounce", 0 };
// Defaults to full gravity and a bounciness of 0.25. The collision class and response type are never used.
ChunkSystem::TSharedPhysicsProperties::TSharedPhysicsProperties() // FUNCTION: SHH 0x105050f0
	: m_gravityScale(1.0f), m_frictionFactor(0.25f), m_class(PHYSICS_CLASS_PLAYER), m_responseType(RESP_Bounce)
{}







// Exposes the gravity scale, the bounciness, the collision class and the response type. "Friction Factor" is in
// fact the bounciness.
void ChunkSystem::TSharedPhysicsProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10505140
{
	pScriptDef->Prop_AddFlt("Gravity Scale", m_gravityScale, 0, 0.0f, 1.0f);
	pScriptDef->Prop_AddFlt("Friction Factor", m_frictionFactor, 0, 0.0f, 1.0f)->SetHelpText("Bounciness: 0 = none, 1 = perfect");
	CollisionClass::Prop_Serialize(pScriptDef, m_class);
	pScriptDef->Prop_AddDrp("Response Type", reinterpret_cast<unsigned int&>(m_responseType), 0, RESPONSE_TYPES, 3);
}
// Reads or writes gravity, bounciness and response type (by name); the collision class is not stored.
void ChunkSystem::TSharedPhysicsProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105051e0
{
	f.XML_Attr("GravityScale", m_gravityScale);
	f.XML_Attr("FrictionFactor", m_frictionFactor);



	f.XML_Attr("ResponseType", idsResp);

	if (f.XML_IsReading())
	{
		if (idsResp == TIDStringLiteral("No Collision"))
			m_responseType = RESP_Ignore;
		else if (idsResp == TIDStringLiteral("Stick"))
			m_responseType = RESP_Stop;
		else if (idsResp == TIDStringLiteral("Bounce"))
			m_responseType = RESP_Bounce;
	}
}
// Starts with the default mass.
ChunkSystem::TPhysicsProperties::TPhysicsProperties() // FUNCTION: SHH 0x105054a0
{
	Reset();
}
// Sets the default mass of 10.
void ChunkSystem::TPhysicsProperties::Reset() // FUNCTION: SHH 0x105054c0
{
	m_mass = 10.0f;
}
// Exposes the mass of a chunk.
void ChunkSystem::TPhysicsProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105054e0
{
	pScriptDef->Prop_AddFlt("Mass", m_mass, 0, 0.0f, 1.0e38f);
}
// Reads or writes the mass; a negative value becomes 0 when reading.
void ChunkSystem::TPhysicsProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10505520
{
	f.XML_Attr("Mass", m_mass);
	if (f.XML_IsReading() && m_mass < 0.0)
		m_mass = 0.0f;
}
void ChunkSystem::TChunkEffectProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10505590
{
	pScriptDef->Prop_AddDrpIDStr("FX ID", m_fxId, 0, IFXHandleManager::GetStringTable()->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
	pScriptDef->Prop_AddFlt("Lifetime", m_lifetime, 0, 0.0f, 1.0e38f)->SetHelpText("Time the effect will last. 0 = until the chunk dies");
}

// Preloads the effect. Outside the editor, a missing effect gives a warning and is then left out.
void ChunkSystem::TChunkEffectProperties::PreCache() // FUNCTION: SHH 0x10505620
{
	if (!m_fxId.IsEmpty())
	{
		if (!IFXHandleManager::PreCacheEffect(m_fxId))
		{
			if (!TGO::RunningEditor())
			{
				Warning(WARNING_FXArt, TString((char*)"TChunkEffectTemplate: Could not precache FX '%s'", m_fxId.ToCharPtr()));
				m_fxId = TIDString();
			}
		}
	}
}
// Reads or writes the effect id and how long the effect lasts.
void ChunkSystem::TChunkEffectProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10505770
{
	f.XML_Attr("FX", m_fxId);
	f.XML_Attr("FXLifeTime", m_lifetime);
}











// Defaults to a chunk that lives for 1.2 seconds, fades out in 1.2 seconds, spins, and has no speed of its own.
ChunkSystem::TChunkSetupProperties::TChunkSetupProperties() // FUNCTION: SHH 0x105057b0
	: m_angularVelocity(180.0f), m_angularVelocityDeviation(180.0f), m_speed(0.0f), m_speedDeviation(0.0f), m_lifespan(1.2f), m_lifespanDeviation(0.0f), m_fadeTime(1.2f), m_fadeDeviation(0.0f), m_velocitySource(0), m_chunkFlags(1), bLandBeforeFade(false), bRandomOrientation(false), bAddBlendMode(false), bOverrideColor(false), bAutoVelocity(false), bFrozen(false)
{}
// Has nothing to prepare; always returns true.
bool ChunkSystem::TChunkSetupProperties::Init() // FUNCTION: SHH 0x10505940
{
	return true;
}
// Exposes the lifespan, speed, spin, fade, colour and flags of a chunk, and its two effects.
void ChunkSystem::TChunkSetupProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10505950
{
	pScriptDef->Prop_AddFlt("Lifespan", m_lifespan, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Lifespan Deviation", m_lifespanDeviation, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Speed", m_speed, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Speed Deviation", m_speedDeviation, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Angular Velocity", m_angularVelocity, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Angular Velocity Deviation", m_angularVelocityDeviation, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Fade Time", m_fadeTime, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Fade Time Deviation", m_fadeDeviation, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddInstPtr("Velocity Source", m_velocitySource, 0);
	pScriptDef->Prop_AddClr("Override Color", m_overrideColor, 0);
	pScriptDef->Prop_AddFlg_Begin_("Flags", m_chunkFlags, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlgBit("Land Before Fade?", m_chunkFlags, 0, 1);
	pScriptDef->Prop_AddFlgBit("Random Starting Orientation?", m_chunkFlags, 0, 2);
	pScriptDef->Prop_AddFlgBit("Add Blend Mode?", m_chunkFlags, 0, 4);
	pScriptDef->Prop_AddFlgBit("Override Color?", m_chunkFlags, 0, 8);
	pScriptDef->Prop_AddFlgBit("Auto Velocity?", m_chunkFlags, 0, 0x10);
	pScriptDef->Prop_AddFlg_End();
	pScriptDef->Prop_AddGrp_("Effect properties", m_effectProps, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddGrp_("Collide effect properties", m_collideEffectProps, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;

}
// Gives a new chunk its random speed, spin and lifetime, its flags and its effects. The colour is not used.
void ChunkSystem::TChunkSetupProperties::SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const // FUNCTION: SHH 0x10505cc0
{
	if (!(m_chunkFlags & 0x20))
	{
		if (m_chunkFlags & 2)
		{
			TRotation randomRotation(TGO::RandNormal(), TGO::Rand(360.0f));
			TAxisAngle aa(randomRotation.ToQuat());
			chunk->m_orientation.Set(aa);
		}

		IObject* velSource = m_velocitySource;
		if (source && (m_chunkFlags & 0x10))
			velSource = source;

		if (velSource)
		{
			chunk->m_velocity = (chunk->m_position - velSource->Mtx_GetWorld().rl).Normal() * (m_speed + TGO::RandInRange(-m_speedDeviation, m_speedDeviation));
			chunk->m_velocity += velSource->GetVelocity();
		}
		else if (m_speed > 0.0 || m_speedDeviation > 0.0)
		{
			chunk->m_velocity *= (m_speed + TGO::RandInRange(-m_speedDeviation, m_speedDeviation));
		}

		if (m_angularVelocity > 0.0 || m_angularVelocityDeviation > 0.0)
		{
			TRotation angVel(TGO::RandNormal(), m_angularVelocity + TGO::RandInRange(-m_angularVelocityDeviation, m_angularVelocityDeviation));
			chunk->m_angularVelocity = angVel.axis * (angVel.angle * (float)(3.14159265358979323846 / 180.0));
		}
	}
	else
	{
		chunk->m_velocity.Zero();
		chunk->m_angularVelocity.Zero();
	}

	chunk->m_lifetime = m_lifespan + TGO::RandInRange(-m_lifespanDeviation, m_lifespanDeviation);
	chunk->m_fadeTime = m_fadeTime + TGO::RandInRange(-m_fadeDeviation, m_fadeDeviation);
	chunk->m_flags = m_chunkFlags;
	chunk->m_overrideColor = m_overrideColor;

	if (!m_effectProps.m_fxId.IsEmpty())
		chunk->m_chunkEffect = new TChunkEffect(m_effectProps);

	if (!m_collideEffectProps.m_fxId.IsEmpty())
		chunk->m_collideChunkEffect = new TChunkEffect(m_collideEffectProps);
}
// Preloads the chunk's own effect and its collision effect.
void ChunkSystem::TChunkSetupProperties::PreCache() // FUNCTION: SHH 0x10506580
{
	m_effectProps.PreCache();
	m_collideEffectProps.PreCache();
}
// Reads or writes the settings and flags. Reading only turns flags on, so the defaults stay set.
void ChunkSystem::TChunkSetupProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105065b0
{
	f.XML_Attr("AngularVelocity", m_angularVelocity);
	f.XML_Attr("AngularVelocityDeviation", m_angularVelocityDeviation);
	f.XML_Attr("Speed", m_speed);
	f.XML_Attr("SpeedDeviation", m_speedDeviation);
	f.XML_Attr("LifeTime", m_lifespan);
	f.XML_Attr("LifeTimeDeviation", m_lifespanDeviation);
	f.XML_Attr("FadeTime", m_fadeTime);
	f.XML_Attr("FadeTimeDeviation", m_fadeDeviation);
	f.XML_Element("OverrideColor", m_overrideColor, 0, "id");










	f.XML_Attr("LandBeforeFade?", bLandBeforeFade);
	f.XML_Attr("RandomOrientation?", bRandomOrientation);
	f.XML_Attr("AddBlendMode?", bAddBlendMode);
	f.XML_Attr("OverrideColor?", bOverrideColor);
	f.XML_Attr("AutoVelocity?", bAutoVelocity);
	f.XML_Attr("Frozen?", bFrozen);
	f.XML_Element("chunk:ChunkEffectProperties", m_effectProps, 0, "id");
	f.XML_Element("chunk:ChunkCollideEffectProperties", m_collideEffectProps, 0, "id");

	if (f.XML_IsReading())
	{
		if (bLandBeforeFade)
			m_chunkFlags |= 1;
		if (bRandomOrientation)
			m_chunkFlags |= 2;
		if (bAddBlendMode)
			m_chunkFlags |= 4;
		if (bOverrideColor)
			m_chunkFlags |= 8;
		if (bAutoVelocity)
			m_chunkFlags |= 0x10;
		if (bFrozen)
			m_chunkFlags |= 0x20;
	}
}
// FUNCTION: SHH 0x10506f20 ??$XML_Element@UTChunkEffectProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkEffectProperties@ChunkSystem@@00@Z
// FUNCTION: SHH 0x10507060 ??$XML_Element@UTChunkEffectProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkEffectProperties@ChunkSystem@@11@Z
// FUNCTION: SHH 0x105067f0 static ValidateName
