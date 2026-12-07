// flags: /GS /Ob0 /GR /arch:SSE /Oy-
#include <winsock2.h>
#include <windows.h>
#include "GameNetDebugClient.h"
#include "NetHelpers.h"
#include "NetSocket.hpp"
#include "NetStream.hpp"
#include "../../Standard/StdSimple.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdCriticalSection.h"
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdMathTransform.h"
#include "../../Standard/StdMathTrig.h"
#include "../../StdOS/StdThreading.h"
#include "../../StdOS/PC/StdThreading_PCXbox.h"

using namespace net_tools;

namespace
{
	const double HEARTBEAT_TIMEOUT = 7.0;
	const double SEND_TIMEOUT = 3.0;
	const float CAMERA_OFFSET = 80.0f;
	const int TEXT_BUFFER_SIZE = 1024;
	TCriticalSection s_csConnection;
}

TGameNetDebugClient::TGameNetDebugClient() // STUB: SHH 0x111b5af0 // Equal with no /arch (x87, lock-free kit); the driver cannot drop the contract /arch:SSE2.
	: unk0(0), m_nConsoleAddr(0), m_bConnected(false), m_pClient(0), m_pBinaryClient(0), m_nBufferPos(0),
	  m_fElapsed(0.0f), m_fLastConnectionAttempt(0.0f), m_fTimeSinceHeartbeat(0.0f), m_pConnectionThread(0),
	  unk430(false), m_bCanSendData(false), m_pConnectionEvent(0), m_bExitConnectionThread(false),
	  m_pConnectionCallback(0), m_pConnectionCallbackData(0), m_pCommandCallback(0), unk448(0)
{
	MemSet(m_aInputBuffer, 0, sizeof(m_aInputBuffer));
	m_pConnectionEvent = new TSynchronizationEvent(false, false);
}

TGameNetDebugClient::~TGameNetDebugClient() // FUNCTION: SHH 0x111b5c70
{
	if (m_pConnectionThread)
	{
		m_bExitConnectionThread = true;
		m_pConnectionEvent->Set();
		m_pConnectionThread->WaitForThread(INFINITE);
		delete m_pConnectionThread;
		m_pConnectionThread = 0;
	}
	unk0 = 0;
	CloseConnection();
}

void TGameNetDebugClient::SetConsoleAddr(int nAddr) // FUNCTION: SHH 0x111b5d40
{
	m_nConsoleAddr = nAddr;
}

void TGameNetDebugClient::CloseConnection() // STUB: SHH 0x111b5d60 // Equal with no /arch (x87, lock-free kit); the driver cannot drop the contract /arch:SSE2.
{
	TCriticalSectionLocker lock(s_csConnection);
	if (IsStreamValid())
		SendCommandText(TString("goodbye"));
	if (m_pClient)
	{
		Log(TString("TGameNetDebugClient: Disconnected from game at %s.",
			m_pClient->GetSocket() ? TIPAddress::GenerateIPString(m_pClient->GetSocket()->GetRemoteEndPoint().GetAddr()).GetBufPtr() : "(Unknown Host)"));
	}
	delete m_pClient;
	m_pClient = 0;
	delete m_pBinaryClient;
	m_pBinaryClient = 0;
	m_fLastConnectionAttempt = 0.0f;
	m_fTimeSinceHeartbeat = 0.0f;
	m_fElapsed = 0.0f;
	m_nConsoleAddr = 0;
	if (m_pConnectionCallback)
		m_pConnectionCallback(false, m_pConnectionCallbackData);
}

void TGameNetDebugClient::Update(float fElapsed) // STUB: SHH 0x111b5fa0 // Equal with no /arch (x87, lock-free kit); the driver cannot drop the contract /arch:SSE2.
{
	if (unk430)
		return;
	if (fElapsed > 1.0)
		fElapsed = 1.0f;

	if (m_nConsoleAddr && unk0 != m_nConsoleAddr)
	{
		if (IsConnected() && unk0 && !unk430)
			CloseConnection();
		unk0 = m_nConsoleAddr;
		m_fLastConnectionAttempt = 0.0f;
	}

	CheckConnection();
	if (IsConnected())
	{
		m_fTimeSinceHeartbeat += fElapsed;
		if (m_fTimeSinceHeartbeat > HEARTBEAT_TIMEOUT)
			CloseConnection();
		else if (m_fTimeSinceHeartbeat > SEND_TIMEOUT)
			m_bCanSendData = false;
		else
			m_bCanSendData = true;

		CheckForIncomingData();
	}
	else
		m_fElapsed += fElapsed;
}

void TGameNetDebugClient::Disconnect() // FUNCTION: SHH 0x111b60d0
{
	if (IsConnected())
		CloseConnection();
}

