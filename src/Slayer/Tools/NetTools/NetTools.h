#ifndef NETTOOLS_H
#define NETTOOLS_H

#include "NetIP.hpp"

namespace net_tools
{
void Init();
void Shutdown();

namespace ip
{
	TIPAddress GetHostByName(const char* hostName);
	TString GetHostByAddress(const TIPAddress& addr);
	inline TIPAddress None() { return TIPAddress::Parse("0.0.0.0"); } // FUNCTION: SHH 0x111b86d0
}
}

#endif
