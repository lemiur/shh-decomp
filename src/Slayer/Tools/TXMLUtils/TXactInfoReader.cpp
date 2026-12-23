#include "TXactInfoReader.h"
#include "XMLUtils.h"
#include "../../Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../../Standard/StdFileName.h"
#include "../../Standard/StdMemory.h"
#include <exception>
TXactInfoReader::TXactInfoReader() : m_name(""), m_pDoc(0) // FUNCTION: SHH 0x10898690
{
}
// Nothing to release beyond the reference to the XML document.
TXactInfoReader::~TXactInfoReader() // FUNCTION: SHH 0x10898700
{
}
// Appends the value of one attribute for every node that matches an XPath. Does nothing without a document.
void TXactInfoReader::CollectNodeAttributes(const TString& nodeName, const TString& attrName, TArray<TString>& outValues) const // FUNCTION: SHH 0x10898740
{
	if (m_pDoc != 0)
	{
		MSXML2::IXMLDOMNodeListPtr pNodeList = 0;
		pNodeList = m_pDoc->documentElement->selectNodes(nodeName.GetBufPtr());
		long count = 0;
		pNodeList->get_length(&count);
		if (count > 0)
		{
			for (unsigned int i = 0; i < (unsigned int)count; ++i)
			{
				MSXML2::IXMLDOMNodePtr pNode = 0;
				pNodeList->get_item(i, &pNode);
				outValues.Add(XMLUtils::GetAttribute(pNode, attrName));
			}
		}
	}
}
// Appends the names of a bank's sounds in one category. The category goes in the parameter cue.
void TXactInfoReader::GetSounds(const TString& soundBank, const TString& cue, TArray<TString>& outSounds) const // FUNCTION: SHH 0x10898a10
{
	TString path("/CollectiveXAP/SoundBank[@Name = '%s']/Sound[@Category = '%s']", soundBank.GetBufPtr(), cue.GetBufPtr());
	CollectNodeAttributes(path, "Name", outSounds);
}
// Appends the names of all cues in a sound bank.
void TXactInfoReader::GetCues(const TString& soundBank, TArray<TString>& outCues) const // FUNCTION: SHH 0x10898ab0
{
	TString path("/CollectiveXAP/SoundBank[@Name = '%s']/Cue", soundBank.GetBufPtr());
	CollectNodeAttributes(path, "Name", outCues);
}
// Appends the names of all sound categories in the project.
void TXactInfoReader::GetCategories(TArray<TString>& outCategories) const // FUNCTION: SHH 0x10898b50
{
	CollectNodeAttributes("/CollectiveXAP/SoundCategory", "Name", outCategories);
}







































// Finds the category of a cue by way of the first sound that the cue uses. outCategory stays unchanged when
// there is no such sound or it has no category.
void TXactInfoReader::GetCategory(TString& soundBank, TString& cue, TString& outCategory) // FUNCTION: SHH 0x10898be0
{
	TString xpath("/CollectiveXAP/SoundBank[@Name = '%s']/Cue[@Name = '%s']/SoundEntry", soundBank.GetBufPtr(), cue.GetBufPtr());
	TArray<TString> sounds;
	CollectNodeAttributes(xpath, "Name", sounds);
	if (!sounds.IsEmpty())
	{
		TString catPath("/CollectiveXAP/SoundBank[@Name = '%s']/Sound[@Name = '%s']/CategoryEntry", soundBank.GetBufPtr(), sounds[0].GetBufPtr());
		TArray<TString> categories;
		CollectNodeAttributes(catPath, "Name", categories);
		if (!categories.IsEmpty())
		{
			ASSERT(categories.Length() == 1);
			outCategory = categories[0];
		}
	}
}



// Replaces the name of a category with that of its parent. The category must have exactly one parent.
void TXactInfoReader::GetParentCategory(TString& category) // FUNCTION: SHH 0x10898db0
{
	TString xpath("/CollectiveXAP/GlobalSettings/Category[@Name = '%s']/CategoryEntry", category.GetBufPtr());
	TArray<TString> names;
	CollectNodeAttributes(xpath, "Name", names);
	ASSERT(names.Length() == 1);
	category.Set(names[0].GetBufPtr());
}
// Appends the names of all sound banks in the project.
void TXactInfoReader::GetSoundBanks(TArray<TString>& outSoundBanks) const // FUNCTION: SHH 0x10898ec0
{
	CollectNodeAttributes("/CollectiveXAP/SoundBank", "Name", outSoundBanks);
}
// Loads an XACT project in XML form. Returns a reader that the caller must delete, or 0 on failure.
TXactInfoReader* TXactInfoReader::CreateXactInfoReader(const TFileName& filename) // FUNCTION: SHH 0x10898f50
{
	TXactInfoReader* xactInfoReader = 0;
	const char* fullPath = filename.GetFullFilePath();
	MSXML2::IXMLDOMDocument2Ptr pDoc = XMLUtils::CreateDOM();
	int loaded = pDoc->load(fullPath);
	if (loaded == VARIANT_TRUE)
	{
		pDoc->setProperty("SelectionLanguage", "XPath");
		xactInfoReader = new TXactInfoReader();
		xactInfoReader->m_pDoc = pDoc;
		xactInfoReader->m_name = filename.GetFile(REMOVE_EXT);
	}
	return xactInfoReader;
}

// FUNCTION: SHH 0x108994f0 ??0_bstr_t@@QAE@PBD@Z
// FUNCTION: SHH 0x108995d0 ??1_bstr_t@@QAE@XZ
// FUNCTION: SHH 0x10899610 ?Release@Data_t@_bstr_t@@QAEKXZ
// FUNCTION: SHH 0x10899680 ??_GData_t@_bstr_t@@AAEPAXI@Z
// FUNCTION: SHH 0x108996f0 ?selectNodes@IXMLDOMNode@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNodeList@MSXML2@@$1?_GUID_2933bf82_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@V_bstr_t@@@Z
// FUNCTION: SHH 0x10899810 ?GetdocumentElement@IXMLDOMDocument@MSXML2@@QAE?AV?$_com_ptr_t@V?$_com_IIID@UIXMLDOMElement@MSXML2@@$1?_GUID_2933bf86_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@XZ
// FUNCTION: SHH 0x108998c0 ??1_variant_t@@QAE@XZ
// FUNCTION: SHH 0x108998e0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNode@MSXML2@@$1?_GUID_2933bf80_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x10899910 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNodeList@MSXML2@@$1?_GUID_2933bf82_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x10899940 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMElement@MSXML2@@$1?_GUID_2933bf86_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x10899970 ??4?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAEAAV0@ABV0@@Z
// FUNCTION: SHH 0x108999f0 ??1?$_com_ptr_t@V?$_com_IIID@UIXMLDOMDocument2@MSXML2@@$1?_GUID_2933bf95_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@QAE@XZ
// FUNCTION: SHH 0x10899a20 ?_AddRef@?$_com_ptr_t@V?$_com_IIID@UIXMLDOMNodeList@MSXML2@@$1?_GUID_2933bf82_7b36_11d2_b20e_00c04f983e60@@3U__s_GUID@@B@@@@AAEXXZ
