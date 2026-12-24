// include: c:\slayer\PC
#include "../../StdAudioCurve.h"
#include "StdAudioDebug.h"
#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include <TXMLPropertyFormatter.hpp>
#include "StdDynArray.hpp"
#include "../../StdAudioFilter.h"
#include "XMLHeader.h"
using namespace StdAudio;
namespace StdAudio {
struct CurvePointStruct
{
	float m_fX;
	float m_fY;
	long m_InterpType;
};
}
namespace
{
// Inferred name for the curve-size diagnostic limit.
const int MAX_CURVE_POINTS = 256;
static const char* sg_InterpTypeNames[] = { "Linear", "Shelf", "Edge", "EqualPower", "Falloff", 0 };
static float (*sg_InterpFuncTable[])(float, float, float, float, float) =
{
	StdAudioCurvePoint::__InterpFunction_Linear,
	StdAudioCurvePoint::__InterpFunction_Shelf,
	StdAudioCurvePoint::__InterpFunction_Edge,
	StdAudioCurvePoint::__InterpFunction_EqualPower,
	StdAudioCurvePoint::__InterpFunction_Falloff
};
}
StdAudioCurvePoint::StdAudioCurvePoint() : m_fX(0.0f), m_fY(0.0f), m_InterpType(InterpType_Linear) // FUNCTION: SHH 0x10c2fca0
{
}

// Sets the point's position and how the curve runs from this point to the next one.
StdAudioCurvePoint::StdAudioCurvePoint(float fX, float fY, InterpType interpType) : m_fX(fX), m_fY(fY), m_InterpType(interpType) // FUNCTION: SHH 0x10c2fcf0
{
}

// Nothing to release; a point only holds its own values.
StdAudioCurvePoint::~StdAudioCurvePoint() // FUNCTION: SHH 0x10c2fd30
{
}






// Returns true if both points have the same position and interpolation type.
bool StdAudioCurvePoint::operator==(const StdAudioCurvePoint& ref) const // FUNCTION: SHH 0x10c2fd50
{
	return m_fX == ref.m_fX && m_fY == ref.m_fY && m_InterpType == ref.m_InterpType;
}
// Returns true if the points differ in position or interpolation type.
bool StdAudioCurvePoint::operator!=(const StdAudioCurvePoint& ref) const // FUNCTION: SHH 0x10c2fdc0
{
	return !(m_fX == ref.m_fX && m_fY == ref.m_fY && m_InterpType == ref.m_InterpType);
}

// Reads or writes the point's position and the name of its interpolation type.
void StdAudio::StdAudioCurvePoint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2fe30 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	f.XML_Attr("X", m_fX);
	f.XML_Attr("Y", m_fY);
	f.XML_EnumAttr("InterpType", reinterpret_cast<unsigned int&>(m_InterpType), sg_InterpTypeNames);
}

// Returns the function that computes an interpolation type. An unknown type counts as linear.
float (*StdAudioCurvePoint::GetInterpFunction(InterpType interpType))(float, float, float, float, float) // FUNCTION: SHH 0x10c2fe80
{
	if (interpType < 0 || interpType >= InterpType_Count)
		interpType = InterpType_Linear;
	return sg_InterpFuncTable[interpType];
}


// Returns the name of an interpolation type as used in XML files. An unknown type counts as "Linear".
const char* StdAudioCurvePoint::GetInterpName(InterpType interpType) // FUNCTION: SHH 0x10c2feb0
{
	if (interpType < 0 || interpType >= InterpType_Count)
		interpType = InterpType_Linear;
	return sg_InterpTypeNames[interpType];
}






// Starts without points. GetValue() then returns its input unchanged.
StdAudioCurve::StdAudioCurve() // FUNCTION: SHH 0x10c2fee0
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
}
// Starts without points as well: the points that are passed in are ignored.
StdAudioCurve::StdAudioCurve(StdAudioArray<StdAudioCurvePoint>& points) // FUNCTION: SHH 0x10c2ff40
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
	// NOTE: Retail initializes an empty curve in this overload.
}
StdAudioCurve::StdAudioCurve(StdAudioCurvePoint* pPoints, unsigned int nNumPoints) // FUNCTION: SHH 0x10c2ffa0
{
	m_Type = SA_ITEM_CURVE;
	m_Size = sizeof(StdAudioCurve);
	SetPoints(pPoints, nNumPoints);
}
StdAudioCurve::~StdAudioCurve() // FUNCTION: SHH 0x10c30040
{
	m_Points.Clear();
}

