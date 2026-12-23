// NetworkImplement.cpp -- networking interface for builds with networking disabled.
#include "NetworkImplement.h"
#include "../../Standard/StdString.h"
#include <exception>
namespace RakNet
{
	void GET_BASE_OBJECT_FROM_ID();
}




































// Does nothing. An empty stand-in for RakNet's lookup of an object by its network ID.
void RakNet::GET_BASE_OBJECT_FROM_ID() // FUNCTION: SHH 0x10f6b7e0
{
}


// Does nothing: there are no packets to log without networking.
void TNetwork::LogPackets() // FUNCTION: SHH 0x10f6b7f0
{
}







// Does nothing: a build without networking has no network objects to create.
void TNetwork::Allocate() // FUNCTION: SHH 0x10f6b800
{
}









































// Does nothing, because Allocate() creates nothing.
void TNetwork::Deallocate() // FUNCTION: SHH 0x10f6b810
{
}





















// Always returns 0: there is no network clock.
unsigned int TNetwork::GetNetworkTime() // FUNCTION: SHH 0x10f6b820
{




	return 0;
}
// Nothing to set up: all functions are static and empty.
TNetwork::TNetwork() // FUNCTION: SHH 0x10f6b830
{
}



// Nothing to release.
TNetwork::~TNetwork() // FUNCTION: SHH 0x10f6b840
{
}


// Does nothing: the encryption keys are ignored.
void TNetwork::InitializeSecurity(unsigned char* pubKeyE, unsigned char* pubKeyN, unsigned char* privKeyP, unsigned char* privKeyQ) // FUNCTION: SHH 0x10f6b850
{
}





// Always returns false: networking cannot be started.
bool TNetwork::Initialize(unsigned short maximumNumberOfPeers, unsigned short maximumNumberOfIncomingConnections, unsigned short localPort) // FUNCTION: SHH 0x10f6b860
{





	return false;
}
// Always returns false: no connection can be made.
bool TNetwork::Connect(TString, unsigned short) // FUNCTION: SHH 0x10f6b870
{







	return false;
}
// Always returns false: the network is never running.
bool TNetwork::IsActive() // FUNCTION: SHH 0x10f6b890
{




	return false;
}
// Always returns false: nothing is sent.
bool TNetwork::Send(TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId) // FUNCTION: SHH 0x10f6b8a0
{







	return false;
}
// Does nothing, since there is never a connection to close.
void TNetwork::Disconnect() // FUNCTION: SHH 0x10f6b8b0
{
}



// Always returns NULL: no packet ever arrives.
int* TNetwork::Receive() // FUNCTION: SHH 0x10f6b8c0
{




	return 0;
}
// Does nothing, because Receive() never returns a packet.
void TNetwork::DeallocatePacket(int* packet) // FUNCTION: SHH 0x10f6b8d0
{
}



// Always returns NULL: no connection statistics are kept.
int* const TNetwork::GetStatistics(int playerId) // FUNCTION: SHH 0x10f6b8e0
{




	return 0;
}
// Always returns 0: no other machines can take part.
unsigned short TNetwork::GetMaximumNumberOfPeers() // FUNCTION: SHH 0x10f6b8f0
{




	return 0;
}
// Always returns 0: no incoming connections are accepted.
unsigned short TNetwork::GetMaximumIncomingConnections() // FUNCTION: SHH 0x10f6b900
{




	return 0;
}
// Always returns false and leaves both parameters unchanged.
bool TNetwork::GetConnectionList(int* remoteSystems, unsigned short* numberOfSystems) // FUNCTION: SHH 0x10f6b910
{




	return false;
}
// Always returns 0, whatever the index.
int TNetwork::GetPlayerIDFromIndex(int index) // FUNCTION: SHH 0x10f6b920
{




	return 0;
}
// Always returns NULL, not an empty string.
const unsigned char* TNetwork::PlayerIDToDottedIP(int playerId) // FUNCTION: SHH 0x10f6b930
{




	return 0;
}
// Always returns false: no player ID is valid without networking.
bool TNetwork::ValidID(int playerId) // FUNCTION: SHH 0x10f6b940
{




	return false;
}
int TNetwork::GetAveragePing(int playerId) // FUNCTION: SHH 0x10f6b950
{




	return 0;
}
// Always returns 0: no ping is measured.
int TNetwork::GetLastPing(int playerId) // FUNCTION: SHH 0x10f6b960
{




	return 0;
}
// Always returns 0, as there is no connection whose ping could be compared.
int TNetwork::GetLowestPing(int playerId) // FUNCTION: SHH 0x10f6b970
{




	return 0;
}
void TNetwork::RegisterStaticRPC(const char* uniqueID, void (*functionPointer)(TRPCParameters*)) // FUNCTION: SHH 0x10f6b980
{
}



