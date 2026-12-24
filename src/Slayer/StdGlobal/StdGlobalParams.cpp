



#include <exception>
#include "StdGlobalParams.h"
#include "EGlobalConsoleInterface.h"
#include "EGInterface.h"
#include "../Standard/StdSimple.h"
#include <limits.h>
// GLOBAL: SHH 0x11df34ab
bool TConRenderOptions::s_bInitialized;
TConRenderOptions::TConRenderOptions() // FUNCTION: SHH 0x10f0b4f0
{
	if (!s_bInitialized)
	{
		Mem_PushCategory("Console", MEMORYGROUP_PROGRAMMING);

		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_wireframe", &wire, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_light", &lighting, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_scenery", &scenery, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_instancemeshes", &instanceMeshes, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_skinnedmeshes", &skinnedMeshes, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_standardmeshes", &standardMeshes, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particles", &particles, "?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_entities", &entities, "Render entities", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_collision", &collision, "Display collision info instead of scene rendering?", 0, false, INT_MIN + 2, INT_MAX);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_fog", &fog, "Enable depth fog?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_hdr", &hdr, "Enable HDR?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_colorcontrol", &colorcontrol, "Enable color control?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_lightcomplexity", reinterpret_cast<int*>(&lightComplexity), "Show lighting complexity?", 0, false, INT_MIN + 2, INT_MAX);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_blendShapes", &blendShapes, "Enable Blendshapes?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_portals", &portals, "Draw portals?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_lightFrustums", &lightFrustums, "Draw light frustums?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_sectorBounds", &sectorBounds, "Draw sector bounds?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_gpuProfiler", &gpuProfiler, "Enable GPU profiler?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_convexHulls", &convexHulls, "Draw convex hulls?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_bones", &bones, "Render character bone/skeletons?", 0, false, INT_MIN + 2, INT_MAX);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_singlesector", &singleSector, "Render only the sector containing the camera, disabling others?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_skybox", &skybox, "Should the skybox be rendered?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_skyboxonly", &skyboxOnly, "Render only the skybox, disabling other sectors?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_idonly", &idOnly, "Renders only the object matching the id (0 means disable this feature)", 0, false, INT_MIN + 2, INT_MAX);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particles", &particleSynth, "Enable particle rendering?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particlebounds", &particleBoundSphere, "Display particle system render sphere bound", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particleaxis", &particleAxis, "Display particle system world matrix", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_stripfx", &stripFX, "Render StripFX?", 0, false);

		s_bInitialized = true;
		Mem_PopCategory("Console");
	}
	Defaults();













}
// Lets the next instance register its rnd_ console variables again. The existing ones stay registered.
TConRenderOptions::~TConRenderOptions() // FUNCTION: SHH 0x10f0bd30
{
	s_bInitialized = false;
}
// Turns on normal rendering with fog, HDR and skybox, and turns the debug displays off.
void TConRenderOptions::Defaults() // FUNCTION: SHH 0x10f0bd50
{
	MemSet(this, 0, sizeof(*this));
	wire = false;
	blendShapes = true;
	colorcontrol = true;
	hdr = true;
	particles = true;
	standardMeshes = true;
	skinnedMeshes = true;
	instanceMeshes = true;
	scenery = true;
	lighting = true;
	entities = true;
	convexHulls = false;
	gpuProfiler = false;
	sectorBounds = false;
	lightFrustums = false;
	portals = false;
	showDepthComplexity = 0;
	toggleTransparenciesAndOpaques = 0;
	toggleVSync = 0;
	perpixelShader = 1;
	projectorShader = 1;
	sunlightShader = 1;
	lightComplexity = 0;
	fog = true;
	skyboxOnly = false;
	bones = 0;
	particles = true;
	particleSynth = true;
	version = true;
	skybox = true;
	stripFX = true;
	particleAxis = false;
	particleBoundSphere = false;
}
// Registers the console variables for warnings, debug drawing, AI, camera, sound and screen settings.
void TDynamicParams::InitConsole() // FUNCTION: SHH 0x10f0be70
{
	Mem_PushCategory("Console", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_animation", &IStandard->base.pIF->pStaticParams->warnCategories[0], "Show animation warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_audio", &IStandard->base.pIF->pStaticParams->warnCategories[1], "Show audio warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_cinematics", &IStandard->base.pIF->pStaticParams->warnCategories[2], "Show cinematics warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_characterart", &IStandard->base.pIF->pStaticParams->warnCategories[3], "Show character art warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_design", &IStandard->base.pIF->pStaticParams->warnCategories[4], "Show design warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_environmentalart", &IStandard->base.pIF->pStaticParams->warnCategories[5], "Show environmental art warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_fxart", &IStandard->base.pIF->pStaticParams->warnCategories[6], "Show fx art warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_scripting", &IStandard->base.pIF->pStaticParams->warnCategories[7], "Show scripting warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_leveldesign", &IStandard->base.pIF->pStaticParams->warnCategories[8], "Show level design warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_miscart", &IStandard->base.pIF->pStaticParams->warnCategories[9], "Show misc art warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("warn_programming", &IStandard->base.pIF->pStaticParams->warnCategories[10], "Show programming warnings", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("gravity", &gravity, "Gravity constant", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("vsync", &vsync, "VSync amount", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("facialAnimMaxWeight", &facialAnimMaxWeight, "Weight all phoneme playback by this amount (between 0 and 1 please).", 0, false, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("grid", &drawDebug.drawGrid, "Draw grid", 0, false, 0.0f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchmode", &watchMode, "Object watch mode", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aiDisabled", &aiDisabled, "Disables AI", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("physics", &drawPhysics, "Display physics/collision debug info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("collisionWindow", &collisionWindowSettings, "Alt-C window settings", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("hud", &drawHUD, "HUD alpha", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawRenderBounds", &drawRenderBounds, "Draw Render Bounds", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxlights", &maxLights, "Maximum number of hardware lights", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("shadows", &drawStencilShadows, "Render stencil shadows", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("allshadows", &drawAllShadows, "All shadow rendering", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("attachments", &drawDebug.drawAttachments, "Render attachment point debug info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fpsLimit", &fpsLimit, "Engine FPS limit", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxFPSLimit", &maxFPSLimit, "Max Engine FPS limit", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("charfade", &drawCharFade, "Character fade distance", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("minsoundreport", &minSoundReport, "Toggles channel sound info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volume", &soundVolume, "Sound volume", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noMusic", &noMusic, "Disable in-game music", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timermaxcount", &timerMaxCount, "Maximum number of timers to display", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("deathtime", &deathTime, "Wait time after character death", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchrange", &watchRange, "Watch info render range", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchifgosted", &watchIfGosted, "Watch gosted objects also", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("microsecondmin", &microsecondMin, "Minimum number of micro seconds to display for hierarchy timer", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("psysDynLightsEnabled", &particleDynLightsEnabled, "Toggles dynamic lights for particle spawning", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("notext", &showNoText, "Disable onscreen debug text", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("boxes", &drawDebug.drawBoxes, "Render mesh bounding boxes", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameras", &drawCameras, "Display camera debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watch", &drawWatch, "Display watch info rendering", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noMakeNoise", &noMakeNoise, "Disable TGO::MakeNoise", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("armageddon", &armageddon, "Kills all characters", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("disableShutDown", &disableShutDownCharacters, "Disable character Shutdown mode", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("attackDisabled", &aiAttackDisabled, "Disable AI attacking", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawnav", &drawDebug.drawNav, "Display navigational debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawaimbones", &drawDebug.drawAimBones, "Display precision blend aim bone", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawNetworking", &drawDebug.drawNetworking, "Display networking debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("facing", &drawDebug.drawFacing, "Display character facing", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("velocity", &drawDebug.drawVelocity, "Display velocity", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("target", &drawDebug.drawTarget, "Display character targets", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("tweening", &drawDebug.drawTweening, "Display character tweening", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("speed", &drawDebug.drawSpeed, "Display character speed", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cineNodes", &drawDebug.drawCineNodes, "Display cinematic node orientation/positions?", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("bones", &drawDebug.drawBoneData, "Display character bone data", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("boundingspheres", &drawDebug.drawBoundingSpheres, "Display render bounding spheres", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("heldphysics", &drawDebug.drawHeldPhysics, "Display held item debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("capsuleTrace", &drawDebug.drawCapsuleTrace, "Display capsule traces", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawAHO", &drawDebug.drawAHO, "Display animation helper objects", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawBoundInfo", &drawDebug.drawBoundInfo, "Display bound info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("ledgeDebug", &drawDebug.drawLedgeStepping, "Display ledge stepping traces", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dismemberment", &drawDismemberment, "Render dismembered meshes", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("shadowmesh", &drawShadowMesh, "Render shadow meshes", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("chunkBounds", &drawChunkBounds, "Display chunk bounds", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dynamic", &drawDynamicHeights, "Display dynamic character heights", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("pushbones", &drawPushBones, "Display push bones", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("projectiles", &drawProjectiles, "Render projectiles", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("playerinvisible", &aiPlayerInvisible, "Player invisible to AI", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("paths", &aiPaths, "Display AI paths", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("coverpoints", &aiCoverPoints, "Display AI coverpoints", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawfov", &aiDrawFOV, "Draw FOV", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("formations", &aiDrawFormations, "Draw AI formations", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("futureposition", &drawFuturePosition, "Draw future character position", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noReactions", &noReactions, "Disable character reactions", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("walkable", &drawWalkable, "Draw walkable path nodes", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("meshorigin", &drawMeshOrigin, "Draw mesh world matrix", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cylinders", &drawCylinders, "Draw character cylinders", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("screentext", &drawScreenText, "Draw onscreen text", 0, false, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("borderx", &drawBorderX, "Overlay X border", 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("bordery", &drawBorderY, "Overlay Y border", 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targeting", &drawDebug.drawTargeting, "Display character targetting info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("normals", &drawNormals, "Draw face normals", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("counters", &counters, 0, 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cinematics", &drawDebug.drawCinematics, "Show cinematics", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugGfxIgnoreZ", &drawDebug.ignoreZ, "Certain debug graphics ignore Z-buffer", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("suppression", &aiSuppression, "Display AI suppression lines", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebuggeneral", &aiDebugGeneral, "Toggle general debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugactions", &aiDebugActions, "Toggle action debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebuggoals", &aiDebugGoals, "Toggle goal debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugplanning", &aiDebugPlanning, "Toggle planner debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugtargeting", &aiDebugTargeting, "Toggle targeting debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugsenses", &aiDebugSensing, "Toggle sensing debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugastar", &aiDebugAstar, "Toggle a-star debug messages", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebughints", &aiDebugHints, "Render AI hints", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugdialog", &aiDebugDialog, "Render Debug AI Dialog", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aidebugnavmesh", &aiDebugNavmesh, "Render Navmesh", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawweapon", &bDrawDebugWeapon, "Draw Clip Info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("visemeTweenCurve", &visemeTweenCurve, "0=Sine, 1='S', 2=modified 'S'", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("visemeSquaredWeight", &visemeSquaredWeight, "Weight of inverse squared curve adjustment of 'S' curve for when visemeTweenCurve=2", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("visemeDurationWeightTweenTime", &visemeDurationWeightTweenTime, "Weight to apply to duration of viseme to get the tween-in time", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("visemeConstantTweenTime", &visemeConstantTweenTime, "A constant duration for tweening in addition to the weighted duration of viseme", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("expressionTweenTime", &expressionTweenTime, "A constant tween in and out time for facial expressions", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("defaultfov", &defaultfov, "Default camera FOV", 0, false, 5.0f, 170.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fov", &fov, "Current camera FOV", 0, false, 5.0f, 170.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timeScaleSlow", &timeScale_slow, "Timescale slow setting", 0, true, 0.01f, 50.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timeScaleFast", &timeScale_fast, "Timescale fast setting", 0, true, 0.01f, 50.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("transInfo", &logTransInfo, "AI Trans Info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("god", &godMode, "Toggles god mode for player", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("useranges", &useRanges, "Use attach ranges", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fps", &drawFPS, "Draw FPS on screen", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("characterInputDebug", &drawScriptInputDebug, "Debug character input", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noCheat", &noCheat, "Disables tab-fly cheat", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("nogamepadCheat", &noGamepadCheat, "Disables right thumbstick or tab cheats", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugKillAllies", &bKillAlliesWhenUsingShiftK, "Kill Allies When Using Shift K", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("buglog", &drawBugLog, "Display bug log", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logSplats", &bLogSplats, "Log wall splats", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logTriggers", &bLogTriggers, "Log all triggers", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logCinematics", &bLogCinematics, "Log cinematics", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logMusic", &logMusic, "Log music", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logPickupPhysics", &bLogPickupPhysics, "Log pickup physics", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraDistance", &cameraDistance, 0, 0, false, 0.0f, 1000.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraResetDelay", &cameraResetDelay, 0, 0, true, 0.0f, 1000.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraCombatRange", &cameraCombatRange, 0, 0, true, 0.0f, 100000.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertFirstVert", &cameraInvertFirstVert, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertThirdVert", &cameraInvertThirdVert, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertThirdHoriz", &cameraInvertThirdHoriz, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugCamera", &debugCamera, 0, 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("triggerLogUnnamed", &triggerLogUnnamed, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("earAtCam", &earAtCam, 0, 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("particleAxisSize", &particleAxisSize, 0, 0, false, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumemusic", &soundVolumeMusic, "Music volume", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumefx", &soundVolumeFX, "Sound FX volume", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumevoice", &soundVolumeVoice, "Dialog volume", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rumble", &rumble, "Allow controller rumble", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logRumble", &logRumble, "Log out controller rumble", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rumbleScale", &rumbleScale, "Allow global tuning of rumble", 0, false, 0.0f, 1.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("subtitles", &subTitles, "Display subtitles", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("tips", &tips, "Show in-game tips", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("gamma", &gamma, "Gamma", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugtest", &debugTest, 0, 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("mousespeed", &rMouseSpeed, "Mouse speed", 0, true, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dhAimDebug", &dhAimDebug, "Aim Debug display", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dhAimBoneIndex", &dhAimBoneIndex, "Aim bone index", 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("disableIK", &dhDisableIK, "Disable IK aim", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dhAIDebug", &dhAIDebug, "AI debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dbgPrefChar", &dbgPrefChar, "Debug display preferred character", 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rangedStrafeWeight", &rangedStrafeWeight, "Set weighting of strafe input curve", 0, false, 0.0f, 1.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rangedAimWeight", &rangedAimWeight, "Set weighting of aim input curve", 0, false, 0.0f, 1.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debuggerAbsent", &debuggerAbsent, "Debugger will appear to be absent during asserts ", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dbanim", &dbAnim, 0, 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dbcharanim", &dbCharAnim, 0, 0, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("interactivemesh", &interactiveMesh, "Debug render for IInteractiveMesh", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("woundmanager", &woundmanager, "Debug render for woundmanager", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("headTracking", &headTracking, "If 0, no characters will perform any head tracking.", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("ScreenResWidth", &ScreenResWidth, "Screen resolution width", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("ScreenResHeight", &ScreenResHeight, "Screen resolution height", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("ScreenRefresh", &ScreenRefresh, "Screen refresh rate", 0, true, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("FullScreen", &FullScreen, "Fullscreen", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("LowQualityShaders", &LowQualityShaders, "Use low quality shaders.", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("AutoDownResTextures", &AutoDownResTextures, "Automatically downres textures larger than this size.", 0, true, INT_MIN + 2, INT_MAX);
	Mem_PopCategory("Console");
}































// Turns off every debug drawing option: grid, bounding volumes, targets, bones, navigation and the rest.
void TDebugDrawOptions::Defaults() // FUNCTION: SHH 0x10f0f330
{
	drawGrid = 0.0f;
	drawBoundingSpheres = false;
	drawBoxes = false;
	drawFacing = false;
	drawVelocity = false;
	drawTarget = false;
	drawSpeed = false;
	drawBoneData = false;
	drawAttachments = false;
	drawTweening = false;
	drawCineNodes = false;
	drawTargeting = false;
	drawCinematics = false;
	drawHeldPhysics = false;
	drawCapsuleTrace = false;
	drawPickupInWorldTests = false;
	drawAHO = false;
	ignoreZ = false;
	drawLedgeStepping = false;
	drawBoundInfo = false;
	drawNav = false;
	drawAimBones = false;
	dummyAlwaysLast = false;
	drawNetworking = false;
}

// Resets all run-time settings to their defaults. Nothing enforces the frame rate limit, which is set to 30.
void TDynamicParams::Defaults() // FUNCTION: SHH 0x10f0f3f0
{
	fpsLimit = 30;
	maxFPSLimit = 30;
	timerAveraging = true;
	timerUpdateWhileFrozen = false;
	animatedFrameCapture = false;
	allowFixedCharLights = true;
	video_width = 0;
	video_height = 0;
	video_bpp = 0;
	drawChunkBounds = false;
	drawWarning = false;
	drawPhysics = false;
	drawProjectiles = false;
	testDynamicLight = false;
	debugCamera = false;
	drawCameras = false;
	layerRender = 15;
	drawDriverStats = false;
	drawBorderY = 50;
	drawBorderX = 50;
	gravity = true;
	facialAnimMaxWeight = 0.55f;
	noCinematics = false;
	ffAllCinematics = false;
	noReactions = false;
	noMusic = false;
	chunkPhysics = true;
	magGravity = 384.0f;
	soundVolume = 1.0f;
	microsecondMin = 0;
	minSoundReport = false;
	soundVolumeMusic = 1.0f;
	soundVolumeFX = 1.0f;
	soundVolumeVoice = 1.0f;
	gamma = -0.5f;
	vsync = true;
	noCheat = false;
	noGamepadCheat = false;
	tanfov = 0.0f;
	timeScale = 1.0f;
	timeScale_slow = 0.2f;
	timeScale_fast = 2.0f;
	defaultfov = 45.0f;
	fov = 45.0f;
	fogScale = 1.0f;
	meshLOD = 1.0f;
	maxLights = 8;
	alwaysHaveStake = true;
	nDifficultyLevel = 0;
	aiOmnipotent = false;
	aiDebugGeneral = false;
	aiDebugNavmesh = false;
	aiDebugActions = false;
	aiDebugGoals = false;
	aiDebugPlanning = false;
	aiDebugTargeting = false;
	aiDebugSensing = false;
	aiDebugAstar = false;
	aiDebugHints = false;
	aiDebugNavmesh = false;
	aiDebugDialog = false;
	aiPlayerInvisible = false;
	aiPaths = false;
	aiCoverPoints = false;
	aiSuppression = false;
	aiDrawFOV = false;
	aiDrawFormations = false;
	collisionWindowSettings = 0;
	visemeTweenCurve = 2;
	visemeSquaredWeight = 0.4f;
	visemeDurationWeightTweenTime = 1.0f;
	visemeConstantTweenTime = 0.0f;
	expressionTweenTime = 0.4f;
	forcedMove = -1;
	drawCharFade = true;
	useRanges = false;
	aiDisabled = false;
	noMakeNoise = false;
	aiLearningDisabled = false;
	aiAttackDisabled = false;
	armageddon = false;
	godMode = false;
	deathMode = false;
	watchRange = 256.0f;
	watchIfGosted = false;
	useScoot = false;
	drawRenderBounds = false;
	drawBugLog = true;
	drawScreenText = 1.0f;
	drawNormals = false;
	drawCylinders = true;
	drawMeshOrigin = false;
	preDynamicLight = 0.0f;
	testLights = true;
	ambientIntensity = 0.2f;
	drawDismemberment = false;
	drawShadowMesh = false;
	drawPortals = false;
	drawHUD = 1.0f;
	fHUDAlpha = 1.0f;
	drawWalkable = false;
	drawHearts = false;
	drawDynamicHeights = false;
	drawPushBones = false;
	drawWatch = false;
	drawHealth = false;
	drawHitCombos = true;
	showGameplayInfo = true;
	drawStaticShadows = false;
	drawAllShadows = true;
	drawStencilShadows = true;
	timerMaxCount = 20;
	drawShadowVolumes = false;
	drawFPS = false;
	drawScriptInputDebug = false;
	bPlayerIsInvincible = true;
	deathTime = 4.0f;
	flagDebug = false;
	drawScreenReferences = false;
	aiProfileLevel = 1000;
	debugTest = false;
	rMouseSpeed = 1.0f;
	bTriggerTest = false;
	bCharacterSkinDamageDebug = false;
	showAwakeCharacters = false;
	logMusic = false;
	bLogSplats = false;
	bLogTriggers = false;
	bLogCinematics = false;
	bLogPickupPhysics = false;
	watchMode = 0;
	cameraDistance = 100.0f;
	cameraResetDelay = 3.0f;
	cameraCombatRange = 120.0f;
	cameraInvertFirstVert = false;
	cameraInvertThirdVert = false;
	cameraInvertThirdHoriz = false;
	latestSaveGame.Empty();
	debugWatchScreenItem.Empty();
	inputstream = 0;
	defaultSpawnInputStream = -2;
	triggerLogUnnamed = false;
	earAtCam = false;
	everythingEquipable = false;
	logTransInfo = false;
	specialFaces = false;
	particleTimeLimit = 10.0f;
	particleTimeShow = false;
	particleDynLightsEnabled = true;
	particleAxisSize = 20.0f;
	controllerConfig = 1;
	disableSplineCams = false;
	showNoText = true;
	rumble = true;
	logRumble = false;
	rumbleScale = 1.0f;
	subTitles = false;
	tips = true;
	headphones = false;
	drawFuturePosition = false;
	counters = true;
	debugSprites = false;
	drawDebug.Defaults();
	conRenderOptions.Defaults();
	renderSurfaces = 0;
	bDebugCarryRules = false;
	disableShutDownCharacters = false;
	bKillAlliesWhenUsingShiftK = false;
	debuggerAbsent = false;
	dbAnim = 0;
	dbCharAnim = 0;
	dhAimDebug = false;
	dhAimBoneIndex = 0;
	dhDisableIK = false;
	dhAIDebug = false;
	dbgPrefChar = 0;
	bDrawHavokCapsules = true;
	bDrawHavokRagdoll = true;
	bDrawDebugWeapon = false;
	rangedAimWeight = 0.25f;
	rangedStrafeWeight = 0.0f;
	interactiveMesh = false;
	woundmanager = false;
	headTracking = true;
	bTriggerVisibleDebugRender = false;
	ScreenResWidth = 800;
	ScreenResHeight = 600;
	ScreenRefresh = 60;
	FullScreen = true;
	LowQualityShaders = true;
	AutoDownResTextures = 512;

















































}
