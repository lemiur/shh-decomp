// flags: /O2 /GS- /arch:SSE2
#line 3 "c:\\slayer\\PC\\Slayer\\Standard\\StdFileName.cpp"
// __FILE__ of this unit's asserts is the original PC path, set by the #line above.
#include <stdio.h>
#include "StdFileName.h"
#include "StdSimple.h"
#include "StdString.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include "StdCrcPathList.h"
#include "StdArchive.h"
#include "../StdOS/StdThreading.h"

// The names are from the asserts' condition text; the values from the code.
#define MAX_ROOT_LEN 64
#define MAX_PATH_LEN 160
#define MAX_FILE_LEN 48
#define MAX_EXT_LEN 10































// The names of the constant and of the buffers are not recorded, except MAX_THREAD_BULLSHIT in the assert.
#define MAX_THREAD_BULLSHIT 10

static char s_threadPathBuffer[MAX_THREAD_BULLSHIT][272];

static char* GetThreadPathBuffer()
{
	int threadIndex = Threading_GetCurrentThreadIndex();

	ASSERTMSG(threadIndex < MAX_THREAD_BULLSHIT, "Cheers");

	return s_threadPathBuffer[threadIndex];
}




























void L_ConvertSeparators_MakeLowerCase(char* buffer) // FUNCTION: SHH 0x100b6c00
{
	while (*buffer)
	{

		if (*buffer == '/')
		{

			*buffer = '\\';
		}
		else if (*buffer >= 'A' && *buffer <= 'Z')
			*buffer += 'a' - 'A';

		buffer++;
	}
}

void L_ConvertSeparators(char* buffer) // FUNCTION: SHH 0x100b6c40
{
	while (*buffer)
	{

		if (*buffer == '/')
			*buffer = '\\';
		buffer++;
	}
}









