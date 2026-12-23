// NetSocket_PC_Xbox.cpp -- Winsock implementation of the engine socket interface.
// flags: /GS /Ob0 /GR
#include "NetSocket_PC_Xbox.h"
#include "NetTools.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdSimple.h"

bool net_tools::TSocket_Implement::m_winsockInitialized; // GLOBAL: SHH 0x11eb3c80
int net_tools::TSocket_Implement::m_socketCount; // GLOBAL: SHH 0x11eb3c84

namespace { const unsigned int ReceivePeek = 1; }




// Does nothing, because every socket starts up Winsock for itself.
void net_tools::Init() // FUNCTION: SHH 0x111b8840
{
}
// Does nothing, because every socket gives up Winsock when it is closed.
void net_tools::Shutdown() // FUNCTION: SHH 0x111b8850
{
}























// Returns the Winsock handle, for direct calls to Winsock.
inline int net_tools::TSocket_Implement::GetOSHandle() const // FUNCTION: SHH 0x111bacd0
{ return m_socket; }




















// Creates a socket. The caller must delete it with socket::Close().
net_tools::TSocket* net_tools::socket::Open(net_tools::EAddressFamily domain, net_tools::ESocketType socketType, net_tools::EProtocolType protocolType) // FUNCTION: SHH 0x111b8860
{
	return new TSocket_Implement(domain, socketType, protocolType);
}
// Deletes a socket and closes it if it is still open. Does nothing for 0.
void net_tools::socket::Close(net_tools::TSocket* socket) // FUNCTION: SHH 0x111b88e0
{
	delete socket;
}








