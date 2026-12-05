#ifndef TXMLPROPERTYARCHIVEHANDLER_HPP
#define TXMLPROPERTYARCHIVEHANDLER_HPP

#include "TXMLPropertyArchiveHandler.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdTimer.h"
#include "StdAssert.h"
#include "XMLSaxParser.h"
#include "StdTextReader.h"
static const int XML_BINARY_MAGIC_NUMBER = 0x18;
static const char* XML_HEADER = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
// Kept here rather than TXMLPropertyFormatter.h because PackageManager.cpp currently defines it out of line.
inline TXMLPropertyFormatter::TXMLPropertyFormatter(TArchive& archive)
	: m_format(archive.IsReading() ? FORMAT_BinaryRead : FORMAT_BinaryWrite),
	  m_binaryReader(&archive), m_binaryWriter(&archive)
{
}











template <class T>
bool TXMLPropertyArchiveHandler::XML_SerializeText(const char* rootName, T& data, const TFileName& fileName, TSaxParserInterface* pParser)
{	return SerializeMain(rootName, data, XML_HEADER, fileName, pParser);
}



























template <class T>
inline bool TXMLPropertyArchiveHandler::XML_SerializeBinary(T& data, TArchive& archive)
{
	ASSERT(!archive.IsReading());
	int magic = XML_BINARY_MAGIC_NUMBER;
	archive << magic;
	m_debugLastFile = archive.GetName();
	TXMLPropertyFormatter formatter(archive);
	formatter.Serialize(0, data, archive);
	return true;
}




template <class T>
inline bool TXMLPropertyArchiveHandler::XML_DeserializeBinary(T& data, TArchive& archive)
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "XML_DeserializeBinary");

	ASSERT(archive.IsReading());
	int magic = 0;
	archive << magic;

	ASSERTMSG(magic == XML_BINARY_MAGIC_NUMBER, TString("File '%s' does not appear to be a valid binary XML file and will not serialized.", archive.GetName()));
	if (magic != XML_BINARY_MAGIC_NUMBER)
	{
		TTimerManager::PopTimer(__FILE__, __LINE__);
		return false;
	}
	m_debugLastFile = archive.GetName();
	TXMLPropertyFormatter formatter(archive);
	formatter.Serialize(0, data, archive);


	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}
template <class T>
inline bool TXMLPropertyArchiveHandler::XML_SerializeBinary(T& data, const TFileName& fileName)
{
	const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, fileName.GetFullFilePath(), false);
	TArchiveWriteFile archive(fileHandle, false);
	int magic = XML_BINARY_MAGIC_NUMBER;
	archive << magic;
	m_debugLastFile = archive.GetName();
	TXMLPropertyFormatter formatter(archive);
	formatter.Serialize(0, data, archive);
	StdFile::Close(fileHandle);
	return true;
}
template <class T>
inline bool TXMLPropertyArchiveHandler::XML_DeserializeBinary(T& data, const TFileName& fileName)
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName.GetFullFilePath(), false);
	TArchiveReadFile archive(fileHandle, false);
	TTimerManager::PushTimer(__FILE__, __LINE__, "XML_DeserializeBinary");
	int magic = 0;
	archive << magic;
	ASSERTMSG(magic == XML_BINARY_MAGIC_NUMBER, TString("File '%s' does not appear to be a valid binary XML file and will not serialized.", archive.GetName()));
	if (magic != XML_BINARY_MAGIC_NUMBER)
	{
		TTimerManager::PopTimer(__FILE__, __LINE__);
		return false;
	}
	m_debugLastFile = archive.GetName();
	TXMLPropertyFormatter formatter(archive);
	formatter.Serialize(0, data, archive);
	StdFile::Close(fileHandle);

	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}




template <class T>
bool TXMLPropertyArchiveHandler::SerializeMain(const char* rootName, T& data, const TString& preTag, const TFileName& fileName, TSaxParserInterface* pParser)
{
	m_debugLastFile = fileName.GetFilePath(KEEP_EXT);

	const TStdFileHandle* writeHandle = StdFile::Open(CreateAccess, fileName.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(writeHandle))
	{
		return false;
	}

	const TStdFileHandle* memHandle = StdFile::MemoryFileOpen(CreateAccess, 0, 0);
	if (StdFile::GetError(memHandle))
	{
		return false;
	}

	TArchiveWriteFile archive(memHandle, false);
	archive << *preTag;

	TXMLPropertyFormatter formatter(false);
	formatter.Serialize(rootName, data, archive);

	StdFile::Serialize(writeHandle, StdFile::Length(memHandle), const_cast<unsigned char*>(StdFile::MemoryFileQueryData(memHandle)));
	StdFile::Close(writeHandle);
	StdFile::MemoryFileClose(memHandle);

	return true;
}

template <class T>
inline bool TXMLPropertyArchiveHandler::XML_DeserializeText(const char* rootName, T& data, TArchive& archive, int archiveLength, TSaxParserInterface* pParser)
{
	m_debugLastFile = archive.GetName();
	TXMLTextReaderParams params;
	TTextReader textReader(archive, archiveLength, params);
	return XML_DeserializeText(rootName, data, textReader, pParser);
}


template <class T>
inline bool TXMLPropertyArchiveHandler::XML_DeserializeText(const char* rootName, T& data, TTextReader& textReader, TSaxParserInterface* pParser)
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "XML_DeserializeText");

	m_debugLastFile = "text reader";
	bool bStatus = pParser->Parse(this, &textReader);
	if (bStatus)
	{
		TXMLPropertyFormatter formatter(true);
		formatter.Deserialize(rootName, data, m_pRoot);
	}
	Cleanup();

	TTimerManager::PopTimer(__FILE__, __LINE__);

	return bStatus;
}

#endif
