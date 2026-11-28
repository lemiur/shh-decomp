#ifndef ILETTERBOX_H
#define ILETTERBOX_H

#include "IEntity.h"

enum LETTERBOX_STATE
{
	LETTERBOX_OPEN = 0,
	LETTERBOX_CLOSING = 1,
	LETTERBOX_CLOSED = 2,
	LETTERBOX_OPENING = 3
};

struct ILetterBox : public IEntity
{





	INSTANCE_DECLARE(ILetterBox, IEntity, false) // FUNCTION: SHH 0x104b0c30 // FUNCTION: SHH 0x104b0c60 // FUNCTION: SHH 0x104b0cf0 // FUNCTION: SHH 0x104b0d20 // FUNCTION: SHH 0x104b0d40
	ILetterBox(); // iletterbox.cpp:12
	virtual void Tick(const TGTickParams& params); // iletterbox.cpp:122
	LETTERBOX_STATE GetState() const;
	bool IsFullyOpen() const;
	bool IsFullyClosed() const;
	bool IsClosed() const; // iletterbox.cpp:185
	float GetBoxSize() const;
	void InstantOpen(); // iletterbox.cpp:114
	virtual void CleanupSingleton(); // iletterbox.cpp:23
	void Activate(bool bActivate, float fTween, float fSize); // iletterbox.cpp:28
protected:
	float m_fBoxSize; /* +0x220 */
	float m_fPercentClosed; /* +0x224 */
	LETTERBOX_STATE m_nState; /* +0x228 */
	float m_fTotalTweenTime; /* +0x22C */
	float m_fTweenTimeLeft; /* +0x230 */
}; // sizeof 0x240 (X360: 0x230)

#endif
