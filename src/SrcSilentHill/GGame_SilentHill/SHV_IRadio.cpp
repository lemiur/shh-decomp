#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_IRadio.h"
#include "InstanceManager.h"
#include "GO.h"
#include "SHV_IType.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "StdSimple.h"
#include "StdMathInclude.h"
#include "StdTimer.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
// Names for the radio proximity and volume constants are inferred from their use.
static const float RADIO_POLL_INTERVAL = 0.25f;
enum { RADIO_RADIUS = 1200, RADIO_HEIGHT = 72 };
#define RADIO_MIN_VOLUME 0.05f
#define RADIO_FADE_IN_RATE 4.0f
#define RADIO_FADE_OUT_RATE 2.0f
#define RADIO_MIN_DECIBELS -28.0f




















INSTANCE_IMPLEMENT(ISilentHillRadioControl, IEntity) // FUNCTION: SHH 0x10dd75c0 // FUNCTION: SHH 0x10dd75d0 // FUNCTION: SHH 0x10dd75e0 // FUNCTION: SHH 0x10dd75f0 // FUNCTION: SHH 0x10dd7600
// Starts without any state of its own.
ISilentHillRadioControl::ISilentHillRadioControl() // FUNCTION: SHH 0x10dd7640
{

}
// Sets up the base entity and returns whether that worked.
bool ISilentHillRadioControl::Init() // FUNCTION: SHH 0x10dd7660
{
	if (!Parent::Init())
		return false;

	return true;
}
// Unghosts the object, so that the player's radio reacts to it as it does to a monster.
void ISilentHillRadioControl::Trigger() // FUNCTION: SHH 0x10dd7680
{
	Parent::Trigger();
	UnGhost();
}
// Unghosts the object as well, so untriggering does not silence the radio.
void ISilentHillRadioControl::UnTrigger() // FUNCTION: SHH 0x10dd76b0
{
	Parent::UnTrigger();
	UnGhost();
}




INSTANCE_IMPLEMENT(ISilentHillRadio, IEntity) // FUNCTION: SHH 0x10dd76e0 // FUNCTION: SHH 0x10dd76f0 // FUNCTION: SHH 0x10dd7700 // FUNCTION: SHH 0x10dd7710 // FUNCTION: SHH 0x10dd7720
// GLOBAL: SHH 0x118f9998
float ISilentHillRadio::s_globalRadioVolume = 0.9f;
// GLOBAL: SHH 0x118f999c
bool ISilentHillRadio::s_bToggledOn = true;
ISilentHillRadio::ISilentHillRadio() : m_countdownUntilNextPoll(0.25f), m_currentVolume(0.0f), m_bInitialized(false) // FUNCTION: SHH 0x10dd7760
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_SINGLETON;
}
// Nothing to release beyond the members.
ISilentHillRadio::~ISilentHillRadio() // FUNCTION: SHH 0x10dd7800
{

}








