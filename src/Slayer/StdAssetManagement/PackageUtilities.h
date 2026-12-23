#ifndef PACKAGEUTILITIES_H
#define PACKAGEUTILITIES_H

#include "TXMLPropertyArchiveHandler.h"
#include "StdFile.h"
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
	inline bool Deserialize(const char* filename, const char* root, T& outObject, bool bAllowBinarySerialzation)
	{
		TString path(filename);
		TFileName file(path);
		file.SetExt("xmb");

		bool useBinary = true;
		bool bBinaryExists = StdFile::Exists(file.GetFullFilePath(), false);
		bool bTextExists = StdFile::Exists(filename, false);
		bool writeBinary = true;

		if (!bAllowBinarySerialzation)
		{
			useBinary = false;
			writeBinary = false;
		}
		else if (bBinaryExists && !bTextExists)
		{
			useBinary = true;
			writeBinary = false;
		}
		else if (bBinaryExists && bTextExists)
		{
			unsigned int binaryTimestamp = 0;
			unsigned int xmlTime = 0;
			const TStdFileHandle* pBinFile = StdFile::Open(ReadAccess, file.GetFullFilePath(), false);
			if (pBinFile)
			{
				binaryTimestamp = StdFile::TimeAndDate(pBinFile);
				StdFile::Close(pBinFile);
			}
			const TStdFileHandle* textFile = StdFile::Open(ReadAccess, filename, false);
			if (textFile)
			{
				xmlTime = StdFile::TimeAndDate(textFile);
				StdFile::Close(textFile);
			}
			if (xmlTime < binaryTimestamp)
			{
				useBinary = true;
				writeBinary = false;
			}
			else
			{
				useBinary = false;
				writeBinary = true;
			}
		}
		else if (!bBinaryExists)
		{
			useBinary = false;
		}

		if (useBinary)
		{
			TXMLPropertyArchiveHandler xmlReader;
			bool bSuccess = xmlReader.XML_DeserializeBinary(outObject, file);
			if (bSuccess)
				return true;
		}

		if (bTextExists)
		{
			TXMLTextReaderParams params;
			TTextReader reader(filename, params);
			if (reader.m_bInitialized)
			{
				TXMLPropertyArchiveHandler xmlReader;
				TSaxParserInterface* pSaxParser = xml::CreateSaxParser();
				if (pSaxParser)
				{
					bool bSuccess = xmlReader.XML_DeserializeText(root, outObject, reader, pSaxParser);
					xml::DestroySaxParser(pSaxParser);
					pSaxParser = 0;
					if (bSuccess && bAllowBinarySerialzation && writeBinary)
						xmlReader.XML_SerializeBinary(outObject, file);
					return bSuccess;
				}
			}
		}

		return false;
	}

	template <class T>
	inline bool Serialize(const char* filename, const char* root, T& object, bool bAllowBinarySerialzation)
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
