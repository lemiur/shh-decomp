#ifndef XMLDATALOADER_HPP
#define XMLDATALOADER_HPP

#include "XMLDataLoader.h"
#include "TXMLPropertyArchiveHandler.hpp"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdMemory.h"
#include "StdTextReader.h"
#include "StdAssert.h"
#include "../StdGlobal/EGInterface.h"
#include "../StdGlobal/StdGlobalParams.h"

static const char* XML_HEADER = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
























































































































































































































































































































template <class T>
void* TXMLDataLoader::Res_DeserializeText(TArchive& archive, int archiveLength, const TFileName& filePath, void* pExtendedData)
{
	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));
	m_lastSerializationStatus = false;
	T& data = *static_cast<T*>(m_serializedData);
	Mem_PushCategory("XML", MEMORYGROUP_PROGRAMMING);
	if (pIF->pXMLPropertySystem->XML_DeserializeText(m_rootName, data, archive, archiveLength, IStandard->base.pIF->pSaxParser))
	{
		m_lastSerializationStatus = true;
		Mem_PopCategory("XML");
		return &TTextReader::s_NullReader;
	}
	Mem_PopCategory("XML");
	return 0;
}










template <class T>
void* TXMLDataLoader::Res_DeserializeBinary(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData)
{
	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));
	m_lastSerializationStatus = false;
	T& data = *static_cast<T*>(m_serializedData);
	Mem_PushCategory("XMB", MEMORYGROUP_PROGRAMMING);
	if (pIF->pXMLPropertySystem->XML_DeserializeBinary(data, archive))
	{
		m_lastSerializationStatus = true;
		Mem_PopCategory("XMB");
		return &TTextReader::s_NullReader;
	}
	Mem_PopCategory("XMB");
	return 0;
}




template <class T>
bool TXMLDataLoader::XML_SerializeText(const char* rootName, T& data, const TFileName& outputPath, void* pExtendedData)
{
	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pSaxParser, TString("TSaxParser has not been initialized"));
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));
	return pIF->pXMLPropertySystem->SerializeMain(rootName, data, TString(XML_HEADER), outputPath, pIF->pSaxParser);
}



template <class T>
bool TXMLDataLoader::XML_SerializeBinary(T& data, const TFileName& outputPath)
{
	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));
	bool result = false;
	const TStdFileHandle* xmbfile = StdFile::Open(CreateAccess, outputPath.GetFullFilePath(), false);
	if (xmbfile)
	{
		TArchiveWriteFile archive(xmbfile, false);
		result = pIF->pXMLPropertySystem->XML_SerializeBinary(data, archive);
		StdFile::Close(xmbfile);
	}
	return result;
}

template <class T>
bool TXMLDataLoader::XML_Serialize(const char* rootName, T& data, const TFileName& outputPath, void* pExtendedData)
{
	TEInterface* pIF = IStandard->base.pIF;
	if (pIF->pStaticParams && (pIF->pStaticParams->forceGenBinaryXML || pIF->pStaticParams->enableBinaryXML))
		return XML_SerializeBinary(data, outputPath);
	else
		return XML_SerializeText(rootName, data, outputPath, pExtendedData);
}

#endif
