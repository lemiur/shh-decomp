#ifndef TXMLSERIALIZATIONDELEGATES_HPP
#define TXMLSERIALIZATIONDELEGATES_HPP

#include "StdString.h"
#include "StdIDString.hpp"

inline void XML_SerializationDelegate(TString& output, bool data) { output = data ? "true" : "false"; }
inline void XML_SerializationDelegate(TString& output, unsigned char data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, int data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned int data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, short data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned short data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, float data) { output.Set("%f", data); }
inline void XML_SerializationDelegate(TString& output, const TString& data) { output = data; }

template <class T>
inline void GetIntValue(T& data, const TString& input)
{
	if (StrNICmp(input.GetBufPtr(), "true", 4) == 0)
		data = 1;
	else if (StrNICmp(input.GetBufPtr(), "false", 5) == 0)
		data = 0;
	else
		data = static_cast<T>(input.ToInt());
}

inline void XML_DeserializationDelegate(bool& output, const TString& input)
{
	output = StrICmp(input.GetBufPtr(), "true") == 0 || StrICmp(input.GetBufPtr(), "1") == 0;
}

inline void XML_DeserializationDelegate(unsigned char& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(float& output, const TString& input) { output = input.ToFloat(); }
inline void XML_DeserializationDelegate(TString& output, const TString& input) { output = input; }

inline void XML_SerializationDelegate(TString& output, const TIDString& data) { output = data.ToString(); }
inline void XML_DeserializationDelegate(TIDString& output, const TString& input) { output = TIDString(input); }


struct TXMLPropertyFormatter;





















template <class T>
inline void XML_SerializationDelegate(T& data, TXMLPropertyFormatter& f)
{
	data.XML_Serialize(f);
}

// Specialised out of line further down the original file (TVector at 84, TMatrix4 at 224, TQuat at 349,
// TAxisAngle at 360, TRGB at 382, TRGBA at 392, TRectangle at 403).
struct TVector;
struct TMatrix4;
struct TQuat;
struct TAxisAngle;
struct TRGB;
struct TRGBA;
struct TRectangle;
template <> void XML_SerializationDelegate<TVector>(TVector& vector, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TMatrix4>(TMatrix4& matrix, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TQuat>(TQuat& quat, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TAxisAngle>(TAxisAngle& aa, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TRGB>(TRGB& rgb, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TRGBA>(TRGBA& rgba, TXMLPropertyFormatter& f);
template <> void XML_SerializationDelegate<TRectangle>(TRectangle& rect, TXMLPropertyFormatter& f);

// txmlserializationdelegates.hpp:421
struct TBoxBound
{
	float m_length;
	float m_width;
	float m_height;
	TBoxBound() : m_length(0.0f), m_width(0.0f), m_height(0.0f) {}
	void XML_Serialize(TXMLPropertyFormatter& f);
};

// txmlserializationdelegates.hpp:447
struct TSphereBound
{
	float m_radius;
	TSphereBound() : m_radius(0.0f) {}
	void XML_Serialize(TXMLPropertyFormatter& f);
};

// txmlserializationdelegates.hpp:471
struct TCylinderBound
{
	float m_height;
	float m_radius;
	TCylinderBound() : m_height(0.0f), m_radius(0.0f) {}
	void XML_Serialize(TXMLPropertyFormatter& f);
};

// txmlserializationdelegates.hpp:498
struct TBounds
{
	TIDString m_idsType;
	TBoxBound m_box;
	TSphereBound m_sphere;
	TCylinderBound m_cylinder;
	void XML_Serialize(TXMLPropertyFormatter& f);
};

#include "StdColor.h"
#include "TXMLPropertyFormatter.h"

template <>
inline void XML_SerializationDelegate<TRGB>(TRGB& rgb, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10370620
{
	f.XML_Attr("r", rgb.r);
	f.XML_Attr("g", rgb.g);
	f.XML_Attr("b", rgb.b);
}

#endif
