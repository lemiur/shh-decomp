#ifndef RNDRADIANCE_H
#define RNDRADIANCE_H

#include "../../../Standard/StdMathVector.h"
#include "../RndColor.h"

struct TRndColor;
struct TRndRadianceColour
{
	union
	{
		struct
		{
			unsigned short m_r : 5;
			unsigned short m_g : 5;
			unsigned short m_b : 5;
			unsigned short m_bit : 1;
		};
		unsigned short m_ushort;
	};
	void SetColor(float r, float g, float b);
	void SetColor(unsigned short col) { m_ushort = col; }
	TRndRadianceColour() {}
	TRndRadianceColour(float r, float g, float b) { SetColor(r, g, b); }
	TRndRadianceColour(const TRndRadianceColour&, const TRndRadianceColour&, const float);
	const TRndColor GetRGB();
	void operator*=(const float);
};
// Whole-number position of a sample in the radiance grid.
struct TRndNodeCoord
{
	int m_x;
	int m_y;
	int m_z;
	TRndNodeCoord(int x, int y, int z) : m_x(x), m_y(y), m_z(z) {}
};

struct TVector4;
struct TRndColor;
struct TRndRadianceNode
{
private:
	static TVector4 s_normals[6];
public:
	TRndRadianceColour m_light[6];
	TRndRadianceNode();
	TRndRadianceNode(const TRndColor& col);
	TRndRadianceNode(const TRndRadianceNode&, const TRndRadianceNode&, const float);
	void Clear();
	static const TVector4* GetVectors() { return s_normals; }
};

struct TRndRadianceColour;
struct TRndColor;
struct TRndRadianceColourHiRes
{
	float m_r;
	float m_g;
	float m_b;
	TRndRadianceColourHiRes();
	TRndRadianceColourHiRes(float r, float g, float b) : m_r(r), m_g(g), m_b(b) {}
	TRndRadianceColourHiRes(const TRndRadianceColour& col);
	TRndRadianceColourHiRes(const TRndRadianceColourHiRes& col1, const TRndRadianceColourHiRes& col2, const float weight);
	void operator*=(const float scale);
	void operator+=(const TRndRadianceColourHiRes& col);
	const TRndColor GetRGB();
};

struct TRndColor;
struct TRndRadianceNode;
struct TRndRadianceNodeHiRes
{
	TRndRadianceColourHiRes m_light[6];
	float m_sunLightAmount;
	TRndRadianceNodeHiRes() { m_sunLightAmount = 0.0f; }
	TRndRadianceNodeHiRes(const TRndColor& col);
	TRndRadianceNodeHiRes(TRndRadianceNode&);
	TRndRadianceNodeHiRes(const TRndRadianceNodeHiRes& node1, const TRndRadianceNodeHiRes& node2, const float weight);
	TRndRadianceNodeHiRes& operator=(const TRndRadianceNode& node);
	TRndRadianceNodeHiRes& operator+=(const TRndRadianceNodeHiRes& node);
	TRndRadianceNodeHiRes& operator/=(const float val);
};

struct TRndNodeCoord;
struct TRndRadianceNode;
struct TRndRadianceNodeHiRes;
struct TArchive;
struct TRndRadiance
{
	unsigned int GetNodeOffset(const TRndNodeCoord& pos);
	float m_step;
	TRndRadianceNode* m_pData;
	TVector m_offset; // check alignment
	unsigned int m_dimx;
	unsigned int m_dimy;
	unsigned int m_dimz;
	unsigned int m_nodeDimx;
	unsigned int m_nodeDimy;
	void Init(float step, float width, float height, float length, TVector& offset);
	bool GetNode(const TVector& inpos, TRndRadianceNodeHiRes& radianceNode, float& sunlightIntensity, const unsigned int beautylit);
	TRndRadiance();
	~TRndRadiance();
	void LoadFromArchive(TArchive& archive);
};
// Packs a colour into 5 bits per channel; values above 1 are cut to 1, negative ones are not caught.
inline void TRndRadianceColour::SetColor(float r, float g, float b) // FUNCTION: SHH 0x110f2da0
{
	m_r = static_cast<unsigned char>(r >= 1.0 ? 31.0 : r * 31.0);
	m_g = static_cast<unsigned char>(g >= 1.0 ? 31.0 : g * 31.0);
	m_b = static_cast<unsigned char>(b >= 1.0 ? 31.0 : b * 31.0);
}
// Gives all six directions the same colour.
inline TRndRadianceNode::TRndRadianceNode(const TRndColor& col) // FUNCTION: SHH 0x110f3050
{
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColour(col.r, col.g, col.b);
}
