// Reads or writes the settings common to all audio items, and the points of the curve.
void StdAudioCurve::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c300b0
{
	StdAudioItem::XML_Serialize(f);
	TArray<StdAudioCurvePoint> points;
	m_Points.ToTArray(points);
	f.XML_ElementList("Point", points, INT_MAX);
	m_Points.FromTArray(points);
}

// Reads or writes only the points of the curve.
void StdAudioCurve::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c30150
{
	TArray<StdAudioCurvePoint> points;
	m_Points.ToTArray(points);
	f.XML_ElementList("Point", points, INT_MAX);
	m_Points.FromTArray(points);
}








// Adds the points stored in the property data of a configuration file. Returns the size of that data in bytes.
long StdAudioCurve::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c301e0
{
	long nSize = 0;
	long nNumPoints = *reinterpret_cast<const long*>(pProperties);
	pProperties += sizeof(nNumPoints);
	nSize += sizeof(nNumPoints);
	const CurvePointStruct* pPoint = reinterpret_cast<const CurvePointStruct*>(pProperties);
	m_Points.Reserve(nNumPoints);
	for (int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoint)
		m_Points.Add(StdAudioCurvePoint(pPoint->m_fX, pPoint->m_fY,
			static_cast<StdAudioCurvePoint::InterpType>(pPoint->m_InterpType)));
	nSize += nNumPoints * sizeof(CurvePointStruct);
	return nSize;
}



// Inferred name for the byte-order conversion used by the serialized property record.
static inline void SwapCurveWord(char* bytes)
{
	char byte = bytes[0];
	bytes[0] = bytes[3];
	bytes[3] = byte;
	byte = bytes[1];
	bytes[1] = bytes[2];
	bytes[2] = byte;
}
long StdAudioCurve::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c30290
{
	long nSize = 0;
	long nNumPoints = m_Points.Length();
	*reinterpret_cast<long*>(pProperties) = nNumPoints;
	if (bSwapEndian)
		SwapCurveWord(pProperties);
	pProperties += sizeof(nNumPoints);
	nSize += sizeof(nNumPoints);
	CurvePointStruct* pPoint = reinterpret_cast<CurvePointStruct*>(pProperties);
	for (int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoint)
	{
		const StdAudioCurvePoint& pt = m_Points[nPoint];
		pPoint->m_fX = pt.m_fX;
		pPoint->m_fY = pt.m_fY;
		pPoint->m_InterpType = pt.m_InterpType;
		if (bSwapEndian)
		{
			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_fX));

			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_fY));

			SwapCurveWord(reinterpret_cast<char*>(&pPoint->m_InterpType));
		}
	}
	nSize += nNumPoints * sizeof(CurvePointStruct);
	return nSize;
}



// Replaces the curve's points with the given ones, but doesn't copy them: both arrays then share the memory,
// and both free it in the end. The old points are leaked.
void StdAudioCurve::SetPoints(const StdAudioArray<StdAudioCurvePoint>& points) // FUNCTION: SHH 0x10c30460
{
	m_Points = points;
}
void StdAudioCurve::SetPoints(const StdAudioCurvePoint* pPoints, unsigned int nNumPoints) // FUNCTION: SHH 0x10c30490
{
	m_Points.Reserve(nNumPoints);
	for (unsigned int nPoint = 0; nPoint < nNumPoints; ++nPoint, ++pPoints)
		m_Points.Add(*pPoints);
}
int StdAudioCurve::AddPoint(float fX, float fY, StdAudioCurvePoint::InterpType interpType) // FUNCTION: SHH 0x10c30520
{
	int nIndex = GetPosition(fX);
	m_Points.Insert(m_Points.Begin() + nIndex + 1, StdAudioCurvePoint(fX, fY, interpType));
	return nIndex;
}
SA_ERROR StdAudioCurve::SetPoint(int nIndex, float fX, float fY, StdAudioCurvePoint::InterpType interpType) // FUNCTION: SHH 0x10c305d0
{
	if (nIndex < 0 || nIndex >= m_Points.Length())
		return SA_ERROR_OUT_OF_RANGE;
	StdAudioCurvePoint& pt = m_Points[nIndex];
	pt.m_fX = fX;
	pt.m_fY = fY;
	pt.m_InterpType = interpType;
	return SA_ERROR_OK;
}
float StdAudioCurve::GetValue(float fX) const // FUNCTION: SHH 0x10c30640
{
	int nNumPoints = m_Points.Length();
	if (nNumPoints > MAX_CURVE_POINTS)
	{
		STDAUDIO_DEBUG("Insane curve size!");
		return 0.0f;
	}

	if (nNumPoints > 0)
	{
		int nIndex = GetPosition(fX);
		if (nIndex < 0)
			return m_Points[0].m_fY;
		else if (nIndex >= nNumPoints - 1)
			return m_Points[nNumPoints - 1].m_fY;

		const StdAudioCurvePoint& pt1 = m_Points[nIndex];
		if (fX == pt1.m_fX)
			return pt1.m_fY;

		const StdAudioCurvePoint& pt2 = m_Points[nIndex + 1];
		float (*pInterpFunc)(float, float, float, float, float) = StdAudioCurvePoint::GetInterpFunction(pt1.m_InterpType);
		return pInterpFunc(pt1.m_fX, pt1.m_fY, pt2.m_fX, pt2.m_fY, fX);
	}

	return fX;
}


