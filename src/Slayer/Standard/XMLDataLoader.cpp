// XMLDataLoader.cpp -- resource callbacks for XML input.
#include "XMLHeader.h"
#include "XMLDataLoader.h"
#include "StdTextReader.h"
const char* TXMLDataLoader::m_rootName;
void* TXMLDataLoader::m_serializedData;
bool TXMLDataLoader::m_lastSerializationStatus = false;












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