// Prepares the looping radio static as a sound without a position. Does this only once, even if called again.
bool ISilentHillRadio::Init() // FUNCTION: SHH 0x10dd7860
{
	if (!Parent::Init())
		return false;

	if (m_bInitialized)
		return true;

	m_radioSound.Set3D(false);
	m_radioSound.Init("static_lp");
	m_bInitialized = true;

	return true;

}
// Every quarter second, fades the static towards the level set by nearby monsters. Silent if switched off.
void ISilentHillRadio::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10dd7910
{
	TScopeTimer timer(__FILE__, __LINE__, "ISilentHillRadio");

	Parent::Tick(params);

	if (m_countdownUntilNextPoll > 0.0f)
	{

		m_countdownUntilNextPoll -= params.elapsed;
		return;
	}
	if (!CheckRadioVariable() || !s_bToggledOn)
	{
		if (m_radioSound.IsPlaying())
			m_radioSound.Stop();

		return;
	}



	m_countdownUntilNextPoll = RADIO_POLL_INTERVAL;

	TArray<IInstancePtr<IObject> > dNightmareCharacterList;
	GetNearbyNightmareCharacterList(dNightmareCharacterList);
	GetNearbyRadioControlList(dNightmareCharacterList);
	float volume = GetVolumeIntensity(dNightmareCharacterList);

	if (volume > m_currentVolume)
		m_currentVolume = MMin(volume, m_currentVolume + params.elapsed * RADIO_FADE_IN_RATE);
	else if (volume < m_currentVolume)
		m_currentVolume = MMax(volume, m_currentVolume - params.elapsed * RADIO_FADE_OUT_RATE);

	if (m_currentVolume < RADIO_MIN_VOLUME && m_radioSound.IsPlaying())
		m_radioSound.Stop();
	else if (!m_radioSound.IsPlaying() && m_currentVolume > RADIO_MIN_VOLUME)
		m_radioSound.Play();



	const float volumeDB = (1.0f - m_currentVolume) * RADIO_MIN_DECIBELS;
	TSoundAPI::GetSingleton()->SetSoundRPC(m_radioSound.GetSoundHandle(), "static_volume", volumeDB);
}
// Returns the game variable RadioEnabled, or false with a warning if it is not defined.
bool ISilentHillRadio::CheckRadioVariable() const // FUNCTION: SHH 0x10dd7c60
{
	TVariableDefinition variableDef;

	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("RadioEnabled"), variableDef))
	{
		Warning(WARNING_LevelDesign, TString("The radio enabled variable '%s' was not found in the Variables.xml file.", TIDStringLiteral("RadioEnabled").ToCharPtr()));
		return false;
	}

	return variableDef.m_bValue;
}

// Adds the living monsters near the player to the list: within 1200 units and a height of 72.
void ISilentHillRadio::GetNearbyNightmareCharacterList(TArray<IInstancePtr<IObject> >& dNightmareCharacterList) const // FUNCTION: SHH 0x10dd7e20
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return;

	TArray<IObject*> dObjectList;
	TProximity proximity(pPlayer->Mtx_GetPosition(), RADIO_RADIUS, RADIO_HEIGHT);
	TGO::List_GetNearObject(dObjectList, proximity, INightmareCharacter::GetClassScriptDef(), true, -1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		IObject* pObject = dObjectList.At(i);

		if (pObject->m_health.isDead || pObject->m_health.current <= 0.0f)
			continue;

		dNightmareCharacterList.Add(pObject);
	}
}
// Adds the radio control objects near the player to the list. Ghosted ones are left out.
void ISilentHillRadio::GetNearbyRadioControlList(TArray<IInstancePtr<IObject> >& dRadioControlList) const // FUNCTION: SHH 0x10dd7fd0
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return;

	TArray<IObject*> dObjectList;
	TProximity proximity(pPlayer->Mtx_GetPosition(), RADIO_RADIUS, RADIO_HEIGHT);
	TGO::List_GetNearObject(dObjectList, proximity, ISilentHillRadioControl::GetClassScriptDef(), true, -1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		IObject* pObject = dObjectList.At(i);
		dRadioControlList.Add(pObject);
	}
}
// Returns the loudness of the static, 0 to the global radio volume. Closer and more objects make it louder.
float ISilentHillRadio::GetVolumeIntensity(const TArray<IInstancePtr<IObject> >& dMonsterList) const // FUNCTION: SHH 0x10dd8150
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return 0.0f;

	float volume = 0.0f;

	for (int i = 0; i < dMonsterList.Length(); ++i)
	{
		float distance = (pPlayer->Mtx_GetPosition() - dMonsterList.At(i)->Mtx_GetPosition()).Length();
		float intensity = 1.0f - distance / RADIO_RADIUS + RADIO_MIN_VOLUME;

		volume += intensity;
	}


	volume = MathMin(MathMax(volume, 0.0f), 1.0f) * s_globalRadioVolume;

	return volume;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd8730 ??_EISilentHillRadioControl@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8890 ??_GISilentHillRadio@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8c20 ??_E?$TScriptDefTemplate@UISilentHillRadioControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd8fc0 ??_E?$TScriptDefTemplate@UISilentHillRadio@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dd88d0
// FUNCTION: SHH 0x10dd8a50
// FUNCTION: SHH 0x10dd8a80
// FUNCTION: SHH 0x10dd8c70
// FUNCTION: SHH 0x10dd8df0
// FUNCTION: SHH 0x10dd8e20
