#include "SHV_AISensorNeedlerFleshSack.h"









































TAISensorNeedlerFleshSack::TAISensorNeedlerFleshSack() // FUNCTION: SHH 0x10dfb7b0
{
	m_nFleshSackBoneIndex = -1;
}
TAISensorNeedlerFleshSack::~TAISensorNeedlerFleshSack() // FUNCTION: SHH 0x10dfb7e0
{

}









void TAISensorNeedlerFleshSack::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfb800
{
	Parent::InitSensor(eSensorType, pAI);
	NotifyDatabaseRefreshed();
}









void TAISensorNeedlerFleshSack::NotifyDatabaseRefreshed() // STUB: SHH 0x10dfb830
{
	// Pending the skeleton lookup and sensor custom fields.











}









bool TAISensorNeedlerFleshSack::UpdateSensor() // FUNCTION: SHH 0x10dfb9c0
{
	if (CheckAimingAtFleshSack())
		return true;
	if (CheckAggressionLevel())
		return true;
	return true;











}










bool TAISensorNeedlerFleshSack::CheckAimingAtFleshSack() // STUB: SHH 0x10dfba00
{
	// Pending the bone-space aim and stimulus checks.
	return false;







































































































}










bool TAISensorNeedlerFleshSack::CheckAggressionLevel() // STUB: SHH 0x10dfc120
{
	// Pending aggression timing and memory fact setup.
	return false;




































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfc6e0 ??_ETAISensorNeedlerFleshSack@@UAEPAXI@Z
