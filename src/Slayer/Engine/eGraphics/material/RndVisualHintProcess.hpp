// RndVisualHintProcess.hpp -- the body of a material's ProcessVisualHints, included between the braces of its
// definition. It gathers the renderable's visual hints (ambient lights, tints, UV transforms, textures), applies
// the debug render modes to the light counts and the final tint, and uploads the shader constants they feed.

	enum { PS_FINAL_TINT = 2, PS_FINAL_ADD = 3, PS_LIGHT_COUNTS = 4, PS_AMBIENT_TINT = 96, PS_AMBIENT_ADD = 97, VS_AMBIENT_NODE = 8, VS_UV_MATRIX = 195 };
#ifdef RND_VISUALHINT_PROCESS_LERP
	float lerpValue = m_initialLerp;
#endif
#ifdef RND_VISUALHINT_PROCESS_LERPMASK
	float lerpValues[2] = { m_lerpThresholdMinRange[0], m_lerpThresholdMinRange[1] };
#endif
	TRndColor* pAmbientTint = TRndMaterial::s_ambientTint;
	TRndColor* pFinalTint = TRndMaterial::s_finalTint;
	const TRndColor* pAmbientNode = TRndMaterial::s_ambientNode;

	static TVector4 uvs[8];
	for (unsigned int i = 0; i < 8; ++i)
		uvs[i] = TRndMaterial::s_uvMtx[i];

	TResource<TRndTexture> pTexture = m_pTextures ? m_pTextures[0] : TResource<TRndTexture>::Null;

	TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_ADDLIGHT:
		{
			TRndVisualHintP_AddLight* pAddLight = static_cast<TRndVisualHintP_AddLight*>(pHint);
			const TRndColor* pAmbCol = pAddLight->GetAmbient();
			if (pAmbCol)
				pAmbientNode = pAmbCol;
			break;
		}
		case RND_VISUALHINT_TINT:
		{
			TRndVisualHint_Tint* pTint = static_cast<TRndVisualHint_Tint*>(pHint);
			if (pTint->m_bApplyAsAmbient)
				pAmbientTint = &pTint->m_colTint;
			else
				pFinalTint = &pTint->m_colTint;
			break;
		}
		case RND_VISUALHINT_UVMOD:
		{
			TRndVisualHint_UVMod* pUVMod = static_cast<TRndVisualHint_UVMod*>(pHint);
			for (unsigned int i = 0; i < 4; ++i)
			{
				if (pUVMod->m_bUsed[i])
				{
					uvs[i * 2] = pUVMod->m_uvMod[i * 2];
					uvs[i * 2 + 1] = pUVMod->m_uvMod[i * 2 + 1];
				}
			}
			break;
		}
		case RND_VISUALHINT_TEXTURE:
		{
			TRndVisualHintP_Texture* pTextureHint = static_cast<TRndVisualHintP_Texture*>(pHint);
			if (pTextureHint->m_bSetVertexSampler)
				TRndDriver::SetVertexTexture(pTextureHint->m_samplerIndex, pTextureHint->m_pTexture.GetPtr());
			else
			{
				TRndDriver::SetTexture(pTextureHint->m_samplerIndex, pTextureHint->m_pTexture.GetPtr());
				if (pTextureHint->m_samplerIndex == 0)
					pTexture = pTextureHint->m_pTexture;
			}
#ifdef RND_VISUALHINT_PROCESS_TEXTUREREADMASK
			TRndDriver::SetPixelShaderConstant(110, &pTextureHint->m_textureReadMask.r, 0, 1, 1);
			m_textureReadMaskWasHinted = true;
#endif
			break;
		}
#ifdef RND_VISUALHINT_PROCESS_LERP
		case RND_VISUALHINT_LERP:
		{
			TRndVisualHint_Lerp* pLerpHint = static_cast<TRndVisualHint_Lerp*>(pHint);
			lerpValue = pLerpHint->m_percentile;
			break;
		}
#endif
#ifdef RND_VISUALHINT_PROCESS_LERPMASK
		case RND_VISUALHINT_LERP:
		{
			ProcessLerpVisualHint(pHint, lerpValues);
			break;
		}
#endif
#ifdef RND_VISUALHINT_PROCESS_DISPLACEMENT
		case RND_VISUALHINT_LERP:
			ProcessLerpVisualHint(pHint, frameNumber, percentile);
			break;
#endif
#ifdef RND_VISUALHINT_PROCESS_GROUNDFOG
		case RND_VISUALHINT_GROUND_FOG_HOLE:
		{
			TRndVisualHint_GroundFogHole* pHole = static_cast<TRndVisualHint_GroundFogHole*>(pHint);
			m_x = pHole->x;
			m_y = pHole->y;
			m_size = pHole->size;
			m_rotation = pHole->rotation;
			m_heightFieldDepthScale = pHole->heightFieldDepthScale;
			break;
		}