// Returns the index of the last point at or before fX, or -1 if fX lies before the first point. The points must
// be sorted by X.
int StdAudioCurve::GetPosition(float fX) const // FUNCTION: SHH 0x10c307a0
{
	int nNumPoints = m_Points.Length();
	for (int nPoint = nNumPoints - 1; nPoint >= 0; --nPoint)
	{
		const StdAudioCurvePoint& pt = m_Points[nPoint];
		if (pt.m_fX <= fX)
			return nPoint;
	}
	return -1;
}





// Follows a straight line between the two points. If both have the same X, returns the first value.
float StdAudioCurvePoint::__InterpFunction_Linear(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c30810
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaY = fY2 - fY1;

	return fDeltaY * fWeight + fY1;
}



// Keeps the value of the first point until the next point is reached.
float StdAudioCurvePoint::__InterpFunction_Shelf(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308a0
{
	return fY1;
}



// Jumps to the value of the next point as soon as the first point is passed.
float StdAudioCurvePoint::__InterpFunction_Edge(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308b0
{
	return fY2;
}



// Blends between two decibel values so that the sound power, and not the decibel value, changes evenly.
float StdAudioCurvePoint::__InterpFunction_EqualPower(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c308c0
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

	float fPower1 = static_cast<float>(pow(10.0, fY1 / 10.0));
	float fPower2 = static_cast<float>(pow(10.0, fY2 / 10.0));
	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaPower = fPower2 - fPower1;

	float fPower = fPower1 + fDeltaPower * fWeight;

	return log10(fPower) * 10.0f;
}


// Blends between two decibel values so that the sound power multiplied by X changes evenly. The positioner
// passes the squared distance to the listener as X, so equal products at both points follow the inverse-square
// law. Returns the first value if the first point's X is not above 0.
float StdAudioCurvePoint::__InterpFunction_Falloff(float fX1, float fY1, float fX2, float fY2, float fX) // FUNCTION: SHH 0x10c309b0
{
	if (fX1 == fX2)
		return fY1;

	if (fY1 == fY2)
		return fY1;

	if (fX1 <= 0.0f)
		return fY1;

	float fPower1 = static_cast<float>(pow(10.0, fY1 / 10.0));
	float fPower2 = static_cast<float>(pow(10.0, fY2 / 10.0));

	float fScale1 = fPower1 * fX1;
	float fScale2 = fPower2 * fX2;

	float fWeight = (fX - fX1) / (fX2 - fX1);
	float fDeltaScale = fScale2 - fScale1;
	float fScale = fScale1 + fDeltaScale * fWeight;

	float fPower = fScale / fX;

	return log10(fPower) * 10.0f;
}



// FUNCTION: SHH 0x10c30b00 static ValidateName




// FUNCTION: SHH 0x10c31030 ??_EStdAudioCurve@StdAudio@@UAEPAXI@Z
// Verify the compiler-generated deleting destructor with the curve vtable.

// FUNCTION: SHH 0x10c31070 ??1?$StdAudioArray@UStdAudioCurvePoint@StdAudio@@@StdAudio@@QAE@XZ
// Needs the emitted array destructor used in serialization.

// FUNCTION: SHH 0x10c31090 ??0?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAE@XZ
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31110 ??1?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAE@XZ
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31240 ?OnHeapSwitch@?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEXXZ
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31280 ?OnHeapReset@?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEXXZ
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31380 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c314f0 ??_G?$TArray@UStdAudioCurvePoint@StdAudio@@@@UAEPAXI@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31530 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c316d0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c317f0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c319c0 ??$XML_ElementList@UStdAudioCurvePoint@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioCurvePoint@StdAudio@@@@H@Z
// Needs the array or XML instance emitted by curve serialization.
// FUNCTION: SHH 0x10c31a50 ?SetLength@?$TArray@UStdAudioCurvePoint@StdAudio@@@@QAEXHABUStdAudioCurvePoint@StdAudio@@@Z
// Needs the array or XML instance emitted by curve serialization.




