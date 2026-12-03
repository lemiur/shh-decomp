#ifndef IPARTNERMANAGER_H
#define IPARTNERMANAGER_H

#include "IEntity.h"
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"

struct TScriptDef;
struct IPartnerCheckpoint;
struct IObject;
struct TPartnerCheckpointInfo {
	friend struct IPartnerManager;
	TPartnerCheckpointInfo(); // ipartnermanager.cpp:31
	~TPartnerCheckpointInfo(); // ipartnermanager.cpp:35
	void Prop_Serialize(TScriptDef* pScriptDef); // ipartnermanager.cpp:39
	bool Init(); // ipartnermanager.cpp:66
protected:
	IPartnerCheckpoint* GetCheckpoint() const; // ipartnermanager.h:43
	bool IsInCheckpoint(IObject* pObject); // ipartnermanager.cpp:44
	IInstancePtr<IPartnerCheckpoint> m_pCheckpoint; /* +0x000 */
}; // sizeof 0x4

struct IPartnerManager : public IEntity
{
	INSTANCE_DECLARE(IPartnerManager, IEntity, true) // FUNCTION: SHH 0x106cd8f0 // FUNCTION: SHH 0x106cd920 // FUNCTION: SHH 0x106cd9b0 // FUNCTION: SHH 0x106cd9e0 // FUNCTION: SHH 0x106cda00
	typedef int TCheckpointIndex;
	IPartnerManager();
	virtual ~IPartnerManager();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
protected:
	void TickCheckpoints();
	void UpdateLeaderCheckpointIndex();
	void UpdateFollowerCheckpointIndex(int idxCheckpoint);
	void AssignLeader(ICharacter* pLeader);
	void ClearLeaderForFollowers();
	bool IsPartnerTaskObject(unsigned int hObject);
public:
	const IInstancePtr<ICharacter>& GetLeader() const { return m_pLeader; }
	const TArray<IInstancePtr<ICharacter> >& GetFollowers() const { return m_dFollowers; }
protected:
	IInstancePtr<ICharacter> m_pLeader; /* +0x210 */
	TArray<IInstancePtr<ICharacter> > m_dFollowers; /* +0x214 */
	int m_idxLeaderCurrent; /* +0x234 */
	int m_idxLeaderPrevious; /* +0x238 */
	int m_idxFollowersCurrent; /* +0x23C */
	TArray<TPartnerCheckpointInfo> m_dCheckpoints; /* +0x240 */
	bool m_bEnabled; /* +0x260 */
	float m_fUpdateRate; /* +0x264 */
	float m_fNextFollowerUpdateTime; /* +0x268 */
public:
	static TArray<IPartnerManager *> s_dPartnerManagers;
};

#endif
