#ifndef NETWORKEDSYSTEM_H
#define NETWORKEDSYSTEM_H

struct TBitStream;
struct TNetworkedSystem
{
	TNetworkedSystem(); // networkedsystem.cpp:17
	~TNetworkedSystem(); // networkedsystem.cpp:23
	virtual void OnAllocation(); // vtbl slot 0, networkedsystem.cpp:29
	virtual void OnConnectionRequestAccepted(); // vtbl slot 1, networkedsystem.cpp:33
	virtual void OnNewIncomingConnection(); // vtbl slot 2, networkedsystem.cpp:37
	virtual void OnDisconnectionNotification(); // vtbl slot 3, networkedsystem.cpp:41
	virtual void OnConnectionLost(); // vtbl slot 4, networkedsystem.cpp:45
	virtual void FrameUpdate(float elapsed); // vtbl slot 5, networkedsystem.cpp:54
	int GetPlayerID() const; // networkedsystem.cpp:49
	void NetSerialize(TBitStream* bitStream); // networkedsystem.cpp:58
	bool NetDeserialize(TBitStream* bitStream); // networkedsystem.cpp:62
protected:
	friend struct TNetworkManager;
	int m_playerId; /* +0x004 */
}; // sizeof 0x8

#endif
