#include "IObjectReplica.h"
#include <exception>
// The PC build keeps the callbacks but does not transfer replica data.













// Does nothing and returns 0.
int IObjectReplica::SendConstruction(int currentTime, int playerId, RakNet::BitStream* outBitStream, bool* includeTimestamp) // FUNCTION: SHH 0x102519c0
{
	return 0;




}
void IObjectReplica::SendDestruction(RakNet::BitStream* outBitStream, int playerId) // FUNCTION: SHH 0x102519d0
{



}
int IObjectReplica::ReceiveDestruction(RakNet::BitStream* inBitStream, int playerId) // FUNCTION: SHH 0x102519e0
{
	return 0;




}
int IObjectReplica::SendScopeChange(bool inScope, RakNet::BitStream* outBitStream, int currentTime, int playerId) // FUNCTION: SHH 0x102519f0
{
	return 0;




}
int IObjectReplica::ReceiveScopeChange(RakNet::BitStream* inBitStream, int playerId) // FUNCTION: SHH 0x10251a00
{
	return 0;




}
int IObjectReplica::Serialize(bool* sendTimestamp, RakNet::BitStream* outBitStream, int lastSendTime, int* priority, int* reliability, int currentTime, int playerId) // FUNCTION: SHH 0x10251a10
{
	return 0;




}
int IObjectReplica::Deserialize(RakNet::BitStream* inBitStream, int timestamp, int lastDeserializeTime, int playerId) // FUNCTION: SHH 0x10251a20
{
	return 0;




}
bool IObjectReplica::IsNetworkIDAuthority() const // FUNCTION: SHH 0x10251a30
{
	return false;




}
bool IObjectReplica::RequiresSetParent() const // FUNCTION: SHH 0x10251a40
{
	return true;

}
