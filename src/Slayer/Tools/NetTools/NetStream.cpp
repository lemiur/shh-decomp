// NetStream.cpp -- socket-backed archives and buffered writes.
#include "../../Standard/StdMem_Track.h"
#include "NetStream.hpp"
#include "NetSocket.hpp"
#include "../../Standard/StdAssert.h"
net_tools::TNetStream::TNetStream(net_tools::TSocket* socket, net_tools::TStreamMode mode) : m_mode(mode), m_socket(socket) // FUNCTION: SHH 0x111bad70
{
}
// flags: /GS /Ob0 /GR
net_tools::TNetStream::~TNetStream() // FUNCTION: SHH 0x111badb0
{
}
// Receives up to len bytes. Returns the count, 0 when the other side has hung up, or -1 on an error.
int net_tools::TNetStream::Read(void* dst, unsigned int len) // FUNCTION: SHH 0x111badd0
{
	ASSERTMSG(m_socket, "No socket for read");
	int bytes = m_socket->Receive(static_cast<char*>(dst), 0, len, 0);
	return bytes;
}
// Sends len bytes at once. Returns how many were sent, or -1 on an error.
int net_tools::TNetStream::Write(const void* src, unsigned int len) // FUNCTION: SHH 0x111bae90
{
	ASSERTMSG(m_socket, "No socket for write");
	int bytes = m_socket->Send(static_cast<const char*>(src), 0, len, 0);
	return bytes;
}
// Returns true when a read would not have to wait, which is also the case after a hang-up.
bool net_tools::TNetStream::IsDataAvailable() const // FUNCTION: SHH 0x111baf50
{
	ASSERTMSG(m_socket, "No socket to check data for");
	return m_socket->Poll(TSocket::SELECT_Read, 0);
}
// Returns how many received bytes wait to be read.
int net_tools::TNetStream::GetAvailableSize() const // FUNCTION: SHH 0x111bb000
{
	ASSERTMSG(m_socket, "No socket to check data size for");
	return m_socket->GetAvailable();
}
// Collects small writes in a buffer, so that they are sent together. The buffer needs more than 4 bytes.
net_tools::TNetBufferedStreamWriter::TNetBufferedStreamWriter(net_tools::TSocket* socket, int bufferSize) : TNetStream(socket, MODE_Write), m_buffer(0), m_bufferSize(bufferSize) // FUNCTION: SHH 0x111bb0b0
{
	ASSERT(m_bufferSize > 4);
	m_buffer = new unsigned char[m_bufferSize];
	m_pos = 0;
}
// Sends what is left in the buffer and frees it.
net_tools::TNetBufferedStreamWriter::~TNetBufferedStreamWriter() // FUNCTION: SHH 0x111bb180
{
	Flush();
	delete[] m_buffer;
}
// Buffers data and sends full buffers. Data larger than the buffer goes out wrong: its start is repeated.
int net_tools::TNetBufferedStreamWriter::Write(const void* src, unsigned int len) // FUNCTION: SHH 0x111bb200
{
	if (m_pos + len >= m_bufferSize)
	{
		Flush();
	}
	int size = len;

	while (len >= m_bufferSize)
	{
		// The original reuses the start of src for each full chunk.
		MemCpy(m_buffer + m_pos, src, m_bufferSize);
		m_pos += m_bufferSize;
		Flush();
		len -= m_bufferSize;
	}

	MemCpy(m_buffer + m_pos, src, len);
	m_pos += len;

	return size;
}
// Sends everything in the buffer now.
void net_tools::TNetBufferedStreamWriter::Flush() // FUNCTION: SHH 0x111bb2c0
{
	if (m_pos)
	{
		TNetStream::Write(m_buffer, m_pos);
		m_pos = 0;
	}
}

// Compiler-generated in this object.
// FUNCTION: SHH 0x111bb850 ??_ETNetStream@net_tools@@UAEPAXI@Z
// FUNCTION: SHH 0x111bb8e0 ??_ETNetBufferedStreamWriter@net_tools@@UAEPAXI@Z
