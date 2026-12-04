#include "XMLUtils.h"
#include "StdString.h"

void XMLUtils::MovePathUpOneNode(TString& path) // STUB: SHH 0x1089b540 // Needs the MSXML bindings or the original path helper code shape.
{
	// The retail routine leaves the trailing-separator flag false.
	bool bAppendSeparator = false;
	if ((*path)[path.Length() - 1] == '\\')
		path.Remove(path.Length() - 1, 1);
	path.Path_GetFolderPath();
	if (bAppendSeparator)
		path += '\\';
}

bool XMLUtils::CanGoUpOneNode(const TString& path) // STUB: SHH 0x1089b5b0 // Needs the MSXML bindings or the original path helper code shape.
{
	const char* pPath = *path;
	for (int i = 0, nLength = path.Length(); i < nLength; ++i)
	{
		if (pPath[i] == '\\')
			return true;
	}
	return false;
}

// STUB: SHH 0x10899a50 ?CreateDOM@XMLUtils@@YA?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@XZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x10899b90 ?GetAttribute@XMLUtils@@YA?AUTString@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@U2@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x10899d50 ?GetNodeValue@XMLUtils@@YA?AUTString@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x10899e70 ?GetRestriction@XMLUtils@@YA?AUTString@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@U2@1@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089a0b0 ?GetChildNodeByName@XMLUtils@@YA_NV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@UTString@@AAV2@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089a360 ?CreateElement@XMLUtils@@YA?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V2@UTString@@2@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089a5f0 ?FindOrCreateElement@XMLUtils@@YA?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V2@UTString@@2@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089a7f0 ?AddAttributeToNode@XMLUtils@@YA_NV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@UTString@@2@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089aa70 ?RemoveEmptyNodesRecursive@XMLUtils@@YAHV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089ad80 ?UseXPath@XMLUtils@@YA_NV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089af20 ?UseNewParser@XMLUtils@@YA_NV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089b0b0 ?PreserveWhitespace@XMLUtils@@YA_NV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089b140 ?GetDOMChildNode@XMLUtils@@YA?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V2@UTString@@11@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089bd00 ?getNamedItem@IXMLDOMNamedNodeMap@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089be20 ??0_bstr_t@@QAE@PB_W@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089bf20 ??B_bstr_t@@QBEPADXZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089bf90 ?selectSingleNode@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c0b0 ?appendChild@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAU12@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c160 ?createNode@IXMLDOMDocument@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@ABV_variant_t@@V_bstr_t@@1@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c300 ?setNamedItem@IXMLDOMNamedNodeMap@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAUIXMLDOMNode@2@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c3b0 ?createAttribute@IXMLDOMDocument@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMAttribute@MSXML2@@$1?_GUID_2933bf85_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c4d0 ?removeChild@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@PAU12@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c580 ?hasChildNodes@IXMLDOMNode@MSXML2@@QAEFXZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c5e0 ?Gettext@IXMLDOMNode@MSXML2@@QAE?AV_bstr_t@@XZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c660 ??0_bstr_t@@QAE@PA_W_N@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c720 ??0Data_t@_bstr_t@@QAE@PA_W_N@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c7b0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNamedNodeMap@MSXML2@@$1?_GUID_2933bf83_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c7e0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMAttribute@MSXML2@@$1?_GUID_2933bf85_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c810 ?CreateInstance@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAEJABU_GUID@@PAUIUnknown@@K@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c910 ??$?4UIXMLDOMNode@MSXML2@@@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAEAAV0@PAUIXMLDOMNode@MSXML2@@@Z // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c980 ?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@AAEXXZ // Needs the original MSXML type-library bindings and node operations.
// STUB: SHH 0x1089c9b0 ??$?9V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@YA_NHAAV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@@Z // Needs the original MSXML type-library bindings and node operations.
