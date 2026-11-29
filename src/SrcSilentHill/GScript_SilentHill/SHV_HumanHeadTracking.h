#ifndef SHV_HUMANHEADTRACKING_H
#define SHV_HUMANHEADTRACKING_H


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
	void Init();
	void Update(float newX, float newZ, bool bInPrecision);
};

#endif
