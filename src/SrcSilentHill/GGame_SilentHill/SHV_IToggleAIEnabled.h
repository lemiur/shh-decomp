#ifndef SHV_ITOGGLEAIENABLED_H
#define SHV_ITOGGLEAIENABLED_H

#include "IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TArchive;
template <class T> struct IInstancePtr;
struct ICharacter;
struct IToggleAIEnabled : public IEntity
{
	INSTANCE_DECLARE(IToggleAIEnabled, IEntity, true) // FUNCTION: SHH 0x10e35090 // FUNCTION: SHH 0x10e350c0 // FUNCTION: SHH 0x10e35150 // FUNCTION: SHH 0x10e35180 // FUNCTION: SHH 0x10e351a0
	IToggleAIEnabled(); // shv_itoggleaienabled.cpp:17
	virtual void Prop_Serialize(); // override, shv_itoggleaienabled.cpp:22
	virtual void Trigger(); // override, shv_itoggleaienabled.cpp:35
	virtual void UnTrigger(); // override, shv_itoggleaienabled.cpp:41
	virtual void InitInLevel(); // override, shv_itoggleaienabled.cpp:47
	virtual bool SerializePersistentData(TArchive& aArchive); // override, shv_itoggleaienabled.cpp:89
protected:
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	void Toggle(); // shv_itoggleaienabled.cpp:55
	TArray<IInstancePtr<ICharacter> > m_dCharacters; /* +0x210 */
	bool m_bAllCharacters; /* +0x230 */
	bool m_bAllCharactersLastValue; /* +0x231 */
	bool m_bToggled; /* +0x232 */
}; // sizeof 0x240

#endif
