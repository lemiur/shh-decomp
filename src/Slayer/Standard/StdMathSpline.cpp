// flags: /O2 /Ob2
#include "StdMathSpline.h"
int TSpline::UserFrameId(int id) // FUNCTION: SHH 0x1008bdd0
{
	if (userFrames.Length() == 0)
	{
		return -1;
	}
	if (IsLooped())
	{
		while (id < 0)
			id += userFrames.Length();
		while (id >= userFrames.Length())
			id -= userFrames.Length();
	}
	else
	{
		if (id < 0)
			id = 0;
		if (id >= userFrames.Length())
			id = userFrames.Length() - 1;
	}

	return id;
}

// Returns the key at the given index, or null if there is no such key.
TKBPosKeyframe* TKBPosSpline::GetKeyframe(int slot) // FUNCTION: SHH 0x1008c180
{
	TArray<T_Keyframe*>& frames = userFrames;
	if (slot < 0 || slot >= frames.Length())
	{
		return 0;
	}


	return static_cast<TKBPosKeyframe*>(frames[slot]);
}

// Returns the key at the given index, or null if there is no such key.
const TKBPosKeyframe* TKBPosSpline::GetKeyframe(int slot) const // FUNCTION: SHH 0x1008c1b0
{
	const TArray<T_Keyframe*>& frames = userFrames;
	if (slot < 0 || slot >= frames.Length())
	{
		return 0;
	}


	return static_cast<const TKBPosKeyframe*>(frames[slot]);
}

// Adds a key in time order and recalculates the curve. Without allowDuplicates it replaces a key at the same
// time. With frames, the key only goes into that list.
void TKBPosSpline::InsertKeyframe(float time, const TVector& position, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames) // FUNCTION: SHH 0x1008f380
{
	if (!frames)
	{
		if (!allowDuplicates)
			RemoveKeyframe(time);
		frames = &userFrames;
	}

	int index;
	for (index = 0; index < frames->Length(); ++index)
	{
		if (!(time > (*frames)[index]->time))
			break;
	}

	TKBPosKeyframe* keyframe = new TKBPosKeyframe;
	keyframe->position = position;
	keyframe->time = time;
	if (parameters)
	{
		keyframe->parameters.tension = parameters->tension;
		keyframe->parameters.continuity = parameters->continuity;
		keyframe->parameters.bias = parameters->bias;
	}

	frames->InsertAtIndex(index, keyframe);
	if (frames == &userFrames)
		Initialize();
}








// Takes the first key at the given time out of the spline and recalculates the curve. Does nothing if there is
// no such key. The memory of the removed key is not freed.
void TKBPosSpline::RemoveKeyframe(float time) // FUNCTION: SHH 0x1008ee60
{
	TArray<T_Keyframe*>& frames = userFrames;
	int index;
	for (index = 0; index < frames.Length(); ++index)
	{
		if (!(MAbs(time - frames[index]->time) > 0.000001f))
			break;
	}

	if (index != frames.Length())
	{
		frames.Remove(index);
		Initialize();
	}
}













// Returns true if the spline has exactly one key and that key is at the origin. A spline without any keys does
// not count as empty.
bool TKBPosSpline::IsEmpty() // FUNCTION: SHH 0x1008c1e0
{
	if (userFrames.Length() == 1)
	{
		const TVectorP& position = GetKeyframe(0)->position;
		return position.IsZero();
	}
	return false;
}
// Calculates the position at a time, which wraps around if looped and else stops at the first or last key.
void TKBPosSpline::Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const // FUNCTION: SHH 0x1008c250
{
	if (userFrames.Length() == 1)
	{
		interpolation = TVector(GetKeyframe(0)->position);
		return;
	}

	if (!posSplineInfo || !posSplineInfo->numSegments)
		return;

	const TKBPosKeyframe* lastPosKeyframe = GetKeyframe(userFrames.Length() - 1);
	const TKBPosKeyframe* firstPosKeyframe = GetKeyframe(0);





	ASSERT(lastPosKeyframe);
	ASSERT(firstPosKeyframe);


	float range = lastPosKeyframe->time - firstPosKeyframe->time;
	if (!bIgnoreLoop && IsLooped())
	{
		while (fTime < firstPosKeyframe->time)
			fTime += range;
		while (fTime > lastPosKeyframe->time)
			fTime -= range;
	}
	else
	{
		if (fTime < firstPosKeyframe->time)
			fTime = firstPosKeyframe->time;
		if (fTime > lastPosKeyframe->time)
			fTime = lastPosKeyframe->time;
	}

	TPosSegment* segment = posSplineInfo->segments;
	float u = 0.0f;
	if (fTime > segment->segmentInfo.min)
	{
		int i;
		for (i = 0; i < posSplineInfo->numSegments; ++i)
		{
			TPosSegment* seg = &posSplineInfo->segments[i];
			if (fTime < seg->segmentInfo.max)
			{
				u = (fTime - seg->segmentInfo.min) / seg->segmentInfo.range;
				segment = seg;
				break;
			}
		}
		if (i == posSplineInfo->numSegments)
		{
			segment = &posSplineInfo->segments[posSplineInfo->numSegments - 1];
			u = 1.0f;
		}
	}
	Interpolation(u, segment, interpolation);
}






// Calculates the tangent at a time, per segment rather than per second: 1 unit of the curve parameter is one
// whole segment. With a single key it returns the position of that key, not zero. See the version below for an
// error in the cubic term.
void TKBPosSpline::FirstDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const // FUNCTION: SHH 0x1008c680
{
	if (userFrames.Length() == 1)
	{
		interpolation = TVector(GetKeyframe(0)->position);
		return;
	}

	if (!posSplineInfo || !posSplineInfo->numSegments)
		return;

	const TKBPosKeyframe* lastPosKeyframe = GetKeyframe(userFrames.Length() - 1);
	const TKBPosKeyframe* firstPosKeyframe = GetKeyframe(0);





	ASSERT(lastPosKeyframe);
	ASSERT(firstPosKeyframe);


	float range = lastPosKeyframe->time - firstPosKeyframe->time;
	if (!bIgnoreLoop && IsLooped())
	{
		while (fTime < firstPosKeyframe->time)
			fTime += range;
		while (fTime > lastPosKeyframe->time)
			fTime -= range;
	}
	else
	{
		if (fTime < firstPosKeyframe->time)
			fTime = firstPosKeyframe->time;
		if (fTime > lastPosKeyframe->time)
			fTime = lastPosKeyframe->time;
	}

	TPosSegment* segment = posSplineInfo->segments;
	float u = 0.0f;
	if (fTime > segment->segmentInfo.min)
	{
		int i;
		for (i = 0; i < posSplineInfo->numSegments; ++i)
		{
			TPosSegment* seg = &posSplineInfo->segments[i];
			if (fTime < seg->segmentInfo.max)
			{
				u = (fTime - seg->segmentInfo.min) / seg->segmentInfo.range;
				segment = seg;
				break;
			}
		}
		if (i == posSplineInfo->numSegments)
		{
			segment = &posSplineInfo->segments[posSplineInfo->numSegments - 1];
			u = 1.0f;
		}
	}
	FirstDerivative(u, segment, interpolation);
}








