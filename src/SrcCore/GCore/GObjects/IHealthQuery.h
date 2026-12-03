#ifndef IHEALTHQUERY_H
#define IHEALTHQUERY_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IHealthQuery : public IEntity /* +0x0 */
{
	INSTANCE_DECLARE(IHealthQuery, IEntity, true) // FUNCTION: SHH 0x108471e0 // FUNCTION: SHH 0x10847210 // FUNCTION: SHH 0x108472a0 // FUNCTION: SHH 0x108472d0 // FUNCTION: SHH 0x108472f0

	IHealthQuery(); // ihealthquery.cpp:48
	virtual bool Init(); // override, ihealthquery.cpp:53
	virtual void Trigger(); // override, ihealthquery.cpp:97
	virtual void Tick(const TGTickParams& params); // override, ihealthquery.cpp:74
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, ihealthquery.cpp:224
	virtual void Prop_Serialize(); // override, ihealthquery.cpp:190
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, ihealthquery.cpp:237

protected:
	bool TestHealth(); // ihealthquery.cpp:116
	void TriggerOnTrue(); // ihealthquery.cpp:174
	void TriggerOnFalse(); // ihealthquery.cpp:182
	void EnableTick(); // ihealthquery.cpp:64
	void DisableTick(); // ihealthquery.cpp:69

private:
	unsigned int m_healthQueryType; /* +0x220 */
	unsigned int m_testAgainstType; /* +0x224 */
	float m_testAgainstNumber; /* +0x228 */
	IInstancePtr<IObject> m_pTarget; /* +0x22C */
	TArray<IInstancePtr<IObject> > m_dTriggerListOnTrue; /* +0x230 */
	TArray<IInstancePtr<IObject> > m_dTriggerListOnFalse; /* +0x250 */
	bool m_bUsePlayerAsTarget; /* +0x270 */
	bool m_bKeepTestingUntilTrue; /* +0x271 */
}; // sizeof 0x280

struct IHealthChange : public IEntity /* +0x0 */
{
	INSTANCE_DECLARE(IHealthChange, IEntity, true) // FUNCTION: SHH 0x108473a0 // FUNCTION: SHH 0x108473d0 // FUNCTION: SHH 0x10847460 // FUNCTION: SHH 0x10847490 // FUNCTION: SHH 0x108474b0

	IHealthChange(); // ihealthquery.cpp:253
	virtual bool Init(); // override, ihealthquery.cpp:258
	virtual void Trigger(); // override, ihealthquery.cpp:269
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, ihealthquery.cpp:324
	virtual void Prop_Serialize(); // override, ihealthquery.cpp:301
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, ihealthquery.cpp:330

	static bool m_sbDontTriggerHealthBar;

protected:
	void ChangeTargetHealth(); // ihealthquery.cpp:275

private:
	unsigned int m_changeType; /* +0x220 */
	float m_changeNumber; /* +0x224 */
	IInstancePtr<IObject> m_pTarget; /* +0x228 */
	bool m_bUsePlayerAsTarget; /* +0x22C */
	bool m_bSilent; /* +0x22D */
}; // sizeof 0x230

struct IToggleCharacterInvincible : public IEntity /* +0x0 */
{
	INSTANCE_DECLARE(IToggleCharacterInvincible, IEntity, true) // FUNCTION: SHH 0x10847500 // FUNCTION: SHH 0x10847530 // FUNCTION: SHH 0x108475c0 // FUNCTION: SHH 0x108475f0 // FUNCTION: SHH 0x10847610

	IToggleCharacterInvincible(); // ihealthquery.cpp:342
	virtual bool Init(); // override, ihealthquery.cpp:347
	virtual void Trigger(); // override, ihealthquery.cpp:358
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, ihealthquery.cpp:405
	virtual void Prop_Serialize(); // override, ihealthquery.cpp:388
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, ihealthquery.cpp:411

protected:
	void ToggleTargetInvincible(); // ihealthquery.cpp:364

private:
	IInstancePtr<IObject> m_pTarget; /* +0x220 */
	bool m_bUsePlayerAsTarget; /* +0x224 */
	bool m_bSetInvincible; /* +0x225 */
}; // sizeof 0x230

#endif
