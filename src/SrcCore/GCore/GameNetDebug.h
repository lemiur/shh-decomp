#ifndef GAMENETDEBUG_H
#define GAMENETDEBUG_H

#include "StdList.h"

struct TGameNetDebugServer;
namespace net_tools { struct TSocket; }
namespace net_tools { struct TIPEndPoint; }
struct TString;
namespace net_tools { struct TNetStream; }
namespace net_tools { struct TTCPListener; }
struct TGameNetDebugAttachedClient {
	struct TInstanceDescriptor {
		int id; /* +0x000 */
		unsigned int nSize; /* +0x004 */
		TInstanceDescriptor(); // gamenetdebug.h:47
	}; // sizeof 0x8
	TGameNetDebugAttachedClient(int nClientID, TGameNetDebugServer* pServer, net_tools::TSocket* pSocket); // gamenetdebug.cpp:76
	~TGameNetDebugAttachedClient(); // gamenetdebug.cpp:99
	void Update(); // gamenetdebug.cpp:173
	bool IsStreamValid() const; // gamenetdebug.cpp:112
	void SendCommand(const char* szCmd); // gamenetdebug.cpp:130
	void SendData(const char* pData, unsigned int nLen); // gamenetdebug.cpp:139
	int GetLastKnownAddr();
	const net_tools::TIPEndPoint* GetRemoteEndpoint(); // gamenetdebug.cpp:155
	void FlushTextBuffer(); // gamenetdebug.cpp:243
	void FlushBinaryBuffer(); // gamenetdebug.cpp:249
protected:
	void CloseClient(); // gamenetdebug.cpp:218
	void CheckForIncomingData_Text(); // gamenetdebug.cpp:287
	void CheckForIncomingData_Binary(); // gamenetdebug.cpp:263
	TSList<TString>& GetQueuedCommands(); // gamenetdebug.h:74
	TGameNetDebugAttachedClient::TInstanceDescriptor m_instanceDesc; /* +0x000 */
	int m_nAddr; /* +0x008 */
	TGameNetDebugServer* m_pServer; /* +0x00C */
	net_tools::TSocket* m_pSocket; /* +0x010 */
	net_tools::TNetStream* m_pStream; /* +0x014 */
	int m_nBufferPos; /* +0x018 */
	char m_aInputBuffer[4096]; /* +0x01C */
	TSList<TString> m_dQueuedCommands; /* +0x101C */
	net_tools::TTCPListener* m_pBinaryStreamListener; /* +0x1024 */
	net_tools::TSocket* m_pBinarySocket; /* +0x1028 */
	net_tools::TNetStream* m_pBinaryStream; /* +0x102C */
	int m_nClientID; /* +0x1030 */
	int m_nDataBufferPos; /* +0x1034 */
	char m_aDataBuffer[16384]; /* +0x1038 */
}; // sizeof 0x5038

#endif