bool TGameNetDebugClient::IsConnected() const // FUNCTION: SHH 0x111b6100
{
	return m_bConnected;
}

unsigned long TGameNetDebugClient::ConnectionThreadProc(void* pData) // FUNCTION: SHH 0x111b6120
{
	TGameNetDebugClient* pClient = (TGameNetDebugClient*)pData;
	while (!pClient->m_bExitConnectionThread)
	{
		{
			TCriticalSectionLocker locker(s_csConnection);
			pClient->unk430 = true;
			if (!pClient->m_pClient)
				pClient->m_pClient = new TTCPClient();
			TIPAddress addr(pClient->unk0);
			TIPEndPoint endPoint(addr, 35001);
			pClient->m_pClient->Connect(endPoint);
			pClient->unk430 = false;
		}
		Threading_Sleep(0.0f, false);
		pClient->m_pConnectionEvent->WaitDone();
		pClient->m_pConnectionEvent->Reset();
	}
	return 0;
}

void TGameNetDebugClient::CheckConnection() // STUB: SHH 0x111b6250 // Equal with no /arch (x87, lock-free kit); the driver cannot drop the contract /arch:SSE2.
{
	if (IsStreamValid())
	{
		if (!m_bConnected)
		{
			Log(TString("TGameNetDebugClient: Connected to game at %s.",
				m_pClient->GetSocket() ? TIPAddress::GenerateIPString(m_pClient->GetSocket()->GetRemoteEndPoint().GetAddr()).GetBufPtr() : "(Unknown Host)"));
			if (m_pConnectionCallback)
				m_pConnectionCallback(true, m_pConnectionCallbackData);
		}
		m_bConnected = true;
		m_fElapsed = 0.0f;
		return;
	}
	else
	{
		if (m_pClient)
			m_pClient->Close();
		if (IsConnected() && m_pConnectionCallback)
			m_pConnectionCallback(false, m_pConnectionCallbackData);
		m_bConnected = false;
		if (unk430)
			return;
		if (unk0 > 0 && m_fElapsed >= m_fLastConnectionAttempt)
		{
			if (m_pConnectionCallback)
				m_pConnectionCallback(IsConnected(), m_pConnectionCallbackData);
			m_fLastConnectionAttempt = m_fElapsed + 5.0;
			if (!m_pConnectionThread)
			{
				m_pConnectionThread = new TThread(ConnectionThreadProc, this, "GameNetDebugConn", TThread::PRIORITY_NORMAL, 0, 0x4000, 0);
				m_pConnectionThread->AssignThreadToCPU(CPU_Main);
				m_pConnectionThread->Resume();
			}
			else
				m_pConnectionEvent->Set();
		}
	}
}

bool TGameNetDebugClient::IsStreamValid() const // FUNCTION: SHH 0x111b6540
{
	return IsValid(m_pClient);
}

bool TGameNetDebugClient::IsBinaryStreamValid() const // FUNCTION: SHH 0x111b6560
{
	return IsValid(m_pBinaryClient);
}

bool TGameNetDebugClient::IsValid(TTCPClient* pClient) const // FUNCTION: SHH 0x111b6580
{
	if (!pClient)
		return false;
	const TSocket* pSocket = pClient->GetSocket();
	TNetStream* pStream = pClient->GetStream();
	if (!pSocket || !pStream || !pSocket->IsOpen() || !pSocket->IsValid())
		return false;
	if (HasHostConnectionDropped(pClient))
		return false;
	return true;
}

void TGameNetDebugClient::FlushTextBuffer() // FUNCTION: SHH 0x111b6600
{
	MemSet(m_aInputBuffer, 0, sizeof(m_aInputBuffer));
	m_nBufferPos = 0;
}

bool TGameNetDebugClient::WaitUntilCommandReceived(const char* pCommand, int nTimeout) // FUNCTION: SHH 0x111b6630
{
	if (unk430 || !IsStreamValid())
		return false;

	int elapsedTime = 0;
	char inputBuf[256] = { 0 };
	int bufferPos = 0;
	TNetStream* pStream = m_pClient->GetStream();

	while (true)
	{
		while (!pStream->IsDataAvailable())
		{
			Sleep(10);
			elapsedTime += 10;
			if (elapsedTime > nTimeout)
				return false;
		}

		while (pStream->IsDataAvailable())
		{
			int nAvailable = pStream->GetAvailableSize();
			if (!nAvailable)
				break;
			pStream->Read(&inputBuf[bufferPos], nAvailable);
			bufferPos += nAvailable;
			if (StrIStr(inputBuf, pCommand))
			{
				pStream->Flush();
				FlushTextBuffer();
				return true;
			}
		}
	}

	return false;
}













































































































































































































































