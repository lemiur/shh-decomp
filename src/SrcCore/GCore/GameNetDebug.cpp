#include "GameNetDebug.h"
#include "StdString.h"
#include "StdSimple.h"
#include "../../Slayer/Tools/NetTools/NetHelpers.h"
#include "../../Slayer/Tools/NetTools/NetSocket.hpp"
#include "../../Slayer/Tools/NetTools/NetStream.hpp"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include <float.h>
#include "GObjects/GO.h"
#include <stdio.h>





// GLOBAL: SHH 0x11a910c8
TGameNetDebugServer* TGameNetDebugServer::s_pInstance;
















































































TGameNetDebugAttachedClient::~TGameNetDebugAttachedClient() // FUNCTION: SHH 0x10206230
{
	CloseClient();
}









bool TGameNetDebugAttachedClient::IsStreamValid() const // FUNCTION: SHH 0x10206280
{
	if (!m_pSocket || !m_pStream || !m_pSocket->IsOpen() || !m_pSocket->IsValid())
		return false;
	return true;
}














void TGameNetDebugAttachedClient::SendCommand(const char* szCmd) // FUNCTION: SHH 0x102062e0 // The recovered body still needs a completed retail byte comparison.
{
	if (IsStreamValid())
	{
		m_pStream->Write(szCmd, StrLen(szCmd) + 1);
		m_pStream->Write("\r\n", 2);
	}
}

void TGameNetDebugAttachedClient::SendData(const char* pData, unsigned int nLen) // FUNCTION: SHH 0x10206350
{
	if (IsStreamValid())
		m_pStream->Write(pData, nLen);
}











const net_tools::TIPEndPoint* TGameNetDebugAttachedClient::GetRemoteEndpoint() // FUNCTION: SHH 0x10206390 // The recovered body still needs a completed retail byte comparison.
{
	if (m_pSocket)
		return &m_pSocket->GetRemoteEndPoint();
	return 0;
}























































void TGameNetDebugAttachedClient::CloseClient() // FUNCTION: SHH 0x10206540
{
	net_tools::socket::Close(m_pSocket);
	net_tools::socket::Close(m_pBinarySocket);

	delete m_pBinaryStreamListener;

	delete m_pStream;
	delete m_pBinaryStream;

	m_pSocket = NULL;
	m_pStream = NULL;
	m_pBinarySocket = NULL;
	m_pBinaryStream = NULL;
	m_pBinaryStreamListener = NULL;
}













void TGameNetDebugAttachedClient::FlushTextBuffer() // FUNCTION: SHH 0x10206650
{
	MemSet(m_aInputBuffer, 0, sizeof(m_aInputBuffer));
	m_nBufferPos = 0;
}

void TGameNetDebugAttachedClient::FlushBinaryBuffer() // FUNCTION: SHH 0x10206680
{
	MemSet(m_aDataBuffer, 0, sizeof(m_aDataBuffer));
	m_nDataBufferPos = 0;
}






































































































void OnEndFrameCallback() // FUNCTION: SHH 0x10206a30
{
}


TGameNetDebugServer::TGameNetDebugServer() // FUNCTION: SHH 0x10206a40
	: m_fTimeSinceHeartbeat(FLT_MAX), m_pClientListener(0), m_nNextClientID(1), m_nWaitFrames(0), m_pReloadingSector(0)
{
	TRndDeviceManager::AddEndFrameCallback(OnEndFrameCallback);
}

TGameNetDebugServer::~TGameNetDebugServer() // FUNCTION: SHH 0x10206b00
{
	TRndDeviceManager::RemoveEndFrameCallback(OnEndFrameCallback);
	KillAllClients();
	delete m_pClientListener;
}





bool TGameNetDebugServer::Init(int nPort) // FUNCTION: SHH 0x10206bc0
{
	if (m_pClientListener)
		return true;

	m_pClientListener = new net_tools::TTCPListener(nPort);

	if (m_pClientListener->IsActive())
		return true;
	return false;








}













void TGameNetDebugServer::Shutdown() // FUNCTION: SHH 0x10206c70
{
	delete s_pInstance;
	s_pInstance = 0;
}









