#ifndef NETSOCKET_PC_XBOX_H
#define NETSOCKET_PC_XBOX_H

#include <winsock2.h>
#include "NetSocket.hpp"

namespace net_tools
{
struct TSocket_Implement : public TSocket
{
	TSocket_Implement(EAddressFamily domain, ESocketType socketType, EProtocolType protocolType);
	virtual ~TSocket_Implement();
	virtual TSocket* Accept() const;
	virtual bool Bind(int localPort);
	virtual void Close();
	virtual bool Connect(const TIPEndPoint& remoteEndPoint);
	virtual bool Listen(int maxBackLog);
	virtual bool Poll(TSocket::ESelectMode mode, int microSeconds) const;
	virtual int Receive(char* dst, int offset, int size, unsigned int flags);
	virtual int ReceiveFrom(char* dst, int offset, int size, TIPEndPoint& fromEndPoint, unsigned int flags);
	virtual int Send(const char* src, int offset, int size, unsigned int flags);
	virtual int SendTo(const char* src, int offset, int size, const TIPEndPoint& remoteEndPoint, unsigned int flags);
	virtual void Shutdown(TSocket::EShutdownType how);
	virtual void SetBlocking(bool blocking);
	virtual void SetBroadcast(bool broadcast);
	virtual bool IsOpen() const;
	virtual bool IsValid() const;
	virtual int GetAvailable() const;
	virtual int GetOSHandle() const;
private:
	bool ConnectionDropped() const;
	void Winsock_Startup();
	void Winsock_Shutdown();
	void Winsock_OpenSocket();
	TSocket* Winsock_Accept(int, sockaddr&) const;
	bool Winsock_Bind(const TIPEndPoint&);
	unsigned int Winsock_GetSocketFlags(unsigned int flags);
	int m_socket;
	static bool m_winsockInitialized;
	static int m_socketCount;
	virtual void PopulateLocalEndPoint();
};

sockaddr_in CreateSocketAddr(const TIPEndPoint& endPoint);
}

#endif
