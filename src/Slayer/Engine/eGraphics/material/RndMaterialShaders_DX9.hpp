#ifndef RNDMATERIALSHADERS_DX9_HPP
#define RNDMATERIALSHADERS_DX9_HPP

#include "Material/RndMaterial.h"
#include "../RndMode.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../../../Standard/StdMem_Track.h"
#include <string.h>

#pragma intrinsic(strlen, strcpy)

struct TRndMaterialShaderPair
{
	TRndVShader* pVertexShader;
	TRndPShader* pPixelShader; TRndMaterialShaderPair() : pVertexShader(0), pPixelShader(0) {}
};

enum
{
	MATERIAL_SHADER_TECHNIQUES = 1,
	MATERIAL_LIGHTMAP_MODES = 2,
	MATERIAL_SUNLIGHT_MODES = 2,
	MATERIAL_PROJECTOR_COUNTS = 5
};

enum
{
	MATERIAL_VS_WORLD_VIEW_PROJ = 0,
	MATERIAL_VS_WORLD = 4,
	MATERIAL_VS_SKINNING = 14,
	MATERIAL_VS_FOG = 93,
	MATERIAL_PS_AMBIENT_TINT_AND_LERP = 96,
	MATERIAL_PS_AMBIENT_ADD = 97
};

static unsigned int s_refCounter;
static TRndMaterialShaderPair s_passShaders[RND_MODE_NUMTYPES][RND_MATERIALGEOM_NUM_TYPES][MATERIAL_SHADER_TECHNIQUES];
static TRndVShader* s_colorVertexShaders[RND_MATERIALGEOM_NUM_TYPES][MATERIAL_LIGHTMAP_MODES][MATERIAL_SHADER_TECHNIQUES];
static TRndPShader* s_colorPixelShaders[MATERIAL_SUNLIGHT_MODES][MATERIAL_PROJECTOR_COUNTS][MATERIAL_LIGHTMAP_MODES];

// File-static helper name inferred from the shared shader initialization sequence.
static void LoadMaterialShaders(const char* pFilename)
{
	if (s_refCounter != 0)
	{
		++s_refCounter;
		return;
	}
	++s_refCounter;

	for (unsigned int i = 0; i < RND_MODE_NUMTYPES; ++i)
	{
		const TRndMode renderMode = static_cast<TRndMode>(i);
		for (unsigned int j = 0; j < RND_MATERIALGEOM_NUM_TYPES; ++j)
		{
			const TRndMaterialGeomHint geomMode = static_cast<TRndMaterialGeomHint>(j);
			switch (renderMode)
			{
			case RND_MODE_PC_DEPTH:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_PCDS");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_PCDU");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_PCDR");
				break;
			case RND_MODE_SHADOWMAP:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRS");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRU");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_SR");
				break;
			case RND_MODE_SHADOWMAP_DYNAMIC:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRS");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRU");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_SDR");
				break;
			case RND_MODE_SHADOWMAP_ALPHA:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRSA");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRUA");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_SRA");
				break;
			case RND_MODE_SHADOWMAP_ALPHA_DYNAMIC:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRSA");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRUA");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_SDRA");
				break;
			case RND_MODE_CONDITIONALPASS:
			case RND_MODE_ZPREPASS:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPS");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPU");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_ZPP");
				break;
			case RND_MODE_ZPREPASS_ALPHA:
				for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
				{
					if (geomMode == RND_MATERIALGEOM_SKINNED_DYNAMIC)
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPSA");
					else
						s_passShaders[i][j][k].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPUA");
				}
				s_passShaders[i][j][0].pPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_ZPPA");
				break;
			}
		}
	}

	for (unsigned int i = 0; i < RND_MATERIALGEOM_NUM_TYPES; ++i)
	{
		const TRndMaterialGeomHint mode = static_cast<TRndMaterialGeomHint>(i);
		char* pGeometryName = 0;
		switch (mode)
		{
		case RND_MATERIALGEOM_UNSKINNED_DYNAMIC:
			pGeometryName = "DN";
			break;
		case RND_MATERIALGEOM_SKINNED_DYNAMIC:
			pGeometryName = "SK";
			break;
		case RND_MATERIALGEOM_UNSKINNED_STATIC:
			pGeometryName = "ST";
			break;
		}

		for (unsigned int j = 0; j < MATERIAL_LIGHTMAP_MODES; ++j)
		{
			char* pLightmapName = 0;
			if (j == 0)
				pLightmapName = "LM0";
			else
				pLightmapName = "LM1";

			TString shaderName = TString("VS_") + TString(pGeometryName) + TString(pLightmapName);
			char* pShaderFunction = new char[strlen(*shaderName) + 1];
			strcpy(pShaderFunction, *shaderName);
			s_colorVertexShaders[i][j][0] = TRndShaderLib::GetVShaderByName(pFilename, pShaderFunction);
		}
	}

	for (unsigned int i = 0; i < MATERIAL_SUNLIGHT_MODES; ++i)
	{
		const unsigned int sunlight = i;
		char* pSunlightSuffix = 0;
		switch (sunlight)
		{
		case 0:
			pSunlightSuffix = "0";
			break;
		case 1:
			pSunlightSuffix = "1";
			break;
		}

		for (unsigned int j = 0; j < MATERIAL_PROJECTOR_COUNTS; ++j)
		{
			const unsigned int lightCount = j;
			char* pLightCountSuffix = 0;
			switch (lightCount)
			{
			case 0:
				pLightCountSuffix = "0";
				break;
			case 1:
				pLightCountSuffix = "1";
				break;
			case 2:
				pLightCountSuffix = "2";
				break;
			case 3:
				pLightCountSuffix = "3";
				break;
			case 4:
				pLightCountSuffix = "4";
				break;
			}

			for (unsigned int k = 0; k < MATERIAL_LIGHTMAP_MODES; ++k)
			{
				const unsigned int lightmap = k;
				char* szLightmapSuffix = 0;
				switch (lightmap)
				{
				case 0:
					szLightmapSuffix = "0";
					break;
				case 1:
					szLightmapSuffix = "1";
					break;
				}

				TString pixelShaderName = TString("PS_") + TString(pSunlightSuffix) + TString(pLightCountSuffix) + TString(szLightmapSuffix);
				char* pShaderName = new char[strlen(*pixelShaderName) + 1];
				strcpy(pShaderName, *pixelShaderName);
				s_colorPixelShaders[i][j][k] = TRndShaderLib::GetPShaderByName(pFilename, pShaderName);
			}
		}
	}
}

