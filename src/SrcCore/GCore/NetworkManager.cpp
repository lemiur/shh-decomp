#include "NetworkManager.h"
#include "NetworkedSystem.h"
#include "IInstancePtr.hpp"
#include "GO.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "../../Slayer/Engine/ENet/networkimplement.h"
#include "StdMem_Track.h"
namespace
{
	const unsigned short SERVER_PORT = 60000;
	const unsigned short CLIENT_PORT = 60001;
	const int E_NETWORKED_SYSTEM_ANY = -1;
}














TNetworkManager::TNetworkManager() // FUNCTION: SHH 0x10251ba0
{
	serverPlayerID = 0;
	localHostPlayerID = 0;






}

TNetworkManager::~TNetworkManager() // FUNCTION: SHH 0x10251be0
{
}

void TNetworkManager::StartServerAndClient(unsigned short maxConnections, unsigned short serverPort) // FUNCTION: SHH 0x10251c10
{
	TNetwork::Initialize(9, 9, SERVER_PORT);
	RegisterSharedRPCs();
	RegisterServerHandledRPCs();
	RegisterClientHandledRPCs();
	Init();
	InitInLevel();
	localHostPlayerID = TNetwork::GetInternalID();
	serverPlayerID = TNetwork::GetInternalID();






}

void TNetworkManager::StartServer(unsigned short maxConnections, unsigned short serverPort) // FUNCTION: SHH 0x10251c80
{
	TNetwork::Initialize(8, 8, SERVER_PORT);
	RegisterSharedRPCs();
	RegisterServerHandledRPCs();
	Init();
	InitInLevel();
	serverPlayerID = TNetwork::GetInternalID();
	localHostPlayerID = serverPlayerID;









}

void TNetworkManager::StartClient(unsigned short serverPort, TString serverIP, unsigned short clientPort) // FUNCTION: SHH 0x10251ce0
{
	TNetwork::Initialize(1, 0, CLIENT_PORT);
	RegisterSharedRPCs();
	RegisterClientHandledRPCs();
	Init();
	InitInLevel();
	localHostPlayerID = TNetwork::GetInternalID();
	bool res = TNetwork::Connect(serverIP, SERVER_PORT);







	ASSERT(res);
	unsigned short numberOfSystems;
	do
	{
		TNetwork::GetConnectionList(0, &numberOfSystems);
	} while (numberOfSystems == 0);
	FrameUpdate(0.0f);





}

void TNetworkManager::ScopedMemberRPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, bool shiftTimestamp, IObject* object, int excludePlayer, TBitStream* reply) // FUNCTION: SHH 0x10251df0
{











}

void TNetworkManager::Init() // FUNCTION: SHH 0x10251e00
{
	if (TGO::ShouldLogPackets())
		TNetwork::LogPackets();







}
void TNetworkManager::InitInLevel() // FUNCTION: SHH 0x10251e20
{
	deletedInvalidLoadObjects = false;
	TNetwork::EnableReplication(false);
}
void TNetworkManager::OnPacketUnderflow(int sender) // FUNCTION: SHH 0x10251e40
{



}

void TNetworkManager::RegisterServerHandledRPCs() // FUNCTION: SHH 0x10251e50
{

}

void TNetworkManager::RegisterClientHandledRPCs() // FUNCTION: SHH 0x10251e60
{


}

void TNetworkManager::RegisterSharedRPCs() // FUNCTION: SHH 0x10251e70
{



}

void TNetworkManager::Chat(const TString& chatString) // FUNCTION: SHH 0x10251e80
{
	TNetwork::RPC("TNetworkManager::ChatRPC", chatString.GetBufPtr(), (chatString.Length() + 1) * 8, 0, 0, 1, 0, true, false, 0, 0);
}

