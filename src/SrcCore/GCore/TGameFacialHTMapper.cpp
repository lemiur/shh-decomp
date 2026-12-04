
// STUB: SHH 0x10882a90 ?GetPitchAndYaw@@YAXAAUTVector@@AAM1@Z // Needs the head-tracking sample tables and the line segment helpers shared with StdMathLineSeg.
// STUB: SHH 0x10882b80 ?GetFrameAndWeight@@YAXAAUTVector@@AAM1@Z // Needs the head-tracking sample tables and the line segment helpers shared with StdMathLineSeg.
// STUB: SHH 0x10882ed0 ??0TLineSegment@@QAE@XZ // Needs the head-tracking sample tables and the line segment helpers shared with StdMathLineSeg.
// STUB: SHH 0x10882f70 ?SetWithEndPoints@TLineSegment@@QAEXAAUTVector@@0@Z // Needs the head-tracking sample tables and the line segment helpers shared with StdMathLineSeg.
#include <StdMathVector.h>

// GLOBAL: SHH 0x118e97f4
float dAnimYawAngle[10] = { 0.0f, -67.0f, 0.0f, 67.0f, 80.0f, 65.0f, 0.0f, -65.0f, -80.0f, -67.0f };
// GLOBAL: SHH 0x118e981c
float dAnimPitchAngle[10] = { 0.0f, 45.0f, 45.0f, 45.0f, 0.0f, -48.0f, -45.0f, -48.0f, 0.0f, 45.0f };













void GetSegmentEndPoints(int nSeg, TVector& start, TVector& end) // FUNCTION: SHH 0x108829d0 ?GetSegmentEndPoints@@YAXHAAUTVector@@0@Z
{
	if (nSeg > 7) nSeg %= 8;

	start.Set(dAnimYawAngle[nSeg + 1], dAnimPitchAngle[nSeg + 1], 0.0f);
	end.Set(dAnimYawAngle[nSeg + 2], dAnimPitchAngle[nSeg + 2], 0.0f);
}
