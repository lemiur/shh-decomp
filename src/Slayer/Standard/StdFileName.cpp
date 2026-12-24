// flags: /O2 /Ob2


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
// Returns the calling thread's own buffer for a path. The next function that returns a path overwrites it.
static char* GetThreadPathBuffer()
{
	int threadIndex = Threading_GetCurrentThreadIndex();

	ASSERTMSG(threadIndex < MAX_THREAD_BULLSHIT, "Cheers");

	return s_threadPathBuffer[threadIndex];
}



























// Changes every slash in the text to a backslash and every capital letter A to Z to lower case.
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
// Changes every slash in the text to a backslash and leaves the case alone.
void L_ConvertSeparators(char* buffer) // FUNCTION: SHH 0x100b6c40
{
	while (*buffer)
	{

		if (*buffer == '/')
			*buffer = '\\';
		buffer++;
	}
}







// Splits a path into folder, file name and extension. Unless eLowerCase is DONT_MODIFYCASE, everything is
// changed to lower case.
TFileName::TFileName(const TString& path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96b0
{
	useCase = eLowerCase;



	Set(path);
}
// Splits a path into folder, file name and extension, and changes it to lower case if asked to.
TFileName::TFileName(const char* path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96e0
{
	useCase = eLowerCase;



	Set(path);
}



// Sets the root folder that all relative file names start from, unless the root is locked. ignoreCase changes
// it to lower case.
void TFileName::InitRoot(const TString& root, bool ignoreCase) // FUNCTION: SHH 0x100b7da0
{
	char temp[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));



	ASSERT(root.Length() < 256);
	StrCpy(temp, root.GetBufPtr());

	if (ignoreCase)
		L_ConvertSeparators_MakeLowerCase(temp);
	else
		L_ConvertSeparators(temp);

	IStandard->base.SetRoot(temp);

	Log(TString("Root dir is now : %s", GetRoot()));
}
// Changes slashes to backslashes, and letters to lower case unless this name keeps its case.
void TFileName::_ConvertSeparators_and_Lowercase(char* buffer) // FUNCTION: SHH 0x100b6c70
{
	if (!useCase) L_ConvertSeparators(buffer);
	else L_ConvertSeparators_MakeLowerCase(buffer);

}

// Changes the text to lower case, unless this name keeps its case.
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
// Returns the number of characters in the root folder's path.
int TFileName::GetRootLength() // FUNCTION: SHH 0x100b6d00
{
	return IStandard->base.GetRootLength();
}
// Moves the root folder one level up. Returns false and changes nothing when there is no folder above it.
bool TFileName::RootParent() // FUNCTION: SHH 0x100b6d10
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
	if (p) p[1] = 0;
	else
	{
		Log(TString("No Root Found in %s", tmpRoot));
		if (restore == true) tmpRoot[len - 1] = '\\';
		return false;
	}

	IStandard->base.SetRoot(tmpRoot);

	Log(TString("Root dir is now : %s", GetRoot()));

	return true;
}
// Moves the root folder down into the given subfolder, in lower case. Always returns true.
bool TFileName::RootChild(const TString& child) // FUNCTION: SHH 0x100b7020
{
	ASSERTMSG(child.Length()!=0, TString("FILENAME ERROR: child has no content specified"));
	char tmpBuffer[256];
	char tmpRoot[256];
	ASSERT(child.Length() < 256);
	StrCpy(tmpBuffer, child.GetBufPtr());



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


// Replaces the whole name with a path, split at its last backslash into the folder and the file name. The
// extension is split off the file name and kept separately.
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
// Sets the folder and leaves file name and extension alone. A path with a drive letter becomes absolute.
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

// Sets the file name, and the extension if there is one. Folders in front of the name are added to the path.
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
// Sets the file name without looking for a folder or an extension in it.
void TFileName::SetFileOnly(const char* file) // FUNCTION: SHH 0x100b72c0
{
	StrCpy(fileComponent, file);
	LowerCase(fileComponent);
}
// Sets the extension, given with or without its dot; an empty text removes it.
void TFileName::SetExt(const char* ext) // FUNCTION: SHH 0x100b7310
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
		extComponent[MAX_EXT_LEN - 1] = 0;
	}
	else
	{

		extComponent[0] = '.';
		StrNCpy(extComponent + 1, ext, MAX_EXT_LEN - 1);
		extComponent[MAX_EXT_LEN - 1] = 0;
	}

	LowerCase(extComponent);
}


