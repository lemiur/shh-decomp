// flags: /GS /Ob0 /GR /arch:SSE /Oy-
#include <windows.h>
#include "GameNetDebugClient.h"
#include "NetHelpers.h"
#include "NetSocket.hpp"
#include "NetStream.hpp"
#include "../../Standard/StdSimple.h"
#include "../../Standard/StdMathTransform.h"

#include "../../StdOS/PC/StdThreading_PCXbox.h"

using namespace net_tools;

namespace
{
	const double HEARTBEAT_TIMEOUT = 7.0;
	const double SEND_TIMEOUT = 3.0;
	const float CAMERA_OFFSET = 80.0f;
}

TGameNetDebugClient::TGameNetDebugClient() // STUB: SHH 0x111b5af0 // Retail initializes float members with x87 and the unit flags emit SSE stores.
	: unk0(0), m_nConsoleAddr(0), m_bConnected(false), m_pClient(0), m_pBinaryClient(0), m_nBufferPos(0),
	  m_fElapsed(0.0f), m_fLastConnectionAttempt(0.0f), m_fTimeSinceHeartbeat(0.0f), m_pConnectionThread(0),
	  unk430(false), m_bCanSendData(false), m_pConnectionEvent(0), m_bExitConnectionThread(false),
	  m_pConnectionCallback(0), m_pConnectionCallbackData(0), unk444(0), unk448(0)
{
	MemSet(m_aInputBuffer, 0, sizeof(m_aInputBuffer));
	m_pConnectionEvent = new TSynchronizationEvent(false, false);
}

TGameNetDebugClient::~TGameNetDebugClient() // FUNCTION: SHH 0x111b5c70 // The recovered body still needs a completed retail byte comparison.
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

void TGameNetDebugClient::Update(float fElapsed) // STUB: SHH 0x111b5fa0 // Retail uses x87 timer comparisons and the unit flags emit SSE.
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

void TGameNetDebugClient::SendCommand_SoundCueProperty(const char* cue, const char* property, float value) // FUNCTION: SHH 0x111b7400 // The recovered body still needs a completed retail byte comparison.
{
	SendCommandText(TString("sndcueproperty,%s,%s,%f", cue, property, value));
}

void TGameNetDebugClient::SendCommand_SoundGlobalProperty(const char* item, const char* property, float value) // FUNCTION: SHH 0x111b7490 // The recovered body still needs a completed retail byte comparison.
{
	SendCommandText(TString("sndglobalproperty,%s,%s,%f", item, property, value));
}

void TGameNetDebugClient::SendCommand_SoundReverbPreset(const char* preset, float unk1, float unk2, float unk3, float unk4, float unk5, float unk6) // FUNCTION: SHH 0x111b7520 // The recovered body still needs a completed retail byte comparison.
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