// Calculates the second derivative at a time, with respect to the curve parameter, which runs from 0 to 1 in
// each segment. With a single key it returns the position of that key, not zero.
void TKBPosSpline::SecondDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const // FUNCTION: SHH 0x1008ca70
{
	if (userFrames.Length() == 1)
	{
		interpolation = TVector(GetKeyframe(0)->position);
		return;
	}

	if (!posSplineInfo || !posSplineInfo->numSegments)
		return;

	const TKBPosKeyframe* lastPosKeyframe = GetKeyframe(userFrames.Length() - 1);
	const TKBPosKeyframe* firstPosKeyframe = GetKeyframe(0);





	ASSERT(lastPosKeyframe);
	ASSERT(firstPosKeyframe);


	float range = lastPosKeyframe->time - firstPosKeyframe->time;
	if (!bIgnoreLoop && IsLooped())
	{
		while (fTime < firstPosKeyframe->time)
			fTime += range;
		while (fTime > lastPosKeyframe->time)
			fTime -= range;
	}
	else
	{
		if (fTime < firstPosKeyframe->time)
			fTime = firstPosKeyframe->time;
		if (fTime > lastPosKeyframe->time)
			fTime = lastPosKeyframe->time;
	}

	TPosSegment* segment = posSplineInfo->segments;
	float u = 0.0f;
	if (fTime > segment->segmentInfo.min)
	{
		int i;
		for (i = 0; i < posSplineInfo->numSegments; ++i)
		{
			TPosSegment* seg = &posSplineInfo->segments[i];
			if (fTime < seg->segmentInfo.max)
			{
				u = (fTime - seg->segmentInfo.min) / seg->segmentInfo.range;
				segment = seg;
				break;
			}
		}
		if (i == posSplineInfo->numSegments)
		{
			segment = &posSplineInfo->segments[posSplineInfo->numSegments - 1];
			u = 1.0f;
		}
	}
	SecondDerivative(u, segment, interpolation);
}







// Calculates the position at a fraction t of the total length, so that equal steps of t move roughly equal
// distances. t wraps around if the spline is looped and is limited to 0..1 otherwise. The spline needs at least
// two keys.
void TKBPosSpline::InterpolateByArcLength(float t, TVector& interpolation) // FUNCTION: SHH 0x1008e920
{
	if (posSplineInfo->numSegments == 0)
		return;

	if (IsLooped())
	{
		while (t < 0.0f)
			t += 1.0;
		while (t > 1.0f)
			t -= 1.0;
	}

	TPosSegment* segment = 0;
	float u = 0.0f;

	if (t <= 0.0f)
	{
		segment = &posSplineInfo->segments[0];
		u = 0.0f;
	}
	else if (t >= 1.0f)
	{
		u = 1.0f;
		segment = &posSplineInfo->segments[posSplineInfo->numSegments - 1];
	}
	else
	{
		float totalLength = posSplineInfo->arcLength * t;
		float length;
		for (int i = 0; i < posSplineInfo->numSegments; ++i)
		{
			if (totalLength <= posSplineInfo->partialArcLengths[i + 1])
			{
				length = totalLength - posSplineInfo->partialArcLengths[i];
				u = length / (posSplineInfo->partialArcLengths[i + 1] - posSplineInfo->partialArcLengths[i]);
				segment = &posSplineInfo->segments[i];
				break;
			}
		}

		for (int i = 0; i < 16; ++i)
		{
			float diff = Length(u, segment) - length;
			if (MAbs(diff) < 0.000001f)
				break;
			u -= diff / Velocity(u, segment);
		}
	}

	Interpolation(u, segment, interpolation);
}





















#include "StdMathPlane.h"
// Estimates when the spline is nearest to pos. Unreliable if one of the first two keys is the nearest.
float TKBPosSpline::GetTimeFromClosestPosition(const TVector& pos) // FUNCTION: SHH 0x1008ce20
{
	TKBPosKeyframe* key;
	// The original assumes a squared distance will fall below the initial bound.
	unsigned int closest;
	float closestDist = 1e38f;
	unsigned int numFrames = userFrames.Length();
	unsigned int maxFrame = numFrames - 1;

	if (numFrames <= 1)
		return 0.0f;

	for (unsigned int i = 0; i < numFrames; ++i)
	{
		key = GetKeyframe(i);
		float dist = (key->position - TVectorP(pos)).LengthSquared();

		if (dist < closestDist)
		{
			closestDist = dist;
			closest = i;
		}
	}

	float t[5];
	TVector v[5];
	for (unsigned int i = 0; i < 5; ++i)
	{
		unsigned int index = closest - 2 + i;
		if (index < 0) // RULE-EXCEPTION: R17, The original unsigned index makes this extrapolation unreachable.
		{
			TVector v0 = GetKeyframe(0)->position;
			TVector v1 = GetKeyframe(1)->position;
			v[i] = v0 + (v1 - v0) * index;
			t[i] = GetKeyframe(0)->time;
		}
		else if (index > maxFrame)
		{
			TVector v0 = GetKeyframe(maxFrame)->position;
			TVector v1 = GetKeyframe(maxFrame - 1)->position;
			v[i] = v0 + (v0 - v1) * (index - maxFrame);
			t[i] = GetKeyframe(maxFrame)->time;
		}
		else
		{
			v[i] = TVector(GetKeyframe(index)->position);
			t[i] = GetKeyframe(index)->time;
		}
	}


	TPlane pl[3];
	for (unsigned int i = 0; i < 3; ++i)
	{
		TVector v1 = v[i + 1] - v[i];
		v1.Normalize();
		TVector v2 = v[i + 2] - v[i + 1];
		v2.Normalize();
		TVector n = (v1 + v2) * 0.5f;
		if (!n.Normalize())
			n = v2;
		pl[i] = TPlane(n, v[i + 1]);
	}


	float d1 = pl[0].DistanceToPlane(pos);
	if (d1 < 0.0f)
		return t[1];

	float d2 = pl[1].DistanceToPlane(pos);
	if (d2 < 0.0f)
	{
		float f = d1 - d2;
		f = d1 / f;
		return t[1] + (t[2] - t[1]) * f;
	}

	float d3 = pl[2].DistanceToPlane(pos);
	if (d3 < 0.0f)
	{
		float f = d2 - d3;
		f = d2 / f;
		return t[2] + (t[3] - t[2]) * f;
	}

	return t[3];
}








