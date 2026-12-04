// XMLDataLoader.cpp -- resource callbacks for XML input.
#include "XMLDataLoader.h"
#include "StdTextReader.h"
















void* TXMLDataLoader::ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x100fa480
{
	TXMLTextReaderParams params;
	return new TTextReader(archive, archiveLength, params);
}

void TXMLDataLoader::ResourceFree(void* pData) // FUNCTION: SHH 0x100fa540
{
	delete static_cast<TTextReader*>(pData);
}

// FUNCTION: SHH 0x100fa600 ??1TXMLTextReaderParams@@UAE@XZ
// FUNCTION: SHH 0x100fa5c0 ??_GTXMLTextReaderParams@@UAEPAXI@Z
