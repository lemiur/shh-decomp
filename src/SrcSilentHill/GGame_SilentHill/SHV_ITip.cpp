#include "RenderAPI.h"
#include "SHV_ITip.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "GO.h"
#include "../../SrcCore/GCore/TFontManager.h"
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "InstanceManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include <limits.h>
namespace _UI { struct TTipIcon; }
namespace _UI { struct TImbeddedTipIcon; }
#include "CommandManager.h"
#include "SHV_ControllerRemap.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
// GLOBAL: SHH 0x118f89e4
static const char* TIP_COMMANDS[] =
{
	"COMMAND_INVALID", "COMMAND_FORWARD", "COMMAND_BACKWARD", "COMMAND_LEFT", "COMMAND_RIGHT",
	"COMMAND_PUNCH", "COMMAND_KICK", "COMMAND_JUMP", "COMMAND_STALK", "COMMAND_BLOCK",
	"COMMAND_USE", "COMMAND_RELOAD", "COMMAND_INVENTORY", 0
};





















INSTANCE_IMPLEMENT(ITip, IEntity) // FUNCTION: SHH 0x10d6afb0 // FUNCTION: SHH 0x10d6afc0 // FUNCTION: SHH 0x10d6afd0 // FUNCTION: SHH 0x10d6afe0 // FUNCTION: SHH 0x10d6aff0




// Defaults to a tip that stays up for 10 seconds.
ITip::ITip() // FUNCTION: SHH 0x10d6b030
	: m_time(10.0f), m_bFreezesGame(false), m_bDisabledDuringCinematics(true), m_cancelCommand(0)
{
}
// Returns the name of the icon that marks the tip in the editor.
const char* ITip::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d6b0c0
{
	return "tip";
}
// Exposes the tip's text and time. The freeze, cinematics and cancel settings are stored but have no effect.
void ITip::Prop_Serialize() // FUNCTION: SHH 0x10d6b0d0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddIDStr("Tip text", m_text, 0)->SetHelpText("The IDS tag from the string table");
	GetClassScriptDef()->Prop_AddFlt("Time to show tip", m_time, 0, 0.0f, 20.0f)->SetHelpText("This is for time-duration tips.  If this field is zero, the tip will display until this class is Untriggered.");
	GetClassScriptDef()->Prop_AddBool("Freezes Game", m_bFreezesGame, 0)->SetHelpText("Does this Tip freeze the game while it is displaying");
	GetClassScriptDef()->Prop_AddBool("Disabled During Cinematics", m_bDisabledDuringCinematics, 0)->SetHelpText("Should this tip render during cinematics");
	GetClassScriptDef()->Prop_AddDrp("Cancel Command", reinterpret_cast<unsigned int&>(m_cancelCommand), 0, TIP_COMMANDS, sizeof(TIP_COMMANDS) / sizeof(TIP_COMMANDS[0]) - 1)->SetHelpText("The command that can dismiss the ITip");
}
// Turns the cancel command from a list index into a command number, or -1 if the name is unknown.
bool ITip::Init() // FUNCTION: SHH 0x10d6b200
{
	if (!Parent::Init())
		return false;

	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(reinterpret_cast<unsigned char*>(&m_cancelCommand), TIP_COMMANDS[m_cancelCommand]))
		m_cancelCommand = -1;

	return true;
}
// Shows the tip in white at the bottom of the screen for its set time, or until untriggered if that is 0.
void ITip::Trigger() // FUNCTION: SHH 0x10d6b260
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_text, TIDStringLiteral("White"), m_time, 1, 3, false);
}

// Takes the tip off the screen, or out of the queue if it is still waiting.
void ITip::UnTrigger() // FUNCTION: SHH 0x10d6b320
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_text);
}



