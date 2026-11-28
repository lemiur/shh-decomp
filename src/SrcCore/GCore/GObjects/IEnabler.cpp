#include "IEnabler.h"
#include "InstanceManager.h"
#include "../../../Slayer/Standard/StdArchive.h"
#include "GWatchState.h"
#include "TInstRenderData.h"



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

void IEnabler::Prop_Serialize() // STUB: SHH 0x104d89e0 (frame 0x18 short: retail reserves the locals of the TArray inlines VC8 declines; matches once StdDynArray.inl is included and TArray::End/Add are as in the lane report)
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


bool IEnabler::GetDebugWatchInfo(TArray<TWatchText>& list, unsigned int mode, TVector& worldOrigin) // STUB: SHH 0x104d8d40 (matches once TColor() is an inline empty constructor in StdColor.h)
{

	bool bRetVal = Parent::GetDebugWatchInfo(list, mode, worldOrigin);
	switch (mode)
	{

	case WATCHMODE_UNK12:
		list.Add(TWatchText(TString("%s: %s", m_instanceName.ToCharPtr(), m_enabled ? "on" : "off"), m_enabled ? TColor(255, 0, 255, 0) : TColor(255, 255, 0, 0)));
		bRetVal = true;
		break;
	}

	return bRetVal;
}

// PC only (the editor build).
void IEnabler::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104d8e90 (frame 0x18 short: the TInstRenderDataLink constructor is an inline at tinstrenderdata.h:526 that VC8 declines; writing it needs TVector::Set or Zero)
{
	dList.Add(new TInstRenderDataLink(m_triggerObject, this, TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	dList.Add(new TInstRenderDataSprite("Enabler", 32.0f));

	Parent::SlayEd_QueryDrawInfo(dList);
}


// Compiler-generated in this object:
// STUB: SHH 0x104d93f0 ??_GIEnabler@@UAEPAXI@Z (frame 4 short: the ~TArray inline's locals; matches with the StdDynArray.inl change in the lane report)
// FUNCTION: SHH 0x104d97d0 ??_E?$TScriptDefTemplate@UIEnabler@@@@UAEPAXI@Z