TFileName::TFileName(const TString& path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96b0
{
	useCase = eLowerCase;



	Set(path);
}

TFileName::TFileName(const char* path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96e0
{
	useCase = eLowerCase;



	Set(path);
}





void TFileName::InitRoot(const TString& root, bool ignoreCase) // FUNCTION: SHH 0x100b7da0
{
	char temp[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));



	ASSERT(root.Length() < 256);
	StrCpy(temp, *root);

	if (ignoreCase)
		L_ConvertSeparators_MakeLowerCase(temp);
	else
		L_ConvertSeparators(temp);

	IStandard->base.SetRoot(temp);

	Log(TString("Root dir is now : %s", GetRoot()));
}

void TFileName::_ConvertSeparators_and_Lowercase(char* buffer) // FUNCTION: SHH 0x100b6c70
{
	if (!useCase) L_ConvertSeparators(buffer);
	else L_ConvertSeparators_MakeLowerCase(buffer);

}


void TFileName::LowerCase(char* buffer) // FUNCTION: SHH 0x100b6cb0
{

	if (useCase)
	{
		while (*buffer)
		{
			if (*buffer >= 'A' && *buffer <= 'Z')
			{
				*buffer += 'a' - 'A';
			}
			buffer++;
		}
	}
}
const char* TFileName::GetRoot() // FUNCTION: SHH 0x100b6cf0
{
	return IStandard->base.GetRoot();
}

int TFileName::GetRootLength() // FUNCTION: SHH 0x100b6d00
{
	return IStandard->base.GetRootLength();
}

bool TFileName::RootParent() // STUB: SHH 0x100b6d10 (97%: the EH states and slots of the two Log temporaries are swapped)
{
	bool restore = false;
	int len = GetRootLength();

	ASSERTMSG(len!=0, TString("FILENAME ERROR: root has no content specified"));

	char tmpRoot[256];

	StrCpy(tmpRoot, GetRoot());

	if (len && tmpRoot[len - 1] == '\\')
	{
		tmpRoot[len - 1] = 0;
		restore = true;
	}

	char* p = StrRChr(tmpRoot, '\\');
	if (p)
	{

		p[1] = 0;
		IStandard->base.SetRoot(tmpRoot);
		Log(TString("Root dir is now : %s", GetRoot()));
		return true;
	}
	Log(TString("No Root Found in %s", tmpRoot));

	if (restore == true)
		tmpRoot[len - 1] = '\\';
	return false;
}

bool TFileName::RootChild(const TString& child) // FUNCTION: SHH 0x100b7020
{
	ASSERTMSG(child.Length()!=0, TString("FILENAME ERROR: child has no content specified"));
	char tmpBuffer[256];
	char tmpRoot[256];
	ASSERT(child.Length() < 256);
	StrCpy(tmpBuffer, *child);



	L_ConvertSeparators_MakeLowerCase(tmpBuffer);

	StrCpy(tmpRoot, GetRoot());
	StrCat(tmpRoot, tmpBuffer);

	int len = StrLen(tmpRoot);

	if (len && tmpRoot[len - 1] != '\\')
	{
		tmpRoot[len++] = '\\';
		tmpRoot[len] = 0;
	}

	IStandard->base.SetRoot(tmpRoot);

	Log(TString("Root dir is now : %s", GetRoot()));

	return true;
}




void TFileName::Set(const char* path) // FUNCTION: SHH 0x100b9330
{
	char workpath[272];
	StrCpy(workpath, path);

	_ConvertSeparators_and_Lowercase(workpath);

	Clear();


	char* file = StrRChr(workpath, '\\');
	if (file)
	{





		*file = 0;
		file++;


		SetFile(file);

		SetPath(workpath);
	}
	else
		SetFile(workpath);
}

void TFileName::SetPath(const char* path) // FUNCTION: SHH 0x100b8010
{
	ASSERTMSG((path!=NULL) && (StrLen(path)<MAX_PATH_LEN), TString("FILEERROR: path <%s> overflows buffer", path));
	char pathComponent[MAX_PATH_LEN];

	StrNCpy(pathComponent, path, MAX_PATH_LEN - 1);

	_ConvertSeparators_and_Lowercase(pathComponent);


	AppendPathSeparator(pathComponent);
	if (StrChr(path, ':'))


		bAbsolutePath = true;








	pathIndex = AddToPathList(pathComponent);
}


void TFileName::SetFile(const char* file) // FUNCTION: SHH 0x100b8e80
{
	ASSERTMSG((file!=NULL) && (StrLen(file)<MAX_FILE_LEN), TString("FILEERROR: filename <%s> overflows buffer", file));

	char workpath[272];

	StrCpy(workpath, file);

	_ConvertSeparators_and_Lowercase(workpath);



	char* tmp = StrChr(workpath, ':');
	ASSERTMSG(!tmp, TString("Incoming path '%s' contains legacy ':' character!", file));

	tmp = StrRChr(workpath, '\\');
	if (tmp)
	{

		*tmp = 0;
		ChildPath(workpath);


		tmp++;
		StrCpy(workpath, tmp);
	}


	tmp = StrRChr(workpath, '.');
	if (tmp)
	{
		StrNCpy(extComponent, tmp, MAX_EXT_LEN);
		extComponent[MAX_EXT_LEN - 1] = 0;
		*tmp = 0;
	}
	StrCpy(fileComponent, workpath);
}

void TFileName::SetFileOnly(const char* file) // FUNCTION: SHH 0x100b72c0
{
	StrCpy(fileComponent, file);
	LowerCase(fileComponent);
}

void TFileName::SetExt(const char* ext) // STUB: SHH 0x100b7310 (register allocation: retail keeps ext in ebp and this in esi)
{
	ASSERTMSG((ext!=NULL) && (StrLen(ext)<MAX_EXT_LEN), TString("FILEERROR: extension name <%s> overflows buffer", ext));

	if (ext[0] == 0)
	{
		extComponent[0] = 0;
		return;
	}

	if (ext[0] == '.')
	{

		StrNCpy(extComponent, ext, MAX_EXT_LEN);
	}
	else
	{
		extComponent[0] = '.';


		StrNCpy(extComponent + 1, ext, MAX_EXT_LEN - 1);
	}
	extComponent[MAX_EXT_LEN - 1] = 0;
	LowerCase(extComponent);
}





void TFileName::SetRoot(const TString& root) // FUNCTION: SHH 0x100b7470
{
	char buffer[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));

	ASSERTMSG(root.Length()<MAX_ROOT_LEN, TString("FILEERROR: rootname overflows buffer"));


	StrCpy(buffer, *root);
	_ConvertSeparators_and_Lowercase(buffer);

	IStandard->base.SetRoot(buffer);
}

