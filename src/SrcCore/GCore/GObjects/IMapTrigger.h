#ifndef IMAPTRIGGER_H
#define IMAPTRIGGER_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TGTickParams;
struct IMapTrigger : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IMapTrigger, IEntity, true) // FUNCTION: SHH 0x104da620 // FUNCTION: SHH 0x104da650 // FUNCTION: SHH 0x104da6e0 // FUNCTION: SHH 0x104da710 // FUNCTION: SHH 0x104da730
	static bool MapWasCompleted(); // imaptrigger.cpp:69
	static bool MapWasFailed(); // imaptrigger.cpp:73
	static bool SaveInventory(); // imaptrigger.cpp:77
	IMapTrigger(float fadeTime, bool mustComplete, int spawnIndex, TString); // imaptrigger.cpp:52
	IMapTrigger(); // imaptrigger.cpp:37
	virtual ~IMapTrigger(); // override, imaptrigger.cpp:65
	virtual void Prop_Serialize(); // override, imaptrigger.cpp:93
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // imaptrigger.cpp:106
	virtual bool Init(); // override, imaptrigger.cpp:82
	virtual void Tick(const TGTickParams& params); // override, imaptrigger.cpp:188
	virtual void TickFade(float fPercent); // vtbl slot 130, imaptrigger.cpp:169
	virtual void Trigger(); // override, imaptrigger.cpp:118
	virtual void DoMapChange(); // vtbl slot 131, imaptrigger.cpp:213
	const TString& GetTargetMap();
	void SetTargetMap(TString);
	void SetSpawnIndex(int);
	static void ForceSetMapCompleted(bool bCompleted); // imaptrigger.h:46
	float m_fFadeTime; /* +0x210 */
protected: friend struct TConsoleCommandReloadMap; friend struct TConsoleCommandChangeMap;
	float m_fFadeTimeLeft; /* +0x214 */
	bool m_readyToTransition; /* +0x218 */
	float m_fHudAlphaSaved; /* +0x21C */
	TString m_targetMap; /* +0x220 */
	int m_targetSpawn; /* +0x224 */
	bool m_bSaveInventory; /* +0x228 */
	bool m_bObjectivesMustBeDone; /* +0x229 */
	bool m_pauseUntilButtonPress; /* +0x22A */
	static bool s_saveInventory;
	static bool s_mapWasCompleted;
	static bool s_mapWasFailed;
	static bool s_triggered;
}; // sizeof 0x240 (X360: 0x230)

#endif
