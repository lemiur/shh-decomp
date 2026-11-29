#ifndef XMLDATALOADER_H
#define XMLDATALOADER_H

struct TArchive;
struct TFileName;

struct TXMLDataLoader
{
	void Init();
	static void* ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void ResourceFree(void* pData);

	static const char* m_rootName;
	static void* m_serializedData;
	static bool m_lastSerializationStatus;
};

#endif