// Sets the root folder that all file names share, not just this one. Asserts when it is empty or has 64
// characters or more.
void TFileName::SetRoot(const TString& root) // FUNCTION: SHH 0x100b7470
{
	char buffer[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));

	ASSERTMSG(root.Length()<MAX_ROOT_LEN, TString("FILEERROR: rootname overflows buffer"));


	StrCpy(buffer, root.GetBufPtr());
	_ConvertSeparators_and_Lowercase(buffer);

	IStandard->base.SetRoot(buffer);
}
// Replaces the whole name with the path in the string.
void TFileName::Set(const TString& path) // FUNCTION: SHH 0x100b9410
{
	Set(path.GetBufPtr());
}
// Sets the folder from the string; the file name and extension stay the same.
void TFileName::SetPath(const TString& path) // FUNCTION: SHH 0x100b8200
{
	SetPath(path.GetBufPtr());
}
// Sets the file name from the string, and the extension if it contains one.
void TFileName::SetFile(const TString& file) // FUNCTION: SHH 0x100b9160
{
	SetFile(file.GetBufPtr());
}
// Sets the file name without splitting off an extension; in lower case, unless this name keeps its case.
void TFileName::SetFileOnly(const TString& file) // FUNCTION: SHH 0x100b76e0
{
	SetFileOnly(file.GetBufPtr());
}
// Sets the extension from the string, which may start with a dot.
void TFileName::SetExt(const TString& ext) // FUNCTION: SHH 0x100b7700
{	SetExt(ext.GetBufPtr());
}



// Copies folder, file name and extension from another name, but not its choice of case.
void TFileName::Set(const TFileName& filename) // FUNCTION: SHH 0x100b9180
{
	SetPath(filename);
	SetFileOnly(filename);
	SetExt(filename);
}
// Takes over the folder of another file name, including whether it is absolute.
void TFileName::SetPath(const TFileName& newPath) // FUNCTION: SHH 0x100b7720
{
	pathIndex = newPath.pathIndex;
	bAbsolutePath = newPath.bAbsolutePath;
}
// Takes over the file name and extension of another file name, but not its folder.
void TFileName::SetFile(const TFileName& newFile) // FUNCTION: SHH 0x100b8220
{
	StrCpy(fileComponent, newFile.fileComponent);
	StrCpy(extComponent, newFile.extComponent);
}
// Takes over the file name of another file name, without folder and extension.
void TFileName::SetFileOnly(const TFileName& newFile) // FUNCTION: SHH 0x100b8260
{
	StrCpy(fileComponent, newFile.fileComponent);
}
// Takes over the extension of another file name.
void TFileName::SetExt(const TFileName& newExt) // FUNCTION: SHH 0x100b8280
{
	StrNCpy(extComponent, newExt.extComponent, sizeof(extComponent) - 1);
	extComponent[sizeof(extComponent) - 1] = 0;
}




// Writes the full path, from the root folder or drive to the extension, into the caller's buffer.
void TFileName::GetFullFilePath(char* pOutput) const // FUNCTION: SHH 0x100b91d0
{
	_GetFullFilePath_OptionalErrors(pOutput, true);
}

// Returns the full path in this thread's path buffer; it is valid only until the next call of this kind.
const char* TFileName::GetFullFilePath() const // FUNCTION: SHH 0x100b91f0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, true);
	return buffer;
}




// Joins root folder, folder, file name and extension into the full path, with exactly one backslash after the
// root. An absolute name is used without the root. bLogErrors reports a missing file name or root folder.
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

// Returns the full path of the folder, with or without its last backslash; an absolute path always keeps it.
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
// Returns the name of the innermost folder in the path, without backslashes.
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
// Returns the slash, which is replaced in all file names.
char TFileName::WrongSeparator() // FUNCTION: SHH 0x100b7740
{
	return '/';
}
// Returns the backslash, which separates folders in all file names.
char TFileName::CorrectSeparator() // FUNCTION: SHH 0x100b7750
{
	return '\\';
}

// Returns the full path for use in an error message, without logging errors about the name itself.
const char* TFileName::ErrorPath() const // FUNCTION: SHH 0x100b87a0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, false);
	return buffer;
}

// Returns folder and file name without the root folder, with or without the extension. An absolute name is
// returned in full, always with its extension.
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

// Returns the file name without its folder, and with the extension only when KEEP_EXT is given.
const char* TFileName::GetFile(AppendFileType appendExt) const // FUNCTION: SHH 0x100b7760
{
	if (appendExt == REMOVE_EXT)
		return fileComponent;

	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}
