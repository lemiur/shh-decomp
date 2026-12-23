#ifndef NETENDPOINT_HPP
#define NETENDPOINT_HPP

#include "NetIP.hpp"
#include "NetTools.h"

namespace net_tools
{
struct TIPEndPoint
{
	TIPEndPoint();
	TIPEndPoint(const TIPAddress& addr, int port) : m_addr(addr), m_port(port) {} // FUNCTION: SHH 0x111b8000
	TIPEndPoint(const TIPEndPoint& source);
	const TIPAddress& GetAddr() const { return m_addr; } // FUNCTION: SHH 0x111b7f40
	int GetPort() const { return m_port; } // FUNCTION: SHH 0x111bad50
	static TIPEndPoint None();

private:
	TIPAddress m_addr;
	int m_port;
};
// Returns the end point that stands for "no address", with port 0.
inline TIPEndPoint TIPEndPoint::None() { return TIPEndPoint(ip::None(), 0); } // FUNCTION: SHH 0x111bac30
}

#endif