void TGameNetDebugServer::Update(float fElapsed) // FUNCTION: SHH 0x10206cd0
{
	if (!m_pClientListener)
		return;

	if (fElapsed == 0.0)
		fElapsed = 1.0f / 60.0f;

	CheckForNewClients();
	UpdateAttachedClients();

	m_fTimeSinceHeartbeat += fElapsed;
	if (m_fTimeSinceHeartbeat > 2.0)
	{
		SendHeartbeat();
		m_fTimeSinceHeartbeat = 0.0f;
	}
}





void TGameNetDebugServer::SendHeartbeat() // FUNCTION: SHH 0x10206d60
{
	static char szHeartbeat[256];


	TNodeS_<TGameNetDebugAttachedClient*>* pNode = m_dAttachedClients.GetHead();
	if (pNode)
	{
		TString mapName;
		TGO::Map_QueryName(mapName);
		sprintf(szHeartbeat, "heartbeat %s %.2f", *mapName, TGO::GetTotalElapsedGameTime());




		while (pNode)
		{
			TGameNetDebugAttachedClient* pClient = pNode->item;
			pClient->SendCommand(szHeartbeat);
			pNode = pNode->pNext;
		}
	}
}







void TGameNetDebugServer::CheckForNewClients() // FUNCTION: SHH 0x10206e20
{
	while (m_pClientListener->IsPending())
	{
		net_tools::TSocket* pSocket = m_pClientListener->AcceptSocket();
		TGameNetDebugAttachedClient* pClient = new TGameNetDebugAttachedClient(m_nNextClientID++, this, pSocket);
		m_dAttachedClients.PushBack(pClient);
	}
}









void TGameNetDebugServer::UpdateAttachedClients() // FUNCTION: SHH 0x10206f00
{
	TNodeS_<TGameNetDebugAttachedClient*>* pNode = m_dAttachedClients.GetHead();
	while (pNode)
	{
		TGameNetDebugAttachedClient* pClient = pNode->item;
		TNodeS_<TGameNetDebugAttachedClient*>* pNextNode = pNode->pNext;

		if (pClient->IsStreamValid())
		{
			pClient->Update();
			ProcessClientCommands(pClient);
		}
		else
		{
			KillClient(pClient);
			pNextNode = m_dAttachedClients.GetHead();
		}

		pNode = pNextNode;
	}
}













void TGameNetDebugServer::KillAllClients() // FUNCTION: SHH 0x10206f70
{
	TNodeS_<TGameNetDebugAttachedClient*>* pNode = m_dAttachedClients.GetHead();
	while (pNode)
	{
		KillClient(pNode->item);
		pNode = m_dAttachedClients.GetHead();
	}
}





void TGameNetDebugServer::KillClient(TGameNetDebugAttachedClient* pClient) // STUB: SHH 0x10206fb0 // The inline TSList::Remove(iterator) reserves four more frame bytes than retail (StdList.h body).
{
	if (!pClient)
		return;


	bool bFound = false;
	TNodeS_<TGameNetDebugAttachedClient*>* pNode = m_dAttachedClients.GetHead();

	while (pNode)
	{
		if (pNode->item == pClient)
		{
			bFound = true;
			m_dAttachedClients.Remove(TSList<TGameNetDebugAttachedClient*>::iterator(pNode));
			break;
		}
		pNode = pNode->pNext;
	}




	if (bFound)
	{
		pClient->SendCommand("Goodbye");
		delete pClient;
	}
}



















































bool TGameNetDebugServer::IsKillCommand(TString& cmd) const // FUNCTION: SHH 0x102071a0
{



	if (StrICmp(*cmd, "exit") == 0 || StrICmp(*cmd, "quit") == 0 ||
		StrICmp(*cmd, "kill") == 0 || StrICmp(*cmd, "goodbye") == 0)
		return true;


	return false;
}

















































































































































































































































































































































































void TGameNetDebugServer::HandleRendererComplete() // FUNCTION: SHH 0x102085b0
{
}

#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"










































bool TGameNetDebugServer::AssetRequiresPreparation(const TString& assetName) // FUNCTION: SHH 0x102085c0
{
	TResource_Base* pRes = GetAssetResource(assetName);
	if (!pRes)
		return false;

	if (pRes->GetType() == RESOURCETYPE_MODEL)
		return true;



	return false;
}




























































