void TNetworkManager::GetLevelName(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ed0
{






}

void TNetworkManager::ChatRPC(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ee0
{






}

void TNetworkManager::SetNetworkID(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ef0
{












}












int TNetworkManager::CreateObject(TBitStream* inBitStream, unsigned int timestamp, int objectID, int senderId, ReplicaManager* caller) // FUNCTION: SHH 0x10251f00
{
	return 1;










































































































}







TNetworkedSystem* TNetworkManager::GetNetworkedSystem(int playerId, int stateFlags) const // FUNCTION: SHH 0x10251f10
{
	for (int i = 0; i < m_networkedSystems.Length(); ++i)
	{
		if (m_networkedSystems[i]->GetPlayerID() == playerId)
			return m_networkedSystems[i];
	}
	return 0;
}
int TNetworkManager::GetNetworkedSystemCount(int stateFlags) const // FUNCTION: SHH 0x10251f80
{
	return m_networkedSystems.Length();
}
TNetworkedSystem* TNetworkManager::GetNetworkedSystemAtIndex(int index, int stateFlags) const // FUNCTION: SHH 0x10251fa0
{
	int systemIndex = 0;
	for (int i = 0; i < m_networkedSystems.Length(); ++i)
	{
		if (systemIndex++ == index)
			return m_networkedSystems[i];
	}
	return 0;
}

TNetworkedSystem* TNetworkManager::AllocateNetworkedSystem(int playerId) // FUNCTION: SHH 0x10252010 // Verify the allocator and player-ID assignment.
{
	TNetworkedSystem* system = new TNetworkedSystem;
	system->m_playerId = playerId;
	system->OnAllocation();
	return system;

}

void TNetworkManager::DeallocateNetworkedSystem(TNetworkedSystem* system) // FUNCTION: SHH 0x102520a0
{
	for (int i = 0; i < m_networkedSystems.Length(); ++i)
	{
		if (m_networkedSystems[i] == system)
		{
			m_networkedSystems.Remove(i);
			delete system;
			break;
		}
	}


}

TNetworkedSystem* TNetworkManager::AddNetworkedSystem(int playerId) // FUNCTION: SHH 0x10252150
{


	ASSERT(GetNetworkedSystem(playerId, E_NETWORKED_SYSTEM_ANY)==0);
	TNetworkedSystem* remoteSystem = AllocateNetworkedSystem(playerId);
	m_networkedSystems.Add(remoteSystem);
	return remoteSystem;
}




TNetworkedSystem* TNetworkManager::GetLocalHost() const // FUNCTION: SHH 0x102521d0
{
	return GetNetworkedSystem(GetLocalHostPlayerID(), E_NETWORKED_SYSTEM_ANY);
}

TNetworkedSystem* TNetworkManager::GetServerSystem() const // FUNCTION: SHH 0x10252200
{
	return GetNetworkedSystem(GetServerPlayerID(), E_NETWORKED_SYSTEM_ANY);
}

int TNetworkManager::GetServerPlayerID() const // FUNCTION: SHH 0x10252230
{
	return serverPlayerID;
}

int TNetworkManager::GetLocalHostPlayerID() const // FUNCTION: SHH 0x10252250
{
	return localHostPlayerID;
}



void TNetworkManager::FrameUpdate(float elapsed) // FUNCTION: SHH 0x10252270
{



































































































}

void TNetworkManager::OnInvalidPacket(int playerId) // FUNCTION: SHH 0x10252280
{

	ASSERT(0==1);
}

void TNetworkManager::OnDataUnderflow(int playerId) // FUNCTION: SHH 0x102522c0
{
}

void TNetworkManager::OnDataOverflow(int playerId) // FUNCTION: SHH 0x102522d0
{
}

void TNetworkManager::OnUserPacket(unsigned char packetId, int* packet) // FUNCTION: SHH 0x102522e0
{
}

void TNetworkManager::OnPong(int* packet) // FUNCTION: SHH 0x102522f0
{
}

void TNetworkManager::OnRSAMismatch(int* packet) // FUNCTION: SHH 0x10252300
{





}

void TNetworkManager::OnConnectionBanned(int* packet) // FUNCTION: SHH 0x10252310
{





}

void TNetworkManager::OnConnectionRequestAccepted(int* packet) // FUNCTION: SHH 0x10252320
{













}

void TNetworkManager::OnConnectionAttemptFailed(int* packet) // FUNCTION: SHH 0x10252330
{



}

void TNetworkManager::OnNewIncomingConnection(int* packet) // FUNCTION: SHH 0x10252340
{





















}

void TNetworkManager::OnNoFreeIncomingConnections(int* packet) // FUNCTION: SHH 0x10252350
{



}

void TNetworkManager::OnDisconnectionNotification(int* packet) // FUNCTION: SHH 0x10252360
{











}

void TNetworkManager::OnConnectionLost(int* packet) // FUNCTION: SHH 0x10252370
{











}

void TNetworkManager::OnReceivedStaticData(int* packet) // FUNCTION: SHH 0x10252380
{



}

void TNetworkManager::OnInvalidPassword(int* packet) // FUNCTION: SHH 0x10252390
{





}

void TNetworkManager::OnModifedPacket(int* packet) // FUNCTION: SHH 0x102523a0
{





}

void TNetworkManager::OnRemotePortRefused(int* packet) // FUNCTION: SHH 0x102523b0
{





}

void TNetworkManager::OnAvertiseSystem(int* packet) // FUNCTION: SHH 0x102523c0
{





}

// FUNCTION: SHH 0x102525e0 ??0?$TArray@PAUTNetworkedSystem@@@@QAE@XZ
// FUNCTION: SHH 0x10252660 ??1?$TArray@PAUTNetworkedSystem@@@@UAE@XZ
// FUNCTION: SHH 0x10252750 ?OnHeapSwitch@?$TArray@PAUTNetworkedSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10252790 ?OnHeapReset@?$TArray@PAUTNetworkedSystem@@@@UAEXXZ
// FUNCTION: SHH 0x10252850 ?Add@?$TArray@PAUTNetworkedSystem@@@@QAEHABQAUTNetworkedSystem@@@Z
// FUNCTION: SHH 0x102529b0 ?Remove@?$TArray@PAUTNetworkedSystem@@@@QAE_NH@Z
// FUNCTION: SHH 0x10252a20 ??_E?$TArray@PAUTNetworkedSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10252a60 ?At@?$TArray@PAUTNetworkedSystem@@@@QAEAAPAUTNetworkedSystem@@H@Z
// FUNCTION: SHH 0x10252b50 ?At@?$TArray@PAUTNetworkedSystem@@@@QBEABQAUTNetworkedSystem@@H@Z
// FUNCTION: SHH 0x10252c40 ?Erase@?$TArray@PAUTNetworkedSystem@@@@QAEXPAPAUTNetworkedSystem@@0@Z
// FUNCTION: SHH 0x10252d20 ?Expand@?$TArray@PAUTNetworkedSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10252dc0 ?MoveToNewBuffer@?$TArray@PAUTNetworkedSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10252e70 ?SetAllocLength@?$TArray@PAUTNetworkedSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x10253020 ?Allocate@?$TArray@PAUTNetworkedSystem@@@@CAPAPAUTNetworkedSystem@@H@Z

template TArray<TNetworkedSystem*>::TArray();
template TArray<TNetworkedSystem*>::~TArray();
template void TArray<TNetworkedSystem*>::OnHeapSwitch();
template void TArray<TNetworkedSystem*>::OnHeapReset();
template int TArray<TNetworkedSystem*>::Add(TNetworkedSystem* const&);
template bool TArray<TNetworkedSystem*>::Remove(int);
template TNetworkedSystem*& TArray<TNetworkedSystem*>::At(int);
template TNetworkedSystem* const& TArray<TNetworkedSystem*>::At(int)const ;
template void TArray<TNetworkedSystem*>::Erase(TNetworkedSystem**, TNetworkedSystem**);
template void TArray<TNetworkedSystem*>::Expand(int);
template void TArray<TNetworkedSystem*>::MoveToNewBuffer();
template void TArray<TNetworkedSystem*>::SetAllocLength(int);
template TNetworkedSystem** TArray<TNetworkedSystem*>::Allocate(int);