void TFileName::Set(const TString& path) // FUNCTION: SHH 0x100b9410
{
	Set(*path);
}

void TFileName::SetPath(const TString& path) // FUNCTION: SHH 0x100b8200
{
	SetPath(*path);
}

void TFileName::SetFile(const TString& file) // FUNCTION: SHH 0x100b9160
{
	SetFile(*file);
}

void TFileName::SetFileOnly(const TString& file) // FUNCTION: SHH 0x100b76e0
{
	SetFileOnly(*file);
}

void TFileName::SetExt(const TString& ext) // FUNCTION: SHH 0x100b7700
{	SetExt(*ext);
}




void TFileName::Set(const TFileName& filename) // FUNCTION: SHH 0x100b9180
{
	SetPath(filename);
	SetFileOnly(filename);
	SetExt(filename);
}

void TFileName::SetPath(const TFileName& newPath) // FUNCTION: SHH 0x100b7720
{
	pathIndex = newPath.pathIndex;
	bAbsolutePath = newPath.bAbsolutePath;
}

void TFileName::SetFile(const TFileName& newFile) // FUNCTION: SHH 0x100b8220
{
	StrCpy(fileComponent, newFile.fileComponent);
	StrCpy(extComponent, newFile.extComponent);
}

void TFileName::SetFileOnly(const TFileName& newFile) // FUNCTION: SHH 0x100b8260
{
	StrCpy(fileComponent, newFile.fileComponent);
}

void TFileName::SetExt(const TFileName& newExt) // FUNCTION: SHH 0x100b8280
{
	StrNCpy(extComponent, newExt.extComponent, sizeof(extComponent) - 1);
	extComponent[sizeof(extComponent) - 1] = 0;
}





void TFileName::GetFullFilePath(char* pOutput) const // FUNCTION: SHH 0x100b91d0
{
	_GetFullFilePath_OptionalErrors(pOutput, true);
}


const char* TFileName::GetFullFilePath() const // FUNCTION: SHH 0x100b91f0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, true);
	return buffer;
}






void TFileName::_GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const // FUNCTION: SHH 0x100b82b0
{
	if (bAbsolutePath)
	{

		StrCpy(fullPathName, GetPath());
		StrCat(fullPathName, fileComponent);
		StrCat(fullPathName, extComponent);

		return;
	}
	if (bLogErrors && fileComponent[0] == 0)
	{
		Warning(WARNING_Programming, TString("FILENAME ERROR: no file name specified"));
	}

	StrCpy(fullPathName, GetRoot());
	const char* path = GetPath();

	int len = StrLen(fullPathName);
	if (len == 0)
	{
		if (bLogErrors)
			Log(TString("FILENAME ERROR: no root directory specified, forced to using relative for this file operation: %s", fullPathName));
	}
	else
	{


		bool rootSeparator = fullPathName[len - 1] == '\\';


		bool pathSeparator = path[0] == '\\';


		if (rootSeparator && pathSeparator)
		{
			fullPathName[len - 1] = 0;
		}
		else if (!rootSeparator && !pathSeparator)
		{

			fullPathName[len] = '\\';
			fullPathName[len + 1] = 0;
		}
	}

	StrCat(fullPathName, path);
	StrCat(fullPathName, fileComponent);
	StrCat(fullPathName, extComponent);

}


