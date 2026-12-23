#ifndef SCANCONTEXT_H
#define SCANCONTEXT_H

#include "DirectoryTree.h"
#include "PackageUtilities.h"

struct TStdFileHandle;

namespace PackageSystem
{
namespace Helpers
{
	struct TAssetGroupProcessor
	{
		TAssetGroupProcessor();

		char m_typeDescription[32];
		char m_typeExtension[16];
		TArray<TPathFilePair> m_PathFiles;
	};

	struct TScanContext
	{
		typedef void (*OutputCall)(const TString&);

		TScanContext(OutputCall log, OutputCall warning, OutputCall error);
		~TScanContext();

		unsigned int m_LogLevel;
		unsigned int m_WarningLevel;
		TString m_BasePath;
		TString m_DuplicateFile;
		TTargetPlatform m_Platform;
		bool m_PauseOnComplete;
		TAssetGroupProcessor m_dGroup[256];

		void OutputLog(const TString& output, unsigned int level) const
		{
			if (m_LogLevel > level && m_pLog)
				m_pLog(output);
		}

		void OutputWarning(const TString& output, unsigned int level) const
		{
			if (m_WarningLevel > level && m_pWarning)
				m_pWarning(output);
		}

		void OutputError(const TString& output) const
		{
			if (m_pError)
				m_pError(output);
		}

		void DoneLoggingDuplicates();
		void LogDuplicate(const TString& duplicate);

	private:
		OutputCall m_pLog;
		OutputCall m_pWarning;
		OutputCall m_pError;
		const TStdFileHandle* m_pDuplicateFile;
	};












	// Appends a line to the duplicates report and also passes it on as a low-priority warning. Does nothing if
	// no report file is set. The file is created on first use. Line ends become CR LF, and a tab becomes three
	// spaces.
	inline void TScanContext::LogDuplicate(const TString& duplicate) // FUNCTION: SHH 0x10bd4e60
	{
		if (m_DuplicateFile.IsEmpty())
			return;
		if (!m_pDuplicateFile)
		{
			m_pDuplicateFile = StdFile::Open(CreateAccess, *m_DuplicateFile, false);
			if (StdFile::GetError(m_pDuplicateFile))
			{
				OutputWarning("Failed to open duplicate file!", 0);
				m_DuplicateFile.Empty();
			}
		}
		if (m_pDuplicateFile)
		{
			char convertedString[4096];
			int lenString, len, offset, convertedOffset;
			len = duplicate.Length();
			offset = 0;
			convertedOffset = 0;

			while (len--)
			{
				char c = duplicate[offset];

				if (c == '\n' && (offset == 0 || duplicate[offset - 1] != '\r'))
				{

					convertedString[convertedOffset++] = '\r';
					convertedString[convertedOffset++] = '\n';
				}
				else if (c == '\t')
				{
					int spaces = 3;
					while (spaces--)

						convertedString[convertedOffset++] = ' ';
				}

				else

					convertedString[convertedOffset++] = c;

				++offset;
			}


			convertedString[convertedOffset++] = '\r';
			convertedString[convertedOffset++] = '\n';
			convertedString[convertedOffset] = 0;
			lenString = StrLen(convertedString);


			StdFile::Serialize(m_pDuplicateFile, lenString, convertedString);
		}

		OutputWarning(duplicate, 2);
	}
}
}

#endif
