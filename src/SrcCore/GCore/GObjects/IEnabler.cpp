#include "IEnabler.h"
#include "InstanceManager.h"
#include "../../../Slayer/Standard/StdArchive.h"





INSTANCE_IMPLEMENT(IEnabler, IEntity) // FUNCTION: SHH 0x104d8890 // FUNCTION: SHH 0x104d88a0 // FUNCTION: SHH 0x104d88b0 // FUNCTION: SHH 0x104d88c0 // FUNCTION: SHH 0x104d88d0
IEnabler::IEnabler() : m_triggerObject(0), m_startEnabled(false), m_triggerToggles(false) // FUNCTION: SHH 0x104d8910
{
	managerFlags |= MANAGERFLAG_UNK80;
}

bool IEnabler::Init() // FUNCTION: SHH 0x104d89b0
{
	m_enabled = m_startEnabled;
	return Parent::Init();
}

void IEnabler::Prop_Serialize() // STUB: SHH 0x104d89e0 (frame 0x48 short: retail reserves the locals of the TArray inlines that VC8 declines to expand; needs their bodies in StdDynArray.hpp)
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Initially Enabled?", m_startEnabled, 0)->SetHelpText("If it is initially enabled, then being triggered will switch it to disabled");
	GetClassScriptDef()->Prop_AddBool("Trigger Toggles State", m_triggerToggles, 0)->SetHelpText("Set true and trigger events will toggle enabler from on to off or off to on.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger Object", m_triggerObject, 0)->SetHelpText("Trigger sent when enabler is activated.");
}

bool IEnabler::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x104d8a80
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_enabled;

	if (aArchive.IsReading())

		m_startEnabled = m_enabled;


	return aArchive.errorMessage == 0;
}

void IEnabler::RegisterListener(IObject* listener) // FUNCTION: SHH 0x104d8af0
{
	ASSERTMSG(listener, "NULL listener supplied to IEnabler!");
	ASSERTMSG(listener->spawnCategory == SPAWNCATEGORY_STATIC, TErrorString("Listener (%s_%d) supplied to IEnabler is not a static instance!", listener->GetScriptName(), listener->GetID()));
	m_listeners.Add(listener);
}

void IEnabler::SetEnabled(bool enabled) // FUNCTION: SHH 0x104d8c60
{

	m_enabled = enabled;
	if (m_triggerObject) SendTrigger(m_triggerObject, !m_enabled);
}

void IEnabler::Trigger() // FUNCTION: SHH 0x104d8cd0
{
	Parent::Trigger();
	SetEnabled(m_triggerToggles ? !m_enabled : true);
}

void IEnabler::UnTrigger() // FUNCTION: SHH 0x104d8d20
{
	Parent::UnTrigger();
	SetEnabled(false);
}


// STUB: SHH 0x104d8d40 ?GetDebugWatchInfo@IEnabler (lines 70-84): needs the inline TColor(a, r, g, b) constructor and the PC TColor layout (b, g, r, a)















// STUB: SHH 0x104d8e90 ?SlayEd_QueryDrawInfo@IEnabler (PC only): needs the inline TRGB(float, float, float) constructor


// Compiler-generated in this object:
// STUB: SHH 0x104d93f0 ??_GIEnabler@@UAEPAXI@Z (frame 0x1c short, as Prop_Serialize: the ~TArray inline body)
// FUNCTION: SHH 0x104d97d0 ??_E?$TScriptDefTemplate@UIEnabler@@@@UAEPAXI@Z
