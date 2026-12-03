#ifndef ICINEMATICSPLAYER_H
#define ICINEMATICSPLAYER_H

#include "IEntity.h"
#include "AnimPreview.h"

struct TSequenceUsageTracker;
struct ICharacter;

struct ICinematicsPlayer : public IEntity
{
	INSTANCE_DECLARE(ICinematicsPlayer, IEntity, true)
	ICinematicsPlayer();
	virtual ~ICinematicsPlayer();
	virtual bool Init();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual void Tick(const TGTickParams& params);
	virtual void Cine_Tick(float fElapsed);
	virtual bool Cine_IsPlaying();
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual void Prop_Serialize();
	virtual TAnimPreview* GetAnimPreview() { return &m_animPreview; }
protected:
	ICharacter* m_pPlayer;
	TAnimPreview m_animPreview;
	bool m_applyAutoMinTween;
	bool m_saveMinTween;
};

#endif
