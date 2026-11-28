// vtables check for the overload order of `pdb.exe header TArchive TArchiveReadFile`: the by-value needs are
// stand-ins; defining the constructor makes the unit emit ??_7TArchiveReadFile@@6B@.
struct TString { char* p; };
template <class T> struct TArray { T* pData; };
#include "Archive.gen.h"
TArchiveReadFile::TArchiveReadFile(const TStdFileHandle* const& fileHandle, bool bReset) {}
