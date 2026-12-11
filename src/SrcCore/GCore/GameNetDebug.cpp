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
#include "../../Slayer/Standard/StdMathTrig.h"
// include: c:\slayer\pc\slayer\engine\egraphics\geometry



// GLOBAL: SHH 0x11a910c8
TGameNetDebugServer* TGameNetDebugServer::s_pInstance;
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "GObjects/IParticleSynthEffect.h"
#include "GObjects/IFXGroup.h"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "IMesh.h"
#include "StdRTTI.h"
#undef FindResource
#define STREAM_BUFFER_SIZE 4096
#define DATA_BUFFER_SIZE 16384
#include "GObjects/ICharacter.h"
#include "rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../GMesh/GMMesh.h"
#include "../GMesh/GMAnimMeshAHO.h"
#undef FindResource



































TGameNetDebugAttachedClient::TGameNetDebugAttachedClient(int nClientID, TGameNetDebugServer* pServer, net_tools::TSocket* pSocket) // FUNCTION: SHH 0x10205fe0
: m_nAddr(0), m_pServer(pServer), m_pSocket(pSocket), m_nBufferPos(0), m_pBinaryStreamListener(NULL), m_pBinarySocket(NULL), m_pBinaryStream(NULL), m_nClientID(nClientID)
{
	m_pStream = new net_tools::TNetStream(pSocket, net_tools::MODE_Read);
	MemSet(m_aInputBuffer, 0, sizeof(m_aInputBuffer));

	if (pSocket)
		m_nAddr = pSocket->GetRemoteEndPoint().GetAddr().GetAddr();

	int nBinaryPort = nClientID + 35011;
	m_pBinaryStreamListener = new net_tools::TTCPListener(nBinaryPort);
	if (!m_pBinaryStreamListener->IsActive())
	{
		delete m_pBinaryStreamListener;
		m_pBinaryStreamListener = NULL;
	}

	SendCommand(TString("clientbinaryport %d", nBinaryPort).GetBufPtr());
}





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










