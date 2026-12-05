#ifndef PACKAGEUTILITIES_H
#define PACKAGEUTILITIES_H

#include "TXMLPropertyArchiveHandler.hpp"

namespace PackageSystem
{
	enum TTargetPlatform
	{
		PLATFORM_USEDEFAULT = -1,
		PLATFORM_PC = 0,
		PLATFORM_XENON = 1,
		PLATFORM_PS3 = 2,
	};

	const char* const GetPlatformString(TTargetPlatform platform);

	template <class T>
	bool Deserialize(const char* filename, const char* root, T& outObject, bool bAllowBinarySerialzation)
	{
		TString path(filename);
		TFileName file(path);
		file.SetExt("xmb");

		bool bUseBinary = true;
		bool bBinaryExists = StdFile::Exists(file.GetFullFilePath(), false);
		bool bTextExists = StdFile::Exists(filename, false);
		bool bWriteBinary = true;

		if (!bAllowBinarySerialzation)
		{
			bUseBinary = false;
			bWriteBinary = false;
		}
		else if (bBinaryExists && !bTextExists)
		{
			bUseBinary = true;
			bWriteBinary = false;
		}
		else if (bBinaryExists && bTextExists)
		{
			unsigned int binaryTime = 0;
			unsigned int textTime = 0;
			const TStdFileHandle* pBinHandle = StdFile::Open(ReadAccess, file.GetFullFilePath(), false);
			if (pBinHandle)
			{
				binaryTime = StdFile::TimeAndDate(pBinHandle);
				StdFile::Close(pBinHandle);
			}
			const TStdFileHandle* pTextHandle = StdFile::Open(ReadAccess, filename, false);
			if (pTextHandle)
			{
				textTime = StdFile::TimeAndDate(pTextHandle);
				StdFile::Close(pTextHandle);
			}
			if (textTime < binaryTime)
			{
				bUseBinary = true;
				bWriteBinary = false;
			}
			else
			{
				bUseBinary = false;
				bWriteBinary = true;
			}
		}
		else if (!bBinaryExists)
		{
			bUseBinary = false;
		}

		if (bUseBinary)
		{
			TXMLPropertyArchiveHandler xmlReader;
			if (xmlReader.XML_DeserializeBinary(outObject, file))
				return true;
		}

		if (bTextExists)
		{
			TXMLTextReaderParams params;
			TTextReader reader(TFileName(filename), params);
			if (reader.m_bInitialized)
			{
				TXMLPropertyArchiveHandler xmlReader;
				TSaxParserInterface* pSaxParser = xml::CreateSaxParser();
				if (pSaxParser)
				{
					bool bSuccess = xmlReader.XML_DeserializeText(root, outObject, reader, pSaxParser);
					xml::DestroySaxParser(pSaxParser);
					pSaxParser = 0;
					if (bSuccess && bAllowBinarySerialzation && bWriteBinary)
						xmlReader.XML_SerializeBinary(outObject, file);
					return bSuccess;
				}
			}
		}

		return false;
	}

	template <class T>
	bool Serialize(const char* filename, const char* root, T& object, bool bAllowBinarySerialzation)
	{
		TXMLPropertyArchiveHandler xmlWriter;
		TSaxParserInterface* pSaxParser = xml::CreateSaxParser();
		if (pSaxParser)
		{
			bool bSuccess = xmlWriter.XML_SerializeText(root, object, filename, pSaxParser);
			xml::DestroySaxParser(pSaxParser);
			if (bSuccess && bAllowBinarySerialzation)
			{
				TString path(filename);
				TFileName file(path);
				file.SetExt("xmb");
				xmlWriter.XML_SerializeBinary(object, file);
			}
			return bSuccess;
		}
		return false;
	}
}

#endif
