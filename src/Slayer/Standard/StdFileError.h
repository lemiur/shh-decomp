#ifndef STDFILEERROR_H
#define STDFILEERROR_H

// The values of StdFile::GetError. The enum's header is not recorded; every unit that sees StdFile.h cannot
// see it, because MXML::ReadNodes and ExecuteGame compile differently with it declared.
enum StdFileErrorNum
{
	STDFILE_UNKNOWN = -1,
	STDFILE_SUCCESS = 0,
	STDFILE_ERROR_FILE_NOT_FOUND = 2,
	STDFILE_ERROR_READ_FAULT = 30,
	STDFILE_ERROR_EOF = 38,
	STDFILE_ERROR_INVALID_NAME = 123,
	STDFILE_ERROR_IO_PENDING = 937,
	STDFILE_ERROR_UNINITIALIZED_ASYNC = 10106
};

#endif
