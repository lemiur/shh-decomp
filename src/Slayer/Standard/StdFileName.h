#ifndef STDFILENAME_H
#define STDFILENAME_H

struct TArchive;

enum CaseType {
	DONT_MODIFYCASE = 0,
	LOWERCASE = 1,
	UPPERCASE = 2,
}; // sizeof 0x4

enum AppendPathType {
	APPEND_SEPARATOR = 0,
	DONT_APPEND_SEPARATOR = 1,
}; // sizeof 0x4

enum AppendFileType {
	KEEP_EXT = 0,
	REMOVE_EXT = 1,
}; // sizeof 0x4

struct TString;
// The names of the Compare() flags are not recorded; these are invented.
enum
{
	COMPARE_EXT = 1,
	COMPARE_FILE = 2,
	COMPARE_PATH = 4, COMPARE_ALL = 0xF,
};

struct TFileName {
private:
	unsigned char useCase; /* +0x000 */
	unsigned char bAbsolutePath; /* +0x001 */
	short pathIndex; /* +0x002 */
	char fileComponent[48]; /* +0x004 */
	char extComponent[10]; /* +0x034 */
public:
	TFileName(const char* path, CaseType eLowerCase = LOWERCASE); // stdfilename.cpp:138
	TFileName(const TString& path, CaseType eLowerCase = LOWERCASE); // stdfilename.cpp:129
	TFileName(const TFileName& name, CaseType eLowerCase = LOWERCASE) { useCase = eLowerCase; Set(name); } // FUNCTION: SHH 0x10c9ef60
	TFileName(CaseType eLowerCase = LOWERCASE) { useCase = eLowerCase; Clear(); } // FUNCTION: SHH 0x100b7d70
	~TFileName() {} // FUNCTION: SHH 0x101333d0
	void Clear() { bAbsolutePath = false; pathIndex = -1; fileComponent[0] = 0; extComponent[0] = 0; } // FUNCTION: SHH 0x100b6b10
	static void InitRoot(const TString& root, bool ignoreCase); // stdfilename.cpp:151
	static const char* GetRoot(); // stdfilename.cpp:195
	static int GetRootLength(); // stdfilename.cpp:200
	static bool RootParent(); // stdfilename.cpp:205
	static bool RootChild(const TString& child); // stdfilename.cpp:238
	void SetRoot(const TString& root); // stdfilename.cpp:402
	void Set(const TFileName& filename); // stdfilename.cpp:444
	void Set(const TString& path); // stdfilename.cpp:417
	void Set(const char* path); // stdfilename.cpp:271
	void SetPath(const TFileName& newPath); // stdfilename.cpp:451
	void SetPath(const TString& path); // stdfilename.cpp:422
	void SetPath(const char* path); // stdfilename.cpp:301
	void SetFile(const TFileName& newFile); // stdfilename.cpp:457
	void SetFile(const TString& file); // stdfilename.cpp:427
	void SetFile(const char* file); // stdfilename.cpp:328
	void SetFileOnly(const TFileName& newFile); // stdfilename.cpp:463
	void SetFileOnly(const TString& file); // stdfilename.cpp:432
	void SetFileOnly(const char* file); // stdfilename.cpp:366
	void SetExt(const TFileName& newExt); // stdfilename.cpp:468
	void SetExt(const TString& ext); // stdfilename.cpp:437
	void SetExt(const char* ext); // stdfilename.cpp:372
	static char WrongSeparator(); // stdfilename.cpp:609
	static char CorrectSeparator(); // stdfilename.cpp:614
	bool IsValidPath() const; // stdfilename.h:149
	const char* ErrorPath() const; // stdfilename.cpp:620
	void GetFullFilePath(char* pOutput) const; // stdfilename.cpp:478
	const char* GetFullFilePath() const; // stdfilename.cpp:484
	const char* GetFullPath(AppendPathType appendSeparator) const; // stdfilename.cpp:551
	const char* GetPath() const; // stdfilename.cpp:664
	const char* GetLastDirName() const; // stdfilename.cpp:580
	const char* GetFile(AppendFileType appendExt = REMOVE_EXT) const; // stdfilename.cpp:652; the default is the PC assert text filename.GetFile() with a push of 1
	const char* GetFilePath(AppendFileType appendExt = KEEP_EXT) const; // stdfilename.cpp:630
	const char* GetExt(bool addExtSeparator) const; // stdfilename.cpp:669
	const char* GetAllComponents() const; // stdfilename.cpp:681
	int GetExtLen(bool addExtSeparator) const; // stdfilename.cpp:698
	int GetFileLen() const; // stdfilename.cpp:708
	int GetPathLen() const; // stdfilename.cpp:713
	int GetFilePathLen() const; // stdfilename.cpp:718
	bool IsAbsPath() const;
	void LowerCase(char* buffer); // stdfilename.cpp:180
	bool ParentPath(); // stdfilename.cpp:729
	void FileAppend(int number); // stdfilename.cpp:805
	void FileAppend(const TString& appendText); // stdfilename.cpp:790
	void FileAppend(const char* appendText); // stdfilename.cpp:798
	void PathAppend(int number); // stdfilename.cpp:779
	bool ChildPath(const TString& child); // stdfilename.cpp:774
	bool ChildPath(const char* child); // stdfilename.cpp:751
	bool isFileType(const char* compare) const; // stdfilename.cpp:816
	bool ComparePath(const TFileName& test) const; // stdfilename.cpp:834
	bool CompareFile(const TFileName& test) const; // stdfilename.cpp:829
	bool ComparePathFile(const TFileName& test) const; // stdfilename.cpp:839
	bool Compare(const TFileName& test, int with) const; // stdfilename.cpp:844
	void AppendPathSeparator(char* pathComponent); // stdfilename.cpp:855
	void RemovePathSeparator(char* pathComponent); // stdfilename.cpp:866
	bool ErrorCheckFile(); // stdfilename.cpp:876
	short AddToPathList(char* path); // stdfilename.cpp:922
	const char* GetPathFromIndex() const; // stdfilename.cpp:928
	unsigned int GetCrc32FromIndex() const; // stdfilename.cpp:934
protected:
	void _GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const; // stdfilename.cpp:497
	void _ConvertSeparators_and_Lowercase(char* buffer); // stdfilename.cpp:172
}; // sizeof 0x3E

bool Dir_Create(const TFileName& fileName);

#endif
