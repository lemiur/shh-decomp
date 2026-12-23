#ifndef STDMATHPERLINNOISE_H
#define STDMATHPERLINNOISE_H

#include "StdMathMatrix.h"

enum
{
	PERLIN_TABLE_SIZE = 256,
	PERLIN_TABLE_MASK = PERLIN_TABLE_SIZE - 1,
	PERLIN_TABLE_ENTRIES = PERLIN_TABLE_SIZE * 2 + 2
};
// Settings of a noise pattern: its type, number of octaves, size, placement and output range.
struct TPerlinNoiseSpec
{
	TPerlinNoiseSpec();
	TVector m_phaseVector;
	int m_iterations;
	unsigned int m_noiseType;
	float m_alpha;
	float m_beta;
	TMatrix4 m_matrix;
	float m_scale;
	float m_yAspectRatio;
	float m_threshLow;
	float m_threshHigh;
};
// Starts as one octave of normal noise with a size of 50 units and an output range of 0 to 1.
inline TPerlinNoiseSpec::TPerlinNoiseSpec() // FUNCTION: SHH 0x10085660
	: m_phaseVector(0.0f, 1.0f, 0.0f), m_iterations(1), m_noiseType(0)
{
	m_matrix.Identity();
	m_scale = 50.0f;
	m_threshLow = 0.0f;
	m_threshHigh = 1.0f;
	m_alpha = 2.0f;
	m_beta = 2.0f;
	m_yAspectRatio = 1.0f;
}
// Perlin noise in 1, 2 or 3 dimensions. All objects share the same random tables.
struct TPerlinNoise
{
	static void ForceCleanup();
	TPerlinNoise(int dims);
	~TPerlinNoise();
	int GetNumDims() { return m_dimensions + 1; }
	float PerlinNoise1D(float _loc);
	float PerlinNoise2D(const TVector2& noiseLoc);
	float PerlinNoise3D(const TVector& noiseLoc);
	TPerlinNoiseSpec m_noiseSpec;

private:
	void Init();
	float Noise1(float loc);
	float Noise2(const TVector2& noiseLoc);
	float Noise3(const TVector& noiseLoc);
	float SCurve(float t) { return t * t * (3.0f - 2.0f * t); }
	float Lerp(float t, float a, float b) { return a + t * (b - a); }
	float AT2(float rx, float ry, TVector2 q) { return rx * q.x + ry * q.y; }
	float AT3(float rx, float ry, float rz, const TVector& q) { return rx * q.x + ry * q.y + rz * q.z; }
	void Setup(float loc, int& b0, int& b1, float& r0, float& r1)
	{
		float t = loc + 4096.0f;
		b0 = (int)t & PERLIN_TABLE_MASK;
		b1 = (b0 + 1) & PERLIN_TABLE_MASK;
		r0 = t - (int)t;
		r1 = r0 - 1.0f;
	}

	static int m_instanceCount;
	static int* p;
	static float* g1;
	static TVector2* g2;
	static TVector* g3;
	int m_dimensions;
};

extern const char* noiseTypeList[];

#endif
