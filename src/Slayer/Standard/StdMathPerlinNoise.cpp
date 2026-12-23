
#include "StdMathPerlinNoise.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdRandom.h"




// GLOBAL: SHH 0x119f3628
int* TPerlinNoise::p;

// GLOBAL: SHH 0x119f362c
float* TPerlinNoise::g1 = 0;

// GLOBAL: SHH 0x119f3630
TVector2* TPerlinNoise::g2 = 0;

// GLOBAL: SHH 0x119f3634
TVector* TPerlinNoise::g3 = 0;

// GLOBAL: SHH 0x119f3638
int TPerlinNoise::m_instanceCount = 0;

const char* noiseTypeList[] = { "Normal", "Turbulence", "Phase Turbulence", 0 };
// Frees the random tables that all noise objects share. Any object still alive is unusable afterwards.
void TPerlinNoise::ForceCleanup() // FUNCTION: SHH 0x100830f0
{
	delete[] p;
	p = 0;

	delete[] g1;
	g1 = 0;

	delete[] g2;
	g2 = 0;

	delete[] g3;
	g3 = 0;

	m_instanceCount = 0;
}
TPerlinNoise::TPerlinNoise(int dims) // FUNCTION: SHH 0x10083180
{
	ASSERT(dims>0 && dims<4);

	m_dimensions = dims - 1;

	++m_instanceCount;

	Init();
}
// Frees the shared random tables when the last noise object goes away.
TPerlinNoise::~TPerlinNoise() // FUNCTION: SHH 0x100831f0
{
	--m_instanceCount;
	if (m_instanceCount <= 0)
		ForceCleanup();

}

