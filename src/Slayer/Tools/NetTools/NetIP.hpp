#ifndef NETIP_HPP
#define NETIP_HPP
#include <stdlib.h>
#include "../../Standard/StdString.h"
#include <exception>
namespace net_tools
{
struct TIPAddress
{
	TIPAddress(unsigned int addr) : m_addr(addr) {} // FUNCTION: SHH 0x111b7fe0
	unsigned int GetAddr() const { return m_addr; } // FUNCTION: SHH 0x111bad30

	static bool IsLoopback(const TIPAddress& addr);
	static TString GenerateIPString(const TIPAddress& addr);
	static TString GenerateIPString(unsigned int addr);
	static TIPAddress Parse(const char* addr);

private:
	unsigned int m_addr;
};
// Returns the address in the usual form, such as "192.168.0.1".
inline TString TIPAddress::GenerateIPString(const TIPAddress& addr) // FUNCTION: SHH 0x111b7e50
{
	TString str;
	str.Set("%d.%d.%d.%d", (addr.m_addr >> 24) & 0xff, (addr.m_addr >> 16) & 0xff, (addr.m_addr >> 8) & 0xff, addr.m_addr & 0xff);
	return str;
}
// Reads an address such as "192.168.0.1". Returns address 0 when the text does not have four parts.
inline TIPAddress TIPAddress::Parse(const char* addr) // FUNCTION: SHH 0x111b86f0
{
	short nDecimals = 0;
	for (unsigned int i = 0; i < StrLen(addr); i++)
	{
		if (addr[i] == '.')
			nDecimals++;
		if (nDecimals > 3)
			break;
	}

	if (nDecimals != 3)
		return TIPAddress(0);

	unsigned int ip = 0;
	for (int i = 24; i >= 0; i -= 8)
	{
		int cur = atoi(addr);
		ip |= (cur & 0xff) << i;
		if (!i)
			break;
		addr = StrChr(addr, '.');
		if (!addr)
		{
			ip = 0;
			break;
		}
		addr++;
	}

	TIPAddress out(ip);
	return out;
}
}

#endif
