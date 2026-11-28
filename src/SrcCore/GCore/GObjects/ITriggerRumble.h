#ifndef ITRIGGERRUMBLE_H
#define ITRIGGERRUMBLE_H

#include "IEntity.h"





struct TGTickParams;
struct ITriggerRumble : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ITriggerRumble, IEntity, true) // FUNCTION: SHH 0x104f5d50 // FUNCTION: SHH 0x104f5d80 // FUNCTION: SHH 0x104f5e10 // FUNCTION: SHH 0x104f5e40 // FUNCTION: SHH 0x104f5e60
	ITriggerRumble(); // itriggerrumble.cpp:12
	virtual void Prop_Serialize(); // override, itriggerrumble.cpp:59
	virtual void Trigger(); // override, itriggerrumble.cpp:50
	virtual bool Init(); // override, itriggerrumble.cpp:23
	virtual float GetRange() { return m_range; } // FUNCTION: SHH 0x104f5e70
	virtual void Tick(const TGTickParams& params); // override, itriggerrumble.cpp:38
private:
	float m_time; /* +0x220 */
	TString m_name; /* +0x224 */
	float m_fadeUpTime; /* +0x228 */
	float m_fadeDownTime; /* +0x22C */
	float m_range; /* +0x230 */
	IInstancePtr<IObject> m_pRumbleSource; /* +0x234 */
	int m_nRumbleSourceID; /* +0x238 */
}; // sizeof 0x240 (X360: 0x230)

#endif