// Returns the time at which the spline comes nearest to inputLocation. It picks a segment next to the nearest
// key and then halves the search range SearchPasses times, so more passes give a more exact result. The spline
// needs at least two keys.
float TKBPosSpline::GetTimeFromClosestPosition(const TVector& inputLocation, int SearchPasses) // FUNCTION: SHH 0x1008d920
{
	if (SearchPasses <= 0)
		SearchPasses = 1;


	float bestControlPointDistSq = 1e38f;
	int bestControlPointIdx = 0;
	TKBPosKeyframe* bestControlPoint = 0;
	TKBPosKeyframe* nextControlPoint = 0;
	int firstControlPt = 0;
	int lastControlPt = userFrames.Length() - 1;
	for (int ii = firstControlPt; ii <= lastControlPt; ++ii)
	{
		TKBPosKeyframe* currentControlPoint = GetKeyframe(ii);
		ASSERT(currentControlPoint);
		float currentControlPointDistSq = (inputLocation - currentControlPoint->position).LengthSquared();
		if (currentControlPointDistSq < bestControlPointDistSq)
		{
			bestControlPointDistSq = currentControlPointDistSq;
			bestControlPointIdx = ii;
			bestControlPoint = currentControlPoint;
		}
	}


	if (bestControlPointIdx == firstControlPt)
	{
		nextControlPoint = GetKeyframe(firstControlPt + 1);
	}
	else if (bestControlPointIdx == lastControlPt)
	{
		nextControlPoint = bestControlPoint;
		bestControlPoint = GetKeyframe(lastControlPt - 1);
	}
	else
	{
		nextControlPoint = GetKeyframe(bestControlPointIdx + 1);
		TVector Line = nextControlPoint->position - bestControlPoint->position;
		TPlane LinePlane(Line, bestControlPoint->position);
		if (LinePlane.DistanceToPlane(inputLocation) < 0.0f)
		{
			nextControlPoint = bestControlPoint;
			bestControlPoint = GetKeyframe(bestControlPointIdx - 1);
		}
	}

	float StartTime = bestControlPoint->time;



	TPosSegment* interpolationSegment = posSplineInfo->segments;
	for (int i = 0; i < posSplineInfo->numSegments; ++i, ++interpolationSegment)
	{
		if (StartTime < interpolationSegment->segmentInfo.max)
			break;
	}


	float intervalExtent_i = 0.0f;
	float intervalExtent_mid = 0.5f;
	float intervalExtent_j = 1.0f;
	TVector interval_i;
	TVector interval_j;
	float distanceSq_i;
	float distanceSq_j;



	for (int ii = 0; ii < SearchPasses; ++ii)
	{
		Interpolation(intervalExtent_i, interpolationSegment, interval_i);
		distanceSq_i = (inputLocation - interval_i).LengthSquared();

		Interpolation(intervalExtent_j, interpolationSegment, interval_j);
		distanceSq_j = (inputLocation - interval_j).LengthSquared();

		intervalExtent_i = (distanceSq_i < distanceSq_j) ? intervalExtent_i : intervalExtent_mid;
		intervalExtent_j = (distanceSq_i < distanceSq_j) ? intervalExtent_mid : intervalExtent_j;
		intervalExtent_mid = (intervalExtent_i + intervalExtent_j) * 0.5;
	}

	return interpolationSegment->segmentInfo.min + intervalExtent_mid * interpolationSegment->segmentInfo.range;
}