// Nothing to set up: the serializer has no state of its own.
_UI::TTipIconSerializer::TTipIconSerializer() // FUNCTION: SHH 0x10d6b360 // Open. Original-path byte verification is pending.
{

}
// Creates a tip icon and reads its settings. Returns 0 if the XML element is not a tip icon.
_UI::TTipIcon* _UI::TTipIconSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d6b370 // Open. Original-path allocator and exception-handler relocation verification is pending.
{
	if (StrICmp(name, TTipIcon::XML_GetName()) == 0) { TTipIcon* pIcon = new TTipIcon; pIcon->XML_Serialize(f); return pIcon; }

	return 0;
}




// Starts with no offset and with no spaces reserved in the text.
_UI::TTipIcon::TTipIcon() // FUNCTION: SHH 0x10d6b410
	: m_numberOfSpaces(0), m_xOffset(0), m_yOffset(0)
{
}
// Unlocks and lets go of the icon's texture.
_UI::TTipIcon::~TTipIcon() // FUNCTION: SHH 0x10d6b470
{
	if (m_pIconTexture.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pIconTexture.m_pResBase, false, false);

	m_pIconTexture = TResource<TRndTexture>();
}
// Reads the icon's texture name, its offset, and how many spaces it takes up in the text.
void _UI::TTipIcon::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6b530
{
	f.XML_Attr("IconFileName", m_IconFileName);
	f.XML_Attr("IconXOFfset", m_xOffset);
	f.XML_Attr("IconYOffset", m_yOffset);
	f.XML_Attr("NumberOfSpaces", m_numberOfSpaces);
}
// Loads the icon's texture and locks it in memory.
void _UI::TTipIcon::Init() // FUNCTION: SHH 0x10d6b590
{
	IStandard->base.pIF->pRes->GetResource(m_pIconTexture, m_IconFileName, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->Res()->Lock(m_pIconTexture.m_pResBase, 0);
}
// Loads the icon's texture ahead of time.
void _UI::TTipIcon::PreCache() // FUNCTION: SHH 0x10d6b650
{
	IStandard->base.pIF->pRes->PreCache(m_IconFileName, RESOURCETYPE_TEXTURE, 0);
}



// Nothing to set up beyond the word-wrapped text item.
_UI::TUITipScreenItem::TUITipScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10d6b6c0
	: TUIWordWrappedTextScreenItem(pParent, pScreen)
{
}
// Deletes the icons placed in the current text and the list of icons that can be used.
_UI::TUITipScreenItem::~TUITipScreenItem() // FUNCTION: SHH 0x10d6b740
{
	ClearImbeddedIcons();
	ClearAndDelete(m_dTipIcons);
}
// Reads the text item's settings and the list of icons that its text can use.
void _UI::TUITipScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6b7e0
{
	TUIWordWrappedTextScreenItem::XML_Serialize(f);
	f.XML_ElementInstanceList(TTipIconSerializer(), m_dTipIcons, INT_MAX);
}
// Loads the usable icons first, then prepares the text item.
void _UI::TUITipScreenItem::Init() // FUNCTION: SHH 0x10d6b830
{
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		m_dTipIcons[i]->Init();
	}

	TUIWordWrappedTextScreenItem::Init();
}
// Loads the textures of the usable icons ahead of time.
void _UI::TUITipScreenItem::PreCache() // FUNCTION: SHH 0x10d6b890
{
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		m_dTipIcons[i]->PreCache();
	}

	TUIScreenItem::PreCache();
}
// Lays out the current text again, which also chooses its icons anew.
void _UI::TUITipScreenItem::Reset() // FUNCTION: SHH 0x10d6b8f0
{
	SetText(GetTextTag());
}
// Shows another text. Drops the icons of the old text before the new one is laid out.
void _UI::TUITipScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x10d6b970
{
	ClearImbeddedIcons();
	TUIWordWrappedTextScreenItem::SetText(textTag);
}
// Places an icon in the text, at the end of what the current line holds so far.
void _UI::TUITipScreenItem::CreateImbeddedTipIcon(_UI::TTipIcon* pTipIcon, int lineWidth, int currentLine) // FUNCTION: SHH 0x10d6b9e0
{
	int xCord = lineWidth + pTipIcon->m_xOffset;
	int yCord = pTipIcon->m_yOffset;
	TImbeddedTipIcon* pIcon = new TImbeddedTipIcon(xCord, yCord, currentLine, pTipIcon->m_pIconTexture);
	m_dImbeddedIcons.Add(pIcon);
}
// Drops the icons that were allocated in the level's memory, along with the text's level data.
void _UI::TUITipScreenItem::FreeLevelData() // FUNCTION: SHH 0x10d6ba90
{
	TUIWordWrappedTextScreenItem::FreeLevelData();

	for (int i = m_dImbeddedIcons.Length() - 1; i >= 0; --i)
	{
		TImbeddedTipIcon* pIcon = m_dImbeddedIcons[i];
		if (pIcon && !Mem_DataIsInGlobalHeap(pIcon))
		{
			delete pIcon;
			m_dImbeddedIcons.Remove(i);
		}
	}
}
// Replaces a command name in angle brackets with its icon, or drops it. Returns true if it moved past the text.
bool _UI::TUITipScreenItem::OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound) // FUNCTION: SHH 0x10d6bb30
{
	if (pCharacter != '<')
		return TUIWordWrappedTextScreenItem::OnCharacterEvent(pText, pCharacter, currentIndex, lineWidth, lastSpaceIndex, totalStringLength, currentLine, lineStartIndex, bSpaceFound);

	TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());
	int internalIndex = currentIndex + 1;
	int commandIndex = 0;
	int spaceWidth = (int)pFont->GetSpaceWidth();
	unsigned short command[128];
	while (unsigned short pNextChar = pText[internalIndex])
	{
		command[commandIndex] = pNextChar;
		++commandIndex;
		++internalIndex;
		if (pNextChar == '>')
			break;
	}
	command[commandIndex - 1] = 0;

	TTipIcon* pTipIcon = GetCorrectTipIcon(command);
	if (pTipIcon)
	{
		CreateImbeddedTipIcon(pTipIcon, lineWidth, currentLine);
		int numberOfSpaces = pTipIcon->m_numberOfSpaces;
		for (int i = 0; i < numberOfSpaces; ++i)
		{
			pText[currentIndex] = ' ';
			++currentIndex;
			lineWidth += spaceWidth;
		}
		unsigned short* pRestOfString = &pText[internalIndex];
		MemCpy(&pText[currentIndex], pRestOfString, (totalStringLength - internalIndex) * sizeof(unsigned short));
		return true;
	}

	return TUIWordWrappedTextScreenItem::OnCharacterEvent(pText, pCharacter, currentIndex, lineWidth, lastSpaceIndex, totalStringLength, currentLine, lineStartIndex, bSpaceFound);
}
// Draws the text and its icons. Text with icons is laid out again each time, so the icons stay up to date.
void _UI::TUITipScreenItem::Render() // FUNCTION: SHH 0x10d6bdc0
{
	if (IsVisible())
	{
		if (m_dImbeddedIcons.Length() != 0)
			Reset();

		TUIWordWrappedTextScreenItem::Render();
		RenderTipIcons();
	}
}

