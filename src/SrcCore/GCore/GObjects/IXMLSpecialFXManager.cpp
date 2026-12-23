#include "RenderAPI.h"
#include "XMLHeader.h"
#include "XMLSpecialFXObjects.h"









#include "IXMLSpecialFXManager.h"
#include "InstanceManager.h"
#include "ILevelProperties.h"
#include "TInstRenderData.h"
#include "XMLSpecialFXManager.h"


INSTANCE_IMPLEMENT(IXMLSpecialFXTrigger, IEntity) // FUNCTION: SHH 0x1073c530 // FUNCTION: SHH 0x1073c540 // FUNCTION: SHH 0x1073c550 // FUNCTION: SHH 0x1073c560 // FUNCTION: SHH 0x1073c570


// Lets the editor pick up to four special effects from the list of the level's effects XML file.
void IXMLSpecialFXTrigger::Prop_Serialize() // FUNCTION: SHH 0x1073c5b0
{
	Parent::Prop_Serialize();

	TArray<TString>& effectsList = ILevelProperties::GetXMLEffectsList();

	if (effectsList.Length() == 0)
	{
		effectsList.Add(TString("No XML file specified yet"));
	}

	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 1", m_xmlEffectName[0], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 2", m_xmlEffectName[1], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 3", m_xmlEffectName[2], 0, effectsList);
	GetClassScriptDef()->Prop_AddDynDrpStr("SpecialFX Name 4", m_xmlEffectName[3], 0, effectsList);
}

// Pushes each chosen effect, stored as "type:name", onto the special effects manager's default channel (2).
void IXMLSpecialFXTrigger::Trigger() // FUNCTION: SHH 0x1073c6f0
{
	Parent::Trigger();
	for (int i = 0; i < 4; i++)
	{
		if (m_xmlEffectName[i].Length())
		{
			int colonPos = m_xmlEffectName[i].InStr(":");
			if (colonPos == -1)
				continue;
			char buf[256];
			StrCpy(buf, *m_xmlEffectName[i]);
			buf[colonPos] = '\0';
			static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect(buf, &buf[colonPos + 1], 2);
		}
	}
}





// Returns the type of each chosen effect to the global setting. This clears the whole effect type, not only the
// effect that this trigger started.
void IXMLSpecialFXTrigger::UnTrigger() // FUNCTION: SHH 0x1073c810
{
	Parent::UnTrigger();
	for (int i = 0; i < 4; i++)
	{
		if (m_xmlEffectName[i].Length())
		{
			int colonPos = m_xmlEffectName[i].InStr(":");
			if (colonPos == -1)
				continue;
			char buf[256];
			StrCpy(buf, *m_xmlEffectName[i]);
			buf[colonPos] = '\0';
			static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ResetTriggerableEffect(buf, false);
		}
	}
}







// Draws the trigger as a "Glow" sprite in the editor.
void IXMLSpecialFXTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& list) // FUNCTION: SHH 0x1073c930
{
	list.Add(new TInstRenderDataSprite("Glow", 32.0f));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1073d030 ??_G?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1073d080 ??_GIXMLSpecialFXTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x1073cb80 ?CreateInstance@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1073cd00 ?GetTypeInfo@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1073cd30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIXMLSpecialFXTrigger@@@@MAEPAUIInstance@@XZ