const char* TFileName::GetFullPath(AppendPathType appendSeparator) const // FUNCTION: SHH 0x100b8550
{
	char* buffer = GetThreadPathBuffer();

	if (bAbsolutePath)
	{
		return GetPath();
	}



	ASSERTMSG(GetRootLength()!=0, TString("FILENAME ERROR: no root directory"));

	StrCpy(buffer, GetRoot());

	StrCat(buffer, GetPath());
	if (appendSeparator == DONT_APPEND_SEPARATOR)
	{
		int len = StrLen(buffer);


		if (len)
			buffer[len - 1] = 0;
	}


	return buffer;
}

const char* TFileName::GetLastDirName() const // FUNCTION: SHH 0x100b8700
{
	char* buffer = GetThreadPathBuffer();


	char* path = (char*)GetPath();





	int len = StrLen(path);
	if (len && path[len - 1] == '\\')
		path[len - 1] = 0;


	char* dir = StrRChr(path, '\\');
	if (dir == NULL)
		StrCpy(buffer, path);
	else
		StrCpy(buffer, dir + 1);


	if (len && path[len - 1] == 0)
		path[len - 1] = '\\';

	return buffer;
}

char TFileName::WrongSeparator() // FUNCTION: SHH 0x100b7740
{
	return '/';
}

char TFileName::CorrectSeparator() // FUNCTION: SHH 0x100b7750
{
	return '\\';
}


const char* TFileName::ErrorPath() const // FUNCTION: SHH 0x100b87a0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, false);
	return buffer;
}



const char* TFileName::GetFilePath(AppendFileType appendExt) const // FUNCTION: SHH 0x100b9210
{
	char* buffer = GetThreadPathBuffer();


	if (!bAbsolutePath)
	{
		StrCpy(buffer, GetPath());
		StrCat(buffer, fileComponent);

		if (appendExt == KEEP_EXT)
			StrCat(buffer, extComponent);
	}
	else
	{
		GetFullFilePath();
	}

	return buffer;
}


const char* TFileName::GetFile(AppendFileType appendExt) const // FUNCTION: SHH 0x100b7760
{
	if (appendExt == REMOVE_EXT)
		return fileComponent;

	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}

const char* TFileName::GetPath() const // FUNCTION: SHH 0x100b87c0
{
	return GetPathFromIndex();
}

const char* TFileName::GetExt(bool addExtSeparator) const // FUNCTION: SHH 0x100b77b0
{
	if (addExtSeparator != true)
		if (extComponent[0])
			return extComponent + 1;
	return extComponent;
}





const char* TFileName::GetAllComponents() const // FUNCTION: SHH 0x100b87f0
{
	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, GetPath());
	StrCat(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}








int TFileName::GetExtLen(bool addExtSeparator) const // FUNCTION: SHH 0x100b77d0
{
	int len = StrLen(extComponent);


	if (!addExtSeparator && len)
		len--;

	return len;
}
int TFileName::GetFileLen() const // FUNCTION: SHH 0x100b7800
{
	return StrLen(fileComponent);
}

int TFileName::GetPathLen() const // FUNCTION: SHH 0x100b8850
{
	return StrLen(GetPath());
}

int TFileName::GetFilePathLen() const // FUNCTION: SHH 0x100b92a0
{

	return StrLen(GetFilePath(KEEP_EXT));
}






bool TFileName::ParentPath() // FUNCTION: SHH 0x100b8880
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];

	StrCpy(pathComponent, GetPath());

	if (pathComponent[0] == 0) return false;

	RemovePathSeparator(pathComponent);
	char* p = StrRChr(pathComponent, '\\');

	if (p)
		p[1] = 0;
	else pathComponent[0] = 0;


	pathIndex = AddToPathList(pathComponent);

	return true;
}

bool TFileName::ChildPath(const char* child) // FUNCTION: SHH 0x100b8a50
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];

	if (child[0] == '\\') child++;


	StrCpy(pathComponent, GetPath());

	AppendPathSeparator(pathComponent);

	StrCat(pathComponent, child);

	LowerCase(pathComponent);

	AppendPathSeparator(pathComponent);

	pathIndex = AddToPathList(pathComponent);

	return true;
}

bool TFileName::ChildPath(const TString& child) // FUNCTION: SHH 0x100b8c60
{
	return ChildPath(*child);
}