// Draws each icon at its place in the text, following the text's justification and line spacing.
void _UI::TUITipScreenItem::RenderTipIcons() // FUNCTION: SHH 0x10d6be10
{
	unsigned int renderFlags = 12;
	TVector basePos;
	GetRenderPosition(basePos);
	for (int i = 0; i < m_dImbeddedIcons.Length(); ++i)
	{
		TResource<TRndTexture> tex = m_dImbeddedIcons[i]->pTexture;
		TVector pos((float)m_dImbeddedIcons[i]->xCoordinate, (float)m_dImbeddedIcons[i]->yCoordinate, 0.0f);
		switch (GetHorizontalJustification())
		{
		case 0:
			break;
		case 2:
			pos.x -= (float)GetLineWidth(m_dImbeddedIcons[i]->lineNumber) / 2.0;
			break;
		case 1:
			pos.x -= GetLineWidth(m_dImbeddedIcons[i]->lineNumber);
			break;
		case 3:
			pos.x -= (float)GetWidth() / 2.0;
			break;
		}
		switch (GetVerticalJustification())
		{
		case 0:
			pos.y += (GetLineSpacing() * GetHeightScale()) * m_dImbeddedIcons[i]->lineNumber;
			break;
		case 2:
			pos.y -= (GetLineSpacing() * GetHeightScale()) * (GetNumberLines() / 2.0 - m_dImbeddedIcons[i]->lineNumber);
			break;
		case 1:
			pos.y -= (GetLineSpacing() * GetHeightScale()) * (GetNumberLines() - m_dImbeddedIcons[i]->lineNumber);
			break;
		}
		pos += basePos;
		TUISimpleRenderParameters params;
		params.Create(tex, renderFlags, 1, pos, (float)tex->CreationWidth(), (float)tex->CreationHeight(), GetRenderAlpha(), RenderPost3D());
		GetScreen()->GetScreenList()->GetManager()->RenderTexture(params);
	}
}
// Finds the icon for the two left stick prompts, which are not real commands. Returns false for other names.
bool GetExtraIconFileNames(const TString& commandString, TString& fileName) // FUNCTION: SHH 0x10d6c400
{
	if (commandString == "COMMAND_LEFT_STICK_LEFTRIGHT")
	{
		if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetUIPlatform() == 2)
			fileName = "shv_buttonps3stickl_leftright";
		else
			fileName = "shv_buttonstickx360_l_leftright";
		return true;
	}
	else if (commandString == "COMMAND_LEFT_STICK_UPDOWN")
	{
		if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetUIPlatform() == 2)
			fileName = "shv_buttonps3stickl_updown";
		else
			fileName = "shv_buttonstickx360_l_updown";
		return true;
	}
	return false;
}
// Finds the icon for a command name, or 0. With keyboard and mouse, every icon gives way to the PC action icon.
_UI::TTipIcon* _UI::TUITipScreenItem::GetCorrectTipIcon(unsigned short* pCommand) const // FUNCTION: SHH 0x10d6c4a0
{
	TString cmdStr(pCommand);
	int eCommand = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetCommandFromString(cmdStr);
	const char* pIconName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)eCommand, false);
	if (!pIconName)
	{
		TString extraName;
		if (!GetExtraIconFileNames(cmdStr, extraName))
			return 0;
		pIconName = *extraName;
	}
	if (!(unsigned char)IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (pIconName)
			pIconName = "shv_buttonactionpc";
	}
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		if (!StrICmp(pIconName, *m_dTipIcons[i]->m_IconFileName))
			return m_dTipIcons[i];
	}
	return 0;
}



