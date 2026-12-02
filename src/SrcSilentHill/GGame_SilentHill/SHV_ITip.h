#ifndef SHV_ITIP_H
#define SHV_ITIP_H

#include "StdString.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

struct TXMLPropertyFormatter;
struct TRndTexture;

namespace _UI {

struct TTipIcon {
	static const char* XML_GetName(); // shv_itip.h:50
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
	TImbeddedTipIcon(int xCoord, int yCoord, int lineNum, TResource<TRndTexture>); // shv_itip.h:67
	int xCoordinate; /* +0x000 */
	int yCoordinate; /* +0x004 */
	int lineNumber; /* +0x008 */
	TResource<TRndTexture> pTexture; /* +0x00C */
}; // sizeof 0x10

} // namespace _UI

#endif