// Recalculates the curve from the keys: one cubic segment between each pair of neighbours, shaped by their
// tension, continuity and bias, and the running length of the segments. Does nothing if there are fewer than
// two keys.
void TKBPosSpline::Initialize() // FUNCTION: SHH 0x1008f4e0
{
	if (userFrames.Length() < 2)
	{
		return;
	}

	int numFrames = userFrames.Length();

	TKBPosKeyframe* lastPosKeyframe = GetKeyframe(UserFrameId(numFrames - 1));
	TKBPosKeyframe* firstPosKeyframe = GetKeyframe(UserFrameId(0));

	ASSERT(lastPosKeyframe);
	ASSERT(firstPosKeyframe);



	ClearAndDelete(enterFrames);

	if (IsLooped())
	{
		TKBPosKeyframe* posKeyframe1 = GetKeyframe(UserFrameId(numFrames - 1));
		TKBPosKeyframe* posKeyframe2 = GetKeyframe(UserFrameId(numFrames - 2));

		float time1 = firstPosKeyframe->time - (lastPosKeyframe->time - posKeyframe1->time);
		float time2 = time1 - (posKeyframe1->time - posKeyframe2->time);

		InsertKeyframe(time2, posKeyframe2->position, &posKeyframe2->parameters, true, &enterFrames);
	}

	else
	{
		InsertKeyframe(firstPosKeyframe->time, firstPosKeyframe->position, &firstPosKeyframe->parameters, true, &enterFrames);
	}



	ClearAndDelete(exitFrames);

	if (IsLooped())
	{
		TKBPosKeyframe* posKeyframe1 = GetKeyframe(UserFrameId(1));
		TKBPosKeyframe* posKeyframe2 = GetKeyframe(UserFrameId(2));

		float time1 = lastPosKeyframe->time + (posKeyframe1->time - firstPosKeyframe->time);
		float time2 = time1 + (posKeyframe2->time - posKeyframe1->time);
		// The original calculates the second wrapped time but inserts only the first.
		InsertKeyframe(time1, posKeyframe1->position, &posKeyframe1->parameters, true, &exitFrames);
	}
	else
	{
		InsertKeyframe(lastPosKeyframe->time, lastPosKeyframe->position, &lastPosKeyframe->parameters, true, &exitFrames);
	}



	keyframes.Clear();



	for (int i = 0; i < enterFrames.Length(); ++i)
		keyframes.Add(enterFrames[i]);

	for (int i = 0; i < userFrames.Length(); ++i)
		keyframes.Add(userFrames[i]);

	for (int i = 0; i < exitFrames.Length(); ++i)
		keyframes.Add(exitFrames[i]);



	if (posSplineInfo)
	{
		Terminate();
	}

	posSplineInfo = new TPosSplineInfo;



	posSplineInfo->numSegments = keyframes.Length() - 3;
	posSplineInfo->segments = new TPosSegment[posSplineInfo->numSegments];





	TKBPosKeyframe* keys[4];
	int keyIndices[4] = { 0, 1, 2, 3 };
	for (; keyIndices[0] < posSplineInfo->numSegments;
		++keyIndices[0], ++keyIndices[1], ++keyIndices[2], ++keyIndices[3])
	{
		keys[0] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[0]]);
		ASSERT(keys[0]);

		keys[1] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[1]]);
		ASSERT(keys[1]);

		keys[2] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[2]]);
		ASSERT(keys[2]);

		keys[3] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[3]]);
		ASSERT(keys[3]);



		TVector dPosition1 = keys[1]->position - keys[0]->position;
		TVector dPosition2 = keys[2]->position - keys[1]->position;
		TVector dPosition3 = keys[3]->position - keys[2]->position;



		float oppNegTension1 = 1.0 - keys[1]->parameters.tension;
		float oppNegContinuity1 = 1.0 - keys[1]->parameters.continuity;
		float oppPosContinuity1 = 1.0 + keys[1]->parameters.continuity;
		float oppNegBias1 = 1.0 - keys[1]->parameters.bias;
		float oppPosBias1 = 1.0 + keys[1]->parameters.bias;

		ASSERT(keys[2]->time > keys[0]->time);
		float adjoin1 = (2.0 * (keys[2]->time - keys[1]->time)) / (keys[2]->time - keys[0]->time);

		float outMultiplier1 = 0.5 * adjoin1 * oppNegTension1 * oppPosContinuity1 * oppPosBias1;
		float outMultiplier2 = 0.5 * adjoin1 * oppNegTension1 * oppNegContinuity1 * oppNegBias1;

		TVector outTangent = dPosition1 * outMultiplier1 + dPosition2 * outMultiplier2;



		float oppNegTension2 = 1.0 - keys[2]->parameters.tension;
		float oppNegContinuity2 = 1.0 - keys[2]->parameters.continuity;
		float oppPosContinuity2 = 1.0 + keys[2]->parameters.continuity;
		float oppNegBias2 = 1.0 - keys[2]->parameters.bias;
		float oppPosBias2 = 1.0 + keys[2]->parameters.bias;

		ASSERT(keys[3]->time > keys[1]->time);
		float adjoin2 = (2.0 * (keys[2]->time - keys[1]->time)) / (keys[3]->time - keys[1]->time);

		float inMultiplier1 = 0.5 * adjoin2 * oppNegTension2 * oppNegContinuity2 * oppPosBias2;
		float inMultiplier2 = 0.5 * adjoin2 * oppNegTension2 * oppPosContinuity2 * oppNegBias2;

		TVector inTangent = dPosition2 * inMultiplier1 + dPosition3 * inMultiplier2;



		TPosSegment* segment = &posSplineInfo->segments[keyIndices[0]];

		segment->cvs[0] = keys[1]->position;
		segment->cvs[1] = outTangent;
		segment->cvs[2] = dPosition2 * 3.0f - outTangent * 2.0f - inTangent;
		segment->cvs[3] = inTangent + outTangent - dPosition2 * 2.0f;

		segment->segmentInfo.min = keys[1]->time;
		segment->segmentInfo.max = keys[2]->time;
		segment->segmentInfo.range = segment->segmentInfo.max - segment->segmentInfo.min;
	}



	posSplineInfo->partialArcLengths = new float[posSplineInfo->numSegments + 1];
	posSplineInfo->partialArcLengths[0] = 0.0f;



	for (int i = 0; i < posSplineInfo->numSegments; ++i)
	{
		TPosSegment* segment = &posSplineInfo->segments[i];
		float length = Length(1.0f, segment);
		posSplineInfo->partialArcLengths[i + 1] = posSplineInfo->partialArcLengths[i] + length;
	}

	posSplineInfo->arcLength = posSplineInfo->partialArcLengths[posSplineInfo->numSegments];
}
void TKBPosSpline::Terminate() // FUNCTION: SHH 0x1008b1a0
{
	delete posSplineInfo;
	posSplineInfo = 0;
}

// Returns the spline's length up to the end of the segment that contains time t; 0 from the last key on.
float TKBPosSpline::GetArcLength(float t) // FUNCTION: SHH 0x1008b1d0
{
	const TPosSplineInfo* info = posSplineInfo;
	const int numSegments = info->numSegments;
	const TPosSegment* segments = info->segments;
	for (int i = 0; i < numSegments; ++i)
	{
		if (t < segments[i].segmentInfo.max)
			return info->partialArcLengths[i + 1];
	}
	return 0.0f;
}


// Calculates the position within one segment; u runs from 0 at its start to 1 at its end.
void TKBPosSpline::Interpolation(float u, TPosSegment* segment, TVector& interpolation) const // FUNCTION: SHH 0x1008b230
{
	interpolation.x = ((segment->cvs[3].x * u + segment->cvs[2].x) * u + segment->cvs[1].x) * u + segment->cvs[0].x;
	interpolation.y = ((segment->cvs[3].y * u + segment->cvs[2].y) * u + segment->cvs[1].y) * u + segment->cvs[0].y;
	interpolation.z = ((segment->cvs[3].z * u + segment->cvs[2].z) * u + segment->cvs[1].z) * u + segment->cvs[0].z;
}
// Calculates the tangent within one segment. The cubic term is twice as large as it should be.
void TKBPosSpline::FirstDerivative(float u, TPosSegment* segment, TVector& firstDerivative) const // FUNCTION: SHH 0x1008b360
{
	// Retail multiplies the whole quadratic term by 2u.
	firstDerivative.x = (segment->cvs[3].x * (3.0 * u) + segment->cvs[2].x) * (2.0 * u) + segment->cvs[1].x;
	firstDerivative.y = (segment->cvs[3].y * (3.0 * u) + segment->cvs[2].y) * (2.0 * u) + segment->cvs[1].y;
	firstDerivative.z = (segment->cvs[3].z * (3.0 * u) + segment->cvs[2].z) * (2.0 * u) + segment->cvs[1].z;
}
void TKBPosSpline::SecondDerivative(float u, TPosSegment* segment, TVector& secondDerivative) const // FUNCTION: SHH 0x1008b450
{
	secondDerivative.x = segment->cvs[3].x * (6.0 * u) + segment->cvs[2].x * 2.0;
	secondDerivative.y = segment->cvs[3].y * (6.0 * u) + segment->cvs[2].y * 2.0;
	secondDerivative.z = segment->cvs[3].z * (6.0 * u) + segment->cvs[2].z * 2.0;
}
// Returns the approximate length of a segment from its start up to u (numeric integration, 5 samples).
float TKBPosSpline::Length(float u, TPosSegment* segment) // FUNCTION: SHH 0x1008e1a0
{
	static float weights[5] =
	{
		0.118463442f,
		0.239314333f,
		0.284444451f,
		0.239314333f,
		0.118463442f
	};

	static float roots[5] =
	{
		0.0469100773f,
		0.230765343f,
		0.5f,
		0.769234657f,
		0.9530899f
	};

	float result = 0.0f;
	for (int i = 0; i < 5; ++i)
		result += weights[i] * Velocity(u * roots[i], segment);

	result *= u;
	return result;
}









