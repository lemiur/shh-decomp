#ifndef ASSETCONFIGURATION_H
#define ASSETCONFIGURATION_H

#include "PackageUtilities.h"
#include "../Standard/StdDynArray.h"
#include "../Standard/StdString.h"

namespace PackageSystem
{
	enum { ASSET_TYPE_COUNT = 256 };

	struct TAssetConfiguration
	{
		struct TAssetType
		{
			unsigned int m_Type;
			TString m_Extension;
			TString m_Description;
		};
		typedef TArray<TAssetType> TAssetTypeList;

		TAssetConfiguration(TTargetPlatform platform);
		~TAssetConfiguration();
		bool Read(const char* configFile);
		bool EnumerateEntries(TTargetPlatform platform, TAssetTypeList& outList);

		struct TEntry : public TAssetType
		{
			TString m_Platforms;
		};
		typedef TArray<TEntry> TEntryList;

	private:
		TEntryList m_ConfigEntries;
	};

	extern bool s_dIsMultiPlatformType[ASSET_TYPE_COUNT];
	extern bool s_isScanningPCPlatform;
	extern int s_maxFilenameLength;
}

#endif
