#ifndef STDMATHSPLINE_H
#define STDMATHSPLINE_H
#include <exception>
#include "StdDynArray.h"
#include "StdDynArray.hpp"
#include "StdMathQuat.h"
#include "StdMathTrig.h"
#include "StdRtti.h"

struct T_Keyframe;
struct TPosSegment;
struct TRotSegment;
struct TPosSplineInfo;
struct TRotSplineInfo;
// A curve through keys that each have a time. If looped, the time wraps from the last key to the first.
struct TSpline
{
	TSpline();
	virtual ~TSpline();
	virtual void RemoveAll();
	virtual void Loop(bool makeLooped);
	virtual bool IsLooped() const;
	virtual int UserFrameId(int id);
	TArray<T_Keyframe *> userFrames;
	bool looped;
protected:
	virtual void Terminate() = 0;
	TArray<T_Keyframe *> enterFrames;
	TArray<T_Keyframe *> exitFrames;
	TArray<T_Keyframe *> keyframes;
};
// Base of all spline keys; time decides their order.
struct T_Keyframe : public TRTTI
{
	RTTI_DECLARE_NO_ID(T_Keyframe, TRTTI)
	T_Keyframe() {}
	virtual ~T_Keyframe() {}
	float time;
};
// Spline key that holds a position.
struct TPositionKeyframe : public T_Keyframe
{
	RTTI_DECLARE_NO_ID(TPositionKeyframe, T_Keyframe)
	TPositionKeyframe() {}
	virtual ~TPositionKeyframe() {}
	TVectorP position;
};
// Spline key that holds a rotation, both as a quaternion and as axis and angle.
struct TRotKeyframe : public T_Keyframe
{
	RTTI_DECLARE_NO_ID(TRotKeyframe, T_Keyframe)
	TRotKeyframe() {}
	virtual ~TRotKeyframe() {}
	TQuat orientation;
	TAxisAngle rotation;
};
// Shape of the curve at a key (Kochanek-Bartels); all zeros gives a plain smooth curve.
struct TKBParameters
{
	TKBParameters() { tension = continuity = bias = 0.0f; }
	virtual ~TKBParameters() {}
	float tension;
	float continuity;
	float bias;
};
// Position key with tension, continuity and bias.
struct TKBPosKeyframe : public TPositionKeyframe
{
	RTTI_DECLARE_NO_ID(TKBPosKeyframe, TPositionKeyframe)
	TKBPosKeyframe() {}
	virtual ~TKBPosKeyframe() {}
	TKBParameters parameters;
};
// Rotation key with tension, continuity and bias.
struct TKBRotKeyframe : public TRotKeyframe
{
	RTTI_DECLARE_NO_ID(TKBRotKeyframe, TRotKeyframe)
	TKBRotKeyframe() {}
	virtual ~TKBRotKeyframe() {}
	TKBParameters parameters;
};
// Smooth path through positions, with tension, continuity and bias at each key.
struct TKBPosSpline : public TSpline
{
	TKBPosSpline();
	virtual ~TKBPosSpline();
	bool IsEmpty();
	TKBPosKeyframe* GetKeyframe(int slot);
	const TKBPosKeyframe* GetKeyframe(int slot) const;
	void InsertKeyframe(float time, const TVector& position, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe *>* frames);
	void RemoveKeyframe(float time);
	void Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const;
	void FirstDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const;
protected:
	void FirstDerivative(float u, TPosSegment* segment, TVector& firstDerivative) const;
public:
	void SecondDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const;
protected:
	void SecondDerivative(float u, TPosSegment* segment, TVector& secondDerivative) const;
public:
	void InterpolateByArcLength(float t, TVector& interpolation);
	float GetTimeFromClosestPosition(const TVector& pos);
	float GetTimeFromClosestPosition(const TVector& inputLocation, int SearchPasses);
	float GetArcLength(float t);
	virtual void Loop(bool makeLooped);
protected:
	TPosSplineInfo* posSplineInfo;
	void Initialize();
	virtual void Terminate();
	void Interpolation(float u, TPosSegment* segment, TVector& interpolation) const;
	float Length(float u, TPosSegment* segment);
	float Velocity(float u, TPosSegment* segment);
	float Acceleration(float u, TPosSegment* segment);
};
// Sequence of rotations, with tension, continuity and bias at each key.
struct TKBRotSpline : public TSpline
{
	TKBRotSpline();
	virtual ~TKBRotSpline();
	TKBRotKeyframe* GetKeyframe(int slot);
	void InsertKeyframe(float time, const TQuat& orientation, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe *>* frames);
	void InsertKeyframe(float time, const TAxisAngle& rotation, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe *>* frames);
	void RemoveKeyframe(float time);
	void Interpolate(float t, TQuat& interpolation);
	virtual void Loop(bool);
protected:
	TRotSplineInfo* rotSplineInfo;
	void Initialize();
	virtual void Terminate();
	void Interpolation(float u, TRotSegment* segment, TQuat& interpolation);
};
// Start time, end time and duration of a spline segment.
struct TSegmentInfo
{
	TSegmentInfo() { min = max = range = 0.0f; }
	virtual ~TSegmentInfo() {}

