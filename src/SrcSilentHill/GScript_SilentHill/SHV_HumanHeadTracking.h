#ifndef SHV_HUMANHEADTRACKING_H
#define SHV_HUMANHEADTRACKING_H

#include "StdMathTrig.h"
// Smoothed head turn of a human character. LastX (sideways) and LastZ (up and down) are the current angles.
struct HeadTrackingVariables
{
	bool Enabled;
	bool Tracking;
	bool TrackVertical;
	float X_TrackRate;
	float Z_TrackRate;
	float LastX;
	float LastZ;
	HeadTrackingVariables() { Init(); }
	void Init() { Enabled = false; Tracking = false; TrackVertical = true; X_TrackRate = 2.0f; Z_TrackRate = 2.0f; LastX = 0.0f; LastZ = 0.0f; } // FUNCTION: SHH 0x108d2630
	void Update(float newX, float newZ, bool bInPrecision);
};
// Moves the head angles toward a direction, at most 2 degrees per call. Can stop at the mirrored angle.
inline void HeadTrackingVariables::Update(float newX, float newZ, bool bInPrecision) // FUNCTION: SHH 0x10afa4c0
{
	float rMaxTrackingRate = bInPrecision ? 1.5f : 2.0f;
	newX *= 45.0f;
	float rDeltaX = MAbs(MAbs(LastX) - MAbs(newX));
	X_TrackRate = rDeltaX < rMaxTrackingRate ? rDeltaX : rMaxTrackingRate;
	LastX += newX < LastX ? X_TrackRate *= -1.0f : X_TrackRate;
	if (!TrackVertical)
		newZ = 0.0f;
	newZ *= -25.0f;
	float rDeltaZ = MAbs(MAbs(LastZ) - MAbs(newZ));
	Z_TrackRate = rDeltaZ < rMaxTrackingRate ? rDeltaZ : rMaxTrackingRate;
	LastZ += newZ < LastZ ? Z_TrackRate *= -1.0f : Z_TrackRate;
}

#endif
