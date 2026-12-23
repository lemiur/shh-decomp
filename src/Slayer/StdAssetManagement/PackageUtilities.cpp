#include "XMLHeader.h"
#include "PackageUtilities.h"
namespace
{
	const char pc[] = "pc";
	const char xenon[] = "xenon";
	const char ps3[] = "ps3";
}

























// Returns the platform's name as used in the asset configuration: "pc", "xenon" or "ps3". The default platform
// counts as "pc"; an unknown value gives a null pointer.
const char* const PackageSystem::GetPlatformString(const TTargetPlatform platform) // FUNCTION: SHH 0x10bed3f0
{
	switch (platform)
	{
	case PLATFORM_USEDEFAULT:
	case PLATFORM_PC:
		return pc;

	case PLATFORM_XENON:
		return xenon;

	case PLATFORM_PS3:
		return ps3;
	}
	return 0;
}
