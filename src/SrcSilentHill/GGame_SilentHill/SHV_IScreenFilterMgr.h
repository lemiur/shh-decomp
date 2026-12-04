#ifndef SHV_ISCREENFILTERMGR_H
#define SHV_ISCREENFILTERMGR_H

#include "IObject.h"
#include "StdColor.h"


struct IScreenFilterMgr : public IObject
{
	INSTANCE_DECLARE(IScreenFilterMgr, IObject, false) // FUNCTION: SHH 0x10edfc10 // FUNCTION: SHH 0x10edfc40 // FUNCTION: SHH 0x10edfcc0 // FUNCTION: SHH 0x10edfcf0 // FUNCTION: SHH 0x10edfd10
	IScreenFilterMgr();
	virtual ~IScreenFilterMgr();
	void SetScreenFilter(const TRGBA& color, float time_overall_including_in_out, float time_fadein, float time_fadeout);
	void StopScreenFilter();
	virtual void RenderSetup(const TGTickParams& params);

private:
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	bool m_bActive;
	float m_timeRemaining;
	float m_timeTotal;
	float m_timeFadein;
	float m_timeFadeout;
	TRGBA m_color_at_start;
	TRGBA m_color_target;
	TRGBA m_color_lastcomputed;
};

#endif
