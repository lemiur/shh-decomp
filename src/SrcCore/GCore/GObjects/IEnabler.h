#ifndef IENABLER_H
#define IENABLER_H

#include "IEntity.h"

struct TArchive;
struct TVector;
struct IObject;
struct IEnabler : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IEnabler, IEntity, true) // FUNCTION: SHH 0x104d92d0 // FUNCTION: SHH 0x104d9300 // FUNCTION: SHH 0x104d9390 // FUNCTION: SHH 0x104d93c0 // FUNCTION: SHH 0x104d93e0
	IEnabler(); // ienabler.cpp:11
	virtual void Prop_Serialize(); // override, ienabler.cpp:22
	virtual bool SerializePersistentData(TArchive& aArchive); // override, ienabler.cpp:30
	virtual bool Init(); // override, ienabler.cpp:16
	virtual void Trigger(); // override, ienabler.cpp:57
	virtual void UnTrigger(); // override, ienabler.cpp:63
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& list, unsigned int mode, TVector& worldOrigin); // override, ienabler.cpp:70
	// PC only (the editor build).
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	void RegisterListener(IObject* listener); // ienabler.cpp:43
	bool IsEnabled() const;
	bool EnabledState() const { return m_enabled; } // ienabler.h:30
private:
	void SetEnabled(bool enabled); // ienabler.cpp:50
	TArray<IInstancePtr<IObject> > m_listeners; /* +0x220 */
	IInstancePtr<IObject> m_triggerObject; /* +0x240 */
	bool m_startEnabled; /* +0x244 */
	bool m_triggerToggles; /* +0x245 */
	bool m_enabled; /* +0x246 */
}; // sizeof 0x250 (X360: 0x240)

#endif
