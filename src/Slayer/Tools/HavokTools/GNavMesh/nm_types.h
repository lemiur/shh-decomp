#ifndef NM_TYPES_H
#define NM_TYPES_H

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

#endif
