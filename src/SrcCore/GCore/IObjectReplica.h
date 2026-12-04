#ifndef IOBJECTREPLICA_H
#define IOBJECTREPLICA_H

// The platform's replica interface has no state in this build.
class Replica
{
public:
	int GetNetworkID();
	void SetParent(void*);
};

namespace RakNet { class BitStream; }

struct IObjectReplica : public Replica
{
	int SendConstruction(int currentTime, int playerId, RakNet::BitStream* outBitStream, bool* includeTimestamp);
	void SendDestruction(RakNet::BitStream* outBitStream, int playerId);
	int ReceiveDestruction(RakNet::BitStream* inBitStream, int playerId);
	int SendScopeChange(bool inScope, RakNet::BitStream* outBitStream, int currentTime, int playerId);
	int ReceiveScopeChange(RakNet::BitStream* inBitStream, int playerId);
	int Serialize(bool* sendTimestamp, RakNet::BitStream* outBitStream, int lastSendTime, int* priority, int* reliability, int currentTime, int playerId);
	int Deserialize(RakNet::BitStream* inBitStream, int timestamp, int lastDeserializeTime, int playerId);
	bool IsNetworkIDAuthority() const;
	bool RequiresSetParent() const;
};

#endif