// Returns the length of the tangent at u: the speed along the curve per unit of u, not per second.
float TKBPosSpline::Velocity(float u, TPosSegment* segment) // FUNCTION: SHH 0x1008be40
{
	TVector firstDerivative;
	FirstDerivative(u, segment, firstDerivative);
	return sqrtf(firstDerivative.LengthSquared());
}
// Returns the length of the second derivative at u.
float TKBPosSpline::Acceleration(float u, TPosSegment* segment) // FUNCTION: SHH 0x1008bf80
{
	TVector secondDerivative;
	SecondDerivative(u, segment, secondDerivative);
	return sqrtf(secondDerivative.LengthSquared());
}


// Returns the rotation key at the given index, or null if there is no such key.
TKBRotKeyframe* TKBRotSpline::GetKeyframe(int slot) // FUNCTION: SHH 0x1008e390
{
	TArray<T_Keyframe*>& frames = userFrames;
	if (slot < 0 || slot >= frames.Length())
	{
		return 0;
	}

	return static_cast<TKBRotKeyframe*>(frames[slot]);
}

// Adds a key in time order and recalculates the curve; the options work as in the position spline.
void TKBRotSpline::InsertKeyframe(float time, const TQuat& orientation, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames) // FUNCTION: SHH 0x100907f0
{
	if (!frames)
	{
		if (!allowDuplicates)
			RemoveKeyframe(time);
		frames = &userFrames;
	}

	int index;
	for (index = 0; index < frames->Length(); ++index)
	{
		if (!(time > (*frames)[index]->time))
			break;
	}

	TKBRotKeyframe* keyframe = new TKBRotKeyframe;
	keyframe->orientation = orientation;
	keyframe->rotation = TAxisAngle(orientation);
	keyframe->time = time;
	if (parameters)
	{
		keyframe->parameters.tension = parameters->tension;
		keyframe->parameters.continuity = parameters->continuity;
		keyframe->parameters.bias = parameters->bias;
	}

	frames->InsertAtIndex(index, keyframe);
	if (frames == &userFrames)
		Initialize();
}










// Adds a key given as an axis and an angle in radians. It works like the quaternion version above.
void TKBRotSpline::InsertKeyframe(float time, const TAxisAngle& rotation, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames) // FUNCTION: SHH 0x10090950
{
	TQuat orientation(rotation);
	InsertKeyframe(time, orientation, parameters, allowDuplicates, frames);
}
// Takes the key at the given time out and recalculates the curve. The removed key is not freed.
void TKBRotSpline::RemoveKeyframe(float time) // FUNCTION: SHH 0x1008ef10
{
	TArray<T_Keyframe*>& frames = userFrames;
	int index;
	for (index = 0; index < frames.Length(); ++index)
	{
		if (!(MAbs(time - frames[index]->time) > 0.000001f))
			break;
	}

	if (index != frames.Length())
	{
		frames.Remove(index);
		Initialize();
	}
}










// Calculates the rotation at a time, which wraps around if the spline is looped and stops at the first or last
// key otherwise. Unlike the position spline, it crashes if there are no keys.
void TKBRotSpline::Interpolate(float t, TQuat& interpolation) // FUNCTION: SHH 0x1008e3c0
{
	if (userFrames.Length() == 1)
	{
		interpolation = GetKeyframe(0)->orientation;
		return;
	}

	if (!rotSplineInfo->numSegments)
		return;

	TKBRotKeyframe* lastRotKeyframe = GetKeyframe(userFrames.Length() - 1);
	TKBRotKeyframe* firstRotKeyframe = GetKeyframe(0);










	ASSERT(lastRotKeyframe);
	ASSERT(firstRotKeyframe);

	float range = lastRotKeyframe->time - firstRotKeyframe->time;
	if (IsLooped())
	{
		while (t < firstRotKeyframe->time)
			t += range;
		while (t > lastRotKeyframe->time)
			t -= range;
	}
	else
	{
		if (t < firstRotKeyframe->time)
			t = firstRotKeyframe->time;
		if (t > lastRotKeyframe->time)
			t = lastRotKeyframe->time;
	}

	float u = 0.0f;
	TRotSegment* segment = rotSplineInfo->segments;
	if (t > segment->segmentInfo.min)
	{
		int i;
		for (i = 0; i < rotSplineInfo->numSegments; ++i)
		{
			TRotSegment* seg = &rotSplineInfo->segments[i];
			if (t < seg->segmentInfo.max)
			{
				u = (t - seg->segmentInfo.min) / seg->segmentInfo.range;
				segment = seg;
				break;
			}
		}
		if (i == rotSplineInfo->numSegments)
		{
			u = 1.0f;
			segment = &rotSplineInfo->segments[rotSplineInfo->numSegments - 1];
		}
	}
	Interpolation(u, segment, interpolation);
}







