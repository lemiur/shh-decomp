#include "FXStripInstance.h"
#include "FXStripTemplate.h"
#include "../material/RndTexture.h"
#include "StdDynArray.hpp"
#include "../Helpers/Rnd3DPrim.h"












































TFXStripInstance::TFXStripInstance(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1100abd0
	: m_persistent(false), m_StripTemplate(pTemplate.m_pResBase), m_active(false), m_cameraFacing(true), m_alphaMul(1.0f),
	  m_timeElapsed(0.0f), m_currentTextureFrame(0), m_segList(InitStripSegments), m_totalSegsCreated(0)
{
}

TFXStripInstance::~TFXStripInstance() // FUNCTION: SHH 0x1100ad40
{
}







bool TFXStripInstance::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x1100adb0 // Recover template reference conversion and initialization frame.
{
	if (!TFXInstance::Init(pTemplate))
		return false;
	SetTemplate(pTemplate);
	Reset();
	m_StripTemplate->PreCache();
	return true;
}










bool TFXStripInstance::IsActive() const // FUNCTION: SHH 0x1100ae10
{
	return m_active || GetState() == FXACTIVE || m_aNextState == FXACTIVATE;
}







bool TFXStripInstance::SetTemplate(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x1100ae60
{
	m_StripTemplate.m_pResBase = pTemplate.m_pResBase;
	TFXModMapper::SetModNormalizedAge(0.0f);
	m_StripTemplate->m_stripColor.GetColorAt(0.0f, m_stripColor);
	m_stripColor.a = m_StripTemplate->m_stripAlpha.Result();
	m_persistent = m_StripTemplate->m_persistent;
	return TFXInstance::SetTemplate(pTemplate);
}





void TFXStripInstance::Reset() // FUNCTION: SHH 0x1100af30
{
	TFXInstance::Reset(TMatrix4(false));
	m_timeElapsed = 0.0f;
	m_totalSegsCreated = 0;
	while (!m_segList.IsEmpty())
		m_segList.Pop();
}









int TFXStripInstance::Tick(float elapsed, const TMatrix4& tmParent) // FUNCTION: SHH 0x1100afc0 // Recover the tick's branch temporaries and template access frame.
{
	int result = TFXInstance::Tick(elapsed, tmParent);
	unsigned char state = UpdateState(elapsed);
	if (IsActive())
	{
		m_timeElapsed += elapsed;
		if (m_StripTemplate->m_lifetime == 0.0)
			m_normalzedAge = 0.0f;
		else
			m_normalzedAge = m_timeElapsed / m_StripTemplate->m_lifetime;
		TFXModMapper::SetModNormalizedAge(m_normalzedAge);
		TickTextureFrame(elapsed);
		TickInterpolators(elapsed);
		UpdateStrip(elapsed);
	}
	if ((m_timeElapsed >= m_StripTemplate->m_lifetime && m_StripTemplate->m_lifetime != 0.0) || CheckDeletion())
	{
		m_active = false;
		TFXInstance::ChangeState(FXDEACTIVATE, 0.0f);
	}
	return result;
}

















void TFXStripInstance::TickTextureFrame(float elapsed) // STUB: SHH 0x1100b180 // Recover texture frame indexing and wraparound.
{
	m_texFrameElapsed += elapsed;
	if (m_texFrameElapsed >= m_StripTemplate->m_texFrameTime.Result())
	{
		m_texFrameElapsed = 0.0f;
		// The PC build resets the elapsed time and queries the texture count.
		m_StripTemplate->m_textures.Length();
	}
}








void TFXStripInstance::TickInterpolators(float elapsed) // FUNCTION: SHH 0x1100b250
{
	if (m_fadeInSlider.IsActive())
	{
		m_fadeInSlider.Tick(elapsed);
		m_alphaMul = 1.0f - m_fadeInSlider.GetInterpolant();
	}
	if (m_fadeOutSlider.IsActive())
	{
		m_fadeOutSlider.Tick(elapsed);
		m_alphaMul = m_fadeOutSlider.GetInterpolant();
	}
	if (m_colorShifter.IsActive())
	{
		m_colorShifter.Tick(elapsed);
		m_stripColor = m_colorShifter.GetCurrent();
	}
}



int TFXStripInstance::Render(const TMatrix4& cameraPos, const TMatrix4& objectPos, float fade) // FUNCTION: SHH 0x1100b370
{
	if (IsActive())
		RenderStrip(cameraPos.rl);
	return 1;
}






void TFXStripInstance::Trigger() // FUNCTION: SHH 0x1100b3b0
{
	Reset();
	TFXInstance::ChangeState(FXACTIVATE, 0.0f);
	m_active = true;
	m_timeElapsed = 0.0f;
	TFXModMapper::SetModNormalizedAge(0.0f);
	m_fadeInSlider = TFXStripInterpolator<float>(0.0f, 1.0f, m_StripTemplate->m_fadeInTime.Result());
}






void TFXStripInstance::UnTrigger() // FUNCTION: SHH 0x1100b4e0
{
	if (m_StripTemplate->m_fadeOutTime.Result() > 0.0)
		m_fadeOutSlider = TFXStripInterpolator<float>(0.0f, 1.0f, m_StripTemplate->m_fadeOutTime.Result());
	else
	{
		TFXInstance::ChangeState(FXDEACTIVATE, 0.0f);
		m_active = false;
	}
}





// STUB: SHH 0x1100b630 // Recover segment expiration and deforming the active strip.



























void TFXStripInstance::PushNewSegment(const TFXStripSegment& seg) // STUB: SHH 0x1100b950 // Recover the circular push helper's inline frame.
{
	m_segList.Push(seg);
	++m_totalSegsCreated;
}



bool TFXStripInstance::CheckDeletion() // FUNCTION: SHH 0x1100b990
{
	if (m_persistent)
		return false;
	return m_segList.GetSize() <= 0 && m_totalSegsCreated > 0;
}






void TFXStripInstance::InsertDegenerate(const TVector& start, const TVector& end) // STUB: SHH 0x1100b9e0 // Recover the degenerate segment constructor and vector assignments.
{
	TFXStripSegment degSeg;
	degSeg.m_color = TRGBA(0.0f, 0.0f, 0.0f, 0.0f);
	degSeg.m_width = 0.0f;
	degSeg.m_lifetime = m_StripTemplate->m_segLifetime;
	degSeg.m_tip = degSeg.m_base = start;
	PushNewSegment(degSeg);
	degSeg.m_tip = degSeg.m_base = end;
	PushNewSegment(degSeg);
}







void TFXStripInstance::ShiftColor(const TRGBA& targetColor, float time) // FUNCTION: SHH 0x1100baf0
{
	if (time > 0.0)
		m_colorShifter = TFXStripInterpolator<TRGBA>(m_stripColor, targetColor, time);
	else
		m_stripColor = targetColor;
}







TResource<TRndTexture> TFXStripInstance::GetCurrentTexture() const // FUNCTION: SHH 0x1100ce40 // Recover template resource dereference and return-value lifetimes.
{
	TResource<TRndTexture> texture;
	if (!m_StripTemplate->m_textures.IsEmpty())
		texture = m_StripTemplate->m_textures[m_currentTextureFrame];
	return texture;
}







inline float L_CalcAlphaFade(const TFXStripSegment& firstSeg, const TFXStripSegment& thisSeg, const TVector& dir, float len, float fadeInRatio, float fadeOutRatio) // STUB: SHH 0x1100d9a0 // The inline alpha helper is not emitted until its geometry caller is recovered.
{
	float alpha = 1.0f;
	float ratio = MMin(MMax((dir ^ (thisSeg.m_tip - firstSeg.m_tip)) / len, 0.0f), 1.0f);
	if (ratio < fadeInRatio)
		alpha = MMin(MMax(ratio / fadeInRatio, 0.0f), 1.0f);
	else if (ratio > 1.0 - fadeOutRatio)
		alpha = (1.0 - ratio) / fadeOutRatio;
	return alpha;
}









// STUB: SHH 0x1100cef0 // Recover vertex stream writes and joint projection.







































































// STUB: SHH 0x1100dba0 // Recover segment build-data ownership and vertex emission.

























// STUB: SHH 0x1100bb60 // Recover strip geometry submission and material state.





















































void TFXStripInstance::RenderStripDebug() // FUNCTION: SHH 0x1100c240
{
	TString lifetime;
	TMatrix4 pos(true);
	TFXStripSegment endSeg;

	for (TCircularArray<TFXStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{

		pos.rl = it->m_base;

		TRnd3DPrim::Sphere(pos, 2.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 8, 8, true, false, -1);
		pos.rl = it->m_tip;

		TRnd3DPrim::Sphere(pos, 2.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), 8, 8, true, false, -1);
		lifetime.Set("%0.2f", it->m_lifetime); // R36: the original formats this string and never displays it.
	}








	if (GetEndFrameSegment(endSeg))
	{
		pos.rl = endSeg.m_base;
		TRnd3DPrim::Sphere(pos, 2.0f, TRGBA(1.0f, 0.5f, 1.0f, 0.5f), 8, 8, true, false, -1);

		pos.rl = endSeg.m_tip;
		TRnd3DPrim::Sphere(pos, 2.0f, TRGBA(1.0f, 0.5f, 0.5f, 1.0f), 8, 8, true, false, -1);
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1100ce00 ??_ETFXStripInstance@@UAEPAXI@Z
// FUNCTION: SHH 0x1100cd80 ?GetTypeInfo@TFXStripInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1100cdb0 ?GetParentTypeInfo@TFXStripInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1100cde0 ?GetTypeName@TFXStripInstance@@UAEPBDXZ
// FUNCTION: SHH 0x1100dd20 ??C?$TResource@UTFXStripTemplate@@@@QBEPBUTFXStripTemplate@@XZ // Recover the const resource dereference and its assertion site.
// FUNCTION: SHH 0x1100ddd0 ?Tick@?$TFXStripInterpolator@M@@QAEXM@Z
// FUNCTION: SHH 0x1100de50 ?GetInterpolant@?$TFXStripInterpolator@M@@QBEMXZ
// FUNCTION: SHH 0x1100df00 ??0?$TFXStripInterpolator@UTRGBA@@@@QAE@ABUTRGBA@@0M@Z
// FUNCTION: SHH 0x1100dff0 ?Tick@?$TFXStripInterpolator@UTRGBA@@@@QAEXM@Z
// FUNCTION: SHH 0x1100e070 ?GetCurrent@?$TFXStripInterpolator@UTRGBA@@@@QBE?AUTRGBA@@XZ
// STUB: SHH 0x1100e100 ?GetNext@iterator@?$TCircularArray@UTFXStripSegment@@@@QBE?AU12@XZ // The iterator method is not emitted until a geometry caller is recovered.
// FUNCTION: SHH 0x1100e170 ?GetInterpolant@?$TFXStripInterpolator@UTRGBA@@@@QBEMXZ
// FUNCTION: SHH 0x1100e220 ??0?$TCircularArray@UTFXStripSegment@@@@QAE@I@Z
// STUB: SHH 0x1100e330 ?Push@?$TCircularArray@UTFXStripSegment@@@@QAE_NABUTFXStripSegment@@@Z // Recover the circular buffer's inline space check and element copy.
// FUNCTION: SHH 0x1100e420 ?At@?$TArray@U?$TResource@UTRndTexture@@@@@@QBEABU?$TResource@UTRndTexture@@@@H@Z
// FUNCTION: SHH 0x1100e510 ?Expand@?$TCircularArray@UTFXStripSegment@@@@QAEXH@Z // Recover circular array capacity rounding and wrapped data migration.
// FUNCTION: SHH 0x1100e6a0 ??1?$TCircularArray@UTFXStripSegment@@@@QAE@XZ
// FUNCTION: SHH 0x1100e6d0 ?Copy@?$TCircularArray@UTFXStripSegment@@@@QAEXABU1@@Z