// Leaves the colour unset.
inline TRndRadianceColourHiRes::TRndRadianceColourHiRes() // FUNCTION: SHH 0x110f25b0
{
}




// Unpacks a 5-bit colour to floats between 0 and 1.
inline TRndRadianceColourHiRes::TRndRadianceColourHiRes(const TRndRadianceColour& col) // FUNCTION: SHH 0x110f2a30
{
	m_r = static_cast<float>(col.m_r) / 31.0;
	m_g = static_cast<float>(col.m_g) / 31.0;
	m_b = static_cast<float>(col.m_b) / 31.0;
}
// Blends two colours: a weight of 0 gives col1, a weight of 1 gives col2.
inline TRndRadianceColourHiRes::TRndRadianceColourHiRes(const TRndRadianceColourHiRes& col1, const TRndRadianceColourHiRes& col2, const float weight) // FUNCTION: SHH 0x110f2be0
{
	m_r = (col2.m_r - col1.m_r) * weight + col1.m_r;
	m_g = (col2.m_g - col1.m_g) * weight + col1.m_g;
	m_b = (col2.m_b - col1.m_b) * weight + col1.m_b;
}



// Scales all three colour channels.
inline void TRndRadianceColourHiRes::operator*=(const float scale) // FUNCTION: SHH 0x110f2870
{
	m_r *= scale;
	m_g *= scale;
	m_b *= scale;
}
// Adds another colour, without an upper limit.
inline void TRndRadianceColourHiRes::operator+=(const TRndRadianceColourHiRes& col) // FUNCTION: SHH 0x110f2740
{
	m_r += col.m_r;
	m_g += col.m_g;
	m_b += col.m_b;
}













// Gives all six directions the same colour and no sunlight.
inline TRndRadianceNodeHiRes::TRndRadianceNodeHiRes(const TRndColor& col) // FUNCTION: SHH 0x110f25d0
{
	m_sunLightAmount = 0.0f;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(col.r, col.g, col.b);
}










































// Adds the light of another sample, direction by direction, and its sunlight amount.
inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator+=(const TRndRadianceNodeHiRes& node) // FUNCTION: SHH 0x110f26c0
{
	m_sunLightAmount += node.m_sunLightAmount;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] += node.m_light[i];
	return *this;
}




// Divides the light and the sunlight amount by val, to turn a sum of samples into an average.
inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator/=(const float val) // FUNCTION: SHH 0x110f27d0
{
	float scale = 1.0 / val;
	m_sunLightAmount *= scale;
	for (unsigned int j = 0; j < 6; ++j)
		m_light[j] *= scale;
	return *this;
}





// Unpacks a stored sample. The sunlight amount (0 to 1) is spread over the spare bits of the last five colours.
inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator=(const TRndRadianceNode& node) // FUNCTION: SHH 0x110f28f0
{
	unsigned char sunlight = node.m_light[1].m_bit;
	sunlight |= node.m_light[2].m_bit << 1;
	sunlight |= node.m_light[3].m_bit << 2;
	sunlight |= node.m_light[4].m_bit << 3;
	sunlight |= node.m_light[5].m_bit << 4;
	m_sunLightAmount = static_cast<float>(sunlight) / 31.0;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(node.m_light[i]);
	return *this;
}






// Blends two samples, sunlight included: a weight of 0 gives node1, a weight of 1 gives node2.
inline TRndRadianceNodeHiRes::TRndRadianceNodeHiRes(const TRndRadianceNodeHiRes& node1, const TRndRadianceNodeHiRes& node2, const float weight) // FUNCTION: SHH 0x110f2af0
{
	m_sunLightAmount = (node2.m_sunLightAmount - node1.m_sunLightAmount) * weight + node1.m_sunLightAmount;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(node1.m_light[i], node2.m_light[i], weight);
}
// Converts to an engine colour with full alpha.
inline const TRndColor TRndRadianceColourHiRes::GetRGB()
{
	return TRndColorConvert(m_r, m_g, m_b, 1.0f);
}

#endif
