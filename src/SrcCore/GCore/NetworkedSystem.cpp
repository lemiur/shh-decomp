#include "NetworkedSystem.h"
#include <exception>













TNetworkedSystem::TNetworkedSystem() // FUNCTION: SHH 0x10251a70
{

	m_playerId = 0;

}
TNetworkedSystem::~TNetworkedSystem() // FUNCTION: SHH 0x10251aa0
{


}

void TNetworkedSystem::OnAllocation() // FUNCTION: SHH 0x10251ac0
{
}

void TNetworkedSystem::OnConnectionRequestAccepted() // FUNCTION: SHH 0x10251ad0
{
}

void TNetworkedSystem::OnNewIncomingConnection() // FUNCTION: SHH 0x10251ae0
{
}

void TNetworkedSystem::OnDisconnectionNotification() // FUNCTION: SHH 0x10251af0
{
}

void TNetworkedSystem::OnConnectionLost() // FUNCTION: SHH 0x10251b00
{
}

int TNetworkedSystem::GetPlayerID() const // FUNCTION: SHH 0x10251b10
{
	return m_playerId;
}

void TNetworkedSystem::FrameUpdate(float elapsed) // FUNCTION: SHH 0x10251b30
{
}

void TNetworkedSystem::NetSerialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b40
{
}

bool TNetworkedSystem::NetDeserialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b50
{
	return false;
}
