#ifndef RENDERAPI_H
#define RENDERAPI_H

// The renderer's public header: 323 units of the X360 debug build list it with some 130 renderer headers behind it.
// This copy includes the ones whose paths retail spells from here (its assert texts) and leaves the others to the units.
#include "particles/RndParticle.h"
#include "Material/RndTexture.h"
#include "Material/RndSTImageBase.h"
#include "System/RndMemory.h"
#include "Material/RndMaterial.h"
#include "VisualHints/RndVisualHint.h"
#include "Geometry/rndRenderable.h"
#include "Geometry/rndModel.h"
#include "Geometry/RndImm.h"
#include "Scene/RndScene.h"
#include "Scene/rndLight.h"
#include "Scene/RndCamera.hpp"
#include "Scene/RndLight.hpp"
#include "Scene/RndDecalInterface.h"
#include "Material/RndTextureProcedureManager.h"
#include "System/RndDisplayManager.h"

#endif