// Returns the folder as stored in the list of paths, with a backslash at the end.
const char* TFileName::GetPath() const // FUNCTION: SHH 0x100b87c0
{
	return GetPathFromIndex();
}
// Returns the extension, with its dot when addExtSeparator is true.
const char* TFileName::GetExt(bool addExtSeparator) const // FUNCTION: SHH 0x100b77b0
{
	if (addExtSeparator != true)
		if (extComponent[0])
			return extComponent + 1;
	return extComponent;
}




// Returns folder, file name and extension without the root folder. This is the text that is stored in archives.
const char* TFileName::GetAllComponents() const // FUNCTION: SHH 0x100b87f0
{
	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, GetPath());
	StrCat(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}







// Returns the length of the extension; its dot counts only when addExtSeparator is true.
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
// Returns the length of the folder part, with the backslash at its end.
int TFileName::GetPathLen() const // FUNCTION: SHH 0x100b8850
{
	return StrLen(GetPath());
}
// Returns the length of folder, file name and extension together, without the root folder.
int TFileName::GetFilePathLen() const // FUNCTION: SHH 0x100b92a0
{

	return StrLen(GetFilePath(KEEP_EXT));
}




// Moves the name one folder up; the file name stays the same. Returns false when it has no folder. The path
// must not be absolute.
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
// Adds a subfolder to the end of the path, which must not be absolute. Always returns true.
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
// Adds the subfolder in the string to the end of the path.
bool TFileName::ChildPath(const TString& child) // FUNCTION: SHH 0x100b8c60
{
	return ChildPath(child.GetBufPtr());
}
// Adds a number to the end of the path text, after its last backslash. No backslash is added behind it.
void TFileName::PathAppend(int number) // FUNCTION: SHH 0x100b8c80
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];


	sprintf(pathComponent, "%s%d", GetPath(), number);

	pathIndex = AddToPathList(pathComponent);
}
// Adds the string to the end of the file name, in front of the extension.
void TFileName::FileAppend(const TString& appendText) // FUNCTION: SHH 0x100b7810
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, appendText.GetBufPtr());

}
// Adds the text to the end of the file name, in front of the extension.
void TFileName::FileAppend(const char* appendText) // FUNCTION: SHH 0x100b7920
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, appendText);
}
// Adds a number to the end of the file name, in front of the extension.
void TFileName::FileAppend(int number) // FUNCTION: SHH 0x100b7a30
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char tmpStr[32];


	sprintf(tmpStr, "%d", number);

	StrCat(fileComponent, tmpStr);
}
// Returns true when the file has this extension, given with or without the dot; case does not matter.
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
// Returns true when both have the same file name, without looking at folder and extension.
bool TFileName::CompareFile(const TFileName& test) const // FUNCTION: SHH 0x100b7ba0
{
	return StrCmp(fileComponent, test.fileComponent) == 0;
}
// Returns true when both are in the same folder, by comparing their places in the shared list of paths.
bool TFileName::ComparePath(const TFileName& test) const // FUNCTION: SHH 0x100b7bd0
{
	return pathIndex == test.pathIndex;
}
// Returns true when folder, file name and extension are all the same.
bool TFileName::ComparePathFile(const TFileName& test) const // FUNCTION: SHH 0x100b8e00
{
	return Compare(test, COMPARE_PATH | COMPARE_FILE | COMPARE_EXT);
}
// Compares the parts chosen by the COMPARE_ flags; returns true when all of these are the same.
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
// Cuts off the backslash at the end of the path, if there is one.
void TFileName::RemovePathSeparator(char* pathComponent) // FUNCTION: SHH 0x100b7cb0
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] == '\\')
	{
		pathComponent[len - 1] = 0;
	}
}

// Checks nothing and always returns false.
bool TFileName::ErrorCheckFile() // FUNCTION: SHH 0x100b7ce0
{





































	return false;
}



// Adds a folder to the list that all file names share, unless it is in there already. Returns its index, which
// is what a file name stores.
short TFileName::AddToPathList(char* path) // FUNCTION: SHH 0x100b7cf0
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->AddString(path);
}
// Returns the text of the folder from the shared list, or an empty string when no folder is set.
const char* TFileName::GetPathFromIndex() const // FUNCTION: SHH 0x100b7d10
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetString(pathIndex);
}
// Returns the checksum of the folder text from the shared list, or 0 when no folder is set.
unsigned int TFileName::GetCrc32FromIndex() const // FUNCTION: SHH 0x100b7d40
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetCrc32(pathIndex);
}







// Reads or writes a file name as one text, without the root folder. An empty name is stored as length 0 only.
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
// Reads or writes the file name that is pointed to; when reading into a null pointer, creates it first.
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
