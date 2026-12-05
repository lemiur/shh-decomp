#ifndef GAMENETDEBUGCLIENT_H
#define GAMENETDEBUGCLIENT_H

#include "../../Standard/StdString.h"

namespace net_tools
{
struct TTCPClient;
struct TNetStream;
}

struct TMatrix4;
struct TThread;
struct TSynchronizationEvent;

struct TGameNetDebugClient
{
	TGameNetDebugClient();
	~TGameNetDebugClient();

	void SetConsoleAddr(int nAddr);
	void Update(float fElapsed);
	void Disconnect();
	bool IsConnected() const;
	void FlushTextBuffer();
	bool WaitUntilCommandReceived(const char* pCommand, int nTimeout);
	bool IsDataAvailable() const;
	int GetNumBytesAvailable() const;
	void SendCommandText(const TString& command);
	void SendCommandData(void* pData, unsigned int nLength);
	void Read(void* pData, unsigned int nLength);
	void SendCommand_ObjectTransform(int instanceId, const TMatrix4& transform);
	void SendCommand_CameraTransform(const TMatrix4& transform);
	void SendCommand_DeleteInstance(int instanceId);
	void SendCommand_Trigger(int instanceId, bool bUntrigger);
	void SendCommand_SoundCueProperty(const char* cue, const char* property, float value);
	void SendCommand_SoundGlobalProperty(const char* item, const char* property, float value);
	void SendCommand_SoundReverbPreset(const char* preset, float unk1, float unk2, float unk3, float unk4, float unk5, float unk6);
	void SendCommand_SoundLoadReverbPreset(const char* item, const char* preset);
	void SetConnectionCallback(void (*callback)(bool, void*), void* pData);
	net_tools::TNetStream* GetStream();
	net_tools::TNetStream* GetBinaryStream();

protected:
	void CloseConnection();
	static unsigned long ConnectionThreadProc(void* pData);
	void CheckConnection();
	bool IsStreamValid() const;
	bool IsBinaryStreamValid() const;
	bool IsValid(net_tools::TTCPClient* pClient) const;
	void CheckForIncomingData();
	bool HandleCommand(const char* pCommand);
	bool HasHostConnectionDropped(net_tools::TTCPClient* pClient) const;

	int unk0;
	int m_nConsoleAddr;
	bool m_bConnected;
	TString unkC;
	float unk10;
	net_tools::TTCPClient* m_pClient;
	net_tools::TTCPClient* m_pBinaryClient;
	int m_nBufferPos;
	char m_aInputBuffer[1024];
	float m_fElapsed;
	float m_fLastConnectionAttempt;
	float m_fTimeSinceHeartbeat;
	TThread* m_pConnectionThread;
	bool unk430;
	bool m_bCanSendData;
	TSynchronizationEvent* m_pConnectionEvent;
	bool m_bExitConnectionThread;
	void (*m_pConnectionCallback)(bool, void*);
	void* m_pConnectionCallbackData;
	void (*m_pCommandCallback)(const char*);
	int unk448;
};

#endif
