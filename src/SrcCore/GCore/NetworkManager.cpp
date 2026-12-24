#include "NetworkManager.h"
#include "NetworkedSystem.h"
#include "IInstancePtr.hpp"
#include "GO.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "../../Slayer/Engine/ENet/networkimplement.h"
#include "StdMem_Track.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
namespace
{
	const unsigned short SERVER_PORT = 60000;
	const unsigned short CLIENT_PORT = 60001;
	const int E_NETWORKED_SYSTEM_ANY = -1;
}











// Starts with player 0 as both the server and the local host.
TNetworkManager::TNetworkManager() // FUNCTION: SHH 0x10251ba0
{
	serverPlayerID = 0;
	localHostPlayerID = 0;






}
// Does not delete networked systems that are still in the list.
TNetworkManager::~TNetworkManager() // FUNCTION: SHH 0x10251be0
{
}
// Meant to open a server with a local player on port 60000, but TNetwork is a stub. Ignores its arguments.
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
// Meant to open a server without a local player on port 60000, but TNetwork is a stub.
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
// Meant to join a server. Can hang: it waits for a connection count that the TNetwork stub never sets.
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
// Does nothing: calls to a networked object's member functions are not sent.
void TNetworkManager::ScopedMemberRPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, bool shiftTimestamp, IObject* object, int excludePlayer, TBitStream* reply) // FUNCTION: SHH 0x10251df0
{











}
// Turns on packet logging if the startup parameters ask for it. The TNetwork stub logs nothing.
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
// Does nothing: the server has no remote calls to register.
void TNetworkManager::RegisterServerHandledRPCs() // FUNCTION: SHH 0x10251e50
{

}
// Does nothing: the client has no remote calls to register.
void TNetworkManager::RegisterClientHandledRPCs() // FUNCTION: SHH 0x10251e60
{


}
// Does nothing: there are no remote calls that server and client share.
void TNetworkManager::RegisterSharedRPCs() // FUNCTION: SHH 0x10251e70
{



}
// Meant to send a chat line to all players, but TNetwork::RPC() is a stub that sends nothing.
void TNetworkManager::Chat(const TString& chatString) // FUNCTION: SHH 0x10251e80
{
	TNetwork::RPC("TNetworkManager::ChatRPC", chatString.GetBufPtr(), (chatString.Length() + 1) * 8, 0, 0, 1, 0, true, false, 0, 0);
}
// Does nothing. The remote request for the level name gets no answer.
void TNetworkManager::GetLevelName(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ed0
{






}
// Does nothing: a chat line that arrives is not shown.
void TNetworkManager::ChatRPC(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ee0
{






}
// Does nothing: no network ID is assigned.
void TNetworkManager::SetNetworkID(TRPCParameters* rpcParms) // FUNCTION: SHH 0x10251ef0
{












}











// Creates nothing and always returns 1.
int TNetworkManager::CreateObject(TBitStream* inBitStream, unsigned int timestamp, int objectID, int senderId, ReplicaManager* caller) // FUNCTION: SHH 0x10251f00
{
	return 1;










































































































}






// Returns the networked system that belongs to a player, or NULL if there is none. stateFlags is ignored.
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
// Creates a networked system for a player. The caller has to add it to the list.
TNetworkedSystem* TNetworkManager::AllocateNetworkedSystem(int playerId) // FUNCTION: SHH 0x10252010 // Verify the allocator and player-ID assignment.
{
	TNetworkedSystem* system = new TNetworkedSystem;
	system->m_playerId = playerId;
	system->OnAllocation();
	return system;

}
// Removes a networked system from the list and deletes it. Does nothing if it isn't in the list.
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
// Creates a networked system for a player who has none yet, and adds it to the list.
TNetworkedSystem* TNetworkManager::AddNetworkedSystem(int playerId) // FUNCTION: SHH 0x10252150
{


	ASSERT(GetNetworkedSystem(playerId, E_NETWORKED_SYSTEM_ANY)==0);
	TNetworkedSystem* remoteSystem = AllocateNetworkedSystem(playerId);
	m_networkedSystems.Add(remoteSystem);
	return remoteSystem;
}



// Returns the networked system of the player on this machine, or NULL if none was added.
TNetworkedSystem* TNetworkManager::GetLocalHost() const // FUNCTION: SHH 0x102521d0
{
	return GetNetworkedSystem(GetLocalHostPlayerID(), E_NETWORKED_SYSTEM_ANY);
}
// Returns the networked system of the server, or NULL if none was added.
TNetworkedSystem* TNetworkManager::GetServerSystem() const // FUNCTION: SHH 0x10252200
{
	return GetNetworkedSystem(GetServerPlayerID(), E_NETWORKED_SYSTEM_ANY);
}
// Returns the player ID of the server. Always 0, the only ID that the TNetwork stub gives out.
int TNetworkManager::GetServerPlayerID() const // FUNCTION: SHH 0x10252230
{
	return serverPlayerID;
}
// Returns the player ID of this machine. Always 0 as well, because networking is a stub.
int TNetworkManager::GetLocalHostPlayerID() const // FUNCTION: SHH 0x10252250
{
	return localHostPlayerID;
}


// Does nothing: no packets are read or sent during a frame.
void TNetworkManager::FrameUpdate(float elapsed) // FUNCTION: SHH 0x10252270
{



































































































}
// Always asserts: an invalid packet is treated as a programming error.
void TNetworkManager::OnInvalidPacket(int playerId) // FUNCTION: SHH 0x10252280
{

	ASSERT(0==1);
}
// Does nothing when a packet holds less data than expected.
void TNetworkManager::OnDataUnderflow(int playerId) // FUNCTION: SHH 0x102522c0
{
}
// Does nothing when a packet holds more data than expected.
void TNetworkManager::OnDataOverflow(int playerId) // FUNCTION: SHH 0x102522d0
{
}
// Ignores packets with a game-defined ID.
void TNetworkManager::OnUserPacket(unsigned char packetId, int* packet) // FUNCTION: SHH 0x102522e0
{
}
// Ignores the answer to a ping.
void TNetworkManager::OnPong(int* packet) // FUNCTION: SHH 0x102522f0
{
}
// Does nothing when the server's encryption key is not the expected one.
void TNetworkManager::OnRSAMismatch(int* packet) // FUNCTION: SHH 0x10252300
{





}
// Does nothing when the server has banned this machine.
void TNetworkManager::OnConnectionBanned(int* packet) // FUNCTION: SHH 0x10252310
{





}
// Does nothing when the server accepts the connection.
void TNetworkManager::OnConnectionRequestAccepted(int* packet) // FUNCTION: SHH 0x10252320
{













}
// Does nothing when the server can't be reached.
void TNetworkManager::OnConnectionAttemptFailed(int* packet) // FUNCTION: SHH 0x10252330
{



}
// Does nothing when another machine connects.
void TNetworkManager::OnNewIncomingConnection(int* packet) // FUNCTION: SHH 0x10252340
{





















}
// Does nothing when the server is full.
void TNetworkManager::OnNoFreeIncomingConnections(int* packet) // FUNCTION: SHH 0x10252350
{



}
// Does nothing when another machine disconnects properly.
void TNetworkManager::OnDisconnectionNotification(int* packet) // FUNCTION: SHH 0x10252360
{











}
// Does nothing when the connection to another machine breaks off.
void TNetworkManager::OnConnectionLost(int* packet) // FUNCTION: SHH 0x10252370
{











}
// Ignores static data sent by another machine.
void TNetworkManager::OnReceivedStaticData(int* packet) // FUNCTION: SHH 0x10252380
{



}
// Does nothing when the server rejects the password.
void TNetworkManager::OnInvalidPassword(int* packet) // FUNCTION: SHH 0x10252390
{





}
// Does nothing when a packet was tampered with.
void TNetworkManager::OnModifedPacket(int* packet) // FUNCTION: SHH 0x102523a0
{





}
// Does nothing when the other machine refuses the port.
void TNetworkManager::OnRemotePortRefused(int* packet) // FUNCTION: SHH 0x102523b0
{





}
// Ignores other systems that advertise themselves.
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














