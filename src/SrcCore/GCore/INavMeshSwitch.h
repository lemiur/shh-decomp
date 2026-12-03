#ifndef INAVMESHSWITCH_H
#define INAVMESHSWITCH_H

#include "IAIHintRegion.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;

struct INavMeshSwitch : public IAIHintRegion /* +0x0 */
{
	INSTANCE_DECLARE(INavMeshSwitch, IAIHintRegion, true) // FUNCTION: SHH 0x106c66e0 // FUNCTION: SHH 0x106c6710 // FUNCTION: SHH 0x106c67b0 // FUNCTION: SHH 0x106c67e0 // FUNCTION: SHH 0x106c6800

	INavMeshSwitch(); // inavmeshswitch.cpp:44
	virtual void Trigger(); // override, inavmeshswitch.cpp:57
	virtual void UnTrigger(); // override, inavmeshswitch.cpp:70
	virtual void InitInLevel(); // override, inavmeshswitch.cpp:84
	virtual void Prop_Serialize(); // override, inavmeshswitch.cpp:169
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, inavmeshswitch.cpp:254
	virtual void SlayEd_Init(); // override, inavmeshswitch.cpp:267
	void CacheNavMeshFlags(); // inavmeshswitch.cpp:282

	struct TNavMeshSwitchEvent
	{
		enum EFlagOp
		{
			OP_Set = 0,
			OP_Unset = 1,
			OP_DoNothing = 2,
		}; // sizeof 0x4

		TNavMeshSwitchEvent(); // inavmeshswitch.cpp:319
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, inavmeshswitch.cpp:332
		bool CacheFlagIndex(const INavMeshSwitch* pParentSwitch, const TArray<TIDString>& dFlags); // inavmeshswitch.cpp:352
		void Refresh(); // inavmeshswitch.cpp:401

		TIDString m_flagName; /* +0x004 */
		unsigned int m_eOpOnTrigger; /* +0x010 */
		unsigned int m_eOpOnUnTrigger; /* +0x014 */
		int m_nFlagIndex; /* +0x018 */
		bool m_bValid; /* +0x01C */
		TArray<TIDString> m_dFlagNames; /* +0x020 */
	}; // sizeof 0x40

protected:
	void ApplySwitchEvents(bool bTriggered); // inavmeshswitch.cpp:189
	TArray<TNMFaceLocater> m_dContainedFaces; /* +0x3B0 */
	static TArray<TIDString> s_dFlagNames;

	TArray<INavMeshSwitch::TNavMeshSwitchEvent> m_dSwitchEvents; /* +0x3D0 */
	bool m_bTriggerOnStartup; /* +0x3F0 */
}; // sizeof 0x400 (when IAIHint is complete)

#endif
