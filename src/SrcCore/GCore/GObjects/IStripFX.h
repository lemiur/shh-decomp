#ifndef ISTRIPFX_H
#define ISTRIPFX_H

#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Standard/StdMathMatrix.h"

struct TGTickParams;
struct TFXStripTemplate;
struct TFXStripInstance;
struct TVector;

// Member offsets in the comments are PC (X360 + 0x10 from IInstance).
struct IStripFX : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IStripFX, IEntity, false) // FUNCTION: SHH 0x1073bc50 // FUNCTION: SHH 0x1073bc80 // FUNCTION: SHH 0x1073bcb0 // FUNCTION: SHH 0x1073bcd0
	IStripFX(); // istripfx.cpp:23
	virtual ~IStripFX(); // override, istripfx.cpp:38
	virtual void Event_Delete(); // override, istripfx.cpp:45
	virtual void Object_Remove(); // override, istripfx.cpp:53
	virtual void DumpData(); // vtbl slot 149, istripfx.cpp:61
	virtual bool Init(); // override, istripfx.cpp:70
	virtual void Tick(const TGTickParams& params); // override, istripfx.cpp:83
	virtual void RenderSetup(const TGTickParams& params); // override, istripfx.cpp:92
	virtual void Trigger(); // override, istripfx.cpp:101
	virtual void UnTrigger(); // override, istripfx.cpp:108
	static bool PreCache(const char* texturePath, int frames); // istripfx.cpp:115
	static IStripFX* SpawnBegin(TResource<TFXStripTemplate>& pTemplate); // istripfx.cpp:148
	static IStripFX* Spawn(TResource<TFXStripTemplate>& pTemplate); // istripfx.cpp:158
	static IStripFX* SpawnCustom(TResource<TFXStripTemplate>& pTemplate, TFXStripInstance* pInstance); // istripfx.cpp:170
	TResource<TFXStripTemplate>& GetTemplate();
	const TResource<TFXStripTemplate>& GetTemplate() const;
	TFXStripInstance* GetInstance() { return m_pInstance; } // istripfx.h:43
	const TFXStripInstance* GetInstance() const;
	void MoveToNewPositions(const TVector& startPos, const TVector& endPos); // istripfx.cpp:182
protected:
	TMatrix4 m_renderMatrixOverride; /* +0x220 */
	TResource<TFXStripTemplate> m_pTemplate; /* +0x260 */
	TFXStripInstance* m_pInstance; /* +0x264 */
}; // sizeof 0x270 (X360: 0x260)

#endif
