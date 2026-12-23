// NetworkImplement.cpp -- networking interface for builds with networking disabled.
#include "NetworkImplement.h"
#include "../../Standard/StdString.h"
#include <exception>
namespace RakNet
{
	void GET_BASE_OBJECT_FROM_ID();
}





































void RakNet::GET_BASE_OBJECT_FROM_ID() // FUNCTION: SHH 0x10f6b7e0
{
}



void TNetwork::LogPackets() // FUNCTION: SHH 0x10f6b7f0
{
}








void TNetwork::Allocate() // FUNCTION: SHH 0x10f6b800
{
}










































void TNetwork::Deallocate() // FUNCTION: SHH 0x10f6b810
{
}






















unsigned int TNetwork::GetNetworkTime() // FUNCTION: SHH 0x10f6b820
{




	return 0;
}

TNetwork::TNetwork() // FUNCTION: SHH 0x10f6b830
{
}




TNetwork::~TNetwork() // FUNCTION: SHH 0x10f6b840
{
}



void TNetwork::InitializeSecurity(unsigned char* pubKeyE, unsigned char* pubKeyN, unsigned char* privKeyP, unsigned char* privKeyQ) // FUNCTION: SHH 0x10f6b850
{
}






bool TNetwork::Initialize(unsigned short maximumNumberOfPeers, unsigned short maximumNumberOfIncomingConnections, unsigned short localPort) // FUNCTION: SHH 0x10f6b860
{





	return false;
}

bool TNetwork::Connect(TString, unsigned short) // FUNCTION: SHH 0x10f6b870
{







	return false;
}

bool TNetwork::IsActive() // FUNCTION: SHH 0x10f6b890
{




	return false;
}

bool TNetwork::Send(TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId) // FUNCTION: SHH 0x10f6b8a0
{







	return false;
}

void TNetwork::Disconnect() // FUNCTION: SHH 0x10f6b8b0
{
}




int* TNetwork::Receive() // FUNCTION: SHH 0x10f6b8c0
{




	return 0;
}

void TNetwork::DeallocatePacket(int* packet) // FUNCTION: SHH 0x10f6b8d0
{
}




int* const TNetwork::GetStatistics(int playerId) // FUNCTION: SHH 0x10f6b8e0
{




	return 0;
}

unsigned short TNetwork::GetMaximumNumberOfPeers() // FUNCTION: SHH 0x10f6b8f0
{




	return 0;
}

unsigned short TNetwork::GetMaximumIncomingConnections() // FUNCTION: SHH 0x10f6b900
{




	return 0;
}

bool TNetwork::GetConnectionList(int* remoteSystems, unsigned short* numberOfSystems) // FUNCTION: SHH 0x10f6b910
{




	return false;
}

int TNetwork::GetPlayerIDFromIndex(int index) // FUNCTION: SHH 0x10f6b920
{




	return 0;
}

const unsigned char* TNetwork::PlayerIDToDottedIP(int playerId) // FUNCTION: SHH 0x10f6b930
{




	return 0;
}

bool TNetwork::ValidID(int playerId) // FUNCTION: SHH 0x10f6b940
{




	return false;
}
int TNetwork::GetAveragePing(int playerId) // FUNCTION: SHH 0x10f6b950
{




	return 0;
}

int TNetwork::GetLastPing(int playerId) // FUNCTION: SHH 0x10f6b960
{




	return 0;
}

int TNetwork::GetLowestPing(int playerId) // FUNCTION: SHH 0x10f6b970
{




	return 0;
}
void TNetwork::RegisterStaticRPC(const char* uniqueID, void (*functionPointer)(TRPCParameters*)) // FUNCTION: SHH 0x10f6b980
{
}




void TNetwork::RegisterClassMemberRPC(const char* uniqueID, void* functionPointer) // FUNCTION: SHH 0x10f6b990
{
}




bool TNetwork::RPC(const char* uniqueID, const char* data, unsigned int bitLength, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9a0
{




	return true;
}

bool TNetwork::RPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9b0
{




	return true;
}

void TNetwork::EncodeString(const char* input, unsigned int maxCharsToWrite, TBitStream* output) // FUNCTION: SHH 0x10f6b9c0
{
}




bool TNetwork::DecodeString(char* output, unsigned int maxCharsToWrite, TBitStream* input) // FUNCTION: SHH 0x10f6b9d0
{




	return true;
}

int TNetwork::GetInternalID() // FUNCTION: SHH 0x10f6b9e0
{




	return 0;
}

int TNetwork::GetExternalID(int target) // FUNCTION: SHH 0x10f6b9f0
{




	return 0;
}

void TNetwork::IPToPlayerID(const char* host, unsigned short remotePort, int* playerId) // FUNCTION: SHH 0x10f6ba00
{
}



RakPeerInterface* TNetwork::GetPeer() // FUNCTION: SHH 0x10f6ba10
{




	return 0;
}
void TNetwork::ApplyNetworkSimulator(unsigned short maxPacketsOnWire, unsigned short minExtraPing, unsigned short extraPingVariance) // FUNCTION: SHH 0x10f6ba20
{
}




bool TNetwork::IsNetworkSimulatorActive() // FUNCTION: SHH 0x10f6ba30
{




	return false;
}

void TNetwork::AddCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba40
{
}



void TNetwork::RemoveCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba50
{
}



void TNetwork::LogToConsole(const char* channelName, const char* log) // FUNCTION: SHH 0x10f6ba60
{
}




void TNetwork::UpdateConsoleServer() // FUNCTION: SHH 0x10f6ba70
{
}




void TNetwork::Construct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba80
{
}



void TNetwork::Destruct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba90
{
}



void TNetwork::DereferencePointer(Replica* replica) // FUNCTION: SHH 0x10f6baa0
{
}



void TNetwork::SetScope(Replica* replica, bool inScope, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bab0
{
}



void TNetwork::SignalSerializeNeeded(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bac0
{
}



void TNetwork::SetReceiveConstructionCB(int (*constructionCB)(TBitStream*, unsigned int, int, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bad0
{
}



void TNetwork::SetDownloadCompleteCB(int (*sendDownloadCompleteCB)(TBitStream*, unsigned int, int, ReplicaManager*), int (*receiveDownloadCompleteCB)(TBitStream*, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bae0
{
}



bool TNetwork::IsConstructed(Replica* replica, int playerId) // FUNCTION: SHH 0x10f6baf0
{




	return false;
}
bool TNetwork::IsInScope(Replica* replica, int playerId) // FUNCTION: SHH 0x10f6bb00
{




	return false;
}
unsigned int TNetwork::GetReplicaCount() // FUNCTION: SHH 0x10f6bb10
{




	return 0;
}
Replica* TNetwork::GetReplicaAtIndex(unsigned int index) // FUNCTION: SHH 0x10f6bb20
{




	return 0;
}
bool TNetwork::IsReplicationEnabled() // FUNCTION: SHH 0x10f6bb30
{




	return false;
}
void TNetwork::EnableReplication(bool b) // FUNCTION: SHH 0x10f6bb40
{
}



