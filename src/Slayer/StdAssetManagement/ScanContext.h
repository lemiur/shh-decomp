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
			if (m_pLog && level <= m_LogLevel)
				m_pLog(output);
		}

		void OutputWarning(const TString& output, unsigned int level) const
		{
			if (m_pWarning && level <= m_WarningLevel)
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
}
}

#endif
