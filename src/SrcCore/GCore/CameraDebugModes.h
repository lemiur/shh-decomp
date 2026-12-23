#ifndef CAMERADEBUGMODES_H
#define CAMERADEBUGMODES_H

// Retail holds both tables once in every object that includes them. The header's own name is not recorded.
#include <exception>
enum CAMERA_DEBUG_MODES
{
	CAMERA_DEBUG_MODE_NORMAL = 0,
	CAMERA_DEBUG_MODE_SLAYED = 1,
	CAMERA_DEBUG_MODE_OBJECT_CAM = 2,
	CAMERA_DEBUG_MODE_MAX = 3
};

static char* g_cameraDebugModes[4] = { "Camera Debug Mode Normal", "Camera Debug Mode SlayEd", "Camera Debug Mode Object Camera", 0 };
static CAMERA_DEBUG_MODES g_eCameraModes[3] = { CAMERA_DEBUG_MODE_NORMAL, CAMERA_DEBUG_MODE_SLAYED, CAMERA_DEBUG_MODE_OBJECT_CAM };

#endif