// Does nothing: the member function is never registered for remote calls.
void TNetwork::RegisterClassMemberRPC(const char* uniqueID, void* functionPointer) // FUNCTION: SHH 0x10f6b990
{
}



// Sends nothing, but always returns true, as if the remote call had been made.
bool TNetwork::RPC(const char* uniqueID, const char* data, unsigned int bitLength, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9a0
{




	return true;
}
// Same for parameters in a bit stream: nothing is sent, and the result is always true.
bool TNetwork::RPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9b0
{




	return true;
}
// Writes nothing to the output stream.
void TNetwork::EncodeString(const char* input, unsigned int maxCharsToWrite, TBitStream* output) // FUNCTION: SHH 0x10f6b9c0
{
}



// Always returns true, but leaves the output text unchanged.
bool TNetwork::DecodeString(char* output, unsigned int maxCharsToWrite, TBitStream* input) // FUNCTION: SHH 0x10f6b9d0
{




	return true;
}
// Always returns 0 instead of this machine's own address.
int TNetwork::GetInternalID() // FUNCTION: SHH 0x10f6b9e0
{




	return 0;
}
// Always returns 0 instead of the address that other machines see.
int TNetwork::GetExternalID(int target) // FUNCTION: SHH 0x10f6b9f0
{




	return 0;
}
// Does nothing: *playerId is left unchanged.
void TNetwork::IPToPlayerID(const char* host, unsigned short remotePort, int* playerId) // FUNCTION: SHH 0x10f6ba00
{
}


// Always returns NULL: there is no RakNet object behind this class.
RakPeerInterface* TNetwork::GetPeer() // FUNCTION: SHH 0x10f6ba10
{




	return 0;
}
void TNetwork::ApplyNetworkSimulator(unsigned short maxPacketsOnWire, unsigned short minExtraPing, unsigned short extraPingVariance) // FUNCTION: SHH 0x10f6ba20
{
}



// Always returns false: delays and packet loss are never simulated.
bool TNetwork::IsNetworkSimulatorActive() // FUNCTION: SHH 0x10f6ba30
{




	return false;
}
// Does nothing: the remote console does not exist in this build.
void TNetwork::AddCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba40
{
}


// Does nothing, because AddCommandParser() adds nothing.
void TNetwork::RemoveCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba50
{
}


// Does nothing: the message is dropped.
void TNetwork::LogToConsole(const char* channelName, const char* log) // FUNCTION: SHH 0x10f6ba60
{
}



// Does nothing: there is no remote console to update.
void TNetwork::UpdateConsoleServer() // FUNCTION: SHH 0x10f6ba70
{
}



// Does nothing: objects are not created on other machines.
void TNetwork::Construct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba80
{
}


// Does nothing: objects are not destroyed on other machines.
void TNetwork::Destruct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba90
{
}


// Does nothing: no list of shared objects is kept.
void TNetwork::DereferencePointer(Replica* replica) // FUNCTION: SHH 0x10f6baa0
{
}


// Does nothing: which player can see an object is not tracked.
void TNetwork::SetScope(Replica* replica, bool inScope, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bab0
{
}


// Does nothing: changes to an object are not sent to anyone.
void TNetwork::SignalSerializeNeeded(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bac0
{
}


// Does nothing: the callback is never stored or called.
void TNetwork::SetReceiveConstructionCB(int (*constructionCB)(TBitStream*, unsigned int, int, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bad0
{
}


// Does nothing: neither callback is stored or called.
void TNetwork::SetDownloadCompleteCB(int (*sendDownloadCompleteCB)(TBitStream*, unsigned int, int, ReplicaManager*), int (*receiveDownloadCompleteCB)(TBitStream*, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bae0
{
}


// Always returns false: no object exists on another machine.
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