// Subtracts two quaternions component by component; used for the logarithms in Initialize().
static inline TQuat QuatDifference(const TQuat& a, const TQuat& b)
{
	return TQuat(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}
void TKBRotSpline::Initialize() // FUNCTION: SHH 0x100909a0
{
	if (userFrames.Length() < 2)
	{
		return;
	}

	int numFrames = userFrames.Length();

	TKBRotKeyframe* lastRotKeyframe = GetKeyframe(UserFrameId(numFrames - 1));
	TKBRotKeyframe* firstRotKeyframe = GetKeyframe(UserFrameId(0));

	ASSERT(lastRotKeyframe);
	ASSERT(firstRotKeyframe);



	ClearAndDelete(enterFrames);

	if (IsLooped())
	{
		TKBRotKeyframe* rotKeyframe1 = GetKeyframe(UserFrameId(numFrames - 1));
		TKBRotKeyframe* rotKeyframe2 = GetKeyframe(UserFrameId(numFrames - 2));

		float time1 = firstRotKeyframe->time - (lastRotKeyframe->time - rotKeyframe1->time);
		float time2 = time1 - (rotKeyframe1->time - rotKeyframe2->time);

		InsertKeyframe(time2, rotKeyframe2->orientation, &rotKeyframe2->parameters, true, &enterFrames);
	}

	else
	{
		InsertKeyframe(firstRotKeyframe->time, firstRotKeyframe->orientation, &firstRotKeyframe->parameters, true, &enterFrames);
	}



	ClearAndDelete(exitFrames);

	if (IsLooped())
	{
		TKBRotKeyframe* rotKeyframe1 = GetKeyframe(UserFrameId(1));
		TKBRotKeyframe* rotKeyframe2 = GetKeyframe(UserFrameId(2));

		float time1 = lastRotKeyframe->time + (rotKeyframe1->time - firstRotKeyframe->time);
		float time2 = time1 + (rotKeyframe2->time - rotKeyframe1->time);
		// The original calculates the second wrapped time but inserts only the first.
		InsertKeyframe(time1, rotKeyframe1->orientation, &rotKeyframe1->parameters, true, &exitFrames);
	}
	else
	{
		InsertKeyframe(lastRotKeyframe->time, lastRotKeyframe->orientation, &lastRotKeyframe->parameters, true, &exitFrames);
	}


	keyframes.Clear();





	for (int i = 0; i < enterFrames.Length(); ++i)
		keyframes.Add(enterFrames[i]);

	for (int i = 0; i < userFrames.Length(); ++i)
		keyframes.Add(userFrames[i]);

	for (int i = 0; i < exitFrames.Length(); ++i)
		keyframes.Add(exitFrames[i]);



	if (rotSplineInfo)
	{
		Terminate();
	}

	rotSplineInfo = new TRotSplineInfo;



	rotSplineInfo->numSegments = keyframes.Length() - 3;
	rotSplineInfo->segments = new TRotSegment[rotSplineInfo->numSegments];





	TKBRotKeyframe* keys[4];
	int keyIndices[4] = { 0, 1, 2, 3 };
	for (; keyIndices[0] < rotSplineInfo->numSegments;
		++keyIndices[0], ++keyIndices[1], ++keyIndices[2], ++keyIndices[3])
	{
		keys[0] = rtti_cast<TKBRotKeyframe>(keyframes[keyIndices[0]]);
		ASSERT(keys[0]);

		keys[1] = rtti_cast<TKBRotKeyframe>(keyframes[keyIndices[1]]);
		ASSERT(keys[1]);

		keys[2] = rtti_cast<TKBRotKeyframe>(keyframes[keyIndices[2]]);
		ASSERT(keys[2]);

		keys[3] = rtti_cast<TKBRotKeyframe>(keyframes[keyIndices[3]]);
		ASSERT(keys[3]);



		TQuat q1 = keys[0]->orientation;
		TQuat q2 = keys[1]->orientation;
		TQuat q3 = keys[2]->orientation;
		TQuat q4 = keys[3]->orientation;

		float dot1 = q2.x * q3.x + q2.y * q3.y + q2.z * q3.z + q2.w * q3.w;

		if (dot1 < 0.0f)
		{
			q3.Set(-q3.x, -q3.y, -q3.z, -q3.w);
			keys[2]->orientation = q3;
			keys[2]->rotation = MAxisAngFromQuat(q3);
		}



		TQuat log1 = MQuatLogN(MQuatInverse(q1) * q2);
		TQuat log2 = MQuatLogN(MQuatInverse(q2) * q3);
		TQuat log3 = MQuatLogN(MQuatInverse(q3) * q4);



		float oppNegTension1 = 1.0 - keys[1]->parameters.tension;
		float oppNegContinuity1 = 1.0 - keys[1]->parameters.continuity;
		float oppPosContinuity1 = 1.0 + keys[1]->parameters.continuity;
		float oppNegBias1 = 1.0 - keys[1]->parameters.bias;
		float oppPosBias1 = 1.0 + keys[1]->parameters.bias;

		ASSERT(keys[2]->time > keys[0]->time);
		float adjoin1 = (2.0 * (keys[2]->time - keys[1]->time)) / (keys[2]->time - keys[0]->time);

		float outMultiplier1 = 0.5 * adjoin1 * oppNegTension1 * oppPosContinuity1 * oppPosBias1;
		float outMultiplier2 = 0.5 * adjoin1 * oppNegTension1 * oppNegContinuity1 * oppNegBias1;

		TQuat outTangent = log1 * outMultiplier1 + log2 * outMultiplier2;



		float oppNegTension2 = 1.0 - keys[2]->parameters.tension;
		float oppNegContinuity2 = 1.0 - keys[2]->parameters.continuity;
		float oppPosContinuity2 = 1.0 + keys[2]->parameters.continuity;
		float oppNegBias2 = 1.0 - keys[2]->parameters.bias;
		float oppPosBias2 = 1.0 + keys[2]->parameters.bias;

		ASSERT(keys[3]->time > keys[1]->time);
		float adjoin2 = (2.0 * (keys[2]->time - keys[1]->time)) / (keys[3]->time - keys[1]->time);

		float inMultiplier1 = 0.5 * adjoin2 * oppNegTension2 * oppNegContinuity2 * oppPosBias2;
		float inMultiplier2 = 0.5 * adjoin2 * oppNegTension2 * oppPosContinuity2 * oppNegBias2;

		TQuat inTangent = log2 * inMultiplier1 + log3 * inMultiplier2;



		TRotSegment* segment = &rotSplineInfo->segments[keyIndices[0]];

		TQuat exp1 = QuatDifference(outTangent, log2);
		TQuat exp2 = QuatDifference(log2, inTangent);

		segment->cvs[0] = q2;

		segment->cvs[1] = q2 * MQuatExp(exp1 * 0.5f);
		segment->cvs[2] = q3 * MQuatExp(exp2 * 0.5f);

		segment->cvs[3] = q3;

		segment->segmentInfo.min = keys[1]->time;
		segment->segmentInfo.max = keys[2]->time;
		segment->segmentInfo.range = segment->segmentInfo.max - segment->segmentInfo.min;
	}
}


// Frees the calculated segments. The keys stay.
void TKBRotSpline::Terminate() // FUNCTION: SHH 0x1008b580
{
	delete rotSplineInfo;
	rotSplineInfo = 0;
}
// Calculates the rotation at u: a direct blend near the ends of the segment, the curve in the middle.
void TKBRotSpline::Interpolation(float u, TRotSegment* segment, TQuat& interpolation) // FUNCTION: SHH 0x1008b5b0
{
	float blend = 4.0 * (1.0 - u) * u;
	interpolation = MQuatSlerp(MQuatSlerp(segment->cvs[0], segment->cvs[3], u, true),
		MQuatSquad(segment->cvs[0], segment->cvs[1], segment->cvs[2], segment->cvs[3], u), blend, false);
}
































// FUNCTION: SHH 0x1008a450 ??0TErrorString@@QAE@PBD@Z
// FUNCTION: SHH 0x1008a480 ??0TVectorP@@QAE@XZ
// FUNCTION: SHH 0x1008a490 ??0TVectorP@@QAE@MMM@Z
// FUNCTION: SHH 0x1008a4c0 ??0TVectorP@@QAE@ABUTVector@@@Z
// FUNCTION: SHH 0x1008a4e0 ??GTVectorP@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x1008a560 ?LengthSquared@TVectorP@@QBEMXZ
// FUNCTION: SHH 0x1008a590 ?IsZero@TVectorP@@QBE_NXZ
// FUNCTION: SHH 0x1008a5e0 ??0TQuat@@QAE@ABUTAxisAngle@@@Z
// FUNCTION: SHH 0x1008a600 ?Set@TQuat@@QAEXMMMM@Z
// FUNCTION: SHH 0x1008a640 ??HTQuat@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x1008a8b0 ??0TPlane@@QAE@XZ
// FUNCTION: SHH 0x1008a8c0 ??0TRTTI@@QAE@XZ
// FUNCTION: SHH 0x1008a8d0 ?GetRTTI@TRTTI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a8f0 ?GetTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a920 ?IsTypeOf@TRTTI@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008a960 ?GetParentTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a980 ?GetTypeName@TRTTI@@UAEPBDXZ
// FUNCTION: SHH 0x1008a990 ??1TRTTI@@UAE@XZ
// FUNCTION: SHH 0x1008a9a0 ??_GTRTTI@@UAEPAXI@Z
// FUNCTION: SHH 0x1008a9d0 ??0TSegmentInfo@@QAE@XZ
// FUNCTION: SHH 0x1008aa00 ??1TSegmentInfo@@UAE@XZ
// FUNCTION: SHH 0x1008aa10 ??_GTSegmentInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x1008aa40 ??0TPosSegment@@QAE@XZ
// FUNCTION: SHH 0x1008aa70 ??1TPosSegment@@UAE@XZ
// FUNCTION: SHH 0x1008aa90 ??0TPosSplineInfo@@QAE@XZ
// FUNCTION: SHH 0x1008aab0 ??1TPosSplineInfo@@UAE@XZ
// FUNCTION: SHH 0x1008ab10 ??_ETPosSplineInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x1008ab80 ??1TRotSegment@@UAE@XZ
// FUNCTION: SHH 0x1008aba0 ??0TRotSplineInfo@@QAE@XZ
// FUNCTION: SHH 0x1008abc0 ??1TRotSplineInfo@@UAE@XZ
// FUNCTION: SHH 0x1008abf0 ??_ETRotSplineInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x1008ac50 ??0T_Keyframe@@QAE@XZ
// FUNCTION: SHH 0x1008ac60 ?GetRTTI@T_Keyframe@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008ac80 ?GetTypeInfo@T_Keyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008acb0 ?IsTypeOf@T_Keyframe@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008ad40 ?GetParentTypeInfo@T_Keyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008ad70 ?GetTypeName@T_Keyframe@@UAEPBDXZ
// FUNCTION: SHH 0x1008ad80 ??1T_Keyframe@@UAE@XZ
// FUNCTION: SHH 0x1008ad90 ??_ET_Keyframe@@UAEPAXI@Z
// FUNCTION: SHH 0x1008adc0 ??0TPositionKeyframe@@QAE@XZ
// FUNCTION: SHH 0x1008add0 ?GetRTTI@TPositionKeyframe@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008adf0 ?GetTypeInfo@TPositionKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008ae20 ?IsTypeOf@TPositionKeyframe@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008ae90 ?GetParentTypeInfo@TPositionKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008aec0 ?GetTypeName@TPositionKeyframe@@UAEPBDXZ
// FUNCTION: SHH 0x1008aed0 ??1TPositionKeyframe@@UAE@XZ
// FUNCTION: SHH 0x1008aee0 ??_GTPositionKeyframe@@UAEPAXI@Z
// FUNCTION: SHH 0x1008af10 ??1TRotKeyframe@@UAE@XZ
// FUNCTION: SHH 0x1008af20 ??0TKBParameters@@QAE@XZ
// FUNCTION: SHH 0x1008af50 ??1TKBParameters@@UAE@XZ
// FUNCTION: SHH 0x1008af60 ??_GTKBParameters@@UAEPAXI@Z
// FUNCTION: SHH 0x1008af90 ?GetRTTI@TKBPosKeyframe@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008afb0 ??0TKBPosKeyframe@@QAE@XZ
// FUNCTION: SHH 0x1008afe0 ?GetTypeInfo@TKBPosKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008b010 ?IsTypeOf@TKBPosKeyframe@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008b080 ?GetParentTypeInfo@TKBPosKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008b0b0 ?GetTypeName@TKBPosKeyframe@@UAEPBDXZ
// FUNCTION: SHH 0x1008b0c0 ??1TKBPosKeyframe@@UAE@XZ
// FUNCTION: SHH 0x1008b0e0 ??_ETKBPosKeyframe@@UAEPAXI@Z
// FUNCTION: SHH 0x1008b110 ?GetRTTI@TKBRotKeyframe@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008b130 ??_ETPosSegment@@UAEPAXI@Z
// FUNCTION: SHH 0x1008b510 ??_ETRotSegment@@UAEPAXI@Z
// FUNCTION: SHH 0x1008b670 ?Length@?$TArray@PAUT_Keyframe@@@@QBEHXZ
// FUNCTION: SHH 0x1008b680 ??$rtti_cast@UTKBPosKeyframe@@@@YAPAUTKBPosKeyframe@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1008b6c0 ??$rtti_cast@UTKBRotKeyframe@@@@YAPAUTKBRotKeyframe@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1008b700 ?IsPtrType@?$type_utils@PAUT_Keyframe@@@@SA_NXZ
// FUNCTION: SHH 0x1008b710 ?IsInGlobalHeap@?$type_utils@PAUT_Keyframe@@@@SA_NPBUT_Keyframe@@@Z
// FUNCTION: SHH 0x1008b720 ?Begin@?$TArray@PAUT_Keyframe@@@@QAEPAPAUT_Keyframe@@XZ
// FUNCTION: SHH 0x1008b730 ?End@?$TArray@PAUT_Keyframe@@@@QAEPAPAUT_Keyframe@@XZ
// FUNCTION: SHH 0x1008b740 ?At@?$TArray@PAUT_Keyframe@@@@QAEAAPAUT_Keyframe@@H@Z
// FUNCTION: SHH 0x1008b800 ?At@?$TArray@PAUT_Keyframe@@@@QBEABQAUT_Keyframe@@H@Z
// FUNCTION: SHH 0x1008b8c0 ?Capacity@?$TArray@PAUT_Keyframe@@@@QBEHXZ
// FUNCTION: SHH 0x1008b8d0 ?Allocate@?$TArray@PAUT_Keyframe@@@@CAPAPAUT_Keyframe@@H@Z
// FUNCTION: SHH 0x1008b900 ??$DestroyOpt@PAPAUT_Keyframe@@@detail@opt@@YAXPAPAUT_Keyframe@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1008b910 ??$MoveBackwardsOpt@PAUT_Keyframe@@@detail@opt@@YAXPAPAUT_Keyframe@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1008b940 ??$UninitializedCopyOpt@PAPAUT_Keyframe@@PAPAU1@@detail@opt@@YAXPAPAUT_Keyframe@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1008b970 ??$MoveOpt@PAUT_Keyframe@@@detail@opt@@YAXPAPAUT_Keyframe@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x1008b9d0 ??0TVector@@QAE@ABUTVectorP@@@Z
// FUNCTION: SHH 0x1008ba00 ??0TPlane@@QAE@ABUTVector@@0@Z
// FUNCTION: SHH 0x1008bab0 ?DistanceToPlane@TPlane@@QBEMABUTVector@@@Z
// FUNCTION: SHH 0x1008bb20 ??_FTQuat@@QAEXXZ
// FUNCTION: SHH 0x1008bb30 ??0TRotKeyframe@@QAE@XZ
// FUNCTION: SHH 0x1008bb40 ?GetRTTI@TRotKeyframe@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008bb60 ?GetTypeInfo@TRotKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008bb90 ?IsTypeOf@TRotKeyframe@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008bc00 ?GetParentTypeInfo@TRotKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008bc30 ?GetTypeName@TRotKeyframe@@UAEPBDXZ
// FUNCTION: SHH 0x1008bc40 ??_ETRotKeyframe@@UAEPAXI@Z
// FUNCTION: SHH 0x1008bc70 ??0TKBRotKeyframe@@QAE@XZ
// FUNCTION: SHH 0x1008bca0 ?GetTypeInfo@TKBRotKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008bcd0 ?IsTypeOf@TKBRotKeyframe@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008bd40 ?GetParentTypeInfo@TKBRotKeyframe@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008bd70 ?GetTypeName@TKBRotKeyframe@@UAEPBDXZ
// FUNCTION: SHH 0x1008bd80 ??1TKBRotKeyframe@@UAE@XZ
// FUNCTION: SHH 0x1008bda0 ??_GTKBRotKeyframe@@UAEPAXI@Z
// FUNCTION: SHH 0x1008c090 ??A?$TArray@PAUT_Keyframe@@@@QAEAAPAUT_Keyframe@@H@Z
// FUNCTION: SHH 0x1008c0a0 ??A?$TArray@PAUT_Keyframe@@@@QBEABQAUT_Keyframe@@H@Z
// FUNCTION: SHH 0x1008c0b0 ??$Destroy@PAPAUT_Keyframe@@@opt@@YAXPAPAUT_Keyframe@@0@Z
// FUNCTION: SHH 0x1008c0c0 ??$MoveBackwards@PAPAUT_Keyframe@@PAPAU1@@opt@@YAXPAPAUT_Keyframe@@00@Z
// FUNCTION: SHH 0x1008c0f0 ??$UninitializedCopy@PAPAUT_Keyframe@@PAPAU1@@opt@@YAXPAPAUT_Keyframe@@00@Z
// FUNCTION: SHH 0x1008c120 ??$Move@PAPAUT_Keyframe@@PAPAU1@@opt@@YAXPAPAUT_Keyframe@@00@Z
// FUNCTION: SHH 0x1008c150 ??0TRotSegment@@QAE@XZ

// FUNCTION: SHH 0x1008e6b0 ?Clear@?$TArray@PAUT_Keyframe@@@@QAEXXZ
// FUNCTION: SHH 0x1008e6e0 ??$ClearAndDelete@U?$TArray@PAUT_Keyframe@@@@@@YAXAAU?$TArray@PAUT_Keyframe@@@@@Z
// FUNCTION: SHH 0x1008e760 ?Erase@?$TArray@PAUT_Keyframe@@@@QAEXPAPAUT_Keyframe@@0@Z
// FUNCTION: SHH 0x1008e7d0 ?MoveToNewBuffer@?$TArray@PAUT_Keyframe@@@@AAEXXZ
// FUNCTION: SHH 0x1008e830 ?SetAllocLength@?$TArray@PAUT_Keyframe@@@@QAEXH@Z
// FUNCTION: SHH 0x1008edc0 ?Remove@?$TArray@PAUT_Keyframe@@@@QAE_NH@Z
// FUNCTION: SHH 0x1008edf0 ?Expand@?$TArray@PAUT_Keyframe@@@@AAEXH@Z
// FUNCTION: SHH 0x1008efc0 ?Add@?$TArray@PAUT_Keyframe@@@@QAEHABQAUT_Keyframe@@@Z
// FUNCTION: SHH 0x1008f0b0 ?Insert@?$TArray@PAUT_Keyframe@@@@QAEPAPAUT_Keyframe@@PAPAU2@ABQAU2@@Z

// FUNCTION: SHH 0x1008f290 ?InsertAtIndex@?$TArray@PAUT_Keyframe@@@@QAEXHABQAUT_Keyframe@@@Z

// Converts a quaternion to an axis of length 1 and an angle in radians. The quaternion is normalized first. If
// there is no visible rotation, the axis is zero.
inline TAxisAngle::TAxisAngle(const TQuat& q) // FUNCTION: SHH 0x1008a6e0
{
	TQuat qn;
	qn.Set(q.x, q.y, q.z, q.w);
	qn.Normalize();

	float omega = MACos(qn.w);
	float s = MSin(omega);
	w = 2.0 * omega;

	if (MAbs(s) > 0.000001f)
	{
		float invs = 1.0 / s;
		Set(qn.x * invs, qn.y * invs, qn.z * invs, w);
	}
	else
	{
		Set(0.0f, 0.0f, 0.0f, w);
	}
}