TResource_Base* TGameNetDebugServer::GetAssetResource(const TString& assetName) // FUNCTION: SHH 0x102088d0
{
	int assetType = GetAssetType(assetName);
	if (assetType == -1)
		return 0;

	TString sResName(assetName);
	TString sExt(sResName);
	sExt.Path_GetExt();
	sResName.Path_StripExt();

	TResource_Base* pAsset = IStandard->base.pIF->pRes->FindResource(TIDString(sResName), assetType);

	return pAsset;
}









int TGameNetDebugServer::GetAssetType(const TString& assetName) // FUNCTION: SHH 0x102089c0
{
	int type = -1;
	if (StrIStr(assetName.GetBufPtr(), "syt"))
	{
		type = RESOURCETYPE_TEXTURE;
	}
	else if (StrIStr(assetName.GetBufPtr(), ".mat"))
	{
		type = RESOURCETYPE_MATERIAL;
	}
	else if (StrIStr(assetName.GetBufPtr(), ".mdl"))
	{
		type = RESOURCETYPE_MODEL;
	}
	else if (StrIStr(assetName.GetBufPtr(), ".ptm"))
	{
		type = RESOURCETYPE_PARTICLE_TEMPLATE;
	}
	else if (StrIStr(assetName.GetBufPtr(), ".pgp"))
	{
		type = RESOURCETYPE_PARTICLE_GROUP;
	}

	return type;
}

#include "IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "IMesh.h"
#include "StdRTTI.h"

// STUB: SHH 0x1020a190 ?Remove@?$TSList@UTString@@@@QAE?AUiterator@1@U21@@Z // The explicit instance still needs a completed retail byte comparison.
template TSList<TString>::iterator TSList<TString>::Remove(TSList<TString>::iterator);
// STUB: SHH 0x1020a400 ?Remove@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAE?AUiterator@1@U21@@Z // The explicit instance still needs a completed retail byte comparison.
template TSList<TGameNetDebugAttachedClient*>::iterator TSList<TGameNetDebugAttachedClient*>::Remove(TSList<TGameNetDebugAttachedClient*>::iterator);

// FUNCTION: SHH 0x1020a0c0 ??1?$TSList@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x1020a0e0 ?Clear@?$TSList@UTString@@@@QAEXXZ
// FUNCTION: SHH 0x1020a2e0 ?PushBack@?$TSList@UTString@@@@QAEXABUTString@@@Z
// FUNCTION: SHH 0x1020a5a0 ??0?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE@XZ
// FUNCTION: SHH 0x1020a620 ?Clear@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXXZ
// FUNCTION: SHH 0x1020a6e0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEXXZ
// FUNCTION: SHH 0x1020a720 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEXXZ
// FUNCTION: SHH 0x1020a820 ??$rtti_cast@UIMesh@@@@YAPAUIMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1020a890 ??_G?$TArray@U?$IInstancePtr@UIObject@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1020a8d0 ??1?$TArray@U?$IInstancePtr@UIObject@@@@@@UAE@XZ

template TSList<TString>::~TSList();
template void TSList<TString>::Clear();
template void TSList<TString>::PushBack(TString const&);
template TArray<IInstancePtr<IObject> >::TArray();
template void TArray<IInstancePtr<IObject> >::Clear();
template void TArray<IInstancePtr<IObject> >::OnHeapSwitch();
template void TArray<IInstancePtr<IObject> >::OnHeapReset();
template IMesh* rtti_cast<IMesh>(TRTTI*);
template TArray<IInstancePtr<IObject> >::~TArray();
// FUNCTION: SHH 0x1020a3e0 ??1?$TSList@PAUTGameNetDebugAttachedClient@@@@QAE@XZ
template TSList<TGameNetDebugAttachedClient*>::~TSList();
// FUNCTION: SHH 0x1020a510 ?PushBack@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAEXABQAUTGameNetDebugAttachedClient@@@Z
template void TSList<TGameNetDebugAttachedClient*>::PushBack(TGameNetDebugAttachedClient* const&);
// FUNCTION: SHH 0x1020aa00 ?Clear@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAEXXZ
template void TSList<TGameNetDebugAttachedClient*>::Clear();
