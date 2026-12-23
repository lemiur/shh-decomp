#include "RenderAPI.h"
#include "FXStripInstance.h"
#include "FXStripTemplate.h"
#include "../material/RndTexture.h"
#include "StdDynArray.hpp"
#include "../Helpers/Rnd3DPrim.h"
#include "Geometry/RndImm.h"
#include "Scene/RndScene.h"
// GLOBAL: SHH 0x11dfd2f0
static TMatrix4 s_mView;








































// Starts untriggered and camera-facing, without segments.
TFXStripInstance::TFXStripInstance(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1100abd0
	: m_persistent(false), m_StripTemplate(pTemplate.m_pResBase), m_active(false), m_cameraFacing(true), m_alphaMul(1.0f),
	  m_timeElapsed(0.0f), m_currentTextureFrame(0), m_segList(InitStripSegments), m_totalSegsCreated(0)
{
}
// Nothing to release beyond the members.
TFXStripInstance::~TFXStripInstance() // FUNCTION: SHH 0x1100ad40
{
}






// Attaches the template, removes old segments and loads the template's textures.
bool TFXStripInstance::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x1100adb0 // Recover template reference conversion and initialization frame.
{
	if (!TFXInstance::Init(pTemplate))
		return false;
	SetTemplate(pTemplate);
	Reset();
	m_StripTemplate->PreCache();
	return true;
}









// Returns true while the strip is triggered, or while the base effect is active or about to activate.
bool TFXStripInstance::IsActive() const // FUNCTION: SHH 0x1100ae10
{
	return m_active || GetState() == FXACTIVE || m_aNextState == FXACTIVATE;
}






// Attaches the template and takes over its colour, alpha and persistence. The colour is the one at age 0.
bool TFXStripInstance::SetTemplate(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x1100ae60
{
	m_StripTemplate.m_pResBase = pTemplate.m_pResBase;
	TFXModMapper::SetModNormalizedAge(0.0f);
	m_StripTemplate->m_stripColor.GetColorAt(0.0f, m_stripColor);
	m_stripColor.a = m_StripTemplate->m_stripAlpha.Result();
	m_persistent = m_StripTemplate->m_persistent;
	return TFXInstance::SetTemplate(pTemplate);
}




// Removes all segments and sets the time back to 0. A triggered strip stays triggered.
void TFXStripInstance::Reset() // FUNCTION: SHH 0x1100af30
{
	TFXInstance::Reset(TMatrix4(false));
	m_timeElapsed = 0.0f;
	m_totalSegsCreated = 0;
	while (!m_segList.IsEmpty())
		m_segList.Pop();
}







// Ages the strip and updates its fades and segments while it is active. Stops the strip when its lifetime is
// over (0 means no limit) or when a non-persistent strip has lost all its segments.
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















// Restarts the texture timer when a frame is over but never changes the frame, so the strip keeps its first
// texture.
void TFXStripInstance::TickTextureFrame(float elapsed) // FUNCTION: SHH 0x1100b180
{
	m_texFrameElapsed += elapsed;
	if (m_texFrameElapsed >= m_StripTemplate->m_texFrameTime.Result())
	{
		m_texFrameElapsed = 0.0f;
		// R36: The original checks the texture count with an empty body.
		if (m_StripTemplate->m_textures.Length() > 1)
		{
		}
	}
}






// Updates the strip's opacity during fades and its colour during a colour change. The fades look reversed:
// opacity falls from 1 to 0 during the fade-in and rises from 0 to 1 during the fade-out.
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


// Draws the strip while it is active. The object matrix and the fade value are not used. Always returns 1.
int TFXStripInstance::Render(const TMatrix4& cameraPos, const TMatrix4& objectPos, float fade) // FUNCTION: SHH 0x1100b370
{
	if (IsActive())
		RenderStrip(cameraPos.rl);
	return 1;
}





// Restarts the strip without segments, activates it at once and starts the fade-in.
void TFXStripInstance::Trigger() // FUNCTION: SHH 0x1100b3b0
{
	Reset();
	TFXInstance::ChangeState(FXACTIVATE, 0.0f);
	m_active = true;
	m_timeElapsed = 0.0f;
	TFXModMapper::SetModNormalizedAge(0.0f);
	m_fadeInSlider = TFXStripInterpolator<float>(0.0f, 1.0f, m_StripTemplate->m_fadeInTime.Result());
}




// Starts the fade-out, or stops the strip at once if the template has no fade-out time. Nothing here stops the
// strip when the fade-out ends.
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



// Ages the segments, gives them the current strip colour and removes expired ones from the start of the list.
// With m_lifetimeFade, segments fade out as their lifetime runs down.
void TFXStripInstance::UpdateStrip(float elapsed) // FUNCTION: SHH 0x1100b630
{
	float tipAlpha = m_StripTemplate->m_tipAlpha.Result();
	float baseAlpha = m_StripTemplate->m_baseAlpha.Result();

	for (TCircularArray<TFXStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{
		TFXStripSegment& seg = *it;
		seg.m_lifetime -= elapsed;
		seg.m_color = m_stripColor;
		seg.m_baseColor = seg.m_color;
		if (m_StripTemplate->m_lifetimeFade)
		{
			seg.m_color.a = m_stripColor.a * tipAlpha * MClamp(seg.m_lifetime / m_StripTemplate->m_segLifetime, 0.0f, 1.0f);
			seg.m_baseColor.a = seg.m_color.a * baseAlpha;
		}
	}

	while (!m_segList.IsEmpty() && m_segList.Begin()->m_lifetime <= 0.0f)
		m_segList.Pop();
}






// Adds a segment to the end of the strip and counts it.
void TFXStripInstance::PushNewSegment(const TFXStripSegment& seg) // FUNCTION: SHH 0x1100b950
{
	m_segList.Push(seg);
	++m_totalSegsCreated;
}


// Returns true when a strip that is not persistent has created segments and all of them have expired.
bool TFXStripInstance::CheckDeletion() // FUNCTION: SHH 0x1100b990
{
	if (m_persistent)
		return false;
	return m_segList.GetSize() <= 0 && m_totalSegsCreated > 0;
}





// Adds two invisible segments of zero width, one at each point, to make a gap in the strip.
void TFXStripInstance::InsertDegenerate(const TVector& start, const TVector& end) // FUNCTION: SHH 0x1100b9e0
{
	TFXStripSegment degSeg;
	degSeg.m_color.Set(0.0f, 0.0f, 0.0f, 0.0f);
	degSeg.m_width = 0.0f;
	degSeg.m_lifetime = m_StripTemplate->m_segLifetime;
	degSeg.m_tip = degSeg.m_base = start;
	PushNewSegment(degSeg);
	degSeg.m_tip = degSeg.m_base = end;
	PushNewSegment(degSeg);
}






// Changes the strip to a new colour over the given time in seconds, or at once if the time is not above 0.
void TFXStripInstance::ShiftColor(const TRGBA& targetColor, float time) // FUNCTION: SHH 0x1100baf0
{
	if (time > 0.0)
		m_colorShifter = TFXStripInterpolator<TRGBA>(m_stripColor, targetColor, time);
	else
		m_stripColor = targetColor;
}






// Returns the texture of the current frame, or an empty resource if the template has no textures.
inline TResource<TRndTexture> TFXStripInstance::GetCurrentTexture() const // FUNCTION: SHH 0x1100ce40
{
	TResource<TRndTexture> texture;
	if (!m_StripTemplate->m_textures.IsEmpty())
		texture = m_StripTemplate->m_textures[m_currentTextureFrame];
	return texture;
}





// Returns the opacity of a segment from its position on the straight line between the strip's ends. It rises
// over the first part of the line and falls over the last part.
inline float L_CalcAlphaFade(const TFXStripSegment& firstSeg, const TFXStripSegment& thisSeg, const TVector& dir, float len, float fadeInRatio, float fadeOutRatio) // FUNCTION: SHH 0x1100d9a0
{
	float alpha = 1.0f;
	float ratio = MClamp((dir ^ (thisSeg.m_tip - firstSeg.m_tip)) / len, 0.0f, 1.0f);
	if (ratio < fadeInRatio)
		alpha = MClamp(ratio / fadeInRatio, 0.0f, 1.0f);
	else if (1.0 - fadeOutRatio < ratio)
		alpha = (1.0 - ratio) / fadeOutRatio;
	return alpha;
}






// Adds the two edge vertices of a segment to the draw stream. A camera-facing strip is widened around the
// segment's tip; any other strip runs from tip to base. For heat haze the texture coordinates use a view matrix
// that is never set.
inline void TFXStripInstance::RecordSegmentJoint(const TFXStripSegment& seg, const TFXStripBuildData& buildData) // FUNCTION: SHH 0x1100cef0
{
	float alpha = L_CalcAlphaFade(*buildData.m_firstSeg, seg, buildData.m_dirtyDir, buildData.m_dirtyLen, buildData.m_fadeInRatio, buildData.m_fadeOutRatio) * m_alphaMul;

	float halfWidth = seg.m_width * 0.5f;
	TVector v1, v2;
	TRGBA color(seg.m_color);
	TRGBA baseColor;
	color.a *= alpha;
	if (m_cameraFacing)
	{
		v1 = seg.m_tip + buildData.m_lastPerp * halfWidth;
		v2 = seg.m_tip - buildData.m_lastPerp * halfWidth;
		baseColor = color;
	}
	else
	{
		v1 = seg.m_tip;
		v2 = seg.m_base;
		baseColor = seg.m_baseColor;
		baseColor.a *= alpha;
	}
	static TVector2 uv1;
	static TVector2 uv2;
	if (m_StripTemplate->m_UseHeatHaze)
	{
		const float frequency = 0.19634955f;
		TVector projectedV1, projectedV2;
		Matrix4Transform(&projectedV1, &s_mView, &v1);
		Matrix4Transform(&projectedV2, &s_mView, &v2);
		const float u1 = MSin(projectedV1.y * frequency);
		const float u2 = MSin(projectedV2.y * frequency);
		const float v1Offset = MSin(projectedV1.x * frequency);
		const float v2Offset = MSin(projectedV2.x * frequency);
		uv1.x = u1 * 2000.0;
		uv1.y = v1Offset * 1500.0;
		uv2.x = u2 * 2000.0;
		uv2.y = v2Offset * 1500.0;
	}
	else
	{
		uv1.Set(buildData.m_lastU, 0.0f);
		uv2.Set(buildData.m_lastU, 1.0f);
		uv1 += buildData.m_uvOffset;
		uv2 += buildData.m_uvOffset;


	}










	TRndImmStreamAPI* pStream = TRndImm::GetCurrentStream();
	pStream->SetPosition(v1.x, v1.y, v1.z);
	pStream->SetUV(uv1.x, uv1.y);
	pStream->SetColor(color);
	pStream->Next();
	pStream->SetPosition(v2.x, v2.y, v2.z);
	pStream->SetUV(uv2.x, uv2.y);
	pStream->SetColor(baseColor);
	pStream->Next();
}


// Adds a segment to the draw stream after working out its texture position and, for a camera-facing strip, its
// sideways direction. A texture length of 0 stretches the texture over the whole strip.
inline void TFXStripInstance::RecordSegment(const TFXStripSegment& curSeg, const TFXStripSegment& nextSeg, TFXStripBuildData& buildData, int i) // FUNCTION: SHH 0x1100dba0
{



	float segLength = (nextSeg.m_tip - curSeg.m_tip).Length();

	if (buildData.m_texLength == 0.0f)
	{
		buildData.m_lastU = static_cast<float>(i) / static_cast<float>(buildData.m_numSegs);
	}
	else
		buildData.m_lastU += segLength / buildData.m_texLength;
	if (m_cameraFacing)
	{

		buildData.m_lastDir = nextSeg.m_tip - curSeg.m_tip;
		buildData.m_lastPerp = (curSeg.m_tip - buildData.m_camPos) % buildData.m_lastDir;
		buildData.m_lastPerp.Normalize();
	}
	RecordSegmentJoint(curSeg, buildData);
}


// Draws all segments as one textured ribbon with scrolling and faded ends. Draws nothing with fewer than two
// segments.
void TFXStripInstance::RenderStrip(const TVector& cameraPos) // FUNCTION: SHH 0x1100bb60
{
	if (m_segList.GetSize() < 2)
		return;

	TVector2 uvOffset;
	m_StripTemplate->m_uvScrollSpeed.Result(uvOffset);
	uvOffset *= m_timeElapsed;


	static TFXStripBuildData buildData;
	buildData.Reset(&*m_segList.Begin());
	buildData.m_numSegs = m_segList.GetSize() - 1;
	buildData.m_fadeInRatio = m_StripTemplate->m_fadeInRatio.Result();
	buildData.m_fadeOutRatio = m_StripTemplate->m_fadeOutRatio.Result();

	TVector dirtyPath = m_segList.Last()->m_tip - m_segList.First()->m_tip;

	buildData.m_dirtyLen = dirtyPath.Length();
	buildData.m_dirtyDir = dirtyPath.Normal();
	buildData.m_texLength = m_StripTemplate->m_texLength.Result();
	buildData.m_camPos = cameraPos;
	buildData.m_uvOffset = uvOffset;


	TResource<TRndTexture> currentTexture = GetCurrentTexture();
	int rndFlags = 6;

	TCircularArray<TFXStripSegment>::iterator curIter = m_segList.Begin();
	TCircularArray<TFXStripSegment>::iterator nextIter = curIter.GetNext();

	TRndImm::SetMaterial(currentTexture, rndFlags, m_StripTemplate->m_addMode ? RND_FINALBLEND_ADD_ALPHA : RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	if (TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 1, buildData.m_numSegs * 2 + 2, RND3DCOORD, 3))
	{
		for (int i = 0; nextIter != m_segList.End(); ++nextIter, ++curIter, ++i)
		{
			RecordSegment(*curIter, *nextIter, buildData, i);
		}


		if (buildData.m_texLength == 0.0f)
		{
			buildData.m_lastU = 1.0f;
		}

		RecordSegmentJoint(*curIter, buildData);

		TRndImm::End();
	}
}

// Draws a green sphere at the base and a blue one at the tip of each segment. An end-frame segment, if there is
// one, gets lighter colours.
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
// FUNCTION: SHH 0x1100e100 ?GetNext@iterator@?$TCircularArray@UTFXStripSegment@@@@QBE?AU12@XZ
// FUNCTION: SHH 0x1100e170 ?GetInterpolant@?$TFXStripInterpolator@UTRGBA@@@@QBEMXZ
// FUNCTION: SHH 0x1100e220 ??0?$TCircularArray@UTFXStripSegment@@@@QAE@I@Z
// FUNCTION: SHH 0x1100e330 ?Push@?$TCircularArray@UTFXStripSegment@@@@QAE_NABUTFXStripSegment@@@Z
// FUNCTION: SHH 0x1100e420 ?At@?$TArray@U?$TResource@UTRndTexture@@@@@@QBEABU?$TResource@UTRndTexture@@@@H@Z
// FUNCTION: SHH 0x1100e510 ?Expand@?$TCircularArray@UTFXStripSegment@@@@QAEXH@Z // Recover circular array capacity rounding and wrapped data migration.
// FUNCTION: SHH 0x1100e6a0 ??1?$TCircularArray@UTFXStripSegment@@@@QAE@XZ
// FUNCTION: SHH 0x1100e6d0 ?Copy@?$TCircularArray@UTFXStripSegment@@@@QAEXABU1@@Z
