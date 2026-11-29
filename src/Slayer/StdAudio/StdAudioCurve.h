#ifndef STDAUDIOCURVE_H
#define STDAUDIOCURVE_H

#include "StdAudioItem.h"
#include "StdAudioArray.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
struct StdAudioCurvePoint
{
	enum InterpType
	{
		InterpType_Linear = 0,
		InterpType_Shelf = 1,
		InterpType_Edge = 2,
		InterpType_EqualPower = 3,
		InterpType_Falloff = 4,
		InterpType_Count = 5,
	};
	static float __InterpFunction_Linear(float fX1, float fY1, float fX2, float fY2, float fX);
	static float __InterpFunction_Shelf(float fX1, float fY1, float fX2, float fY2, float fX);
	static float __InterpFunction_Edge(float fX1, float fY1, float fX2, float fY2, float fX);
	static float __InterpFunction_EqualPower(float fX1, float fY1, float fX2, float fY2, float fX);
	static float __InterpFunction_Falloff(float fX1, float fY1, float fX2, float fY2, float fX);
	StdAudioCurvePoint();
	StdAudioCurvePoint(float fX, float fY, StdAudioCurvePoint::InterpType interpType);
	virtual ~StdAudioCurvePoint();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c1f340
	static const char* XML_GetName() { return "StdAudioCurve"; }
	bool operator==(const StdAudioCurvePoint& ref) const;
	bool operator!=(const StdAudioCurvePoint& ref) const;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	static float (*GetInterpFunction(StdAudioCurvePoint::InterpType interpType))(float, float, float, float, float);
	static const char* GetInterpName(StdAudioCurvePoint::InterpType interpType);
	float m_fX;
	float m_fY;
	StdAudioCurvePoint::InterpType m_InterpType;
};

struct StdAudioCurve : public StdAudioItem
{
	StdAudioCurve();
	StdAudioCurve(StdAudioArray<StdAudioCurvePoint>& points);
	StdAudioCurve(StdAudioCurvePoint* pPoints, unsigned int nNumPoints);
	virtual ~StdAudioCurve();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	void SetPoints(const StdAudioArray<StdAudioCurvePoint>& points);
	void SetPoints(const StdAudioCurvePoint* pPoints, unsigned int nNumPoints);
	int AddPoint(float fX, float fY, StdAudioCurvePoint::InterpType interpType);
	SA_ERROR SetPoint(int nIndex, float fX, float fY, StdAudioCurvePoint::InterpType interpType);
	float GetValue(float fX) const;
	StdAudioArray<StdAudioCurvePoint> m_Points;
protected:
	int GetPosition(float fX) const;
};
}

#endif