	float min;
	float max;
	float range;
};
// Cubic curve between two position keys; cvs are the coefficients of the powers 0 to 3 of u.
struct TPosSegment
{
	TPosSegment() {}
	virtual ~TPosSegment() {}
	TVectorP cvs[4];
	TSegmentInfo segmentInfo;
};
// Curve between two rotation keys: the first key, two inner control points and the second key.
struct TRotSegment
{
	TRotSegment() {}
	virtual ~TRotSegment() {}
	TQuat cvs[4];
	TSegmentInfo segmentInfo;
};
// Calculated segments of a position spline, with the length up to the start of each one.
struct TPosSplineInfo
{
	TPosSplineInfo() { segments = 0; partialArcLengths = 0; }
	virtual ~TPosSplineInfo() { delete[] segments; Mem_Free(partialArcLengths); }

	int numSegments;
	TPosSegment* segments;
	float* partialArcLengths;
	float arcLength;
};
// Calculated segments of a rotation spline.
struct TRotSplineInfo
{
	TRotSplineInfo() { segments = 0; }
	virtual ~TRotSplineInfo() { delete[] segments; }

	int numSegments;
	TRotSegment* segments;
};
// Starts without keys and not looped.
inline TSpline::TSpline() // FUNCTION: SHH 0x1032a990 // Verify array construction and unwind states.
{
	looped = false;
}
// Deletes all keys. The calculated segments stay until the spline is destroyed or recalculated.
inline void TSpline::RemoveAll() // FUNCTION: SHH 0x1032aa30 // Verify the frame arrays and deletion order.
{
	ClearAndDelete(enterFrames);
	ClearAndDelete(exitFrames);
	ClearAndDelete(userFrames);
}
// Deletes all keys.
inline TSpline::~TSpline() // FUNCTION: SHH 0x1032ab00 // Verify inlined frame deletion and member destruction.
{
	RemoveAll();
}
// Sets whether the spline is looped. This base version does not recalculate the curve.
inline void TSpline::Loop(bool makeLooped) // FUNCTION: SHH 0x1032aa80 // Verify the loop flag assignment.
{
	looped = makeLooped;
}
// Returns true if times past the last key continue at the first key. No segment is added between the two.
inline bool TSpline::IsLooped() const // FUNCTION: SHH 0x1032aaa0 // Verify the loop flag access.
{
	return looped;
}
// Starts without keys; the curve is calculated when keys are added.
inline TKBPosSpline::TKBPosSpline() : posSplineInfo(0)
{
}
// Frees the calculated segments. The base class then deletes the keys.
inline TKBPosSpline::~TKBPosSpline() // FUNCTION: SHH 0x1032abe0 // Verify spline termination and base destruction.
{
	Terminate();
}
// Sets whether the path is looped and recalculates the curve.
inline void TKBPosSpline::Loop(bool makeLooped) // FUNCTION: SHH 0x1032ac50 // Verify the expanded base setter and initialization call.
{
	TSpline::Loop(makeLooped);
	Initialize();
}

#endif
