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


TKBPosKeyframe* TKBPosSpline::GetKeyframe(int slot) // FUNCTION: SHH 0x1008c180
{
	TArray<T_Keyframe*>& frames = userFrames;
	if (slot >= 0)
	{
		if (slot < frames.Length())
			return static_cast<TKBPosKeyframe*>(frames[slot]);
	}

	return 0;
}


const TKBPosKeyframe* TKBPosSpline::GetKeyframe(int slot) const // FUNCTION: SHH 0x1008c1b0
{
	const TArray<T_Keyframe*>& frames = userFrames;
	if (slot >= 0)
	{
		if (slot < frames.Length())
			return static_cast<const TKBPosKeyframe*>(frames[slot]);
	}

	return 0;
}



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
		keyframe->parameters = *parameters;

	frames->InsertAtIndex(index, keyframe);
	if (frames == &userFrames)
		Initialize();
}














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















bool TKBPosSpline::IsEmpty() // STUB: SHH 0x1008c1e0 // The inlined GetKeyframe null path branches in a different order.
{
	if (userFrames.Length() == 1)
	{
		const TVectorP& position = GetKeyframe(0)->position;
		return position.IsZero();
	}
	return false;
}

void TKBPosSpline::Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const // STUB: SHH 0x1008c250 // The inline key lookup and segment-selection branches still differ.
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
			if (fTime < posSplineInfo->segments[i].segmentInfo.max)
			{
				segment = &posSplineInfo->segments[i];
				u = (fTime - segment->segmentInfo.min) / segment->segmentInfo.range;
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










void TKBPosSpline::FirstDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const // STUB: SHH 0x1008c680 // The inline key lookup and first-derivative segment-selection branches still differ.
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
			if (fTime < posSplineInfo->segments[i].segmentInfo.max)
			{
				segment = &posSplineInfo->segments[i];
				u = (fTime - segment->segmentInfo.min) / segment->segmentInfo.range;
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











void TKBPosSpline::SecondDerivative(float fTime, TVector& interpolation, bool bIgnoreLoop) const // STUB: SHH 0x1008ca70 // The inline key lookup and second-derivative segment-selection branches still differ.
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
			if (fTime < posSplineInfo->segments[i].segmentInfo.max)
			{
				segment = &posSplineInfo->segments[i];
				u = (fTime - segment->segmentInfo.min) / segment->segmentInfo.range;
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






























































































































































































































































































































































































































































void TKBPosSpline::Terminate() // FUNCTION: SHH 0x1008b1a0
{
	delete posSplineInfo;
	posSplineInfo = 0;
}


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



void TKBPosSpline::Interpolation(float u, TPosSegment* segment, TVector& interpolation) const // FUNCTION: SHH 0x1008b230
{
	interpolation.x = ((segment->cvs[3].x * u + segment->cvs[2].x) * u + segment->cvs[1].x) * u + segment->cvs[0].x;
	interpolation.y = ((segment->cvs[3].y * u + segment->cvs[2].y) * u + segment->cvs[1].y) * u + segment->cvs[0].y;
	interpolation.z = ((segment->cvs[3].z * u + segment->cvs[2].z) * u + segment->cvs[1].z) * u + segment->cvs[0].z;
}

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







































float TKBPosSpline::Velocity(float u, TPosSegment* segment) // FUNCTION: SHH 0x1008be40
{
	TVector firstDerivative;
	FirstDerivative(u, segment, firstDerivative);
	return sqrtf(firstDerivative.LengthSquared());
}

float TKBPosSpline::Acceleration(float u, TPosSegment* segment) // FUNCTION: SHH 0x1008bf80
{
	TVector secondDerivative;
	SecondDerivative(u, segment, secondDerivative);
	return sqrtf(secondDerivative.LengthSquared());
}



TKBRotKeyframe* TKBRotSpline::GetKeyframe(int slot) // FUNCTION: SHH 0x1008e390
{
	TArray<T_Keyframe*>& frames = userFrames;
	if (slot >= 0)
	{
		if (slot < frames.Length())
			return static_cast<TKBRotKeyframe*>(frames[slot]);
	}

	return 0;
}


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
		keyframe->parameters = *parameters;

	frames->InsertAtIndex(index, keyframe);
	if (frames == &userFrames)
		Initialize();
}















void TKBRotSpline::InsertKeyframe(float time, const TAxisAngle& rotation, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames) // FUNCTION: SHH 0x10090950
{
	TQuat orientation(rotation);
	InsertKeyframe(time, orientation, parameters, allowDuplicates, frames);
}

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











































































































































































































































































void TKBRotSpline::Terminate() // FUNCTION: SHH 0x1008b580
{
	delete rotSplineInfo;
	rotSplineInfo = 0;
}

void TKBRotSpline::Interpolation(float u, TRotSegment* segment, TQuat& interpolation) // STUB: SHH 0x1008b5b0 // The nested quaternion calls stage their weights with different floating-point instructions.
{
	interpolation = MQuatSlerp(MQuatSlerp(segment->cvs[0], segment->cvs[3], u, true),
		MQuatSquad(segment->cvs[0], segment->cvs[1], segment->cvs[2], segment->cvs[3], u),
		4.0f * (1.0f - u) * u, false);
}

template TArray<T_Keyframe*>::TArray();
template int TArray<T_Keyframe*>::Length() const;
template T_Keyframe** TArray<T_Keyframe*>::Begin();
template T_Keyframe** TArray<T_Keyframe*>::End();
template T_Keyframe*& TArray<T_Keyframe*>::At(int);
template T_Keyframe* const& TArray<T_Keyframe*>::At(int) const;
template int TArray<T_Keyframe*>::Capacity() const;
template T_Keyframe** TArray<T_Keyframe*>::Allocate(int);
template T_Keyframe*& TArray<T_Keyframe*>::operator[](int);
template T_Keyframe* const& TArray<T_Keyframe*>::operator[](int) const;
template void TArray<T_Keyframe*>::Clear();
template void TArray<T_Keyframe*>::Erase(T_Keyframe**, T_Keyframe**);
template void TArray<T_Keyframe*>::MoveToNewBuffer();
template void TArray<T_Keyframe*>::SetAllocLength(int);
template bool TArray<T_Keyframe*>::Remove(int);
template void TArray<T_Keyframe*>::Expand(int);
template int TArray<T_Keyframe*>::Add(T_Keyframe* const&);
template T_Keyframe** TArray<T_Keyframe*>::Insert(T_Keyframe**, T_Keyframe* const&);
template void TArray<T_Keyframe*>::InsertAtIndex(int, T_Keyframe* const&);
template bool type_utils<T_Keyframe*>::IsPtrType();
template bool type_utils<T_Keyframe*>::IsInGlobalHeap(const T_Keyframe*);
template TKBPosKeyframe* rtti_cast<TKBPosKeyframe>(TRTTI*);
template TKBRotKeyframe* rtti_cast<TKBRotKeyframe>(TRTTI*);
template void ClearAndDelete(TArray<T_Keyframe*>&);
template void opt::Destroy(T_Keyframe**, T_Keyframe**);
template void opt::UninitializedCopy(T_Keyframe**, T_Keyframe**, T_Keyframe**);
template void opt::Move(T_Keyframe**, T_Keyframe**, T_Keyframe**);
template void opt::detail::DestroyOpt(T_Keyframe**, T_Keyframe**, opt::detail::IsPODTag<true>);
template void opt::detail::UninitializedCopyOpt(T_Keyframe**, T_Keyframe**, T_Keyframe**, opt::detail::IsPODTag<true>);
template void opt::detail::MoveOpt(T_Keyframe**, T_Keyframe**, T_Keyframe**, opt::detail::IsPODTag<true>);

// FUNCTION: SHH 0x1008a450 ??0TErrorString@@QAE@PBD@Z
// FUNCTION: SHH 0x1008a480 ??0TVectorP@@QAE@XZ
// STUB: SHH 0x1008a490 ??0TVectorP@@QAE@MMM@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// FUNCTION: SHH 0x1008a4c0 ??0TVectorP@@QAE@ABUTVector@@@Z
// STUB: SHH 0x1008a4e0 ??GTVectorP@@QBE?AU0@ABU0@@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008a560 ?LengthSquared@TVectorP@@QBEMXZ // The inline copy still needs its original emitting caller.
// FUNCTION: SHH 0x1008a590 ?IsZero@TVectorP@@QBE_NXZ
// FUNCTION: SHH 0x1008a5e0 ??0TQuat@@QAE@ABUTAxisAngle@@@Z
// STUB: SHH 0x1008a600 ?Set@TQuat@@QAEXMMMM@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008a640 ??HTQuat@@QBE?AU0@ABU0@@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008a6e0 ??0TAxisAngle@@QAE@ABUTQuat@@@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008a8b0 ??0TPlane@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// FUNCTION: SHH 0x1008a8c0 ??0TRTTI@@QAE@XZ
// FUNCTION: SHH 0x1008a8d0 ?GetRTTI@TRTTI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a8f0 ?GetTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a920 ?IsTypeOf@TRTTI@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1008a960 ?GetParentTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1008a980 ?GetTypeName@TRTTI@@UAEPBDXZ
// FUNCTION: SHH 0x1008a990 ??1TRTTI@@UAE@XZ
// FUNCTION: SHH 0x1008a9a0 ??_GTRTTI@@UAEPAXI@Z
// STUB: SHH 0x1008a9d0 ??0TSegmentInfo@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008aa00 ??1TSegmentInfo@@UAE@XZ // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008aa10 ??_GTSegmentInfo@@UAEPAXI@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008aa40 ??0TPosSegment@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008aa70 ??1TPosSegment@@UAE@XZ // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008aa90 ??0TPosSplineInfo@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008aab0 ??1TPosSplineInfo@@UAE@XZ // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008ab10 ??_ETPosSplineInfo@@UAEPAXI@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008ab80 ??1TRotSegment@@UAE@XZ // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008aba0 ??0TRotSplineInfo@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008abc0 ??1TRotSplineInfo@@UAE@XZ // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008abf0 ??_ETRotSplineInfo@@UAEPAXI@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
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
// STUB: SHH 0x1008b130 ??_ETPosSegment@@UAEPAXI@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008b510 ??_ETRotSegment@@UAEPAXI@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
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
// STUB: SHH 0x1008b9a0 ?Dot@@YAMABUTVector@@0@Z // The inline copy still needs its original emitting caller.
// FUNCTION: SHH 0x1008b9d0 ??0TVector@@QAE@ABUTVectorP@@@Z
// STUB: SHH 0x1008ba00 ??0TPlane@@QAE@ABUTVector@@0@Z // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008bab0 ?DistanceToPlane@TPlane@@QBEMABUTVector@@@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1008bb20 ??_FTQuat@@QAEXXZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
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
// STUB: SHH 0x1008c150 ??0TRotSegment@@QAE@XZ // The constructor or compiler-generated cleanup still needs its original emitting caller.
// STUB: SHH 0x1008ce20 ?GetTimeFromClosestPosition@TKBPosSpline@@QAEMABUTVector@@@Z // The closest-position search still needs its interval and termination logic.
// STUB: SHH 0x1008d920 ?GetTimeFromClosestPosition@TKBPosSpline@@QAEMABUTVector@@H@Z // The multi-pass closest-position search still needs its interval refinement logic.
// STUB: SHH 0x1008e1a0 ?Length@TKBPosSpline@@IAEMMPAUTPosSegment@@@Z // The arc-length integrator still needs its subdivision and convergence logic.
// STUB: SHH 0x1008e3c0 ?Interpolate@TKBRotSpline@@QAEXMAAUTQuat@@@Z // The rotation evaluator still needs its segment and quaternion blend boundaries.
// FUNCTION: SHH 0x1008e6b0 ?Clear@?$TArray@PAUT_Keyframe@@@@QAEXXZ
// FUNCTION: SHH 0x1008e6e0 ??$ClearAndDelete@U?$TArray@PAUT_Keyframe@@@@@@YAXAAU?$TArray@PAUT_Keyframe@@@@@Z
// FUNCTION: SHH 0x1008e760 ?Erase@?$TArray@PAUT_Keyframe@@@@QAEXPAPAUT_Keyframe@@0@Z
// FUNCTION: SHH 0x1008e7d0 ?MoveToNewBuffer@?$TArray@PAUT_Keyframe@@@@AAEXXZ
// FUNCTION: SHH 0x1008e830 ?SetAllocLength@?$TArray@PAUT_Keyframe@@@@QAEXH@Z
// STUB: SHH 0x1008e920 ?InterpolateByArcLength@TKBPosSpline@@QAEXMAAUTVector@@@Z // The partial arc-length search and inversion still need reconstruction.
// FUNCTION: SHH 0x1008edc0 ?Remove@?$TArray@PAUT_Keyframe@@@@QAE_NH@Z
// FUNCTION: SHH 0x1008edf0 ?Expand@?$TArray@PAUT_Keyframe@@@@AAEXH@Z
// FUNCTION: SHH 0x1008efc0 ?Add@?$TArray@PAUT_Keyframe@@@@QAEHABQAUT_Keyframe@@@Z
// STUB: SHH 0x1008f0b0 ?Insert@?$TArray@PAUT_Keyframe@@@@QAEPAPAUT_Keyframe@@PAPAU2@ABQAU2@@Z // The shared array insertion implementation still needs the retail specialization's emitting caller and layout.
// FUNCTION: SHH 0x1008f290 ?InsertAtIndex@?$TArray@PAUT_Keyframe@@@@QAEXHABQAUT_Keyframe@@@Z
// STUB: SHH 0x1008f4e0 ?Initialize@TKBPosSpline@@IAEXXZ // Endpoint frame ownership and the TCB coefficient construction remain open.
// STUB: SHH 0x100909a0 ?Initialize@TKBRotSpline@@IAEXXZ // Endpoint frame ownership and quaternion tangent construction remain open.
template void opt::MoveBackwards(T_Keyframe**, T_Keyframe**, T_Keyframe**);
template void opt::detail::MoveBackwardsOpt(T_Keyframe**, T_Keyframe**, T_Keyframe**, opt::detail::IsPODTag<true>);
