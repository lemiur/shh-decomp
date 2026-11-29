#ifndef NETENDPOINT_HPP
#define NETENDPOINT_HPP

#include "NetIP.hpp"

namespace net_tools
{
struct TIPEndPoint
{
	TIPEndPoint();
	TIPEndPoint(const TIPAddress& addr, int port);
	TIPEndPoint(const TIPEndPoint& source);
	const TIPAddress& GetAddr() const { return m_addr; }
	int GetPort() const { return m_port; }
	static TIPEndPoint None();

private:
	TIPAddress m_addr;
	int m_port;
};
}

#endif
