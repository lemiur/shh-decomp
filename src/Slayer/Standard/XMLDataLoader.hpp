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
#include "StdGlobalResource.h"



template <class T>
inline bool TXMLDataLoader::XML_Deserialize(const char* rootName, T& data, const TFileName& filePath, bool allowBinarySerialization)
{





	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pSaxParser, TString("TSaxParser has not been initialized"));
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));

	TFileName fileName(filePath);
	TFileName path;
	TString ext(fileName.GetExt(false));

	if (allowBinarySerialization)
	{
		if (pIF->pStaticParams && pIF->pStaticParams->enableBinaryXML)
		{
			if (!StrICmp(*ext, "gat"))
			{
				fileName.SetExt("gab");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_GAT, path))
					return XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_BINARY_GAT, Res_DeserializeBinary<T>);
				else
				{
					fileName.SetExt("gat");

					if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
						RESOURCETYPE_GAT, path))
						if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_GAT, Res_DeserializeText<T>))
						{
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_GAT);
							return true;
						}
				}
			}

			else if (!StrICmp(*ext, "cap"))
			{
				fileName.SetExt("cab");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_CAP, path))
					return XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_BINARY_CAP, Res_DeserializeBinary<T>);
				else
				{
					fileName.SetExt("cap");
					if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
						RESOURCETYPE_CAP, path))
						if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_CAP, Res_DeserializeText<T>))
						{
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_CAP);
							return true;
						}
				}
			}

			else if (!StrICmp(*ext, "fts"))
			{
				fileName.SetExt("ftb");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_FOOTSTEP_RULES, path))
					return XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_BINARY_FOOTSTEP_RULES, Res_DeserializeBinary<T>);
				else
				{
					fileName.SetExt("fts");
					if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
						RESOURCETYPE_FOOTSTEP_RULES, path))
						if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_FOOTSTEP_RULES, Res_DeserializeText<T>))
						{
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_FOOTSTEP_RULES);
							return true;
						}
				}
			}

			else
			{
				fileName.SetExt("xmb");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path))
					return XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_BINARY_XML, Res_DeserializeBinary<T>);
				else
				{
					fileName.SetExt("xml");
					if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
						RESOURCETYPE_XML, path))
						if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_XML, Res_DeserializeText<T>))
						{
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_XML);
							return true;
						}
				}
			}


			return false;
		}
		else
		{
			if (!StrICmp(*ext, "gat"))
			{
				fileName.SetExt("gat");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
					RESOURCETYPE_GAT, path))
					if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_GAT, Res_DeserializeText<T>))
					{
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_GAT);
						return true;
					}
			}

			else if (!StrICmp(*ext, "cap"))
			{
				fileName.SetExt("cap");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
					RESOURCETYPE_CAP, path))
					if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_CAP, Res_DeserializeText<T>))
					{
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_CAP);
						return true;
					}
			}

			else if (!StrICmp(*ext, "fts"))
			{
				fileName.SetExt("fts");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
					RESOURCETYPE_FOOTSTEP_RULES, path))
					if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_FOOTSTEP_RULES, Res_DeserializeText<T>))
					{
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_FOOTSTEP_RULES);
						return true;
					}
			}

			else
			{
				fileName.SetExt("xml");
				if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT),
					RESOURCETYPE_XML, path))
					if (XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_XML, Res_DeserializeText<T>))
					{
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_XML);
						return true;
					}
			}
		}
	}

	else
	{
		fileName.SetExt("xml");
		if (IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
			return XML_DeserializeDelegate(rootName, data, path, RESOURCETYPE_XML, Res_DeserializeText<T>);
	}

	return false;
}

template <class T>
inline bool TXMLDataLoader::XML_DeserializeFromResource(const char* rootName, T& data, TArchive& archive, int archiveLength, const TFileName& filePath, unsigned int resourceType, bool allowBinarySerialization)
{

	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));

	TFileName fileName(filePath);

	if (allowBinarySerialization)
	{




		if (pIF->pStaticParams && pIF->pStaticParams->enableBinaryXML && (resourceType == RESOURCETYPE_BINARY_GAT || resourceType == RESOURCETYPE_BINARY_CAP || resourceType == RESOURCETYPE_BINARY_FOOTSTEP_RULES || resourceType == RESOURCETYPE_BINARY_XML))
		{
			if (pIF->pRes->QueryResourceExists(fileName, resourceType))
				return pIF->pXMLPropertySystem->XML_DeserializeBinary(data, archive);
			else
			{
				ASSERTMSG(pIF->pSaxParser, TString("TSaxParser has not been initialized"));
				if (pIF->pXMLPropertySystem->XML_DeserializeText(rootName, data, archive, archiveLength, pIF->pSaxParser))
				{
					TFileName path;

					if (resourceType == RESOURCETYPE_BINARY_GAT)
					{
						if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_GAT, path))
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_GAT);
					}
					else if (resourceType == RESOURCETYPE_BINARY_CAP)
					{
						if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_CAP, path))
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_CAP);
					}
					else if (resourceType == RESOURCETYPE_BINARY_FOOTSTEP_RULES)
					{
						if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_FOOTSTEP_RULES, path))
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_FOOTSTEP_RULES);
					}
					else
					{
						if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
							XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_XML);
					}

					return true;
				}
			}
		}
		else
		{
			ASSERTMSG(pIF->pSaxParser, TString("TSaxParser has not been initialized"));
			if (pIF->pXMLPropertySystem->XML_DeserializeText(rootName, data, archive, archiveLength, pIF->pSaxParser))
			{
				TFileName path;

				if (resourceType == RESOURCETYPE_GAT)
				{
					if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_GAT, path))
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_GAT);
				}
				else if (resourceType == RESOURCETYPE_CAP)
				{
					if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_CAP, path))
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_CAP);
				}
				else if (resourceType == RESOURCETYPE_FOOTSTEP_RULES)
				{
					if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_FOOTSTEP_RULES, path))
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_FOOTSTEP_RULES);
				}
				else
				{
					if (IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
						XML_SerializeBinaryOnlyIfNeeded(data, path, RESOURCETYPE_XML);
				}

				return true;
			}
		}
	}
	else
	{
		return pIF->pXMLPropertySystem->XML_DeserializeText(rootName, data, archive, archiveLength, pIF->pSaxParser);
	}

	return false;
}