void TGameNetDebugAttachedClient::Update() // FUNCTION: SHH 0x102063c0
{
	if (m_pBinarySocket)
	{
		if (!m_pBinarySocket->IsValid())
		{
			delete m_pBinaryStream;
			net_tools::socket::Close(m_pBinarySocket);
			m_pBinarySocket = NULL;
			m_pBinaryStream = NULL;
		}
	}
	else if (m_pBinaryStreamListener && m_pBinaryStreamListener->IsPending())
	{
		FlushBinaryBuffer();
		m_pBinarySocket = m_pBinaryStreamListener->AcceptSocket();
		m_pBinaryStream = new net_tools::TNetStream(m_pBinarySocket, net_tools::MODE_Read);
		return;
	}

	if (m_pBinarySocket)
		CheckForIncomingData_Binary();

	CheckForIncomingData_Text();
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



void TGameNetDebugAttachedClient::CheckForIncomingData_Binary() // FUNCTION: SHH 0x102066b0
{
	while (m_pBinarySocket->IsValid() && m_pBinaryStream->IsDataAvailable())
	{
		int nSize = m_pBinaryStream->GetAvailableSize();
		if (nSize == 0)
			break;


		ASSERTMSG(m_nDataBufferPos + nSize < DATA_BUFFER_SIZE, TErrorString("Data overflow! (%d bytes so far, %d incoming)", m_nDataBufferPos, nSize));
		char* pDst = &m_aDataBuffer[m_nDataBufferPos];
		int nBytesRead = m_pBinaryStream->Read(pDst, nSize);

		m_nDataBufferPos += nBytesRead;
	}
}










void TGameNetDebugAttachedClient::CheckForIncomingData_Text() // FUNCTION: SHH 0x10206800
{
	while (m_pStream->IsDataAvailable())
	{



		int nSize = m_pStream->GetAvailableSize();
		if (nSize == 0)
			break;

		nSize = MClamp(nSize, 0, STREAM_BUFFER_SIZE);

		char buf[4096];
		int nBytesRead = m_pStream->Read(buf, nSize);
		for (int i = 0; i < nBytesRead; ++i)
		{
			char c = buf[i];
			if (c == '\n' || c == '\0')
			{
				if (m_nBufferPos > 0)
				{
					m_aInputBuffer[m_nBufferPos] = '\0';
					const char* pCmd = m_aInputBuffer;
					m_dQueuedCommands.PushBack(pCmd);
					FlushTextBuffer();
				}
			}
			else if (c == '\r')
			{
			}
			else
			{





				m_aInputBuffer[m_nBufferPos] = c;
				m_nBufferPos++;
				ASSERT(m_nBufferPos < STREAM_BUFFER_SIZE - 1);
			}
		}
	}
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





void TGameNetDebugServer::KillClient(TGameNetDebugAttachedClient* pClient) // FUNCTION: SHH 0x10206fb0
{
	if (!pClient)
		return;


	bool bDisconnected = false;
	TNodeS_<TGameNetDebugAttachedClient*>* pNode = m_dAttachedClients.GetHead();

	while (pNode)
	{
		if (pNode->item == pClient)
		{
			bDisconnected = true;
			m_dAttachedClients.Remove(TSList<TGameNetDebugAttachedClient*>::iterator(pNode));
			break;
		}
		pNode = pNode->pNext;
	}




	if (bDisconnected)
	{
		pClient->SendCommand("Goodbye");
		delete pClient;
	}
}










void TGameNetDebugServer::ProcessClientCommands(TGameNetDebugAttachedClient* pClient) // FUNCTION: SHH 0x10207070
{
	TSList<TString>& dCmds = pClient->GetQueuedCommands();

	TNodeS_<TString>* pNode = dCmds.GetHead();
	while (pNode)
	{
		TString cmd(pNode->item);
		TNodeS_<TString>* pNextNode = pNode->pNext;
		dCmds.Remove(TSList<TString>::iterator(pNode));
		if (IsKillCommand(cmd))
		{
			KillClient(pClient);
			return;
		}
		if (!ProcessInternalCommand(pClient, cmd))
		{
			if (IStandard->base.pIF->lpConsole)
				IStandard->base.pIF->lpConsole->ExecLine(*cmd, true);
		}
		pNode = pNextNode;
	}
	dCmds.Clear();
}


















bool TGameNetDebugServer::IsKillCommand(TString& cmd) const // FUNCTION: SHH 0x102071a0
{



	if (StrICmp(*cmd, "exit") == 0 || StrICmp(*cmd, "quit") == 0 ||
		StrICmp(*cmd, "kill") == 0 || StrICmp(*cmd, "goodbye") == 0)
		return true;


	return false;
}

#include "ICameraControl.h"
#include "InstanceManager.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../../Slayer/StdAudio/Lib/Common/StdAudioReverbFree.h"

bool TGameNetDebugServer::ProcessInternalCommand(TGameNetDebugAttachedClient* pClient, const TString& cmd) // STUB: SHH 0x10207230 // Register rotation after Object_SpawnEnd (line 848) is one step behind retail; exact with a code-free statement on the empty X360 lines 849-852, whose text is unknown.
{
	static TArray<TString> dTokens;

	if (StrIStr(*cmd, "moveobject"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() == 3)
		{
			int id = AToI(*dTokens[1]);

			IObject* pObj = TGO::GetObject(id, false);
			if (!pObj)
				return false;

			static TArray<TString> dFloatTokens;
			dFloatTokens.Clear();
			dTokens[2].GetDelimited(dFloatTokens, ',', false);

			if (dFloatTokens.Length() == 6)
			{
				TMatrix4 mWorldNew;
				UnpackMatrix(dFloatTokens[0], dFloatTokens[1], dFloatTokens[2], dFloatTokens[3], dFloatTokens[4], dFloatTokens[5], mWorldNew);



				if (ICharacter* pChar = rtti_cast<ICharacter>(pObj))
					pChar->Teleport(mWorldNew, true, false, true, false, true, true);
				else if (IMesh* pMesh = rtti_cast<IMesh>(pObj))
					pMesh->Teleport(mWorldNew);
				else
					pObj->Mtx_SetWorld(mWorldNew, true);

				return true;
			}
		}
	}
	else if (StrIStr(*cmd, "movecamera"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() >= 2)
		{
			static TArray<TString> dFloatTokens;
			dFloatTokens.Clear();
			dTokens[1].GetDelimited(dFloatTokens, ',', false);

			if (dFloatTokens.Length() == 6)
			{
				TMatrix4 mWorldNew;
				UnpackMatrix(dFloatTokens[0], dFloatTokens[1], dFloatTokens[2], dFloatTokens[3], dFloatTokens[4], dFloatTokens[5], mWorldNew);


				ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
				if (pCamera->Debug_IsDebugMode())
				{
					pCamera->Mtx_SetWorld(mWorldNew, true);
				}

				return true;
			}
		}
	}
	else if (StrIStr(*cmd, "reloadasset"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() > 1)
		{


			ReloadAsset(dTokens[1]);









			return true;
		}
	}
	else if (StrIStr(*cmd, "deleteinstance"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() > 1)
		{
			int id = AToI(*dTokens[1]);
			IObject* pObjDelete = TGO::GetObject(id, false);
			if (pObjDelete)
			{
				pObjDelete->m_canDeleteIfStatic = true;
				TGO::Object_Delete(pObjDelete);
				gGame->m_pManagerObject->ClearDeletableInstances();
				return true;
			}
		}
	}
	else if (StrIStr(*cmd, "startinstance"))
	{
		pClient->m_instanceDesc.id = 0;

		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() > 2)
		{
			pClient->m_instanceDesc.id = AToI(*dTokens[1]);
			pClient->m_instanceDesc.nSize = AToI(*dTokens[2]);

			pClient->FlushBinaryBuffer();


			pClient->SendCommand("continueinstance");

			return true;
		}
	}
	else if (StrIStr(*cmd, "endinstance"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ' ', false);

		if (dTokens.Length() > 1)
		{
			int id = AToI(*dTokens[1]);

			if (pClient->m_instanceDesc.id != id)
			{

				ASSERT(0);
			}
			else
			{
				bool bOK = pClient->m_nDataBufferPos == pClient->m_instanceDesc.nSize;




				unsigned int nTimeout = 0;
				while (!bOK)
				{
					Sleep(10);
					nTimeout += 10;
					if (nTimeout > 2000)
						break;

					pClient->CheckForIncomingData_Binary();
					bOK = pClient->m_nDataBufferPos == pClient->m_instanceDesc.nSize;
				}



				if (bOK)
				{


					void* pData = pClient->m_aDataBuffer;

					IInstance* pInstance = TInstanceManager::CreateInstanceFromTransmissionData((unsigned char*)pData, pClient->m_nDataBufferPos);
					if (pInstance)
					{


						IObject* pExistingObj = TGO::GetObject(pInstance->GetID(), true);
						if (pExistingObj)
						{
							pExistingObj->m_canDeleteIfStatic = true;
							TGO::Object_Delete(pExistingObj);
							gGame->m_pManagerObject->ClearDeletableInstances();

							if (TGO::GetObject(pInstance->GetID(), true))
							{

								delete pInstance;
								bOK = false;
							}
						}



						if (bOK)
						{
							TMatrix4 mWorld(true);
							if (IObject* pObj = rtti_cast<IObject>(pInstance))
							{
								IStandard->base.pIF->pRes->SetGameReinitializing(true);

								bool bDebugLock = IStandard->base.pIF->pRes->IsDebugLockEnabled();
								if (!bDebugLock) IStandard->base.pIF->pRes->BeginDebugLock();

								mWorld = pObj->Mtx_GetWorld();
								TGO::Object_SpawnEnd(pObj, 0, mWorld, true);




								if (!bDebugLock) IStandard->base.pIF->pRes->EndDebugLock();

								IStandard->base.pIF->pRes->SetGameReinitializing(false);
							}
							else
							{

								delete pInstance;
							}
						}
					}
				}
			}
		}








		pClient->FlushBinaryBuffer();
		pClient->m_instanceDesc.id = 0;

		return true;
	}
	else if (StrIStr(*cmd, "sndcueproperty"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ',', false);

		if (dTokens.Length() == 4)
		{
			float fPropertyValue = AToF(*dTokens[3]);
			TSoundAPI::GetSingleton()->UpdateCueProperty(dTokens[1], dTokens[2], fPropertyValue);
		}



		pClient->FlushBinaryBuffer();
		pClient->m_instanceDesc.id = 0;

		return true;
	}
	else if (StrIStr(*cmd, "sndglobalproperty"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ',', false);

		if (dTokens.Length() == 4)
		{
			float fPropertyValue = AToF(*dTokens[3]);
			TSoundAPI::GetSingleton()->UpdateGlobalProperty(dTokens[1], dTokens[2], fPropertyValue);
		}



		pClient->FlushBinaryBuffer();
		pClient->m_instanceDesc.id = 0;

		return true;
	}
	else if (StrIStr(*cmd, "sndreverbpreset"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ',', false);

		if (dTokens.Length() == 8)
		{
			int nPreset = TSoundAPI::GetSingleton()->FindReverbPreset(TIDString(dTokens[1]));
			if (nPreset > 0)
			{
				StdAudio::StdAudioReverbParams rp;
				rp.m_fDry = AToF(*dTokens[2]);
				rp.m_fWet = AToF(*dTokens[3]);
				rp.m_fWidth = AToF(*dTokens[4]);
				rp.m_fMode = AToF(*dTokens[5]);
				rp.m_fRoomSize = AToF(*dTokens[6]);
				rp.m_fDamp = AToF(*dTokens[7]);

				TSoundAPI::GetSingleton()->ChangeReverbPreset(nPreset, rp);

				if (nPreset == TSoundAPI::GetSingleton()->GetReverbPreset())
					TSoundAPI::GetSingleton()->SetReverbPreset(nPreset);
			}
		}



		pClient->FlushBinaryBuffer();
		pClient->m_instanceDesc.id = 0;

		return true;
	}
	else if (StrIStr(*cmd, "sndloadreverbpreset"))
	{
		dTokens.Clear();
		cmd.GetDelimited(dTokens, ',', false);

		if (dTokens.Length() == 3)
			TSoundAPI::GetSingleton()->SetReverbPreset(TIDString(dTokens[1]), *dTokens[2]);



		pClient->FlushBinaryBuffer();
		pClient->m_instanceDesc.id = 0;

		return true;
	}

	return false;
}











void TGameNetDebugServer::UnpackMatrix(const TString& s1, const TString& s2, const TString& s3, const TString& s4, const TString& s5, const TString& s6, TMatrix4& m) // FUNCTION: SHH 0x10208360
{
	TMatrix4 mTemp(true);
	TVector vAxis(AToF(*s1), AToF(*s2), AToF(*s3));
	float fAngle = vAxis.Length();
	vAxis.Normalize();
	TRotation rot(TVector(vAxis.x, vAxis.y, vAxis.z), fAngle);
	*m.Get_Matrix3() = rot.ToMatrix();
	TVector vPos(AToF(*s4), AToF(*s5), AToF(*s6));
	m.rl = vPos;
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











void TGameNetDebugServer::PrepareForAssetReload(const TString& assetName) // FUNCTION: SHH 0x10208610
{
	TResource_Base* pRes = GetAssetResource(assetName);
	if (!pRes)
		return;

	if (pRes->GetType() == RESOURCETYPE_MODEL)
	{
		TRndModel* pModel = (TRndModel*)pRes->m_pData;
		if (pModel)
		{
			TRndWorld* pWorld = TRndWorld::GetWorld().GetPtr();
			if (pWorld && pWorld->GetNumOfSectors())
			{
				for (unsigned int i = 0; i < pWorld->GetNumOfSectors(); ++i)
				{
					TRndSector* pSector = pWorld->GetSector(i, false).GetPtr();
					if (pSector && pSector->GetModelCount())
					{
						for (unsigned int j = 0; j < pSector->GetModelCount(); ++j)
						{
							TRndModel* pSectorModel = pSector->GetModel(j).GetPtr();
							if (pSectorModel && pSectorModel == pModel)
							{
								pSector->SetEnabled(false);
								m_pReloadingSector = pSector;
								m_nWaitFrames = 5;
								return;
							}
						}
					}
				}
			}
		}
	}
}










void TGameNetDebugServer::HandleResourceLoadComplete(TResource_Base* pRes) // FUNCTION: SHH 0x10208820
{
	if (!pRes)
		return;

	if (pRes->GetType() == RESOURCETYPE_MODEL)
	{
		TRndModel* pModel = (TRndModel*)pRes->m_pData;
		if (pRes)
		{
			TRndSector* pSector = m_pReloadingSector;
			if (pSector && pSector->GetModelCount())
			{
				for (unsigned int i = 0; i < pSector->GetModelCount(); ++i)
				{
					TResource_Base* pModelRes = pSector->GetModel(i).m_pResBase;
					if (pModelRes == pRes)
					{
						pSector->SetEnabled(true);
						m_pReloadingSector = NULL;
						return;
					}
				}
			}
		}
	}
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










// FUNCTION: SHH 0x10209db0 ?Allocate@?$TResource@UTRndModel@@@@QAE_NW4RESOURCETYPE@@@Z
// FUNCTION: SHH 0x10209f90 ??0TResource_Base@@QAE@XZ
void TGameNetDebugServer::ReloadAsset(const TString& assetName) // FUNCTION: SHH 0x10208aa0
{
	TString sResName(assetName);
	TString sExt(sResName);
	sExt.Path_GetExt();
	sResName.Path_StripExt();

	bool bReloadedAsset = false; // RULE-EXCEPTION: R36, retail initializes an unused local bool at [ebp-0x19]
	int eResType = GetAssetType(assetName);
	if (eResType != -1)
	{
		int nStreamGroup = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
		while (nStreamGroup > -1)
		{
			nStreamGroup--;
			IStandard->base.pIF->pRes->BeginStreamGroup(nStreamGroup);
			TResource_Base* pRes = GetAssetResource(assetName);
			if (pRes && (pRes->m_streamGroup == -1 || pRes->m_pData != NULL))
			{
				switch (eResType)
				{
				case RESOURCETYPE_MATERIAL:
				case RESOURCETYPE_TEXTURE:
					ReloadResource(pRes, sResName);
					TRndProjectorLight::ResetProjectors();
					break;
				case RESOURCETYPE_PARTICLE_TEMPLATE:
				case RESOURCETYPE_PARTICLE_GROUP:
					ReloadParticleOwners(pRes, sResName);
					break;
				case RESOURCETYPE_MODEL:
					{
						static TArray<IObject*> dAllObjects;
						dAllObjects.Clear();
						TGO::List_GetAllObjects(dAllObjects);
						bool bAssetReloaded = false;
						bool bFoundOwner = false;
						for (unsigned int i = 0; i < (unsigned int)dAllObjects.Length(); ++i)
						{
							IObject* pObj = dAllObjects.At(i);
							if (pObj)
							{
								ICharacter* pChar = rtti_cast<ICharacter>(pObj);
								IMesh* pMeshObject = NULL;
								if (!pChar)
								{
									pMeshObject = rtti_cast<IMesh>(pObj);
									if (!pMeshObject)
										continue;
								}
								TResource<TRndModel> pTemplate;
								TFileName fileName;
								TGMMeshSpec& meshSpec = pChar ? pChar->m_meshSpec : pMeshObject->mesh;
								TResource<TRndModel>& modelRes = pChar ? pChar->m_pMesh->m_pModel : pMeshObject->m_pMesh->m_pModel;
								void (*streamingActivate)(TResource_Base*, void*, void*) = pChar ? ICharacter::StreamingCallbackActivate : IMesh::StreamingCallbackActivate;
								void (*streamingDeactivate)(TResource_Base*, void*, void*) = pChar ? ICharacter::StreamingCallbackDeactivate : IMesh::StreamingCallbackDeactivate;
								meshSpec.GetResourceLockName(fileName);
								IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
								if (pTemplate.m_pResBase == pRes)
								{
									bFoundOwner = true;
									streamingDeactivate(pRes, pObj, NULL);
									if (!bAssetReloaded)
									{
										ReloadResource(pRes, sResName);
										bAssetReloaded = true;
									}
									TResource<TRndModel> pNewModel;
									pNewModel.Allocate(RESOURCETYPE_MODEL);
									pNewModel->CreateFromTemplate(pTemplate, (char*)fileName.GetFile(REMOVE_EXT));
									modelRes = pNewModel;
									streamingActivate(pRes, pObj, NULL);
								}
							}
						}
						if (!bFoundOwner && !bAssetReloaded)
						{
							ReloadResource(pRes, sResName);
							HandleResourceLoadComplete(pRes);
						}
					}
					break;
				}
			}
			IStandard->base.pIF->pRes->EndStreamGroup();
		}
	}
}


































































void TGameNetDebugServer::ReloadResource(TResource_Base* pRes, const TString& sResName) // FUNCTION: SHH 0x10208f80
{
	int type = pRes->GetType();
	unsigned int nLocks = pRes->m_lockCount;
	IStandard->base.pIF->pRes->Unlock(pRes, true, true);
	bool bOldEmulate = IStandard->base.pIF->pStaticParams->emulateStreaming;
	IStandard->base.pIF->pStaticParams->emulateStreaming = true;
	while (pRes->m_lockCount < nLocks)
	{
		IStandard->base.pIF->pRes->Lock(pRes, NULL);
	}
	IStandard->base.pIF->pStaticParams->emulateStreaming = bOldEmulate;
	if (pRes->m_streamGroup != -1)
	{
		pRes->m_pStreamedData = pRes->m_pData;
	}
}










void TGameNetDebugServer::ReloadParticleOwners(TResource_Base* pResBase, const TString& sResName) // FUNCTION: SHH 0x10209040
{
	static TArray<IInstancePtr<IObject> > dParticleOwners;
	dParticleOwners.Clear();
	TProximity prox;
	TGO::List_GetNearObject(dParticleOwners, prox, IParticleSynthEffect::GetClassScriptDef(), true, -1, true);
	ReloadResource(pResBase, sResName);
	for (unsigned int i = 0; i < (unsigned int)dParticleOwners.Length(); ++i)
	{
		IObject* pObj = dParticleOwners.At(i);
		if (pObj)
			((IFXGroup*)pObj)->OnResourceReloaded();
	}
}





// FUNCTION: SHH 0x1020a190 ?Remove@?$TSList@UTString@@@@QAE?AUiterator@1@U21@@Z
template TSList<TString>::iterator TSList<TString>::Remove(TSList<TString>::iterator);
// FUNCTION: SHH 0x1020a400 ?Remove@?$TSList@PAUTGameNetDebugAttachedClient@@@@QAE?AUiterator@1@U21@@Z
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