// Starts without a command or a target. Both come from the XML.
_UI::TUIControllerButtonIconChanger::TUIControllerButtonIconChanger(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10d6c650
	: TUIController(pParent, pScreen)
{
}
// Nothing to release beyond the members.
_UI::TUIControllerButtonIconChanger::~TUIControllerButtonIconChanger() // FUNCTION: SHH 0x10d6c6c0
{
}

// Reads which command's icon to show, and the screen item that shows it.
void _UI::TUIControllerButtonIconChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6c730
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Command", m_commandString);
	f.XML_Attr("TargetScreenItem", m_targetScreenItem);
}
// Puts the command's button icon on the target screen item, or the PC action icon with keyboard and mouse.
void _UI::TUIControllerButtonIconChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x10d6c780
{
	Parent::Trigger(pCaller);

	int command = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetCommandFromString(m_commandString);
	const char* iconFileName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)command, false);
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		iconFileName = "shv_buttonactionpc";
	if (!iconFileName)
		return;

	TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScreen()->GetScreenList()->GetScreenItem(m_targetScreenItem));

	if (pScreenItem)
		pScreenItem->SetTexture(iconFileName);
}









// FUNCTION: SHH 0x10d6db70 ??$ClearAndDelete@U?$TArray@PAUTImbeddedTipIcon@_UI@@@@@@YAXAAU?$TArray@PAUTImbeddedTipIcon@_UI@@@@@Z

