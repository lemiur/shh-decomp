#ifndef RNDMOVIEFILE_H
#define RNDMOVIEFILE_H

struct TArchive;
struct TArchiveReadFile;
struct TFileName;

struct TRndMovieFile
{
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
	TRndMovieFile();
	~TRndMovieFile();
	void LoadFromArchive(TArchiveReadFile& archive, int archiveLength);
	void* m_pMovieFileData;
	int m_movieFileSize;
};

#endif
