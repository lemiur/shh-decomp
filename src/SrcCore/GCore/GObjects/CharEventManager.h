#ifndef CHAREVENTMANAGER_H
#define CHAREVENTMANAGER_H

#include "StdRTTI.h"
#include "StdString.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "StdHashString.h"
#include "../ScriptSequenceEditor.h"

struct GSound;
struct TFileName;
struct TFXHandle;
struct ICharacter;
struct TXMLPropertyFormatter;
struct TInGameSequenceEditorBaseGroup;
struct TCharEvent_Sequence;
struct TCharEventManager;
namespace scripting { struct TSequence; }

struct TCharEventNode : public TRTTI
{
	RTTI_DECLARE_NO_ID(TCharEventNode, TRTTI)
	virtual const char* XML_GetInstName() const { return "CharEventNode"; }
	static const char* XML_GetName();
	TCharEventNode();
	virtual void PreCache();
	virtual void Init(TCharEventManager* pParent);
	virtual void InitInLevel(TCharEventManager* pParent);
	virtual void FrameTick(int tick, TCharEventManager* pParent);
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);
	virtual bool InGameSequenceEditorValidateEventData(TInGameSequenceEditorBaseGroup* pDisplay);
};

struct TCharEventTree
{
	TCharEventTree(TString);
	virtual ~TCharEventTree();
	void PreCache();
	void Init(TCharEventManager* pParent);
	void InitInLevel(TCharEventManager* pParent);
	void FrameTick(int tick, TCharEventManager* pParent);
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	TString GetSourceName() const;
	void AddEvent(TCharEventNode* pNode);
	bool SerializeToXML();
	void SetUpdated();
	bool GetUpdated();
	bool m_loadedOnce;
	TString m_name;
	TArray<TCharEventNode *> m_events;
	bool m_bUpdated;
};

struct TCharEventManager
{
	template <class T>
	struct THashTemplate
	{
		struct TPair
		{
			TPair(const char* key, T value);
			const char* m_key;
			T m_value;
		};
		THashTemplate();
		THashTemplate(const THashTemplate<T>&);
		~THashTemplate();
		void Add(const char* key, T value);
		void CreateHash();
		const THashString<T,101>& GetHash() const;
		TArray<TPair> m_pairs;
		THashAllocator<T>* m_pAllocator;
		THashString<T,101> m_table;
	};

	static void OnMapUnload();
	void InitInLevel();
	void ExecuteFrame(int frame, const int slot);
	static void PreCache(const TFileName& resource);
	static TCharEventManager* Create(const TFileName& resource, ICharacter* pParent);
	void EnterSequence(const scripting::TSequence* pSequence, int slot);
	void EnterSequence(const char* strSequence, const char* strAnimation, int slot);
	void ExitSequence(int slot);
	void AddSound(GSound* pSound);
	void AddFX(const char* refID, TFXHandle* pFX);
	void AddSequenceLink(const char* seqName, TCharEvent_Sequence* pSeqEvent);
	void AddAnimLink(const char* animName, TCharEvent_Sequence* pAnimEvent);
	ICharacter* GetCharacter() const;
	GSound* GetSound(const char* name) const;
	TFXHandle* GetFX(const char* refID) const;
	~TCharEventManager();
private:
	TCharEventManager(TCharEventTree* pEventTree, ICharacter* pParent);
	float m_elapsed;
	int m_lastTick[33];
	ICharacter* m_pParent;
	TCharEventTree* m_pEventTree;
	void AddEventToEventTree(TCharEventNode* pNode);
	void ReCreateSequenceHashTable();
	void ReCreateSoundHashTable();
	void GetLoadedSoundInfo(TArray<TLoadedSoundInfo>& dLoadedSoundInfo);
	TCharEvent_Sequence* m_pCurrentSeqEvent[33];
	TCharEvent_Sequence* m_pCurrentAnimEvent[33];
	typedef TCharEventManager::THashTemplate<GSound *> TSoundSetHashTemplate;
	TCharEventManager::THashTemplate<TCharEvent_Sequence *> m_sequenceTable;
	TCharEventManager::THashTemplate<TCharEvent_Sequence *> m_animTable;
	TCharEventManager::THashTemplate<GSound *> m_soundByNameTable;
	TCharEventManager::THashTemplate<TFXHandle *> m_fxTable;
	typedef TArray<TCharEventManager::THashTemplate<GSound *>::TPair> TSoundSetTable;
	typedef THash<TArray<TCharEventManager::THashTemplate<GSound *>::TPair> *> TSoundSetLoadCache;
	static THash<TArray<TCharEventManager::THashTemplate<GSound *>::TPair> *>* s_pCachedSoundByNameEvents;
	void LoadResources(TCharEventTree* pTree);
};

#endif