// FUNCTION: SHH 0x10d6dc10 ??$ClearAndDelete@U?$TArray@PAUTTipIcon@_UI@@@@@@YAXAAU?$TArray@PAUTTipIcon@_UI@@@@@Z


// FUNCTION: SHH 0x10d6d320 ??_GTUITipScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6d480 ??_GTUIControllerButtonIconChanger@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x10d6d040 ?GetTypeInfo@ITip@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d6d070 ?IsTypeOf@ITip@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10d6d100 ?GetParentTypeInfo@ITip@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d6d130 ?GetTypeName@ITip@@UAEPBDXZ
// FUNCTION: SHH 0x10d6d150 ?IsEditorType@ITip@@UBE_NXZ
// FUNCTION: SHH 0x10d6d160 ??_GITip@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6f180 ?CreateInstance@?$TScriptDefTemplate@UITip@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d6f300 ?GetTypeInfo@?$TScriptDefTemplate@UITip@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10d6f330 ?CreateDefaultInstance@?$TScriptDefTemplate@UITip@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10d6f4d0 ??_E?$TScriptDefTemplate@UITip@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d6d4c0 ??0?$TArray@PAUTTipIcon@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d6d540 ??1?$TArray@PAUTTipIcon@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d6d630 ?OnHeapSwitch@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d670 ?OnHeapReset@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d730 ??0?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d6d7b0 ??1?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d6d8a0 ?OnHeapSwitch@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d8e0 ?OnHeapReset@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d6d9a0 ?Add@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEHABQAUTImbeddedTipIcon@_UI@@@Z
// FUNCTION: SHH 0x10d6db00 ?Remove@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d6ded0 ?Clear@?$TArray@PAUTTipIcon@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10d6df50 ?At@?$TArray@PAUTTipIcon@_UI@@@@QAEAAPAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e040 ?At@?$TArray@PAUTTipIcon@_UI@@@@QBEABQAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e130 ?Clear@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10d6e1b0 ?At@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEAAPAUTImbeddedTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6e2a0 ?Erase@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXPAPAUTImbeddedTipIcon@_UI@@0@Z
// FUNCTION: SHH 0x10d6e380 ?Expand@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d6e420 ?MoveToNewBuffer@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d6e9f0 ?Add@?$TArray@PAUTTipIcon@_UI@@@@QAEHABQAUTTipIcon@_UI@@@Z
// FUNCTION: SHH 0x10d6eb50 ?SetAllocLength@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d6ed00 ?Allocate@?$TArray@PAUTImbeddedTipIcon@_UI@@@@CAPAPAUTImbeddedTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6ed50 ?Expand@?$TArray@PAUTTipIcon@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d6edf0 ?MoveToNewBuffer@?$TArray@PAUTTipIcon@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d6eea0 ?SetAllocLength@?$TArray@PAUTTipIcon@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d6f050 ?Allocate@?$TArray@PAUTTipIcon@_UI@@@@CAPAPAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH 0x10d6f0a0 ?Erase@?$TArray@PAUTTipIcon@_UI@@@@QAEXPAPAUTTipIcon@_UI@@0@Z


























// FUNCTION: SHH 0x10d6de50 ??_G?$TArray@PAUTTipIcon@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6de90 ??_E?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d6dcf0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyFormatter@@QAEXABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z


// FUNCTION: SHH 0x10d6e4d0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z

// FUNCTION: SHH 0x10d6e5c0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z

// FUNCTION: SHH 0x10d6e6e0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z

// FUNCTION: SHH 0x10d6e8d0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z

