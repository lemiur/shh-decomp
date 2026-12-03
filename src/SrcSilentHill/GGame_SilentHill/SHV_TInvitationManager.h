#ifndef SHV_TINVITATIONMANAGER_H
#define SHV_TINVITATIONMANAGER_H

#include "StdIDString.hpp"
#include "StdStack.h"

struct TInvitation {
	TIDString msg; /* +0x000 */
	float disptime; /* +0x00C */
	float starttime; /* +0x010 */
	TInvitation();
	TInvitation(const TInvitation& copyfrom);
}; // sizeof 0x14

struct TInvitationManager {
	TInvitationManager();
	~TInvitationManager();
	void Push(TIDString, float);
	void Pop();
private:
	TStack<TInvitation> m_msgStack; /* +0x000 */
	void RemoveAll();
	void RemoveTopItemFromDisplay();
	void DisplayTopItem();
	bool PushingTheSameTIDTwice(TIDString);
	void RemoveExpiredItems();
}; // sizeof 0x24

#endif
