// XMLDataLoader.cpp -- resource callbacks for XML input.
#include "XMLHeader.h"
#include "XMLDataLoader.h"
#include "StdTextReader.h"
const char* TXMLDataLoader::m_rootName;
void* TXMLDataLoader::m_serializedData;
bool TXMLDataLoader::m_lastSerializationStatus = false;










// Loads an XML file into a new TTextReader, which ResourceFree() deletes. The file name and extended data are
// not used.
void* TXMLDataLoader::ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x100fa480
{
	TXMLTextReaderParams params;
	return new TTextReader(archive, archiveLength, params);
}
// Deletes the text reader that ResourceSerialize() created.
void TXMLDataLoader::ResourceFree(void* pData) // FUNCTION: SHH 0x100fa540
{
	delete static_cast<TTextReader*>(pData);
}

// FUNCTION: SHH 0x100fa600 ??1TXMLTextReaderParams@@UAE@XZ
// FUNCTION: SHH 0x100fa5c0 ??_GTXMLTextReaderParams@@UAEPAXI@Z
