#include "NetworkedSystem.h"
#include <exception>












// Starts with player ID 0. The network manager sets the real ID right after.
TNetworkedSystem::TNetworkedSystem() // FUNCTION: SHH 0x10251a70
{

	m_playerId = 0;

}
TNetworkedSystem::~TNetworkedSystem() // FUNCTION: SHH 0x10251aa0
{


}
// Does nothing. The network manager calls it once the player ID is set.
void TNetworkedSystem::OnAllocation() // FUNCTION: SHH 0x10251ac0
{
}
// Does nothing when the server accepts this system's connection.
void TNetworkedSystem::OnConnectionRequestAccepted() // FUNCTION: SHH 0x10251ad0
{
}
// Does nothing when this system connects.
void TNetworkedSystem::OnNewIncomingConnection() // FUNCTION: SHH 0x10251ae0
{
}
// Does nothing when this system disconnects properly.
void TNetworkedSystem::OnDisconnectionNotification() // FUNCTION: SHH 0x10251af0
{
}
// Does nothing when the connection to this system breaks off.
void TNetworkedSystem::OnConnectionLost() // FUNCTION: SHH 0x10251b00
{
}
// Returns the ID of the player that this system belongs to.
int TNetworkedSystem::GetPlayerID() const // FUNCTION: SHH 0x10251b10
{
	return m_playerId;
}
// Does nothing: a networked system has no work to do per frame.
void TNetworkedSystem::FrameUpdate(float elapsed) // FUNCTION: SHH 0x10251b30
{
}
// Writes nothing to the bit stream.
void TNetworkedSystem::NetSerialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b40
{
}
// Reads nothing from the bit stream and always returns false.
bool TNetworkedSystem::NetDeserialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b50
{
	return false;
}