// Creates the Winsock socket right away. IsOpen() returns false if that failed.
net_tools::TSocket_Implement::TSocket_Implement(net_tools::EAddressFamily domain, net_tools::ESocketType socketType, net_tools::EProtocolType protocolType) : TSocket(domain, socketType, protocolType), m_socket(INVALID_SOCKET) // FUNCTION: SHH 0x111b8920
{


	++m_socketCount;
	Winsock_OpenSocket();
}
net_tools::TSocket_Implement::~TSocket_Implement() // FUNCTION: SHH 0x111b89b0
{
	--m_socketCount;
	if (IsOpen())
		Close();
}
// Accepts the next connection and returns its socket, or 0. Leaks the socket handle made by the constructor.
net_tools::TSocket* net_tools::TSocket_Implement::Accept() const // FUNCTION: SHH 0x111b8a30
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));

	sockaddr addr;
	int length = sizeof(addr);
	int socket = accept(m_socket, &addr, &length);
	if (socket == INVALID_SOCKET)
	{
		Warning(WARNING_Programming, "Unable to accept connection");
		return 0;
	}

	sockaddr_in in = *reinterpret_cast<sockaddr_in*>(&addr);
	TIPAddress remoteAddr(ntohl(in.sin_addr.s_addr));
	TSocket_Implement* socketInst = new TSocket_Implement(m_domain, m_socketType, m_protocolType);
	socketInst->m_connected = true;
	socketInst->m_remoteEndPoint = TIPEndPoint(remoteAddr, ntohs(in.sin_port));
	socketInst->m_socket = socket;

	char opt = 1;
	// NOTE: The original keeps the result of setting the listener's option.
	int ret = setsockopt(m_socket, SOL_SOCKET, SO_DONTLINGER, &opt, sizeof(opt));

	return socketInst;

}
// Reserves a local port on all network interfaces. Warns and returns false on failure.
bool net_tools::TSocket_Implement::Bind(int localPort) // FUNCTION: SHH 0x111b8c40
{
	if (m_socket < 0)
		return false;

	ASSERTMSG(IsOpen(), TString("Socket is not opened"));

	sockaddr_in addr;
	MemSet(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(localPort);
	addr.sin_addr.s_addr = INADDR_ANY;

	int res = bind(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
	if (res)
	{
		Warning(WARNING_Programming, "Unable to bind to local end point");
		return false;
	}

	PopulateLocalEndPoint();

	return true;


}
// Shuts the connection down in both directions, discards what can still be read and frees the socket.
void net_tools::TSocket_Implement::Close() // FUNCTION: SHH 0x111b8db0
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));

	Shutdown(SHUTDOWN_Both);
	char c;
	int res = 0;
	while ((res = recv(m_socket, &c, sizeof(c), 0)) > 0)
	{
		// Drain pending data after shutting down the socket.
	}
	m_connected = false;
	m_listening = false;
	closesocket(m_socket);
	m_socket = INVALID_SOCKET;
	Winsock_Shutdown();

}
sockaddr_in net_tools::CreateSocketAddr(const net_tools::TIPEndPoint& endPoint) // FUNCTION: SHH 0x111b8ee0
{
	sockaddr_in addr;
	MemSet(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(endPoint.GetPort());
	addr.sin_addr.s_addr = htonl(endPoint.GetAddr().GetAddr());
	return addr;
}
bool net_tools::TSocket_Implement::Connect(const net_tools::TIPEndPoint& remoteEndPoint) // FUNCTION: SHH 0x111b8f60
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	ASSERTMSG(!m_connected, TString("Socket is already connected to remote host"));

	sockaddr_in addr = CreateSocketAddr(remoteEndPoint);

	int res = connect(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
	if (res == SOCKET_ERROR)
		return false;

	m_connected = true;
	m_remoteEndPoint = remoteEndPoint;
	PopulateLocalEndPoint();
	return true;


}
// Starts listening, with up to maxBackLog connections waiting. Warns and returns false on failure.
bool net_tools::TSocket_Implement::Listen(int maxBackLog) // FUNCTION: SHH 0x111b9140
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	ASSERTMSG(!m_listening, TString("Socket is already listening"));

	int res = listen(m_socket, maxBackLog);
	if (res)
	{
		Warning(WARNING_Programming, "Could not open socket for listening");
		return false;
	}
	m_listening = true;
	PopulateLocalEndPoint();
	return true;

}
// Receives up to size bytes at dst + offset. Returns the count, 0 when hung up, or -1 on an error.
int net_tools::TSocket_Implement::Receive(char* dst, int offset, int size, unsigned int flags) // FUNCTION: SHH 0x111b92f0
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	return recv(m_socket, dst + offset, size, Winsock_GetSocketFlags(flags));
}
// Receives a datagram and its sender, whose port stays in network byte order. Returns 0 on an error.
int net_tools::TSocket_Implement::ReceiveFrom(char* dst, int offset, int size, net_tools::TIPEndPoint& fromEndPoint, unsigned int flags) // FUNCTION: SHH 0x111b93e0
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));

	sockaddr_in addr;
	int addressSize = sizeof(addr);
	int numBytes = recvfrom(m_socket, dst + offset, size, Winsock_GetSocketFlags(flags), reinterpret_cast<sockaddr*>(&addr), &addressSize);
	if (numBytes > 0)
	{
		TIPAddress remoteAddr(addr.sin_addr.s_addr);
		remoteAddr = TIPAddress((addr.sin_addr.S_un.S_un_b.s_b1 << 24) | (addr.sin_addr.S_un.S_un_b.s_b2 << 16) |
			(addr.sin_addr.S_un.S_un_b.s_b3 << 8) | addr.sin_addr.S_un.S_un_b.s_b4);
		fromEndPoint = TIPEndPoint(remoteAddr, addr.sin_port);

		return numBytes;
	}
	else
		return 0;
}
// Sends size bytes from src + offset. Returns how many were sent, or -1 on an error.
int net_tools::TSocket_Implement::Send(const char* src, int offset, int size, unsigned int flags) // FUNCTION: SHH 0x111b9550
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	return send(m_socket, src + offset, size, Winsock_GetSocketFlags(flags));
}
// Sends a datagram to an end point, without a connection. Returns how many bytes were sent, or -1.
int net_tools::TSocket_Implement::SendTo(const char* src, int offset, int size, const net_tools::TIPEndPoint& remoteEndPoint, unsigned int flags) // FUNCTION: SHH 0x111b9640
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	sockaddr_in addr = CreateSocketAddr(remoteEndPoint);
	return sendto(m_socket, src + offset, size, Winsock_GetSocketFlags(flags), reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
}
// Ends sending, receiving or both, but keeps the socket open.
void net_tools::TSocket_Implement::Shutdown(net_tools::TSocket::EShutdownType how) // FUNCTION: SHH 0x111b9780
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	switch (how)
	{
	case SHUTDOWN_Receive: shutdown(m_socket, SD_RECEIVE); break;
	case SHUTDOWN_Send: shutdown(m_socket, SD_SEND); break;
	case SHUTDOWN_Both: shutdown(m_socket, SD_BOTH); break;
	}
}
// Chooses whether calls wait until they are done or return at once.
void net_tools::TSocket_Implement::SetBlocking(bool blocking) // FUNCTION: SHH 0x111b9890
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	unsigned long mode = !blocking;
	ioctlsocket(m_socket, FIONBIO, &mode);
	m_blocking = blocking;
}
// Returns true while there is a Winsock socket, connected or not.
bool net_tools::TSocket_Implement::IsOpen() const // FUNCTION: SHH 0x111b9980
{
	return m_socket != INVALID_SOCKET;
}
// Returns true when the socket is open and the other side has not hung up.
bool net_tools::TSocket_Implement::IsValid() const // FUNCTION: SHH 0x111b99a0
{
	return IsOpen() && !ConnectionDropped();
}
// Returns true when the socket is readable but has no data, the sign that the other side has hung up.
bool net_tools::TSocket_Implement::ConnectionDropped() const // FUNCTION: SHH 0x111b99f0
{
	if (Poll(SELECT_Read, 0) && GetAvailable() == 0)
		return true;

	return false;


}
// Allows or forbids sending to broadcast addresses.
void net_tools::TSocket_Implement::SetBroadcast(bool broadcast) // FUNCTION: SHH 0x111b9a30
{
	char opt = broadcast ? 1 : 0;
	setsockopt(m_socket, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));
}
// Returns how many bytes can be read without waiting.
int net_tools::TSocket_Implement::GetAvailable() const // FUNCTION: SHH 0x111b9a70
{
	ASSERTMSG(IsOpen(), TString("Socket is not opened"));
	unsigned long amount = 0;
	ioctlsocket(m_socket, FIONREAD, &amount);
	return amount;
}
// Waits up to microSeconds and returns true when the socket is readable, writable or failed, as mode asks.
bool net_tools::TSocket_Implement::Poll(net_tools::TSocket::ESelectMode mode, int microSeconds) const // FUNCTION: SHH 0x111b9b50
{

	fd_set set;
	FD_ZERO(&set);
	FD_SET(m_socket, &set);
	timeval timeout;
	timeout.tv_sec = 0;
	timeout.tv_usec = microSeconds;

	fd_set* readfds = 0;
	fd_set* writefds = 0;
	fd_set* errorfds = 0;

	switch (mode)
	{
	case SELECT_Read: readfds = &set; break;
	case SELECT_Write: writefds = &set; break;
	case SELECT_Error: errorfds = &set; break;
	}

	int res = select(-1, readfds, writefds, errorfds, &timeout);
	if (res == SOCKET_ERROR)
	{
		Warning(WARNING_Programming, "select failed");
		return false;
	}

	if (res)
		return FD_ISSET(m_socket, &set) != 0;

	return false;



}
// Starts up Winsock 2.2 and aborts the program if that fails. Runs once for every socket.
void net_tools::TSocket_Implement::Winsock_Startup() // FUNCTION: SHH 0x111b9d40
{




	int res = 0;
	WSADATA data;
	res = WSAStartup(MAKEWORD(2, 2), &data);
	if (res)
	{
		Abort("Error initializing winsock");
		m_winsockInitialized = false;
	}
	else
	{
		m_winsockInitialized = true;
	}


}
// Gives up one use of Winsock, the counterpart of Winsock_Startup().
void net_tools::TSocket_Implement::Winsock_Shutdown() // FUNCTION: SHH 0x111b9e00
{
	WSACleanup();
}
// Starts up Winsock and creates a socket of the chosen type and protocol.
void net_tools::TSocket_Implement::Winsock_OpenSocket() // FUNCTION: SHH 0x111b9e20
{
	ASSERTMSG(!IsOpen(), TString("Attempting to open the socket twice"));

	Winsock_Startup();
	if (m_socketType == SOCKET_DataGram)
	{

		ASSERTMSG(m_protocolType == PROTOCOL_UDP, TString("Datagram socket types must use the UDP protocol"));
	}
	else if (m_socketType == SOCKET_Stream)
	{
		ASSERTMSG(m_protocolType == PROTOCOL_TCP, TString("Stream socket types must use the TCP protocol"));
	}


	int domain = 0;
	switch (m_domain)
	{
	case FAMILY_InterNetwork:
		domain = AF_INET;
		break;
	default:
		ASSERTMSG(FALSE, TString("Invalid domain specified"));
		break;
	}

	int socketType = 0;
	switch (m_socketType)
	{
	case SOCKET_DataGram:
		socketType = SOCK_DGRAM;
		break;
	case SOCKET_Stream:
		socketType = SOCK_STREAM;
		break;
	default:

		ASSERTMSG(FALSE, TString("Invalid socket type specified"));
		break;
	}

	int protocolType = 0;
	switch (m_protocolType)
	{
	case PROTOCOL_UDP:
		protocolType = IPPROTO_UDP;
		break;
	case PROTOCOL_TCP:
		protocolType = IPPROTO_TCP;
		break;
	default:

		ASSERTMSG(FALSE, TString("Invalid protocol type specified"));
		break;
	}

	m_socket = ::socket(domain, socketType, protocolType);


}
// Translates receive flags for Winsock. Peeking (1) is the only one that is supported.
unsigned int net_tools::TSocket_Implement::Winsock_GetSocketFlags(unsigned int flags) // FUNCTION: SHH 0x111ba220
{

	unsigned int wsFlags = 0;
	if (flags & ReceivePeek)
		wsFlags |= MSG_PEEK;

	return wsFlags;


}
// Stores the local address and port of the socket. Logs the reason when they can't be found out.
void net_tools::TSocket_Implement::PopulateLocalEndPoint() // FUNCTION: SHH 0x111ba250
{
	if (m_socket)
	{
		sockaddr_in addr;
		int addrLen = sizeof(addr);
		int result = getsockname(m_socket, reinterpret_cast<sockaddr*>(&addr), &addrLen);
		if (result)
		{
			result = WSAGetLastError();
			switch (result)
			{
			case 0:
				break;
			case WSAEINVAL:
				Log("A socket failed to determine its local end point because it hadn't been bound yet");
				break;
			case WSANOTINITIALISED:
				Log("A socket failed to determine its local end point because WSAStartup hadn't been called yet");
				break;
			case WSAENETDOWN:
				Log("A socket failed to determine its local end point because the network subsystem was down");
				break;
			case WSAEFAULT:
				Log("A socket failed to determine its local end point because the namelen parameter eas too small?");
				break;
			case WSAENOTSOCK:
				Log("A socket failed to determine its local end point because the the socket descriptor was invalid");
				break;
			default:
				Log("Unknown error occured while a socket tried to determine its local end point");
				break;
			}
		}

		m_localEndPoint = TIPEndPoint(htonl(addr.sin_addr.s_addr), htons(addr.sin_port));
	}













}


// Compiler-generated in this object:
// FUNCTION: SHH 0x111bac90 ??_GTSocket@net_tools@@MAEPAXI@Z
// FUNCTION: SHH 0x111bacf0 ??_ETSocket_Implement@net_tools@@UAEPAXI@Z
