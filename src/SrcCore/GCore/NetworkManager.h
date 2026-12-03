#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include "StdDynArray.h"

struct TString;
struct TBitStream;
struct IObject;
struct TRPCParameters;
class ReplicaManager;
struct TNetworkedSystem;
struct TNetworkManager
{
	TNetworkManager(); // networkmanager.cpp:30
	~TNetworkManager(); // networkmanager.cpp:42
	void InitInLevel(); // networkmanager.cpp:141
	virtual void FrameUpdate(float elapsed); // vtbl slot 0, networkmanager.cpp:423
	virtual void StartServerAndClient(unsigned short maxConnections, unsigned short serverPort); // vtbl slot 1, networkmanager.cpp:46
	virtual void StartServer(unsigned short maxConnections, unsigned short serverPort); // vtbl slot 2, networkmanager.cpp:64
	virtual void StartClient(unsigned short serverPort, TString, unsigned short); // vtbl slot 3, networkmanager.cpp:84
	void ScopedMemberRPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, bool shiftTimestamp, IObject* object, int excludePlayer, TBitStream* reply); // networkmanager.cpp:114
	virtual void OnPacketUnderflow(int sender); // vtbl slot 4, networkmanager.cpp:146
	virtual void Chat(const TString& chatString); // vtbl slot 5, networkmanager.cpp:171
	static void GetLevelName(TRPCParameters* rpcParms); // networkmanager.cpp:176
	static void ChatRPC(TRPCParameters* rpcParms); // networkmanager.cpp:186
	static void SetNetworkID(TRPCParameters* rpcParms); // networkmanager.cpp:196
	static void OnTrigger(TRPCParameters*);
	static int CreateObject(TBitStream* inBitStream, unsigned int timestamp, int objectID, int senderId, ReplicaManager* caller); // networkmanager.cpp:223
	virtual TNetworkedSystem* GetLocalHost() const; // vtbl slot 6, networkmanager.cpp:401
	virtual TNetworkedSystem* GetServerSystem() const; // vtbl slot 7, networkmanager.cpp:406
	virtual int GetServerPlayerID() const; // vtbl slot 8, networkmanager.cpp:411
	virtual TNetworkedSystem* GetNetworkedSystem(int playerId, int stateFlags) const; // vtbl slot 9, networkmanager.cpp:340
	virtual int GetNetworkedSystemCount(int stateFlags) const; // vtbl slot 10, networkmanager.cpp:349
	virtual TNetworkedSystem* GetNetworkedSystemAtIndex(int index, int stateFlags) const; // vtbl slot 11, networkmanager.cpp:353
	virtual int GetLocalHostPlayerID() const; // vtbl slot 12, networkmanager.cpp:416
	virtual void OnInvalidPacket(int playerId); // vtbl slot 13, networkmanager.cpp:526
	virtual void OnDataUnderflow(int playerId); // vtbl slot 14, networkmanager.cpp:532
	virtual void OnDataOverflow(int playerId); // vtbl slot 15, networkmanager.cpp:536
protected:
	void Init(); // networkmanager.cpp:129
	virtual TNetworkedSystem* AllocateNetworkedSystem(int playerId); // vtbl slot 16, networkmanager.cpp:364
	virtual void DeallocateNetworkedSystem(TNetworkedSystem* system); // vtbl slot 17, networkmanager.cpp:373
	virtual TNetworkedSystem* AddNetworkedSystem(int playerId); // vtbl slot 18, networkmanager.cpp:388
	virtual void RegisterServerHandledRPCs(); // vtbl slot 19, networkmanager.cpp:153
	virtual void RegisterClientHandledRPCs(); // vtbl slot 20, networkmanager.cpp:158
	virtual void RegisterSharedRPCs(); // vtbl slot 21, networkmanager.cpp:164
	virtual void OnUserPacket(unsigned char packetId, int* packet); // vtbl slot 22, networkmanager.cpp:540
	virtual void OnPong(int* packet); // vtbl slot 23, networkmanager.cpp:544
	virtual void OnRSAMismatch(int* packet); // vtbl slot 24, networkmanager.cpp:548
	virtual void OnConnectionBanned(int* packet); // vtbl slot 25, networkmanager.cpp:557
	virtual void OnConnectionRequestAccepted(int* packet); // vtbl slot 26, networkmanager.cpp:566
	virtual void OnConnectionAttemptFailed(int* packet); // vtbl slot 27, networkmanager.cpp:583
	virtual void OnNewIncomingConnection(int* packet); // vtbl slot 28, networkmanager.cpp:590
	virtual void OnNoFreeIncomingConnections(int* packet); // vtbl slot 29, networkmanager.cpp:615
	virtual void OnDisconnectionNotification(int* packet); // vtbl slot 30, networkmanager.cpp:622
	virtual void OnConnectionLost(int* packet); // vtbl slot 31, networkmanager.cpp:637
	virtual void OnReceivedStaticData(int* packet); // vtbl slot 32, networkmanager.cpp:652
	virtual void OnInvalidPassword(int* packet); // vtbl slot 33, networkmanager.cpp:659
	virtual void OnModifedPacket(int* packet); // vtbl slot 34, networkmanager.cpp:668
	virtual void OnRemotePortRefused(int* packet); // vtbl slot 35, networkmanager.cpp:677
	virtual void OnAvertiseSystem(int* packet); // vtbl slot 36, networkmanager.cpp:686
	TArray<TNetworkedSystem *> m_networkedSystems; /* +0x004 */
	int serverPlayerID; /* +0x024 */
	int localHostPlayerID; /* +0x028 */
	bool deletedInvalidLoadObjects; /* +0x02C */
}; // sizeof 0x30

#endif
