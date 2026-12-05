#ifndef CINEVENTMANAGER_H
#define CINEVENTMANAGER_H

#include "StdDynArray.h"
#include "StdRTTI.h"

struct IStreamedCinematicManager;
struct TFileName;
struct TXMLPropertyFormatter;

struct TCinEventNode : public TRTTI
{
	RTTI_DECLARE_NO_ID(TCinEventNode, TRTTI)
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	static const char* XML_GetName() { return "CinEventNode"; }

	TCinEventNode();
	virtual void PreCache(IStreamedCinematicManager* pCine) {}
	virtual void Init(IStreamedCinematicManager* pCine) {}
	virtual void InitInLevel(IStreamedCinematicManager* pCine) {}
	virtual void FrameTick(int tick, IStreamedCinematicManager* pCine) {}
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine) {}
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

	bool m_TriggerAtExit;
};

struct TCinEventTree
{
	void PreCache(IStreamedCinematicManager* pCine);
	void Init(IStreamedCinematicManager* pCine);
	void InitInLevel(IStreamedCinematicManager* pCine);
	void FrameTick(int tick, IStreamedCinematicManager* pCine);
	void Event_StartPlaying(IStreamedCinematicManager* pCine);
	void Event_StopPlaying(IStreamedCinematicManager* pCine);
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	virtual ~TCinEventTree();
	TCinEventTree() {}

private:
	TArray<TCinEventNode*> m_events;
};

struct TCinEventManager
{
	void Init();
	void InitInLevel();
	void Event_StartPlaying();
	void Event_StopPlaying();
	void Tick(float elapsed);
	static TCinEventManager* Create(const TFileName& resource, IStreamedCinematicManager* pParent);
	void OnLoopBackToBeginning();
	~TCinEventManager();

private:
	TCinEventManager(TCinEventTree* pEventTree, IStreamedCinematicManager* pParent);
	float m_elapsed;
	int m_lastTick;
	TCinEventTree* m_pEventTree;
	IStreamedCinematicManager* m_pParent;
};

struct TCinEventTreeSerializer
{
private: friend struct TCinEventManager;
	static TCinEventTree* Lock(const TFileName& resource);
	static void Destroy(TCinEventTree*);
	static void CreatePropHandler();
};

#endif
