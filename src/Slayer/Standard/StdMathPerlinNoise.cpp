// flags: /Oi
#include "StdMathPerlinNoise.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdRandom.h"




// GLOBAL: SHH 0x119f3628
int* TPerlinNoise::p;

// GLOBAL: SHH 0x119f362c
float* TPerlinNoise::g1;

// GLOBAL: SHH 0x119f3630
TVector2* TPerlinNoise::g2;

// GLOBAL: SHH 0x119f3634
TVector* TPerlinNoise::g3;

// GLOBAL: SHH 0x119f3638
int TPerlinNoise::m_instanceCount;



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
TPerlinNoise::TPerlinNoise(int dims) // STUB: SHH 0x10083180 // Constructor initialization still reserves a different stack frame.
{
	ASSERT(dims>0 && dims<4);

	m_dimensions = dims - 1;

	++m_instanceCount;

	Init();
}

TPerlinNoise::~TPerlinNoise() // FUNCTION: SHH 0x100831f0
{
	--m_instanceCount;
	if (m_instanceCount <= 0)
		ForceCleanup();

}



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

float TPerlinNoise::PerlinNoise2D(const TVector2& noiseLoc) // STUB: SHH 0x10084620 // Translation and octave-factor temporaries use different stack slots.
{
	float sum = 0.0f;
	float val;
	int i;
	float scale = 1.0f;
	const TVector& translation = m_noiseSpec.m_matrix.rl;
	TVector2 loc = TVector2(translation.x + noiseLoc.x, translation.y + noiseLoc.y) / m_noiseSpec.m_scale;
	if (m_noiseSpec.m_noiseType == 0)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; ++i)
		{
			val = Noise2(loc);
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			float beta = m_noiseSpec.m_beta;
			loc.x *= beta;
			loc.y *= beta;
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
			float beta = m_noiseSpec.m_beta;
			loc.x *= beta;
			loc.y *= beta;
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

float TPerlinNoise::PerlinNoise3D(const TVector& noiseLoc) // STUB: SHH 0x10084930 // The third noise mode still differs in phase evaluation and octave accumulation.
{
	float sum = 0.0f;
	TVector sLoc, loc;
	float val;
	int i;
	float scale = 1.0f;
	sLoc.Set(noiseLoc.x / m_noiseSpec.m_scale,
	               noiseLoc.y * m_noiseSpec.m_yAspectRatio / m_noiseSpec.m_scale,
	               noiseLoc.z / m_noiseSpec.m_scale);
	Matrix4Transform(&loc, &m_noiseSpec.m_matrix, &sLoc);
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
		sum = (float)sin(sum + phase) * 0.5f + 1.0f;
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