// Returns one octave of smooth 1D noise, roughly between -0.5 and 0.5. It is 0 at whole numbers, and the
// pattern repeats every 256 units.
float TPerlinNoise::Noise1(float loc) // FUNCTION: SHH 0x10083220
{
	int bx0, bx1;
	float rx0, rx1;


	Setup(loc, bx0, bx1, rx0, rx1);


	float sx = SCurve(rx0);
	float u = rx0 * g1[p[bx0]];
	float v = rx1 * g1[p[bx1]];
	return Lerp(sx, u, v);
}
// Returns one octave of smooth 2D noise around 0. The pattern repeats every 256 units on both axes.
float TPerlinNoise::Noise2(const TVector2& noiseLoc) // FUNCTION: SHH 0x10083330
{
	int bx0, bx1, by0, by1, i, j, b00, b10, b01, b11;
	float rx0, rx1, ry0, ry1;
	Setup(noiseLoc.x, bx0, bx1, rx0, rx1);
	Setup(noiseLoc.y, by0, by1, ry0, ry1);
	i = p[bx0];
	j = p[bx1];
	b00 = p[i + by0];
	b10 = p[j + by0];
	b01 = p[i + by1];
	b11 = p[j + by1];
	float sx = SCurve(rx0), sy = SCurve(ry0);
	TVector2 q;
	q = g2[b00];
	float u = AT2(rx0, ry0, q);
	q = g2[b10];
	float v = AT2(rx1, ry0, q);
	float a = Lerp(sx, u, v);
	q = g2[b01];
	u = AT2(rx0, ry1, q);
	q = g2[b11];
	v = AT2(rx1, ry1, q);
	float b = Lerp(sx, u, v);
	return Lerp(sy, a, b);


































}
// Returns one octave of smooth 3D noise around 0. The pattern repeats every 256 units on every axis.
float TPerlinNoise::Noise3(const TVector& noiseLoc) // FUNCTION: SHH 0x10083760
{
	int bx0, bx1, by0, by1, bz0, bz1;
	float rx0, rx1, ry0, ry1, rz0, rz1;
	Setup(noiseLoc.x, bx0, bx1, rx0, rx1);
	Setup(noiseLoc.y, by0, by1, ry0, ry1);
	Setup(noiseLoc.z, bz0, bz1, rz0, rz1);
	int i = p[bx0], j = p[bx1];
	int b00 = p[i + by0], b10 = p[j + by0];
	int b01 = p[i + by1], b11 = p[j + by1];
	float sx = SCurve(rx0), sy = SCurve(ry0), sz = SCurve(rz0);
	TVector q;
	q = g3[b00 + bz0];
	float u = AT3(rx0, ry0, rz0, q);
	q = g3[b10 + bz0];
	float v = AT3(rx1, ry0, rz0, q);
	float a = Lerp(sx, u, v);
	q = g3[b01 + bz0];
	u = AT3(rx0, ry1, rz0, q);
	q = g3[b11 + bz0];
	v = AT3(rx1, ry1, rz0, q);
	float b = Lerp(sx, u, v);
	float c = Lerp(sy, a, b);
	q = g3[b00 + bz1];
	u = AT3(rx0, ry0, rz1, q);
	q = g3[b10 + bz1];
	v = AT3(rx1, ry0, rz1, q);
	a = Lerp(sx, u, v);
	q = g3[b01 + bz1];
	u = AT3(rx0, ry1, rz1, q);
	q = g3[b11 + bz1];
	v = AT3(rx1, ry1, rz1, q);
	b = Lerp(sx, u, v);
	float d = Lerp(sy, a, b);
	return Lerp(sz, c, d);
























}
void TPerlinNoise::Init() // FUNCTION: SHH 0x10083f10
{
	int i;
	if (!p)
	{
		p = new int[PERLIN_TABLE_ENTRIES];
		for (i = 0; i < PERLIN_TABLE_SIZE; ++i)
			p[i] = i;
		while (--i)
		{
			int j = TRandom::RandInt(PERLIN_TABLE_SIZE);
			int k = p[i];
			p[i] = p[j];
			p[j] = k;
		}
		for (i = 0; i < PERLIN_TABLE_SIZE + 2; ++i)
			p[PERLIN_TABLE_SIZE + i] = p[i];
	}
	switch (m_dimensions)
	{
	case 0:
		if (!g1)
		{
			g1 = new float[PERLIN_TABLE_ENTRIES];
			for (i = 0; i < PERLIN_TABLE_SIZE; ++i)
				g1[i] = TRandom::RandUnit();
			for (i = 0; i < PERLIN_TABLE_SIZE + 2; ++i)
				g1[PERLIN_TABLE_SIZE + i] = g1[i];
		}
		break;
	case 1:
		if (!g2)
		{
			g2 = new TVector2[PERLIN_TABLE_ENTRIES];
			for (i = 0; i < PERLIN_TABLE_SIZE; ++i)
				g2[i] = TRandom::RandNormal2();
			for (i = 0; i < PERLIN_TABLE_SIZE + 2; ++i)
				g2[PERLIN_TABLE_SIZE + i] = g2[i];
		}
		break;
	case 2:
		if (!g3)
		{
			g3 = new TVector[PERLIN_TABLE_ENTRIES];
			for (i = 0; i < PERLIN_TABLE_SIZE; ++i)
				g3[i] = TRandom::RandNormal();
			for (i = 0; i < PERLIN_TABLE_SIZE + 2; ++i)
				g3[PERLIN_TABLE_SIZE + i] = g3[i];
		}
		break;
	default:
		ASSERT(0);
		break;
	}
	for (int i = 0; i < PERLIN_TABLE_ENTRIES; ++i)
	{
		ASSERT((i>-1024) && (i<1024));
	}






















































































}
// Adds up the octaves set in m_noiseSpec at _loc, clamps the sum to 0..1 and maps it to the output range.
float TPerlinNoise::PerlinNoise1D(float _loc) // FUNCTION: SHH 0x100843b0
{
	float sum = 0.0f;
	float loc;
	float val;
	int i;
	float scale = 1.0f;
	loc = _loc / m_noiseSpec.m_scale;
	if (m_noiseSpec.m_noiseType == 0)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise1(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum += 0.5f;
	}
	else
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise1(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum = (sum < 0.0f ? -sum : sum) * 2.0f;
	}
	if (sum < 0.0f)
		sum = 0.0f;
	else if (sum > 1.0f)
		sum = 1.0f;
	if (m_noiseSpec.m_threshLow != 0.0f || m_noiseSpec.m_threshHigh != 1.0f)
	{
		sum *= m_noiseSpec.m_threshHigh - m_noiseSpec.m_threshLow;
		sum += m_noiseSpec.m_threshLow;
	}
	return sum;

















































}
// Works like PerlinNoise1D() for a 2D point. Of the spec's matrix it uses only the X and Y translation.
float TPerlinNoise::PerlinNoise2D(const TVector2& noiseLoc) // FUNCTION: SHH 0x10084620
{
	float sum = 0.0f;
	float val;
	int i;
	float scale = 1.0f;
	// The two-dimensional sampler uses the XY fields of the translation.
	TVector2 loc = (reinterpret_cast<const TVector2&>(m_noiseSpec.m_matrix.GetTranslation()) + noiseLoc) / m_noiseSpec.m_scale;
	if (m_noiseSpec.m_noiseType == 0)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise2(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;


		}
		sum += 0.5f;
	}
	else
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise2(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;


		}
		sum = (sum < 0.0f ? -sum : sum) * 2.0f;
	}
	if (sum < 0.0f)
		sum = 0.0f;
	else if (sum > 1.0f)
		sum = 1.0f;
	if (m_noiseSpec.m_threshLow != 0.0f || m_noiseSpec.m_threshHigh != 1.0f)
	{
		sum *= m_noiseSpec.m_threshHigh - m_noiseSpec.m_threshLow;
		sum += m_noiseSpec.m_threshLow;
	}
	return sum;



















































}
// Works like PerlinNoise1D() for a 3D point, placed by the spec's matrix. Adds the phase turbulence type.
float TPerlinNoise::PerlinNoise3D(const TVector& noiseLoc) // FUNCTION: SHH 0x10084930
{
	float sum = 0.0f;
	TVector sLoc;
	float val;
	int i;
	float scale = 1.0f;
	sLoc.Set(noiseLoc.x / m_noiseSpec.m_scale,
	               noiseLoc.y * m_noiseSpec.m_yAspectRatio / m_noiseSpec.m_scale,
	               noiseLoc.z / m_noiseSpec.m_scale);
	TVector loc = m_noiseSpec.m_matrix * sLoc;
	if (m_noiseSpec.m_noiseType == 0)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise3(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum += 0.5f;
	}
	else if (m_noiseSpec.m_noiseType == 1)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise3(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum = (sum < 0.0f ? -sum : sum) * 2.0f;
	}
	else
	{
		float phase = TVector(loc.x * m_noiseSpec.m_phaseVector.x,
		                      loc.y * m_noiseSpec.m_phaseVector.y,
		                      loc.z * m_noiseSpec.m_phaseVector.z).Length();
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise3(loc);
			float add = val / scale;
			if (add < 0.0f)
				add *= -1.0f;
			sum += add;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum = (float)sin(phase + sum) * 0.5f + 1.0f;
	}
	if (sum < 0.0f)
		sum = 0.0f;
	else if (sum > 1.0f)
		sum = 1.0f;
	if (m_noiseSpec.m_threshLow != 0.0f || m_noiseSpec.m_threshHigh != 1.0f)
	{
		sum *= m_noiseSpec.m_threshHigh - m_noiseSpec.m_threshLow;
		sum += m_noiseSpec.m_threshLow;
	}
	return sum;











































































}


