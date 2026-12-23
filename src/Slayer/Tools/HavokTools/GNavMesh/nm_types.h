#ifndef NM_TYPES_H
#define NM_TYPES_H

#include "../../../Standard/StdArchive.h"

struct TArchive;
// Refers to a nav mesh face by its area and its index in that area. All bits set in either means "none".
struct TNMFaceLocater
{
	static TNMFaceLocater INVALID_LOCATOR;
	unsigned char m_area;
	unsigned short m_face;
	TNMFaceLocater();
	TNMFaceLocater(unsigned char area, unsigned short face);
	void Set(unsigned char area, unsigned short face);
	void SetFaceIndex(unsigned short face);
	unsigned short GetFaceIndex() const { return m_face; }
	void SetAreaIndex(unsigned char area);
	unsigned char GetAreaIndex() const { return m_area; }
	bool IsValid() const;
	void Binary_Serialize(TArchive& archive);
};
// Starts out invalid.
inline TNMFaceLocater::TNMFaceLocater()
	: m_area(static_cast<unsigned char>(-1)), m_face(static_cast<unsigned short>(-1))
{
}
// Refers to a face of the given area.
inline TNMFaceLocater::TNMFaceLocater(unsigned char area, unsigned short face)
	: m_area(area), m_face(face)
{
}
// Changes the area and keeps the face index.
inline void TNMFaceLocater::SetAreaIndex(unsigned char area)
{
	m_area = area;
}
// Returns true when both indexes are set. It does not check that the face exists.
inline bool TNMFaceLocater::IsValid() const
{
	return m_area != static_cast<unsigned char>(-1) && m_face != static_cast<unsigned short>(-1);
}
// Refers to a nav mesh edge by its area and its index in that area. All bits set in either means "none".
struct TNMEdgeLocater
{
	unsigned char m_area;
	unsigned short m_edge;
	TNMEdgeLocater();
	TNMEdgeLocater(unsigned char area, unsigned short edge);
	void Set(unsigned char area, unsigned short edge);
	void SetEdgeIndex(unsigned short edge);
	unsigned short GetEdgeIndex() const { return m_edge; }
	void SetAreaIndex(unsigned char area);
	unsigned char GetAreaIndex() const { return m_area; }
	bool IsValid() const;
	void Binary_Serialize(TArchive& archive);
};
// Returns true when both indexes are set. It does not check that the edge exists.
inline bool TNMEdgeLocater::IsValid() const
{
	return m_area != static_cast<unsigned char>(-1) && m_edge != static_cast<unsigned short>(-1);
}
// Starts out invalid, referring to no edge.
inline TNMEdgeLocater::TNMEdgeLocater()
	: m_area(static_cast<unsigned char>(-1)), m_edge(static_cast<unsigned short>(-1))
{
}
// Refers to an edge of the given area.
inline TNMEdgeLocater::TNMEdgeLocater(unsigned char area, unsigned short edge)
	: m_area(area), m_edge(edge)
{
}
// Makes the locater refer to another face.
inline void TNMFaceLocater::Set(unsigned char area, unsigned short face)
{
	m_area = area;
	m_face = face;
}
// Makes the locater refer to another edge.
inline void TNMEdgeLocater::Set(unsigned char area, unsigned short edge)
{
	m_area = area;
	m_edge = edge;
}
// Reads or writes the area and face indexes.
inline void TNMFaceLocater::Binary_Serialize(TArchive& archive)
{
	archive << m_area;
	archive << m_face;
}
// Changes the face index and keeps the area.
inline void TNMFaceLocater::SetFaceIndex(unsigned short face)
{
	m_face = face;
}
// Returns true when both refer to the same face of the same area.
inline bool operator==(const TNMFaceLocater& af1, const TNMFaceLocater& af2) // FUNCTION: SHH 0x105daad0
{
	bool bEqual = false;
	bEqual = (af1.GetAreaIndex() == af2.GetAreaIndex());
	bEqual &= (af1.GetFaceIndex() == af2.GetFaceIndex());
	return bEqual;
}
// Returns true when they refer to different faces.
inline bool operator!=(const TNMFaceLocater& a, const TNMFaceLocater& b)
{
	return !(a == b);
}

#endif
