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
	virtual const char* XML_GetInstName() const { return "CharEventNode"; } // FUNCTION: SHH 0x1071e000
	static const char* XML_GetName();
	TCharEventNode() {}
	virtual void PreCache() {} // FUNCTION: SHH 0x1071e020
	virtual void Init(TCharEventManager* pParent) {} // FUNCTION: SHH 0x1071e030
	virtual void InitInLevel(TCharEventManager* pParent) {} // FUNCTION: SHH 0x1071e040
	virtual void FrameTick(int tick, TCharEventManager* pParent) {} // FUNCTION: SHH 0x1071e050
	virtual void Event_Trigger(TCharEventManager* pParent) {} // FUNCTION: SHH 0x1071e060
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter) {} // FUNCTION: SHH 0x1071e070
	virtual bool InGameSequenceEditorValidateEventData(TInGameSequenceEditorBaseGroup* pDisplay) { return true; } // FUNCTION: SHH 0x1071e080
};

struct TCharEventTree
{
	TCharEventTree(TString name) : m_loadedOnce(false), m_name(name), m_bUpdated(false) {}
	virtual ~TCharEventTree();
	void PreCache();
	void Init(TCharEventManager* pParent);
	void InitInLevel(TCharEventManager* pParent);
	void FrameTick(int tick, TCharEventManager* pParent);
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	TString GetSourceName() const;
	void AddEvent(TCharEventNode* pNode);
	bool SerializeToXML();
	void SetUpdated() { m_bUpdated = true; }
	bool GetUpdated() { return m_bUpdated; }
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
			TPair(const char* key, T value) : m_key(key), m_value(value) {}
			const char* m_key;
			T m_value;
		};
		THashTemplate() : m_pAllocator(0) {}
		THashTemplate(const THashTemplate<T>&);
		~THashTemplate() {}
		void Add(const char* key, T value) { m_pairs.Add(TPair(key, value)); }
		void CreateHash()
		{
			if (m_pairs.IsEmpty())
				return;
			m_table.Clear();
			m_table.m_copyStrings = false;
			m_pAllocator = new THashAllocator<T>(m_pairs.Length());
			m_table.m_pAllocator = m_pAllocator;
			m_table.m_bDeleteAllocator = true;
			for (int i = 0; i < m_pairs.Length(); ++i)
				m_table.Insert(m_pairs[i].m_key, m_pairs[i].m_value);
			m_pairs.Reset();
		}
		const THashString<T,101>& GetHash() const { return m_table; }
		TArray<TPair> m_pairs;
		THashAllocator<T>* m_pAllocator;
		THashString<T,101> m_table;
	};
	friend struct TInGameCreateLoadEventGroup; friend struct TInGameCreateTickEventGroup;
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
	ICharacter* GetCharacter() const { return m_pParent; }
	GSound* GetSound(const char* name) const;
	TFXHandle* GetFX(const char* refID) const;
	~TCharEventManager();
private: friend struct TInGameSoundListGroup; friend struct TInGameSequenceEditor;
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

struct TCharEventController
{
	TCharEventNode* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TXMLPropertyArchiveHandler;

struct TCharEventTreeSerializer
{
	friend struct TCharEventManager; friend struct TInGameSequenceEditor;

private:
	static TCharEventTree* Lock(const TFileName& resource);
	static void CreatePropHandler();
	static TXMLPropertyArchiveHandler* m_pPropHandler;
	static TArray<TCharEventTree*> m_treeCache;
	static bool SerializeTreesToXML();
	static void GetFileNameList(TArray<TString>& dFileNames);
	static bool SerializeTreeToXML(const TString& fileName);

public:
	static void OnMapUnload();
};

#endif
