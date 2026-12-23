#ifndef NETSOCKET_HPP
#define NETSOCKET_HPP

#include "NetEndPoint.hpp"

namespace net_tools
{
enum EAddressFamily
{
	FAMILY_InterNetwork
};

enum ESocketType
{
	SOCKET_Stream,
	SOCKET_DataGram
};

enum EProtocolType
{
	PROTOCOL_TCP,
	PROTOCOL_UDP
};

struct TSocket;
namespace socket
{
	void Close(TSocket* socket);
}
// A network socket on any platform. socket::Open() creates one and socket::Close() deletes it.
struct TSocket
{
	enum ESelectMode
	{
		SELECT_Read,
		SELECT_Write,
		SELECT_Error
	};
	enum EShutdownType
	{
		SHUTDOWN_Send,
		SHUTDOWN_Receive,
		SHUTDOWN_Both
	};

	virtual TSocket* Accept() const = 0;
	virtual bool Bind(int port) = 0;
	virtual void Close() = 0;
	virtual bool Connect(const TIPEndPoint& endpoint) = 0;
	virtual bool Listen(int backlog) = 0;
	virtual bool Poll(ESelectMode mode, int timeout) const = 0;
	virtual int Receive(char*, int, int, unsigned int) = 0;
	virtual int ReceiveFrom(char*, int, int, TIPEndPoint&, unsigned int) = 0;
	virtual int Send(const char*, int, int, unsigned int) = 0;
	virtual int SendTo(const char*, int, int, const TIPEndPoint&, unsigned int) = 0;
	virtual void Shutdown(EShutdownType type) = 0;
	virtual void SetBlocking(bool blocking) = 0;
	virtual void SetBroadcast(bool broadcast) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool IsValid() const = 0;
	virtual int GetAvailable() const = 0;
	virtual int GetOSHandle() const;
	// Returns true once the socket is connected. It stays true when the other side hangs up.
	bool IsConnected() const { return m_connected; } // FUNCTION: SHH 0x111b8550
	bool IsListening() const { return m_listening; }
	bool IsBlocking() const { return m_blocking; }
	const TIPEndPoint& GetLocalEndPoint() const { return m_localEndPoint; }
	const TIPEndPoint& GetRemoteEndPoint() const { return m_remoteEndPoint; } // FUNCTION: SHH 0x111b7f60

protected:
	friend void socket::Close(TSocket* socket);
	TSocket(EAddressFamily domain, ESocketType socketType, EProtocolType protocolType);
	virtual ~TSocket();

	bool m_connected;
	bool m_listening;
	bool m_blocking;
	EAddressFamily m_domain;
	ESocketType m_socketType;
	EProtocolType m_protocolType;
	TIPEndPoint m_localEndPoint;
	TIPEndPoint m_remoteEndPoint;

	virtual void PopulateLocalEndPoint() = 0;
};
// Starts unconnected and in blocking mode, without a local or remote end point.
inline TSocket::TSocket(EAddressFamily domain, ESocketType socketType, EProtocolType protocolType)
	: m_connected(false), m_listening(false), m_blocking(true),
	  m_domain(domain), m_socketType(socketType), m_protocolType(protocolType),
	  m_localEndPoint(TIPEndPoint::None()), m_remoteEndPoint(TIPEndPoint::None()) // FUNCTION: SHH 0x111babb0
{
}
// Nothing to release here; the platform's own class closes the socket.
inline TSocket::~TSocket() {} // FUNCTION: SHH 0x111bac70
inline int TSocket::GetOSHandle() const { return 0; } // FUNCTION: SHH 0x111bac60

namespace socket
{
	TSocket* Open(EAddressFamily domain, ESocketType socketType, EProtocolType protocolType);
	void Close(TSocket* socket);
}
}

#endif
