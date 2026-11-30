#ifndef IPARTNERMANAGER_H
#define IPARTNERMANAGER_H

#include "IInstancePtr.hpp"

struct TScriptDef;
struct IPartnerCheckpoint;
struct IObject;
struct TPartnerCheckpointInfo {
	TPartnerCheckpointInfo(); // ipartnermanager.cpp:31
	~TPartnerCheckpointInfo(); // ipartnermanager.cpp:35
	void Prop_Serialize(TScriptDef* pScriptDef); // ipartnermanager.cpp:39
	bool Init(); // ipartnermanager.cpp:66
protected:
	IPartnerCheckpoint* GetCheckpoint() const; // ipartnermanager.h:43
	bool IsInCheckpoint(IObject* pObject); // ipartnermanager.cpp:44
	IInstancePtr<IPartnerCheckpoint> m_pCheckpoint; /* +0x000 */
}; // sizeof 0x4

#endif
