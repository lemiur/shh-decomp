#ifndef TXMLSERIALIZATIONDELEGATES_HPP
#define TXMLSERIALIZATIONDELEGATES_HPP

#include "StdString.h"
#include "StdIDString.hpp"
// Converts a value to the text that stands for it in an XML file; one overload per basic type.
inline void XML_SerializationDelegate(TString& output, bool data) { output = data ? "true" : "false"; }
inline void XML_SerializationDelegate(TString& output, unsigned char data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, int data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned int data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, short data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned short data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, float data) { output.Set("%f", data); }
inline void XML_SerializationDelegate(TString& output, const TString& data) { output = data; }
// Reads an integer. Text that starts with "true" or "false", in any case, counts as 1 or 0.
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
// Reads a bool: "true", in any case, and "1" are true, everything else is false.
inline void XML_DeserializationDelegate(bool& output, const TString& input)
{
	output = StrICmp(input.GetBufPtr(), "true") == 0 ? true : StrICmp(input.GetBufPtr(), "1") == 0;
}
// Converts XML text back to a value; one overload per basic type.
inline void XML_DeserializationDelegate(unsigned char& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(float& output, const TString& input) { output = input.ToFloat(); }
inline void XML_DeserializationDelegate(TString& output, const TString& input) { output = input; }
// ID strings appear in XML as their plain text.
inline void XML_SerializationDelegate(TString& output, const TIDString& data) { output = data.ToString(); }
inline void XML_DeserializationDelegate(TIDString& output, const TString& input) { output = TIDString(input); }


struct TXMLPropertyFormatter;




















// Passes the object on to its own XML_Serialize(). Types without such a function have a specialization.
template <class T>
inline void XML_SerializationDelegate(T& data, TXMLPropertyFormatter& f)
{
	data.XML_Serialize(f);
}

// Specialised further down the original file (TVector at 84, TMatrix4 at 224, TQuat at 349,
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
#include "StdSimple.h"
// Reads or writes a color as the attributes r, g and b.
template <>
inline void XML_SerializationDelegate<TRGB>(TRGB& rgb, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10370620
{
	f.XML_Attr("r", rgb.r);
	f.XML_Attr("g", rgb.g);
	f.XML_Attr("b", rgb.b);
}
// Reads or writes a color as the attributes r, g, b and a.
template <>
inline void XML_SerializationDelegate<TRGBA>(TRGBA& rgba, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e7e5e0
{
	f.XML_Attr("r", rgba.r);
	f.XML_Attr("g", rgba.g);
	f.XML_Attr("b", rgba.b);
	f.XML_Attr("a", rgba.a);
}
// Reads or writes a rectangle as position x and y, width w and height h.
template <>
inline void XML_SerializationDelegate<TRectangle>(TRectangle& rect, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102e92f0
{
	f.XML_Attr("x", rect.x);
	f.XML_Attr("y", rect.y);
	f.XML_Attr("w", rect.width);
	f.XML_Attr("h", rect.height);
}

#include "StdMathQuat.h"
// Reads or writes a vector as the attributes x, y and z.
template <>
inline void XML_SerializationDelegate<TVector>(TVector& vector, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102e2bd0
{
	f.XML_Attr("x", vector.x);
	f.XML_Attr("y", vector.y);
	f.XML_Attr("z", vector.z);
}
// Reads or writes a quaternion as the attributes x, y, z and w.
template <>
inline void XML_SerializationDelegate<TQuat>(TQuat& quat, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102e8cb0
{
	f.XML_Attr("x", quat.x);
	f.XML_Attr("y", quat.y);
	f.XML_Attr("z", quat.z);
	f.XML_Attr("w", quat.w);
}
// Reads or writes a rotation as the attributes x, y and z of the axis and the angle.
template <>
inline void XML_SerializationDelegate<TAxisAngle>(TAxisAngle& aa, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102e8e70
{
	f.XML_Attr("x", aa.x);
	f.XML_Attr("y", aa.y);
	f.XML_Attr("z", aa.z);
	f.XML_Attr("angle", aa.w);
}
// Reads or writes the length, width and height of the box.
inline void TBoxBound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103e1420
{
	f.XML_Attr("Length", m_length);
	f.XML_Attr("Width", m_width);
	f.XML_Attr("Height", m_height);
}
// Reads or writes the radius of the sphere.
inline void TSphereBound::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Radius", m_radius);
}
// Reads or writes the height and radius of the cylinder.
inline void TCylinderBound::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("Height", m_height);
	f.XML_Attr("Radius", m_radius);
}

#include "StdMathMatrix.h"
















// Reads a matrix in any of several forms: axis vectors and position under three sets of names, or a position
// with Euler angles in degrees (six orders), a quaternion or an axis with angle. A rotation of zero counts as
// missing. Any other rotation replaces the whole matrix, so the position must then come from "math:Position".
template <>
inline void XML_SerializationDelegate<TMatrix4>(TMatrix4& matrix, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102e7540
{
	f.XML_Element("math:Vector3", matrix.rx, "rx");
	f.XML_Element("math:Vector3", matrix.ry, "ry");
	f.XML_Element("math:Vector3", matrix.rz, "rz");
	f.XML_Element("math:Vector3", matrix.rl, "rl");

	f.XML_Element("math:XVector", matrix.rx);
	f.XML_Element("math:YVector", matrix.ry);
	f.XML_Element("math:ZVector", matrix.rz);
	f.XML_Element("math:LVector", matrix.rl);

	f.XML_Element("math:Right", matrix.rx);
	f.XML_Element("math:Up", matrix.ry);
	f.XML_Element("math:Look", matrix.rz);
	f.XML_Element("math:At", matrix.rl);

	TVector pos;
	pos.Set(0.0f, 0.0f, 0.0f);
	f.XML_Element("math:Position", pos);
	if (pos.IsNonZero()) matrix.rl = pos;
	TVector rot;
	rot.Set(0.0f, 0.0f, 0.0f);
	f.XML_Element("math:Vector3", rot, "xyz");
	f.XML_Element("math:XYZRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		Matrix4Construct(matrix, rot.x, rot.y, rot.z, pos);
		return;
	}
	f.XML_Element("math:Vector3", rot, "xzy");
	f.XML_Element("math:XZYRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		TMatrix3 mXRot, mYRot, mZRot, mRes;
		Matrix3Construct(mXRot, rot.x, 0.0f, 0.0f);
		Matrix3Construct(mYRot, 0.0f, rot.y, 0.0f);
		Matrix3Construct(mZRot, 0.0f, 0.0f, rot.z);
		mRes = mXRot * mZRot * mYRot;
		matrix = TMatrix4(mRes, pos);
		return;
	}
	f.XML_Element("math:Vector3", rot, "yxz");
	f.XML_Element("math:YXZRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		TMatrix3 mXRot, mYRot, mZRot, mRes;
		Matrix3Construct(mXRot, rot.x, 0.0f, 0.0f);
		Matrix3Construct(mYRot, 0.0f, rot.y, 0.0f);
		Matrix3Construct(mZRot, 0.0f, 0.0f, rot.z);
		mRes = mYRot * mXRot * mZRot;
		matrix = TMatrix4(mRes, pos);
		return;
	}
	f.XML_Element("math:Vector3", rot, "yzx");
	f.XML_Element("math:YZXRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		TMatrix3 mXRot, mYRot, mZRot, mRes;
		Matrix3Construct(mXRot, rot.x, 0.0f, 0.0f);
		Matrix3Construct(mYRot, 0.0f, rot.y, 0.0f);
		Matrix3Construct(mZRot, 0.0f, 0.0f, rot.z);
		mRes = mYRot * mZRot * mXRot;
		matrix = TMatrix4(mRes, pos);
		return;
	}
	f.XML_Element("math:Vector3", rot, "zxy");
	f.XML_Element("math:ZXYRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		TMatrix3 mXRot, mYRot, mZRot, mRes;
		Matrix3Construct(mXRot, rot.x, 0.0f, 0.0f);
		Matrix3Construct(mYRot, 0.0f, rot.y, 0.0f);
		Matrix3Construct(mZRot, 0.0f, 0.0f, rot.z);
		mRes = mZRot * mXRot * mYRot;
		matrix = TMatrix4(mRes, pos);
		return;
	}
	f.XML_Element("math:Vector3", rot, "zyx");
	f.XML_Element("math:ZYXRotation", rot);
	if (rot.IsNonZero())
	{
		rot *= 0.017453292f;
		TMatrix3 mXRot, mYRot, mZRot, mRes;
		Matrix3Construct(mXRot, rot.x, 0.0f, 0.0f);
		Matrix3Construct(mYRot, 0.0f, rot.y, 0.0f);
		Matrix3Construct(mZRot, 0.0f, 0.0f, rot.z);
		mRes = mZRot * mYRot * mXRot;
		matrix = TMatrix4(mRes, pos);
		return;
	}


	TQuat quat;
	quat.Identity();
	f.XML_Element("math:Quat", quat);


	if (!quat.IsIdentity())
	{
		TMatrix3 mRes;
		mRes = MMatrix3FromQuat(quat);
		matrix = TMatrix4(mRes, pos);
		return;
	}
	TAxisAngle axisAngle;
	axisAngle.Set(0.0f, 0.0f, 0.0f, 0.0f);
	f.XML_Element("math:AxisAngle", axisAngle);
	if (!axisAngle.IsZero())
	{
		// The original reads the element a second time, into a shadowing local.
		TAxisAngle axisAngle;
		f.XML_Element("math:AxisAngle", axisAngle);
		TMatrix3 mRes;
		mRes = MMatrix3FromQuat(MQuatFromAxisAng(axisAngle));
		matrix = TMatrix4(mRes, pos);
	}
}






















































































































































// Reads or writes the type of the bounds and then the one shape that it names: cylinder, sphere or box.
inline void TBounds::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103e0c70
{
	f.XML_Attr("Type", m_idsType);
	if (m_idsType == TIDStringLiteral("Cylinder"))
		f.XML_Element("bound:Cylinder", m_cylinder);
	else if (m_idsType == TIDStringLiteral("Sphere"))
		f.XML_Element("bound:Sphere", m_sphere);
	else if (m_idsType == TIDStringLiteral("Box"))
		f.XML_Element("bound:Box", m_box);
}

#endif