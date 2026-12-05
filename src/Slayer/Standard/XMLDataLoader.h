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
	static bool XML_DeserializeFromResource(const char* rootName, T& data, TArchive& archive, int archiveLength, const TFileName& filePath, unsigned int resourceType, bool allowBinarySerialization);
	template <class T>
	static inline bool XML_DeserializeDelegate(const char* rootName, T& data, const TFileName& filePath, unsigned int resourceType, void* (*callback)(TArchive&, int, const TFileName&, void*));
	template <class T>
	static inline void XML_SerializeBinaryOnlyIfNeeded(T& data, const TFileName& filePath, unsigned int resourceType);
	template <class T>
	static bool XML_Serialize(const char* rootName, T& data, const TFileName& outputPath, void* pExtendedData = 0);
	template <class T>
	static inline bool XML_SerializeText(const char* rootName, T& data, const TFileName& outputPath, void* pExtendedData = 0);
	template <class T>
	static inline bool XML_SerializeBinary(T& data, const TFileName& outputPath);
	template <class T>
	static void* Res_DeserializeText(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	template <class T>
	static void* Res_DeserializeBinary(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);

	static const char* m_rootName;
	static void* m_serializedData;
	static bool m_lastSerializationStatus;
};

#endif