template <class T>
bool TXMLDataLoader::XML_DeserializeDelegate(const char* rootName, T& data, const TFileName& filePath, unsigned int resourceType, void* (*callback)(TArchive&, int, const TFileName&, void*))
{
	TResource_Base* pResource = IStandard->base.pIF->pRes->GetResource(filePath, resourceType);

	m_rootName = rootName;
	m_serializedData = &data;

	IStandard->base.pIF->pRes->Lock(pResource, 0);
	if (!pResource || !pResource->m_pData)
		return false;

	const unsigned char* pXMLData = 0;
	unsigned int size = 0;

	// Raw-data and standard-text resources hold the file image; any other type holds the deserialized object.
	if (TResourceManager::QueryAssetIsRawData(resourceType))
	{



		TRawResourceData* pRawData = static_cast<TRawResourceData*>(pResource->m_pData);
		ASSERT(pRawData);
		pXMLData = static_cast<const unsigned char*>(pRawData->pBuffer);
		size = pRawData->size;
	}
	else if (TResourceManager::QueryAssetIsStandardText(resourceType))
	{
		TTextReader* pReader = static_cast<TTextReader*>(pResource->m_pData);
		ASSERT(pReader);
		pXMLData = reinterpret_cast<const unsigned char*>(pReader->pBuffer);
		size = pReader->nBuffer;
	}
	else
	{
		m_lastSerializationStatus = pResource->m_pData != 0;
		data = *static_cast<T*>(pResource->m_pData);
		return m_lastSerializationStatus;
	}

	const TStdFileHandle* hXMLFile = StdFile::MemoryFileOpen(ReadAccess, pXMLData, size);
	TArchiveReadFile archive(hXMLFile, false);
	void* pResult = callback(archive, size, filePath, 0);
	m_lastSerializationStatus = pResult != 0;
	m_serializedData = 0;
	m_rootName = 0;
	StdFile::MemoryFileClose(hXMLFile);
	IStandard->base.pIF->pRes->Unlock(pResource, false, false);
	return m_lastSerializationStatus;
}










template <class T>
inline void* TXMLDataLoader::Res_DeserializeText(TArchive& archive, int archiveLength, const TFileName& filePath, void* pExtendedData)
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
inline void* TXMLDataLoader::Res_DeserializeBinary(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData)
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
	return pIF->pXMLPropertySystem->XML_SerializeText(rootName, data, outputPath, pIF->pSaxParser);
}



template <class T>
bool TXMLDataLoader::XML_SerializeBinary(T& data, const TFileName& outputPath)
{
	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));
	bool bSuccess = false;
	if (const TStdFileHandle* xmbfile = StdFile::Open(CreateAccess, outputPath.GetFullFilePath(), false))
	{
		TArchiveWriteFile archive(xmbfile, false);
		bSuccess = pIF->pXMLPropertySystem->XML_SerializeBinary(data, archive);
		StdFile::Close(xmbfile);
	}

	return bSuccess;
}

template <class T>
inline bool TXMLDataLoader::XML_Serialize(const char* rootName, T& data, const TFileName& outputPath, void* pExtendedData)
{
	TEInterface* pIF = IStandard->base.pIF;
	if (pIF->pStaticParams && (pIF->pStaticParams->genBinaryXML || pIF->pStaticParams->forceGenBinaryXML))
		return XML_SerializeBinary(data, outputPath);
	else
		return XML_SerializeText(rootName, data, outputPath, pExtendedData);
}













template <class T>
void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded(T& data, const TFileName& filePath, unsigned int resourceType)
{

	TEInterface* pIF = IStandard->base.pIF;
	ASSERTMSG(pIF->pXMLPropertySystem, TString("TXMLPropertyArchiveHandler has not been initialized"));

	if (pIF->pStaticParams && pIF->pStaticParams->genBinaryXML)
	{
		TFileName binaryFile(filePath, LOWERCASE);
		TString extention(pIF->pRes->QueryResourceTypeExtension(resourceType));
		extention.Remove(extention.Length() - 1, 1);
		extention.Append('b');
		binaryFile.SetExt(extention);

		if (!pIF->pStaticParams->forceGenBinaryXML)
		{
			unsigned int binaryFileTime = 0;
			unsigned int textFileTime = 0;
			if (const TStdFileHandle* hBinary = StdFile::Open(ReadAccess, binaryFile.GetFullFilePath(), false))
			{
				binaryFileTime = StdFile::TimeAndDate(hBinary);
				StdFile::Close(hBinary);
			}
			if (const TStdFileHandle* hText = StdFile::Open(ReadAccess, filePath.GetFullFilePath(), false))
			{
				textFileTime = StdFile::TimeAndDate(hText);
				StdFile::Close(hText);
			}

			if (textFileTime < binaryFileTime)
			{
				// The binary file is newer than its text source.
				return;
			}
		}

		if (const TStdFileHandle* xmbfile = StdFile::Open(CreateAccess, binaryFile.GetFullFilePath(), false))
		{
			TArchiveWriteFile archive(xmbfile, false);
			pIF->pXMLPropertySystem->XML_SerializeBinary(data, archive);
			StdFile::Close(xmbfile);
		}
	}
}

#endif
