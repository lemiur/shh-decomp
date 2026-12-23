#include <winsock2.h>
#include <stdlib.h>
#include "NetTools.h"

// flags: /GS /Ob0




// Looks up the address of a host, or returns None() when it is unknown. The bytes stay in network order, unlike
// those from TIPAddress::Parse().
net_tools::TIPAddress net_tools::ip::GetHostByName(const char* hostName) // FUNCTION: SHH 0x111b8570
{
	hostent* host = gethostbyname(hostName);
	if (!host)
		return None();

	return TIPAddress(*reinterpret_cast<unsigned int*>(host->h_addr_list[0]));



}
// Looks up the host name of an address, or "". It passes the address as text, but Windows expects 4 bytes.
TString net_tools::ip::GetHostByAddress(const net_tools::TIPAddress& addr) // FUNCTION: SHH 0x111b85c0
{
	TString strAddr = TIPAddress::GenerateIPString(addr);
	hostent* host = gethostbyaddr(*strAddr, strAddr.Length(), AF_INET);
	if (!host)
		return TString("");



	return TString(static_cast<const char*>(host->h_name));

}
