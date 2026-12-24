#include <StdMathVector.h>
#include <StdMathTrig.h>
#include <StdMathLineSeg.h>




// GLOBAL: SHH 0x118e97f4
float dAnimYawAngle[10] = { 0.0f, -67.0f, 0.0f, 67.0f, 80.0f, 65.0f, 0.0f, -65.0f, -80.0f, -67.0f };
// GLOBAL: SHH 0x118e981c
float dAnimPitchAngle[10] = { 0.0f, 45.0f, 45.0f, 45.0f, 0.0f, -48.0f, -45.0f, -48.0f, 0.0f, 45.0f };











// Gets the two ends of one of the eight sides that bound the range of head poses. x is the yaw and y the pitch,
// in degrees. A side number above 7 starts over at 0.
void GetSegmentEndPoints(int nSeg, TVector& start, TVector& end) // FUNCTION: SHH 0x108829d0 ?GetSegmentEndPoints@@YAXHAAUTVector@@0@Z
{
	if (nSeg > 7) nSeg %= 8;

	start.Set(dAnimYawAngle[nSeg + 1], dAnimPitchAngle[nSeg + 1], 0.0f);
	end.Set(dAnimYawAngle[nSeg + 2], dAnimPitchAngle[nSeg + 2], 0.0f);
}

// Gets pitch and yaw of a direction in degrees. The yaw stays between -90 and 90, so a target behind the head
// gives the same yaw as one in front.
void GetPitchAndYaw(TVector& LocalToTarget, float& fPitchAngleDeg, float& fYawAngleDeg) // FUNCTION: SHH 0x10882a90
{


	TVector vYaw(LocalToTarget);
	vYaw.y = 0.0f;
	vYaw.Normalize();
	fYawAngleDeg = MASin(vYaw.x) * 57.29578f;


	TVector vPitch(LocalToTarget);
	if (vPitch.x < vPitch.z)
		vPitch.x = 0.0f;
	else
		vPitch.z = 0.0f;

	vPitch.Normalize();
	fPitchAngleDeg = MASin(vPitch.y) * 57.29578f;



}

// Turns a direction, relative to the head, into a frame of the head pose animation and its weight. Frames 1 to
// 9 go once around the edge of the range. The weight is 0 straight ahead, 1 at the edge and more beyond it.
void GetFrameAndWeight(TVector& LocalVecToTarget, float& fFrame, float& fWeight) // FUNCTION: SHH 0x10882b80
{


	float fPitch, fYaw;
	GetPitchAndYaw(LocalVecToTarget, fPitch, fYaw);






	TVector TargetTrack(fYaw, fPitch, 0.0f);
	TVector TargetTrackExtended(TargetTrack);
	TargetTrackExtended.Normalize();
	TargetTrackExtended *= 150.0f;

	TLineSegment TargetAngleRep(TVector::ZERO, TargetTrackExtended);

	for (int nSegment = 0; nSegment <= 7; nSegment++)
	{
		TVector EdgeStart, EdgeEnd;
		GetSegmentEndPoints(nSegment, EdgeStart, EdgeEnd);
		TLineSegment PolyEdge;
		PolyEdge.SetWithEndPoints(EdgeStart, EdgeEnd);

		TVector IntersectPos;
		if (TargetAngleRep.Intersect(PolyEdge, IntersectPos))
		{
			TVector EdgeStartToIntersect = IntersectPos - EdgeStart;
			float EdgeLen = PolyEdge.GetLength();
			float StartToIntersectLen = EdgeStartToIntersect.Length();
			fFrame = (float)(nSegment + 1) + StartToIntersectLen / EdgeLen;
			float OriginToIntersectLen = IntersectPos.Length();
			float LookVecLen = TargetTrack.Length();
			fWeight = LookVecLen / OriginToIntersectLen;
			return;
		}
	}

	fFrame = 0.0f;
	fWeight = 0.0f;
}
