#ifndef NM_TYPES_H
#define NM_TYPES_H

#include "../../../Standard/StdArchive.h"

struct TArchive;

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

inline TNMFaceLocater::TNMFaceLocater()
	: m_area(static_cast<unsigned char>(-1)), m_face(static_cast<unsigned short>(-1))
{
}

inline TNMFaceLocater::TNMFaceLocater(unsigned char area, unsigned short face)
	: m_area(area), m_face(face)
{
}

inline void TNMFaceLocater::SetAreaIndex(unsigned char area)
{
	m_area = area;
}

inline bool TNMFaceLocater::IsValid() const
{
	return m_area != static_cast<unsigned char>(-1) && m_face != static_cast<unsigned short>(-1);
}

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

inline bool TNMEdgeLocater::IsValid() const
{
	return m_area != static_cast<unsigned char>(-1) && m_edge != static_cast<unsigned short>(-1);
}

inline TNMEdgeLocater::TNMEdgeLocater()
	: m_area(static_cast<unsigned char>(-1)), m_edge(static_cast<unsigned short>(-1))
{
}

inline TNMEdgeLocater::TNMEdgeLocater(unsigned char area, unsigned short edge)
	: m_area(area), m_edge(edge)
{
}

inline void TNMFaceLocater::Set(unsigned char area, unsigned short face)
{
	m_area = area;
	m_face = face;
}

inline void TNMEdgeLocater::Set(unsigned char area, unsigned short edge)
{
	m_area = area;
	m_edge = edge;
}

inline void TNMFaceLocater::Binary_Serialize(TArchive& archive)
{
	archive << m_area;
	archive << m_face;
}

inline void TNMFaceLocater::SetFaceIndex(unsigned short face)
{
	m_face = face;
}

inline bool operator==(const TNMFaceLocater& af1, const TNMFaceLocater& af2) // FUNCTION: SHH 0x105daad0
{
	bool bEqual = false;
	bEqual = (af1.GetAreaIndex() == af2.GetAreaIndex());
	bEqual &= (af1.GetFaceIndex() == af2.GetFaceIndex());
	return bEqual;
}

inline bool operator!=(const TNMFaceLocater& a, const TNMFaceLocater& b)
{
	return !(a == b);
}

#endif
