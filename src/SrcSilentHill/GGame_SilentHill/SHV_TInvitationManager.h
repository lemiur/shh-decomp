#ifndef SHV_TINVITATIONMANAGER_H
#define SHV_TINVITATIONMANAGER_H
#include <exception>
#include "StdIDString.hpp"
#include "StdStack.h"

struct TInvitation {
	TIDString msg; /* +0x000 */
	float disptime; /* +0x00C */
	float starttime; /* +0x010 */
	TInvitation() : disptime(0.0f), starttime(0.0f) {}
	TInvitation(const TInvitation& copyfrom) { msg = copyfrom.msg; disptime = copyfrom.disptime; starttime = copyfrom.starttime; }
}; // sizeof 0x14

struct TInvitationManager {
	TInvitationManager();
	~TInvitationManager();
	void Push(TIDString, float);
	void Pop();
	void RemoveAll();
private:
	TStack<TInvitation> m_msgStack; /* +0x000 */
	void RemoveTopItemFromDisplay();
	void DisplayTopItem();
	bool PushingTheSameTIDTwice(TIDString);
	void RemoveExpiredItems();
}; // sizeof 0x24

#endif
