#include "NetHelpers.h"
#include "NetSocket.hpp"
#include "NetStream.hpp"
#include "../../Standard/StdAssert.h"

// flags: /GS /Ob0

net_tools::TTCPListener::TTCPListener(int port) : m_socket(0), m_port(port) // FUNCTION: SHH 0x111b8050
{
	m_socket = socket::Open(FAMILY_InterNetwork, SOCKET_Stream, PROTOCOL_TCP);
	bool listening = false;
	if (m_socket->Bind(port))
		listening = m_socket->Listen(MaxBackLog);
	if (!listening)
	{
		socket::Close(m_socket);
		m_socket = 0;
	}
	// statement
	// statement

}

net_tools::TTCPListener::~TTCPListener() // FUNCTION: SHH 0x111b80e0
{
	socket::Close(m_socket);
}

net_tools::TSocket* net_tools::TTCPListener::AcceptSocket() const // FUNCTION: SHH 0x111b8100
{
	if (!IsActive() && !m_socket)
		return 0;

	return m_socket->Accept();
}

bool net_tools::TTCPListener::IsActive() const // FUNCTION: SHH 0x111b8140
{
	return m_socket != 0;
}

bool net_tools::TTCPListener::IsPending() const // FUNCTION: SHH 0x111b8160
{
	if (m_socket)
		return m_socket->Poll(TSocket::SELECT_Read, 0);

	return false;
	// statement
}

net_tools::TTCPClient::TTCPClient() : m_socket(0), m_stream(0) // FUNCTION: SHH 0x111b8190
{
}

net_tools::TTCPClient::TTCPClient(TSocket* socket) : m_socket(socket) // FUNCTION: SHH 0x111b81c0
{
	m_stream = new TNetStream(m_socket, MODE_Read);
}

net_tools::TTCPClient::~TTCPClient() // FUNCTION: SHH 0x111b8250
{
	Close();
}

void net_tools::TTCPClient::Connect(const net_tools::TIPEndPoint& remoteEndPoint) // FUNCTION: SHH 0x111b8270
{
	ASSERTMSG(!m_socket, TString("Cannot reconnect, socket already created"));
	if (m_socket)
		return;

	m_socket = socket::Open(FAMILY_InterNetwork, SOCKET_Stream, PROTOCOL_TCP);
	if (m_socket->Connect(remoteEndPoint))
	{
		m_stream = new TNetStream(m_socket, MODE_Read);
	}
	else
	{
		Close();
	}
}

void net_tools::TTCPClient::Close() // FUNCTION: SHH 0x111b83c0
{

	delete m_stream;
	m_stream = 0;

	if (m_socket && m_socket->IsConnected())
		m_socket->Close();

	socket::Close(m_socket);
	m_socket = 0;
}
