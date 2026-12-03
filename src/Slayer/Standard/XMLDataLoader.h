#ifndef XMLDATALOADER_H
#define XMLDATALOADER_H

struct TArchive;
struct TFileName;

struct TXMLDataLoader
{
	void Init();
	static void* ResourceSerialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void ResourceFree(void* pData);
	template <class T>
	static bool XML_Deserialize(const char* rootName, T& data, const TFileName& filePath, bool allowBinarySerialization);
	template <class T>
	static bool XML_Serialize(const char* rootName, T& data, const TFileName& filePath, void* extendedData);

	static const char* m_rootName;
	static void* m_serializedData;
	static bool m_lastSerializationStatus;
};

#endif
