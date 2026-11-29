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
	template <class T> bool Serialize(const char* filename, const char* root, T& object, bool bAllowBinarySerialzation);
	template <class T> bool Deserialize(const char* filename, const char* root, T& outObject, bool bAllowBinarySerialzation);
}

#endif
