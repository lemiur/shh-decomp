#include "NetHelpers.h"
#include "NetSocket.hpp"
#include "NetStream.hpp"
#include "../../Standard/StdAssert.h"

// flags: /GS /Ob0
// Opens a TCP socket and listens on the port. IsActive() returns false if that failed.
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
// Stops listening and closes the socket.
net_tools::TTCPListener::~TTCPListener() // FUNCTION: SHH 0x111b80e0
{
	socket::Close(m_socket);
}
// Accepts the next connection and returns its socket, which the caller must close. Returns 0 on failure.
net_tools::TSocket* net_tools::TTCPListener::AcceptSocket() const // FUNCTION: SHH 0x111b8100
{
	if (!IsActive() && !m_socket)
		return 0;

	return m_socket->Accept();
}
// Returns true while the listener has a socket, which means that it could open its port.
bool net_tools::TTCPListener::IsActive() const // FUNCTION: SHH 0x111b8140
{
	return m_socket != 0;
}
// Returns true when a connection is waiting to be accepted.
bool net_tools::TTCPListener::IsPending() const // FUNCTION: SHH 0x111b8160
{
	if (m_socket)
		return m_socket->Poll(TSocket::SELECT_Read, 0);

	return false;
	// statement
}
// Starts without a connection; Connect() opens one.
net_tools::TTCPClient::TTCPClient() : m_socket(0), m_stream(0) // FUNCTION: SHH 0x111b8190
{
}
// Takes over a socket that is already connected, for example one from a listener.
net_tools::TTCPClient::TTCPClient(TSocket* socket) : m_socket(socket) // FUNCTION: SHH 0x111b81c0
{
	m_stream = new TNetStream(m_socket, MODE_Read);
}
// Closes the connection.
net_tools::TTCPClient::~TTCPClient() // FUNCTION: SHH 0x111b8250
{
	Close();
}
// Connects to a host and waits for the outcome. When it fails, GetStream() returns 0.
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
// Closes the connection and deletes its stream and socket. Does no harm when there is none.
void net_tools::TTCPClient::Close() // FUNCTION: SHH 0x111b83c0
{

	delete m_stream;
	m_stream = 0;

	if (m_socket && m_socket->IsConnected())
		m_socket->Close();

	socket::Close(m_socket);
	m_socket = 0;
}
