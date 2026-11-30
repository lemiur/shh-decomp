#ifndef SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H
#define SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H

#include "StdString.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"

struct TXMLPropertyFormatter;
struct TXMLWirePuzzleMeshData {
	TString m_meshName; /* +0x000 */
	int m_xDifference; /* +0x004 */
	TGMMeshSpec m_meshSpec; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_iinvestigationpuzctlrwireswap.cpp:857
	void CreateXMLAssets(); // shv_iinvestigationpuzctlrwireswap.cpp:868
	void PreCacheDataFromXML(); // shv_iinvestigationpuzctlrwireswap.cpp:863
	void Init(); // shv_iinvestigationpuzctlrwireswap.cpp:875
}; // sizeof 0x60

#endif
