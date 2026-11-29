#ifndef NETENDPOINT_HPP
#define NETENDPOINT_HPP

#include "NetIP.hpp"
#include "NetTools.h"

namespace net_tools
{
struct TIPEndPoint
{
	TIPEndPoint();
	TIPEndPoint(const TIPAddress& addr, int port);
	TIPEndPoint(const TIPEndPoint& source);
	const TIPAddress& GetAddr() const { return m_addr; }
	int GetPort() const { return m_port; } // FUNCTION: SHH 0x111bad50
	static TIPEndPoint None();

private:
	TIPAddress m_addr;
	int m_port;
};

inline TIPEndPoint TIPEndPoint::None() { return TIPEndPoint(ip::None(), 0); } // FUNCTION: SHH 0x111bac30
}

#endif
