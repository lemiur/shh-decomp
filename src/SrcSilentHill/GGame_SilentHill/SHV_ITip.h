#ifndef SHV_ITIP_H
#define SHV_ITIP_H

#include "StdString.h"
#include "StdIDString.hpp"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/IEntity.h"

struct TXMLPropertyFormatter;
struct TRndTexture;

struct ITip : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ITip, IEntity, true)
	ITip(); // shv_itip.cpp:50
	virtual bool Init(); // override, shv_itip.cpp:70
	virtual void Trigger(); // override, shv_itip.cpp:81
	virtual void UnTrigger(); // override, shv_itip.cpp:87
	virtual void Prop_Serialize(); // override, shv_itip.cpp:60
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itip.cpp:55
protected:
	TIDString m_text; /* +0x220 */
	float m_time; /* +0x22C */
	bool m_bFreezesGame; /* +0x230 */
	bool m_bDisabledDuringCinematics; /* +0x231 */
	int m_cancelCommand; /* +0x234 */
}; // sizeof 0x240

namespace _UI {

struct TTipIcon {
	static const char* XML_GetName() { return "TipIcon"; } // shv_itip.h:50
	virtual const char* XML_GetInstName() const { return "TipIcon"; } // FUNCTION: SHH 0x10d6d1e0 // vtbl slot 0, shv_itip.h:50
	TTipIcon(); // shv_itip.cpp:111
	~TTipIcon(); // shv_itip.cpp:116
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_itip.cpp:124
	void Init(); // shv_itip.cpp:132
	void PreCache(); // shv_itip.cpp:138
	TString m_IconFileName; /* +0x004 */
	TResource<TRndTexture> m_pIconTexture; /* +0x008 */
	int m_numberOfSpaces; /* +0x00C */
	int m_xOffset; /* +0x010 */
	int m_yOffset; /* +0x014 */
}; // sizeof 0x18

struct TImbeddedTipIcon {
	TImbeddedTipIcon(int xCoord, int yCoord, int lineNum, TResource<TRndTexture> pText) // shv_itip.h:67
	{
		xCoordinate = xCoord;
		yCoordinate = yCoord;
		lineNumber = lineNum;
		pTexture = pText;
	}
	int xCoordinate; /* +0x000 */
	int yCoordinate; /* +0x004 */
	int lineNumber; /* +0x008 */
	TResource<TRndTexture> pTexture; /* +0x00C */
}; // sizeof 0x10

struct TTipIconSerializer
{
	TTipIconSerializer();
	TTipIcon* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

} // namespace _UI

#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"

namespace _UI {

struct TUITipScreenItem : public TUIWordWrappedTextScreenItem
{
	TUITipScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUITipScreenItem();
	UI_XML_DECLARE("Tip") // FUNCTION: SHH 0x10d6d200
	RTTI_DECLARE(TUITipScreenItem, TUIWordWrappedTextScreenItem) // FUNCTION: SHH 0x10d6d220 // FUNCTION: SHH 0x10d6d250 // FUNCTION: SHH 0x10d6d2d0 // FUNCTION: SHH 0x10d6d300
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Init();
	virtual void Render();
	virtual void PreCache();
	virtual void FreeLevelData();
	virtual void SetText(TIDString);
	void Reset();
protected:
	virtual bool OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound);
	void ClearImbeddedIcons() { ClearAndDelete(m_dImbeddedIcons); }
	TTipIcon* GetCorrectTipIcon(unsigned short* pCommand) const;
	void CreateImbeddedTipIcon(TTipIcon* pTipIcon, int lineWidth, int currentLine);
	void RenderTipIcons();
private:
	TArray<TTipIcon*> m_dTipIcons;
	TArray<TImbeddedTipIcon*> m_dImbeddedIcons;
};

struct TUIControllerButtonIconChanger : public TUIController
{
	TUIControllerButtonIconChanger(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerButtonIconChanger();
	UI_XML_DECLARE("IconChanger") // FUNCTION: SHH 0x10d6d360
	RTTI_DECLARE(TUIControllerButtonIconChanger, TUIController) // FUNCTION: SHH 0x10d6d380 // FUNCTION: SHH 0x10d6d3b0 // FUNCTION: SHH 0x10d6d430 // FUNCTION: SHH 0x10d6d460
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Trigger(TUIElement* pCaller);
private:
	TString m_commandString;
	TIDString m_targetScreenItem;
};

} // namespace _UI

#endif