void TFileName::PathAppend(int number) // FUNCTION: SHH 0x100b8c80
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];


	sprintf(pathComponent, "%s%d", GetPath(), number);

	pathIndex = AddToPathList(pathComponent);
}

void TFileName::FileAppend(const TString& appendText) // FUNCTION: SHH 0x100b7810
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, *appendText);

}

void TFileName::FileAppend(const char* appendText) // FUNCTION: SHH 0x100b7920
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, appendText);
}

void TFileName::FileAppend(int number) // FUNCTION: SHH 0x100b7a30
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char tmpStr[32];


	sprintf(tmpStr, "%d", number);

	StrCat(fileComponent, tmpStr);
}

bool TFileName::isFileType(const char* compare) const // FUNCTION: SHH 0x100b7b50
{

	if (compare[0] == '.')
	{
		return StrICmp(extComponent, compare) == 0;
	}
	else
	{
		return StrICmp(extComponent + 1, compare) == 0;
	}
}

bool TFileName::CompareFile(const TFileName& test) const // FUNCTION: SHH 0x100b7ba0
{
	return StrCmp(fileComponent, test.fileComponent) == 0;
}

bool TFileName::ComparePath(const TFileName& test) const // FUNCTION: SHH 0x100b7bd0
{
	return pathIndex == test.pathIndex;
}

bool TFileName::ComparePathFile(const TFileName& test) const // FUNCTION: SHH 0x100b8e00
{
	return Compare(test, COMPARE_PATH | COMPARE_FILE | COMPARE_EXT);
}

bool TFileName::Compare(const TFileName& test, int with) const // FUNCTION: SHH 0x100b7bf0
{
	if ((with & COMPARE_PATH) && !ComparePath(test))
		return false;
	if ((with & COMPARE_FILE) && !CompareFile(test))
		return false;
	if ((with & COMPARE_EXT) && StrCmp(GetExt(false), test.GetExt(false)) != 0)
		return false;

	return true;
}
void TFileName::AppendPathSeparator(char* pathComponent) // FUNCTION: SHH 0x100b7c80
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] != '\\')
	{
		pathComponent[len] = '\\';

		pathComponent[len + 1] = 0;
	}
}

void TFileName::RemovePathSeparator(char* pathComponent) // FUNCTION: SHH 0x100b7cb0
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] == '\\')
	{
		pathComponent[len - 1] = 0;
	}
}


bool TFileName::ErrorCheckFile() // FUNCTION: SHH 0x100b7ce0
{





































	return false;
}





short TFileName::AddToPathList(char* path) // FUNCTION: SHH 0x100b7cf0
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->AddString(path);
}

const char* TFileName::GetPathFromIndex() const // FUNCTION: SHH 0x100b7d10
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetString(pathIndex);
}

unsigned int TFileName::GetCrc32FromIndex() const // FUNCTION: SHH 0x100b7d40
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetCrc32(pathIndex);
}








TArchive& operator<<(TArchive& archive, TFileName& fileName) // FUNCTION: SHH 0x100b9430
{
	archive.LabelBegin("TFileName");

	if (archive.IsReading())
	{
		int len;
		archive << len;
		if (len == 0)
		{
			fileName.Clear();
		}
		else
		{
			char buffer[1024];

			ASSERTMSG(len < 1024, TString("Filename length > 1024 characters: probably corrupt pack file!"));
			archive.Serialize(buffer, len);



			buffer[len] = 0;

			fileName.Clear();
			fileName.Set(buffer);
		}
	}
	else
	{
		const char* path = fileName.GetAllComponents();
		int len = StrLen(path);
		archive << len;
		if (len)
			archive.Serialize((void*)path, len);
	}
	archive.LabelEnd();

	return archive;
}

TArchive& operator<<(TArchive& archive, TFileName*& pFilename) // FUNCTION: SHH 0x100b9620
{
	if (archive.IsReading())
	{
		if (pFilename == NULL)
			pFilename = new TFileName;
	}

	archive << *pFilename;

	return archive;
}