#endif
#ifdef RND_VISUALHINT_PROCESS_PARTICLE
		case RND_VISUALHINT_WEATHER_DATA:
		{
			TRndVisualHintP_WeatherData* pWeatherData = static_cast<TRndVisualHintP_WeatherData*>(pHint);
			const float* pDepthToWorld = pWeatherData->GetDepthToWorldCoefficients();
			const float* pProjToDepth = pWeatherData->GetProjToDepthCoefficients();
			float offsets[4];
			offsets[0] = pProjToDepth[0];
			offsets[1] = pProjToDepth[1];
			offsets[2] = pWeatherData->GetCameraHeight();
			offsets[3] = 0.0f;
			TRndDriver::SetVertexShaderConstant(244, &pWeatherData->GetProjectorLight()->GetShaderTextureMatrix().rx.x, 0, 1, 4);
			TRndDriver::SetVertexTexture(0, pWeatherData->GetDepthTexture());
			TRndDriver::SetVertexSamplerState(0, RND_SMP_BORDERCOLOR, 0);
			TRndDriver::SetVertexSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_BORDER);
			TRndDriver::SetVertexSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_BORDER);
			TRndDriver::SetVertexSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
			TRndDriver::SetVertexSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
			TRndDriver::SetVertexSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
			TRndDriver::SetVertexShaderConstant(243, offsets, 0, 1, 1);
			TRndDriver::SetVertexShaderConstant(248, pDepthToWorld, 0, 1, 1);
			break;
		}
