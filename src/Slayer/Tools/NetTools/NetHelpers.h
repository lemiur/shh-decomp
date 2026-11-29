#ifndef NETHELPERS_H
#define NETHELPERS_H

namespace net_tools
{
struct TSocket;
struct TNetStream;
struct TIPEndPoint;

struct TTCPListener
{
	TTCPListener(int port);
	~TTCPListener();
	TSocket* AcceptSocket() const;
	bool IsActive() const;
	bool IsPending() const;
	const TSocket* GetSocket() const { return m_socket; }

	enum { MaxBackLog = 32 };

private:
	TSocket* m_socket;
	int m_port;
};

struct TTCPClient
{
	TTCPClient();
	TTCPClient(TSocket* socket);
	~TTCPClient();
	void Connect(const TIPEndPoint& remoteEndPoint);
	void Close();
	TNetStream* GetStream() { return m_stream; }
	const TNetStream* GetStream() const { return m_stream; }
	const TSocket* GetSocket() const { return m_socket; }

private:
	TSocket* m_socket;
	TNetStream* m_stream;
};
}

#endif
