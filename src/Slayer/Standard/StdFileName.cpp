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




































// The names of the constant and of the buffers are not recorded, except MAX_THREAD_BULLSHIT in the assert.
#define MAX_THREAD_BULLSHIT 10

static char s_threadPathBuffer[MAX_THREAD_BULLSHIT][272];

static char* GetThreadPathBuffer()
{
	int threadIndex = Threading_GetCurrentThreadIndex();

	ASSERTMSG(threadIndex < MAX_THREAD_BULLSHIT, "Cheers");

	return s_threadPathBuffer[threadIndex];
}





























void L_ConvertSeparators_MakeLowerCase(char* buffer) // STUB: SHH 0x100b6c00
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

void L_ConvertSeparators(char* buffer) // STUB: SHH 0x100b6c40
{
	while (*buffer)
	{

		if (*buffer == '/')
			*buffer = '\\';
		buffer++;
	}
}









TFileName::TFileName(const TString& path, CaseType eLowerCase) // STUB: SHH 0x100b96b0
{
	useCase = eLowerCase;



	Set(path);
}

TFileName::TFileName(const char* path, CaseType eLowerCase) // STUB: SHH 0x100b96e0
{
	useCase = eLowerCase;



	Set(path);
}


























void TFileName::_ConvertSeparators_and_Lowercase(char* buffer) // STUB: SHH 0x100b6c70
{
	if (!useCase) L_ConvertSeparators(buffer);
	else L_ConvertSeparators_MakeLowerCase(buffer);

}


void TFileName::LowerCase(char* buffer) // STUB: SHH 0x100b6cb0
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
const char* TFileName::GetRoot() // STUB: SHH 0x100b6cf0
{
	return IStandard->base.GetRoot();
}

int TFileName::GetRootLength() // STUB: SHH 0x100b6d00
{
	return IStandard->base.GetRootLength();
}


































































































































































void TFileName::SetFileOnly(const char* file) // STUB: SHH 0x100b72c0
{
	StrCpy(fileComponent, file);
	LowerCase(fileComponent);
}














































void TFileName::Set(const TString& path) // STUB: SHH 0x100b9410
{
	Set(*path);
}

void TFileName::SetPath(const TString& path) // STUB: SHH 0x100b8200
{
	SetPath(*path);
}

void TFileName::SetFile(const TString& file) // STUB: SHH 0x100b9160
{
	SetFile(*file);
}

void TFileName::SetFileOnly(const TString& file) // STUB: SHH 0x100b76e0
{
	SetFileOnly(*file);
}

void TFileName::SetExt(const TString& ext) // STUB: SHH 0x100b7700
{	SetExt(*ext);
}




void TFileName::Set(const TFileName& filename) // STUB: SHH 0x100b9180
{
	SetPath(filename);
	SetFileOnly(filename);
	SetExt(filename);
}

void TFileName::SetPath(const TFileName& newPath) // STUB: SHH 0x100b7720
{
	pathIndex = newPath.pathIndex;
	bAbsolutePath = newPath.bAbsolutePath;
}

void TFileName::SetFile(const TFileName& newFile) // STUB: SHH 0x100b8220
{
	StrCpy(fileComponent, newFile.fileComponent);
	StrCpy(extComponent, newFile.extComponent);
}

void TFileName::SetFileOnly(const TFileName& newFile) // STUB: SHH 0x100b8260
{
	StrCpy(fileComponent, newFile.fileComponent);
}

void TFileName::SetExt(const TFileName& newExt) // STUB: SHH 0x100b8280
{
	StrNCpy(extComponent, newExt.extComponent, sizeof(extComponent) - 1);
	extComponent[sizeof(extComponent) - 1] = 0;
}





void TFileName::GetFullFilePath(char* pOutput) const // STUB: SHH 0x100b91d0
{
	_GetFullFilePath_OptionalErrors(pOutput, true);
}


const char* TFileName::GetFullFilePath() const // STUB: SHH 0x100b91f0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, true);
	return buffer;
}






















































































































char TFileName::WrongSeparator() // STUB: SHH 0x100b7740
{
	return '/';
}

char TFileName::CorrectSeparator() // STUB: SHH 0x100b7750
{
	return '\\';
}


const char* TFileName::ErrorPath() const // STUB: SHH 0x100b87a0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, false);
	return buffer;
}

























const char* TFileName::GetFile(AppendFileType appendExt) const // STUB: SHH 0x100b7760
{
	if (appendExt == REMOVE_EXT)
		return fileComponent;

	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}

const char* TFileName::GetPath() const // STUB: SHH 0x100b87c0
{
	return GetPathFromIndex();
}

const char* TFileName::GetExt(bool addExtSeparator) const // STUB: SHH 0x100b77b0
{
	if (addExtSeparator != true)
		if (extComponent[0])
			return extComponent + 1;
	return extComponent;
}





const char* TFileName::GetAllComponents() const // STUB: SHH 0x100b87f0
{
	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, GetPath());
	StrCat(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}








int TFileName::GetExtLen(bool addExtSeparator) const // STUB: SHH 0x100b77d0
{
	int len = StrLen(extComponent);


	if (!addExtSeparator && len)
		len--;

	return len;
}
int TFileName::GetFileLen() const // STUB: SHH 0x100b7800
{
	return StrLen(fileComponent);
}

int TFileName::GetPathLen() const // STUB: SHH 0x100b8850
{
	return StrLen(GetPath());
}



































































































bool TFileName::isFileType(const char* compare) const // STUB: SHH 0x100b7b50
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

bool TFileName::CompareFile(const TFileName& test) const // STUB: SHH 0x100b7ba0
{
	return StrCmp(fileComponent, test.fileComponent) == 0;
}

bool TFileName::ComparePath(const TFileName& test) const // STUB: SHH 0x100b7bd0
{
	return pathIndex == test.pathIndex;
}

bool TFileName::ComparePathFile(const TFileName& test) const // STUB: SHH 0x100b8e00
{
	return Compare(test, COMPARE_PATH | COMPARE_FILE | COMPARE_EXT);
}

bool TFileName::Compare(const TFileName& test, int with) const // STUB: SHH 0x100b7bf0
{
	if ((with & COMPARE_PATH) && !ComparePath(test))
		return false;
	if ((with & COMPARE_FILE) && !CompareFile(test))
		return false;
	if ((with & COMPARE_EXT) && StrCmp(GetExt(false), test.GetExt(false)) != 0)
		return false;

	return true;
}
void TFileName::AppendPathSeparator(char* pathComponent) // STUB: SHH 0x100b7c80
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] != '\\')
	{
		pathComponent[len] = '\\';

		pathComponent[len + 1] = 0;
	}
}

void TFileName::RemovePathSeparator(char* pathComponent) // STUB: SHH 0x100b7cb0
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] == '\\')
	{
		pathComponent[len - 1] = 0;
	}
}


bool TFileName::ErrorCheckFile() // STUB: SHH 0x100b7ce0
{





































	return false;
}





short TFileName::AddToPathList(char* path) // STUB: SHH 0x100b7cf0
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->AddString(path);
}

const char* TFileName::GetPathFromIndex() const // STUB: SHH 0x100b7d10
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetString(pathIndex);
}

unsigned int TFileName::GetCrc32FromIndex() const // STUB: SHH 0x100b7d40
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetCrc32(pathIndex);
}