void TGameNetDebugClient::CheckForIncomingData() // FUNCTION: SHH 0x111b6790
{
	if (unk430 || !IsStreamValid())
		return;

	TNetStream* pStream = m_pClient->GetStream();
	int numAvail;
	int bytesRead;
	while (pStream->IsDataAvailable())
	{
		numAvail = pStream->GetAvailableSize();
		if (!numAvail)
			return;
		numAvail = MClamp(numAvail, 0, TEXT_BUFFER_SIZE);
		char buf[TEXT_BUFFER_SIZE];
		bytesRead = pStream->Read(buf, numAvail);
		for (int i = 0; i < bytesRead; i++)
		{
			char c = buf[i];
			if (c == '\n' || c == '\0')
			{
				if (m_nBufferPos > 0)
				{
					m_aInputBuffer[m_nBufferPos] = '\0';
					const char* pCmd = m_aInputBuffer;
					if (!HandleCommand(pCmd) && m_pCommandCallback)
						m_pCommandCallback(pCmd);
					m_nBufferPos = 0;
				}
			}
			else if (c == '\r')
			{
			}
			else
			{
				m_aInputBuffer[m_nBufferPos] = c;
				m_nBufferPos++;
				ASSERT(m_nBufferPos < TEXT_BUFFER_SIZE - 1);
			}
		}
	}
}

bool TGameNetDebugClient::HandleCommand(const char* pCommand) // STUB: SHH 0x111b69a0 // Equal with no /arch (x87, lock-free kit); the driver cannot drop the contract /arch:SSE2.
{
	m_fTimeSinceHeartbeat = 0.0f;
	static TArray<TString> dTokens;
	dTokens.Clear();

	if (StrIStr(pCommand, "clientbinaryport"))
	{
		TString strCmd(pCommand);
		strCmd.GetDelimited(dTokens, ' ', false);
		if (dTokens.Length() > 0)
		{
			delete m_pBinaryClient;
			m_pBinaryClient = new TTCPClient();
			TIPAddress addr(unk0);
			TIPEndPoint endPoint(addr, AToI(*dTokens[1]));
			m_pBinaryClient->Connect(endPoint);
			return true;
		}
	}
	else if (StrIStr(pCommand, "heartbeat"))
	{
		TString strCmd(pCommand);
		strCmd.GetDelimited(dTokens, ' ', false);
		if (dTokens.Length() > 1)
			unkC = dTokens[1];
		if (dTokens.Length() > 2)
			unk10 = AToF(*dTokens[2]);
		return true;
	}
	return false;
}

bool TGameNetDebugClient::IsDataAvailable() const // FUNCTION: SHH 0x111b6c10
{
	if (!IsStreamValid())
		return false;
	return m_pClient->GetStream()->IsDataAvailable();
}

int TGameNetDebugClient::GetNumBytesAvailable() const // FUNCTION: SHH 0x111b6c40
{
	if (!IsStreamValid())
		return 0;
	return m_pClient->GetStream()->GetAvailableSize();
}

void TGameNetDebugClient::SendCommandText(const TString& command) // FUNCTION: SHH 0x111b6c70
{
	if (m_bCanSendData && IsStreamValid())
	{
		m_pClient->GetStream()->Write(command.GetBufPtr(), command.Length() + 1);
		m_pClient->GetStream()->Write("\r\n", 2);
	}
}

void TGameNetDebugClient::SendCommandData(void* pData, unsigned int nLength) // FUNCTION: SHH 0x111b6d00
{
	if (m_bCanSendData && IsStreamValid())
		m_pClient->GetStream()->Write(pData, nLength);
}

void TGameNetDebugClient::Read(void* pData, unsigned int nLength) // FUNCTION: SHH 0x111b6d60
{
	if (IsStreamValid())
		m_pClient->GetStream()->Read(pData, nLength);
}

bool TGameNetDebugClient::HasHostConnectionDropped(TTCPClient* pClient) const // FUNCTION: SHH 0x111b6da0
{
	if (unk430)
		return true;

	bool bDropped = false;
	int recvRes = 0;
	bool bAvail = true;
	SOCKET sock = (SOCKET)pClient->GetSocket()->GetOSHandle();

	timeval timeout;
	timeout.tv_sec = 0;
	timeout.tv_usec = 0;

	fd_set fdRead;
	fd_set fdsExcept;
	FD_ZERO(&fdRead);
	FD_ZERO(&fdsExcept);
	FD_SET(sock, &fdRead);
	FD_SET(sock, &fdsExcept);

	recvRes = select(0, &fdRead, 0, &fdsExcept, &timeout);
	bAvail = recvRes > 0;
	if (bAvail)
		bAvail = FD_ISSET(sock, &fdRead) != 0;

	if (bAvail)
	{
		char peekBuf[1] = "";
		recvRes = recv(sock, peekBuf, 1, MSG_PEEK);
		bAvail = recvRes > 0;
		if (!bAvail)
		{
			int err = WSAGetLastError();
			bDropped = (err == WSAENETRESET || err == WSAECONNABORTED || err == WSAECONNRESET || err == WSAEINVAL || recvRes == 0);
		}
	}

	return bDropped;
}

