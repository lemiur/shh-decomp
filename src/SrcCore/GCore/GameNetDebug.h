#ifndef GAMENETDEBUG_H
#define GAMENETDEBUG_H

#include "StdList.h"
#include "StdDynArray.h"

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
		TInstanceDescriptor() : id(0), nSize(0) {} // gamenetdebug.h:47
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
protected: friend struct TGameNetDebugServer;
	void CloseClient(); // gamenetdebug.cpp:218
	void CheckForIncomingData_Text(); // gamenetdebug.cpp:287
	void CheckForIncomingData_Binary(); // gamenetdebug.cpp:263
	TSList<TString>& GetQueuedCommands() { return m_dQueuedCommands; } // gamenetdebug.h:74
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

struct TString;
struct TMatrix4;
struct TResource_Base;
namespace net_tools { struct TTCPListener; }
struct TRndSector;
struct TGameNetDebugServer
{
	bool Init(int nPort); // gamenetdebug.cpp:382
	void Update(float fElapsed); // gamenetdebug.cpp:424
	static void OnRendererComplete();
	static void Shutdown(); // gamenetdebug.cpp:410
	static TGameNetDebugServer* GetInstance() { if (!s_pInstance) s_pInstance = new TGameNetDebugServer(); return s_pInstance; } // gamenetdebug.h:112
	void HandleRendererComplete(); // gamenetdebug.cpp:1001
	void KillAllClients(); // gamenetdebug.cpp:530
protected:
	TGameNetDebugServer(); // gamenetdebug.cpp:362
	~TGameNetDebugServer(); // gamenetdebug.cpp:367
	void CheckForNewClients(); // gamenetdebug.cpp:481
	void UpdateAttachedClients(); // gamenetdebug.cpp:499
	void SendHeartbeat(); // gamenetdebug.cpp:451
	void KillClient(TGameNetDebugAttachedClient* pClient); // gamenetdebug.cpp:548
	bool IsKillCommand(TString& cmd) const; // gamenetdebug.cpp:628
	void ProcessClientCommands(TGameNetDebugAttachedClient* pClient); // gamenetdebug.cpp:586
	bool ProcessInternalCommand(TGameNetDebugAttachedClient* pClient, const TString& cmd); // gamenetdebug.cpp:649
	void UnpackMatrix(const TString& s1, const TString& s2, const TString& s3, const TString& s4, const TString& s5, const TString& s6, TMatrix4& m); // gamenetdebug.cpp:976
	void ReloadAsset(const TString& assetName); // gamenetdebug.cpp:1221
	void ReloadResource(TResource_Base* pRes, const TString& sResName); // gamenetdebug.cpp:1366
	void ReloadParticleOwners(TResource_Base* pResBase, const TString& sResName); // gamenetdebug.cpp:1399
	void PrepareForAssetReload(const TString& assetName); // gamenetdebug.cpp:1080
	TResource_Base* GetAssetResource(const TString& assetName); // gamenetdebug.cpp:1162
	int GetAssetType(const TString& assetName); // gamenetdebug.cpp:1186
	bool AssetRequiresPreparation(const TString& assetName); // gamenetdebug.cpp:1057
	void HandleResourceLoadComplete(TResource_Base* pRes); // gamenetdebug.cpp:1126
	TArray<TString> m_dAssetNamesForDeferredReload; /* +0x000 */
	TArray<TString> m_dAssetNamesForPrepare; /* +0x020 */
	float m_fTimeSinceHeartbeat; /* +0x040 */
	net_tools::TTCPListener* m_pClientListener; /* +0x044 */
	TSList<TGameNetDebugAttachedClient *> m_dAttachedClients; /* +0x048 */
	int m_nNextClientID; /* +0x050 */
	int m_nWaitFrames; /* +0x054 */
	TRndSector* m_pReloadingSector; /* +0x058 */
	static TGameNetDebugServer* s_pInstance;
}; // sizeof 0x5C

#endif
