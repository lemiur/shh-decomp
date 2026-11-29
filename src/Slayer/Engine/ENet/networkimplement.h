#ifndef NETWORKIMPLEMENT_H
#define NETWORKIMPLEMENT_H

struct TString;
struct TBitStream;
struct TRPCParameters;
class RakPeerInterface;
class CommandParserInterface;
class Replica;
class ReplicaManager;
struct TNetwork
{
	static void Allocate();
	static void Deallocate();
	TNetwork();
	~TNetwork();
	static void LogPackets();
	static unsigned int GetNetworkTime();
	static void InitializeSecurity(unsigned char* pubKeyE, unsigned char* pubKeyN, unsigned char* privKeyP, unsigned char* privKeyQ);
	static bool Initialize(unsigned short maximumNumberOfPeers, unsigned short maximumNumberOfIncomingConnections, unsigned short localPort);
	static bool Connect(TString, unsigned short);
	static bool IsActive();
	static bool Send(TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId);
	static void Disconnect();
	static int* Receive();
	static void DeallocatePacket(int* packet);
	static int* const GetStatistics(int playerId);
	static unsigned short GetMaximumNumberOfPeers();
	static unsigned short GetMaximumIncomingConnections();
	static bool GetConnectionList(int* remoteSystems, unsigned short* numberOfSystems);
	static int GetPlayerIDFromIndex(int index);
	static const unsigned char* PlayerIDToDottedIP(int playerId);
	static bool ValidID(int playerId);
	static int GetAveragePing(int playerId);
	static int GetLastPing(int playerId);
	static int GetLowestPing(int playerId);
	static void RegisterStaticRPC(const char* uniqueID, void (*functionPointer)(TRPCParameters*));
	static void RegisterClassMemberRPC(const char* uniqueID, void* functionPointer);
	static bool RPC(const char* uniqueID, const char* data, unsigned int bitLength, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply);
	static bool RPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply);
	static void EncodeString(const char* input, unsigned int maxCharsToWrite, TBitStream* output);
	static bool DecodeString(char* output, unsigned int maxCharsToWrite, TBitStream* input);
	static int GetInternalID();
	static int GetExternalID(int target);
	static void IPToPlayerID(const char* host, unsigned short remotePort, int* playerId);
	static RakPeerInterface* GetPeer();
	static void ApplyNetworkSimulator(unsigned short maxPacketsOnWire, unsigned short minExtraPing, unsigned short extraPingVariance);
	static bool IsNetworkSimulatorActive();
	static void AddCommandParser(CommandParserInterface* commandParser);
	static void RemoveCommandParser(CommandParserInterface* commandParser);
	static void LogToConsole(const char* channelName, const char* log);
	static void UpdateConsoleServer();
	static void Construct(Replica* replica, int playerId, bool broadcast);
	static void Destruct(Replica* replica, int playerId, bool broadcast);
	static void DereferencePointer(Replica* replica);
	static void SetScope(Replica* replica, bool inScope, int playerId, bool broadcast);
	static void SignalSerializeNeeded(Replica* replica, int playerId, bool broadcast);
	static void SetReceiveConstructionCB(int (*constructionCB)(TBitStream*, unsigned int, int, int, ReplicaManager*));
	static void SetDownloadCompleteCB(int (*sendDownloadCompleteCB)(TBitStream*, unsigned int, int, ReplicaManager*), int (*receiveDownloadCompleteCB)(TBitStream*, int, ReplicaManager*));
	static bool IsConstructed(Replica* replica, int playerId);
	static bool IsInScope(Replica* replica, int playerId);
	static unsigned int GetReplicaCount();
	static Replica* GetReplicaAtIndex(unsigned int index);
	static bool IsReplicationEnabled();
	static void EnableReplication(bool b);
};

#endif