void TGameNetDebugClient::SendCommand_ObjectTransform(int instanceId, const TMatrix4& transform) // FUNCTION: SHH 0x111b7050
{
	TRotation rotation(*transform.Get_Matrix3());
	TVector axis(rotation.axis.x, rotation.axis.y, rotation.axis.z);
	axis.Normalize();
	axis *= rotation.angle;
	const TVector& position = transform.rl;
	SendCommandText(TString("moveobject %d %f,%f,%f,%f,%f,%f", instanceId,
		axis.x, axis.y, axis.z, position.x, position.y, position.z));
}

void TGameNetDebugClient::SendCommand_CameraTransform(const TMatrix4& transform) // FUNCTION: SHH 0x111b7170
{
	TRotation rotation(*transform.Get_Matrix3());
	TVector axis(rotation.axis.x, rotation.axis.y, rotation.axis.z);
	axis.Normalize();
	axis *= rotation.angle;
	TVector position(transform.rl);
	position -= transform.rz * CAMERA_OFFSET;
	SendCommandText(TString("movecamera %f,%f,%f,%f,%f,%f",
		axis.x, axis.y, axis.z, position.x, position.y, position.z));
}

void TGameNetDebugClient::SendCommand_DeleteInstance(int instanceId) // FUNCTION: SHH 0x111b72b0
{
	SendCommandText(TString("deleteinstance %d", instanceId));
}

void TGameNetDebugClient::SendCommand_Trigger(int instanceId, bool bUntrigger) // FUNCTION: SHH 0x111b7330
{
	if (!bUntrigger)
		SendCommandText(TString("trigger %d", instanceId));
	else
		SendCommandText(TString("trigger %d -u", instanceId));
}

void TGameNetDebugClient::SendCommand_SoundCueProperty(const char* cue, const char* property, float value) // FUNCTION: SHH 0x111b7400
{
	SendCommandText(TString("sndcueproperty,%s,%s,%f", cue, property, value));
}

void TGameNetDebugClient::SendCommand_SoundGlobalProperty(const char* item, const char* property, float value) // FUNCTION: SHH 0x111b7490
{
	SendCommandText(TString("sndglobalproperty,%s,%s,%f", item, property, value));
}

void TGameNetDebugClient::SendCommand_SoundReverbPreset(const char* preset, float unk1, float unk2, float unk3, float unk4, float unk5, float unk6) // FUNCTION: SHH 0x111b7520
{
	SendCommandText(TString("sndreverbpreset,%s,%f,%f,%f,%f,%f,%f", preset, unk1, unk2, unk3, unk4, unk5, unk6));
}

void TGameNetDebugClient::SendCommand_SoundLoadReverbPreset(const char* item, const char* preset) // FUNCTION: SHH 0x111b75d0
{
	SendCommandText(TString("sndloadreverbpreset,%s,%s", item, preset));
}

void TGameNetDebugClient::SetConnectionCallback(void (*callback)(bool, void*), void* pData) // FUNCTION: SHH 0x111b7650
{
	m_pConnectionCallback = callback;
	m_pConnectionCallbackData = pData;
	if (m_pConnectionCallback)
		m_pConnectionCallback(IsConnected(), m_pConnectionCallbackData);
}

TNetStream* TGameNetDebugClient::GetStream() // FUNCTION: SHH 0x111b76b0
{
	if (!IsStreamValid())
		return 0;
	return m_pClient->GetStream();
}

TNetStream* TGameNetDebugClient::GetBinaryStream() // FUNCTION: SHH 0x111b76e0
{
	if (!IsBinaryStreamValid())
		return 0;
	return m_pBinaryClient->GetStream();
}

// FUNCTION: SHH 0x111b7f80 ?GetSocket@TTCPClient@net_tools@@QBEPBUTSocket@2@XZ
// FUNCTION: SHH 0x111b8030 ?GetStream@TTCPClient@net_tools@@QAEPAUTNetStream@2@XZ
// FUNCTION: SHH 0x111b7e10 ??_GTThread@@QAEPAXI@Z
// FUNCTION: SHH 0x111b7fa0 ??_GTTCPClient@net_tools@@QAEPAXI@Z
