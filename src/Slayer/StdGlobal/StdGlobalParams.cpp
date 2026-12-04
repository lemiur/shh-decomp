#include "StdGlobalParams.h"
#include "EGlobalConsoleInterface.h"
#include "EGInterface.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdMemory.h"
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

TConRenderOptions::~TConRenderOptions() // FUNCTION: SHH 0x10f0bd30
{
	s_bInitialized = false;
}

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

void TDynamicParams::InitConsole() // STUB: SHH 0x10f0be70 // Open. The retail console registrations still need names, bounds, and callback types.
{
	// The console interface and its variable registration helpers are unresolved.
}

































































































































































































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


void TDynamicParams::Defaults() // STUB: SHH 0x10f0f3f0 // Open. Retail initializes inputstream as a byte where the shared declaration uses an int.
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
