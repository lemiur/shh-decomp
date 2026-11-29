#ifndef PACKAGEUTILITIES_H
#define PACKAGEUTILITIES_H

namespace PackageSystem
{
	enum TTargetPlatform
	{
		PLATFORM_USEDEFAULT = -1,
		PLATFORM_PC = 0,
		PLATFORM_XENON = 1,
		PLATFORM_PS3 = 2,
	};

	const char* const GetPlatformString(TTargetPlatform platform);
}

#endif
