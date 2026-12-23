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

struct T_Keyframe : public TRTTI
{
	RTTI_DECLARE_NO_ID(T_Keyframe, TRTTI)
	T_Keyframe() {}
	virtual ~T_Keyframe() {}
	float time;
};

struct TPositionKeyframe : public T_Keyframe
{
	RTTI_DECLARE_NO_ID(TPositionKeyframe, T_Keyframe)
	TPositionKeyframe() {}
	virtual ~TPositionKeyframe() {}
	TVectorP position;
};

struct TRotKeyframe : public T_Keyframe
{
	RTTI_DECLARE_NO_ID(TRotKeyframe, T_Keyframe)
	TRotKeyframe() {}
	virtual ~TRotKeyframe() {}
	TQuat orientation;
	TAxisAngle rotation;
};

struct TKBParameters
{
	TKBParameters() { tension = continuity = bias = 0.0f; }
	virtual ~TKBParameters() {}
	float tension;
	float continuity;
	float bias;
};

struct TKBPosKeyframe : public TPositionKeyframe
{
	RTTI_DECLARE_NO_ID(TKBPosKeyframe, TPositionKeyframe)
	TKBPosKeyframe() {}
	virtual ~TKBPosKeyframe() {}
	TKBParameters parameters;
};

struct TKBRotKeyframe : public TRotKeyframe
{
	RTTI_DECLARE_NO_ID(TKBRotKeyframe, TRotKeyframe)
	TKBRotKeyframe() {}
	virtual ~TKBRotKeyframe() {}
	TKBParameters parameters;
};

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

struct TSegmentInfo
{
	TSegmentInfo() { min = max = range = 0.0f; }
	virtual ~TSegmentInfo() {}

	float min;
	float max;
	float range;
};

struct TPosSegment
{
	TPosSegment() {}
	virtual ~TPosSegment() {}
	TVectorP cvs[4];
	TSegmentInfo segmentInfo;
};

struct TRotSegment
{
	TRotSegment() {}
	virtual ~TRotSegment() {}
	TQuat cvs[4];
	TSegmentInfo segmentInfo;
};

struct TPosSplineInfo
{
	TPosSplineInfo() { segments = 0; partialArcLengths = 0; }
	virtual ~TPosSplineInfo() { delete[] segments; Mem_Free(partialArcLengths); }

	int numSegments;
	TPosSegment* segments;
	float* partialArcLengths;
	float arcLength;
};

struct TRotSplineInfo
{
	TRotSplineInfo() { segments = 0; }
	virtual ~TRotSplineInfo() { delete[] segments; }

	int numSegments;
	TRotSegment* segments;
};

inline TSpline::TSpline() // FUNCTION: SHH 0x1032a990 // Verify array construction and unwind states.
{
	looped = false;
}

inline void TSpline::RemoveAll() // FUNCTION: SHH 0x1032aa30 // Verify the frame arrays and deletion order.
{
	ClearAndDelete(enterFrames);
	ClearAndDelete(exitFrames);
	ClearAndDelete(userFrames);
}

inline TSpline::~TSpline() // FUNCTION: SHH 0x1032ab00 // Verify inlined frame deletion and member destruction.
{
	RemoveAll();
}

inline void TSpline::Loop(bool makeLooped) // FUNCTION: SHH 0x1032aa80 // Verify the loop flag assignment.
{
	looped = makeLooped;
}

inline bool TSpline::IsLooped() const // FUNCTION: SHH 0x1032aaa0 // Verify the loop flag access.
{
	return looped;
}

inline TKBPosSpline::TKBPosSpline() : posSplineInfo(0)
{
}

inline TKBPosSpline::~TKBPosSpline() // FUNCTION: SHH 0x1032abe0 // Verify spline termination and base destruction.
{
	Terminate();
}

inline void TKBPosSpline::Loop(bool makeLooped) // FUNCTION: SHH 0x1032ac50 // Verify the expanded base setter and initialization call.
{
	TSpline::Loop(makeLooped);
	Initialize();
}

#endif