#endif
		}
		pHint = pHint->m_pNext;
	}

	bUseSunlight = TRndMaterial::s_bUseSunlight;
	numProjectors = TRndMaterial::s_numProjectors;
	numPerPixels = TRndMaterial::s_numPerPixels;

	if (TRndMaterial::s_numProjectors || TRndMaterial::s_bUseSunlight || TRndMaterial::s_numPerPixels)
	{
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_SUNLIGHT_SHADER))
			bUseSunlight = false;
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_PROJECTOR_SHADER))
		{
			numProjectors = 0;
			TRndMaterial::s_numProjectorsUncapped = 0;
		}
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLE_PERPIXEL_SHADER))
		{
			numPerPixels = 0;
			TRndMaterial::s_numPerPixelsUncapped = 0;
		}
	}

	float lightData[4];
	lightData[0] = bUseSunlight;
	lightData[1] = static_cast<float>(numProjectors);
	lightData[2] = static_cast<float>(numPerPixels);
	TRndDriver::SetPixelShaderConstant(PS_LIGHT_COUNTS, lightData, 0, 1, 1);

	if (TRndCameraState::GetCurrent() && !TRndCameraState::GetCurrent()->IsUnk8())
	{
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY) || TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPERPIXELCOMPLEXITY))
		{
			pFinalTint = TRndMaterial::s_finalTintDebug;
			unsigned int totalProjectors = 0;
			if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY))
				totalProjectors += TRndMaterial::s_numProjectorsUncapped;
			else
				totalProjectors += TRndMaterial::s_numPerPixelsUncapped;

			if (totalProjectors <= 5)
			{
				TVector color;
				switch (totalProjectors)
				{
				case 0: color = TVector(1.0f, 1.0f, 1.0f); break;
				case 1: color = TVector(0.0f, 1.0f, 0.0f); break;
				case 2: color = TVector(1.0f, 1.0f, 0.0f); break;
				case 3: color = TVector(0.0f, 0.0f, 1.0f); break;
				case 4: color = TVector(1.0f, 0.0f, 1.0f); break;
				case 5: color = TVector(1.0f, 0.0f, 0.0f); break;
				}
				TRndMaterial::s_finalTintDebug[0].r = color.x / 2.0;
				TRndMaterial::s_finalTintDebug[0].g = color.y / 2.0;
				TRndMaterial::s_finalTintDebug[0].b = color.z / 2.0;
				TRndMaterial::s_finalTintDebug[1].r = color.x / 4.0;
				TRndMaterial::s_finalTintDebug[1].g = color.y / 4.0;
				TRndMaterial::s_finalTintDebug[1].b = color.z / 4.0;
			}
			else
			{
				TRndMaterial::s_finalTintDebug[0].r = 0.1f;
				TRndMaterial::s_finalTintDebug[0].g = 0.1f;
				TRndMaterial::s_finalTintDebug[0].b = 0.1f;
				TRndMaterial::s_finalTintDebug[1].r = 0.0f;
				TRndMaterial::s_finalTintDebug[1].g = 0.0f;
				TRndMaterial::s_finalTintDebug[1].b = 0.0f;
			}
		}

		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWOVERDRAW))
		{
			pFinalTint = TRndMaterial::s_finalTintDebug;
			TRndMaterial::SetBlendMode(RND_FINALBLEND_ADD);
			if (pRenderable->IsOpaque())
			{
				TRndMaterial::s_finalTintDebug[1].r = 0.0f;
				TRndMaterial::s_finalTintDebug[1].g = 0.1f;
				TRndMaterial::s_finalTintDebug[1].b = 0.0f;
				TRndMaterial::s_finalTintDebug[1].a = 1.0f;
			}
			else
			{
				TRndMaterial::s_finalTintDebug[1].r = 0.1f;
				TRndMaterial::s_finalTintDebug[1].g = 0.0f;
				TRndMaterial::s_finalTintDebug[1].b = 0.0f;
			}
			TRndMaterial::s_finalTintDebug[0].r = 0.0f;
			TRndMaterial::s_finalTintDebug[0].g = 0.0f;
			TRndMaterial::s_finalTintDebug[0].b = 0.0f;
			TRndMaterial::s_finalTintDebug[0].a = 1.0f;
			TRndMaterial::s_finalTintDebug[1].a = 0.0f;
		}

		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWCULLDIRECTION))
		{
			pFinalTint = TRndMaterial::s_finalTintDebug;
			if (m_backfaceCull)
			{
				TRndMaterial::s_finalTintDebug[1].r = 0.0f;
				TRndMaterial::s_finalTintDebug[1].g = 1.0f;
				TRndMaterial::s_finalTintDebug[1].b = 0.0f;
			}
			else
			{
				TRndMaterial::s_finalTintDebug[1].r = 1.0f;
				TRndMaterial::s_finalTintDebug[1].g = 0.0f;
				TRndMaterial::s_finalTintDebug[1].b = 0.0f;
			}
			TRndMaterial::s_finalTintDebug[0].r = 0.0f;
			TRndMaterial::s_finalTintDebug[0].g = 0.0f;
			TRndMaterial::s_finalTintDebug[0].b = 0.0f;
			TRndMaterial::s_finalTintDebug[0].a = 1.0f;
			TRndMaterial::s_finalTintDebug[1].a = 0.0f;
		}

		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWZPREPASS))
		{
			pFinalTint = TRndMaterial::s_finalTintDebug;
			if (pRenderable->IsZPrePassable())
			{
				TRndMaterial::SetBlendMode(RND_FINALBLEND_REPLACE);
				TRndMaterial::s_finalTintDebug[0].r = 0.0f;
				TRndMaterial::s_finalTintDebug[0].g = 1.0f;
				TRndMaterial::s_finalTintDebug[0].b = 0.0f;
			}
			else
			{
				TRndMaterial::SetBlendMode(RND_FINALBLEND_ADD);
				TRndMaterial::s_finalTintDebug[0].r = 1.0f;
				TRndMaterial::s_finalTintDebug[0].g = 0.0f;
				TRndMaterial::s_finalTintDebug[0].b = 0.0f;
			}
			TRndMaterial::s_finalTintDebug[1].r = 0.0f;
			TRndMaterial::s_finalTintDebug[1].g = 0.0f;
			TRndMaterial::s_finalTintDebug[1].b = 0.0f;
			TRndMaterial::s_finalTintDebug[0].a = 1.0f;
			TRndMaterial::s_finalTintDebug[1].a = 0.0f;
		}
	}

	if (pFinalTint->a < 1.0)
		TRndMaterial::SetBlendMode(RND_FINALBLEND_ALPHA);

	TRndColor ambientTint = *pAmbientTint;
	TRndDriver::SetPixelShaderConstant(PS_FINAL_TINT, &pFinalTint[0].r, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_FINAL_ADD, &pFinalTint[1].r, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_AMBIENT_TINT, &ambientTint.r, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_AMBIENT_ADD, &pAmbientTint[1].r, 0, 1, 1);
	TRndDriver::SetVertexShaderConstant(VS_AMBIENT_NODE, &pAmbientNode->r, 0, 6, 1);
	TRndDriver::SetVertexShaderConstant(VS_UV_MATRIX, &uvs[0].x, 0, 4, 2);

	TRndDriver::SetTexture(0, pTexture.GetPtr());
	TRndMaterial::s_pLastTexture = pTexture.GetPtr();
#ifdef RND_VISUALHINT_PROCESS_LERP
	TRndDriver::SetPixelShaderConstant(112, &lerpValue, 0, 1, 1);
#endif
#ifdef RND_VISUALHINT_PROCESS_LERPMASK
	TRndDriver::SetPixelShaderConstant(113, lerpValues, 0, 1, 1);
#endif