// File-static helper name inferred from the shared shader-release sequence.
static void UnloadMaterialShaders()
{
	if (--s_refCounter != 0)
		return;
	for (unsigned int i = 0; i < RND_MODE_NUMTYPES; ++i)
	{
		for (unsigned int j = 0; j < RND_MATERIALGEOM_NUM_TYPES; ++j)
		{
			for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
			{
				if (s_passShaders[i][j][k].pVertexShader)
					TRndShaderLib::ReleaseVShader(s_passShaders[i][j][k].pVertexShader);
				if (s_passShaders[i][j][k].pPixelShader)
					TRndShaderLib::ReleasePShader(s_passShaders[i][j][k].pPixelShader);
			}
		}
	}

	for (unsigned int i = 0; i < RND_MATERIALGEOM_NUM_TYPES; ++i)
	{
		for (unsigned int j = 0; j < MATERIAL_LIGHTMAP_MODES; ++j)
		{
			for (unsigned int k = 0; k < MATERIAL_SHADER_TECHNIQUES; ++k)
			{
				if (s_colorVertexShaders[i][j][k])
					TRndShaderLib::ReleaseVShader(s_colorVertexShaders[i][j][k]);
			}
		}
	}

	for (unsigned int i = 0; i < MATERIAL_SUNLIGHT_MODES; ++i)
	{
		for (unsigned int j = 0; j < MATERIAL_PROJECTOR_COUNTS; ++j)
		{
			for (unsigned int k = 0; k < MATERIAL_LIGHTMAP_MODES; ++k)
			{
				TRndShaderLib::ReleasePShader(s_colorPixelShaders[i][j][k]);
			}
		}
	}
}

// File-static helper name inferred from the DX9 shader selection sequence.
static void SetMaterialShaders(TRndMode renderMode, TRndMaterialGeomHint geomMode, bool bUseSunlight,
							   unsigned int numProjectors, unsigned int numPerPixels, bool bUseLightmaps, bool bLightAsStatic)
{
	unsigned int technique = 0;
	if (renderMode != RND_MODE_NORMAL)
	{
		TRndDriver::SetVertexShader(s_passShaders[renderMode][geomMode][technique].pVertexShader);
		TRndDriver::SetPixelShader(s_passShaders[renderMode][geomMode][0].pPixelShader);
	}
	else
	{
		unsigned int sunlightMode = bUseSunlight ? 1 : 0;
		unsigned int bLightmap = bUseLightmaps ? 1 : 0;
		// NOTE: The original computes this mode although DX9 does not use it.
		unsigned int lightAsStatic = bLightAsStatic ? 1 : 0;
		TRndDriver::SetVertexShader(s_colorVertexShaders[geomMode][bLightmap][technique]);
		TRndDriver::SetPixelShader(s_colorPixelShaders[sunlightMode][numProjectors][bLightmap]);
	}
}

// This block shares the same alpha-pass shader overrides between the two mask materials.
// Macro name inferred from their identical DX9 shader setup.
#define LOAD_MASK_MATERIAL_SHADERS(library, shadowLibrary, depthLibrary) \
	LoadMaterialShaders(library); \
	for (unsigned int i = 0; i < RND_MATERIALGEOM_NUM_TYPES; ++i) \
	{ \
		for (unsigned int j = 0; j < MATERIAL_SHADER_TECHNIQUES; ++j) \
		{ \
			if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pPixelShader) \
					TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pPixelShader); \
			if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pPixelShader) \
					TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pPixelShader); \
			if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pVertexShader) \
					TRndShaderLib::ReleaseVShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pVertexShader); \
			if (s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pVertexShader) \
					TRndShaderLib::ReleaseVShader(s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pVertexShader); \
			if (s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pPixelShader) \
					TRndShaderLib::ReleasePShader(s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pPixelShader); \
			if (s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pVertexShader) \
					TRndShaderLib::ReleaseVShader(s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pVertexShader); \
	 \
			if (i == RND_MATERIALGEOM_SKINNED_DYNAMIC) \
			{ \
				s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRSA3"); \
				s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRSA3"); \
			} \
			else \
			{ \
				s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRUA3"); \
				s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_SRUA3"); \
			} \
	 \
			if (i == RND_MATERIALGEOM_SKINNED_DYNAMIC) \
				s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPSA3"); \
			else \
				s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][j].pVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_ZPPUA3"); \
		} \
	 \
		s_passShaders[RND_MODE_SHADOWMAP_ALPHA][i][0].pPixelShader = TRndShaderLib::GetPShaderByName(shadowLibrary, "PS_SRA"); \
		s_passShaders[RND_MODE_SHADOWMAP_ALPHA_DYNAMIC][i][0].pPixelShader = TRndShaderLib::GetPShaderByName(shadowLibrary, "PS_SDRA"); \
		s_passShaders[RND_MODE_ZPREPASS_ALPHA][i][0].pPixelShader = TRndShaderLib::GetPShaderByName(depthLibrary, "PS_ZPPA"); \
	}

#endif
