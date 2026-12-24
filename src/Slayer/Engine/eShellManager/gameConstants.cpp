// include: c:\slayer\PC
#include "Slayer\Engine\eShellManager\console\consolevariables.h"
#include "RenderAPI.h"
#include "gamemanager.h"
#include "gameconstants.h"
#include "console\consolevariables.h"
#include "StdDynArray.hpp"
#include <string.h>
#include "StdFile.h"
#include "../../Standard/StdTextReader.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"








#define SET_GAME_CONSTANT(kind, member, name, initial) \
	IStandard->base.pIF->p##kind##Params->member = (initial); \
	m_constants.AddConstant((name), &IStandard->base.pIF->p##kind##Params->member)
#define SET_GAME_CONSTANT_RANGE(kind, member, name, initial, low, high) \
	IStandard->base.pIF->p##kind##Params->member = (initial); \
	m_constants.AddConstant((name), &IStandard->base.pIF->p##kind##Params->member, (low), (high))

// Gives the startup parameters their default values and registers each under a name, so that the command line
// and default_pc.cfg can set it. A few, such as streamingMemoryScale, are left out. "relaunch" and the
// "reload..." values carry settings over a restart of the game.
void TGameManager::AddConstants() // FUNCTION: SHH 0x10f62850
{
	SET_GAME_CONSTANT(Static, relaunch, "relaunch", false);
	SET_GAME_CONSTANT_RANGE(Static, reloadVidResWidth, "reloadVidResWidth", 0, INT_MIN + 2, INT_MAX);
	SET_GAME_CONSTANT_RANGE(Static, reloadVidResHeight, "reloadVidResHeight", 0, INT_MIN + 2, INT_MAX);
	SET_GAME_CONSTANT_RANGE(Static, reloadRefresh, "reloadRefresh", 0, INT_MIN + 2, INT_MAX);
	SET_GAME_CONSTANT(Static, reloadFullScreen, "reloadFullScreen", true);
	SET_GAME_CONSTANT(Static, reloadLowQualityShaders, "reloadLowQualityShaders", false);
	SET_GAME_CONSTANT(Static, strLevelName, "map", "");



	SET_GAME_CONSTANT(Static, strPlayerName, "player", "");
	SET_GAME_CONSTANT(Static, GoToLauncherOnCrash, "GoToLauncherOnCrash", true);



	SET_GAME_CONSTANT_RANGE(Static, playerMesh, "playerMesh", -1, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, fullAmmo, "fullAmmo", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, strippedGraphics, "strippedGraphics", false);




	SET_GAME_CONSTANT(Static, fullScreen, "fullScreen", false);









	SET_GAME_CONSTANT(Static, globalVariables, "globalVariables", "");





	SET_GAME_CONSTANT(Static, disableMemoryImages, "disableMemoryImages", false);




	SET_GAME_CONSTANT(Static, savedPickups, "savedPickups", "");




	SET_GAME_CONSTANT_RANGE(Static, playerHealth, "playerHealth", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT(Static, useWidescreen, "widescreen", false);




	SET_GAME_CONSTANT(Static, useLetterbox, "letterbox", false);




	SET_GAME_CONSTANT(Static, stepVisemes, "stepVisemes", false);




	SET_GAME_CONSTANT(Static, disableFacialAnimation, "disableFacialAnimation", false);




	SET_GAME_CONSTANT(Static, disableSunlight, "disableSunlight", false);




	SET_GAME_CONSTANT(Static, disableBlendShapes, "disableBlendShapes", false);




	SET_GAME_CONSTANT_RANGE(Static, skipFirstTextureMIP, "skipFirstTextureMIP", 4096, INT_MIN + 2, INT_MAX);









	SET_GAME_CONSTANT(Static, convertTriStripsIntoTriLists, "convertTriStripsIntoTriLists", false);




	SET_GAME_CONSTANT_RANGE(Static, highResolutionScreenshotScale, "highResolutionScreenshotScale", 5, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, disableVSync, "disableVSync", false);






	SET_GAME_CONSTANT_RANGE(Static, multiplayerMode, "multiplayerMode", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, disableDefaultPlayerSpawn, "disableDefaultPlayerSpawn", false);




	SET_GAME_CONSTANT(Static, logPackets, "logPackets", false);






	SET_GAME_CONSTANT_RANGE(Static, cheatsEnabled, "cheats", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, equippedPickup, "equippedPickup", "");




	SET_GAME_CONSTANT(Static, logXML, "logmemorystats", false);





	SET_GAME_CONSTANT(Static, logMaterialDescriptors, "logmaterialdescriptors", false);




	SET_GAME_CONSTANT(Static, logFramerate, "logframerate", false);




	SET_GAME_CONSTANT_RANGE(Static, nextmap, "nextmap", 0, INT_MIN + 2, INT_MAX);
	SET_GAME_CONSTANT(Static, ExitAfterLoad, "ExitAfterLoad", false);



	SET_GAME_CONSTANT(Static, secretSwitch, "secretSwitch", false);




	SET_GAME_CONSTANT_RANGE(Static, SpecialDemoMode, "SpecialDemoMode", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, logBones, "logbones", false);




	SET_GAME_CONSTANT(Static, logMemory, "logmemory", false);




	SET_GAME_CONSTANT(Static, logStaticManagerMeshes, "logStaticManagerMeshes", false);




	SET_GAME_CONSTANT(Static, strLoadingParams, "loadparams", "");




	SET_GAME_CONSTANT(Static, strLoadingScreenXmlName, "loadingscreenxml", "");




	SET_GAME_CONSTANT(Static, strLoadingScreenTip, "loadingscreentip", "");




	SET_GAME_CONSTANT(Static, strOutroMovie, "outromovie", "");




	SET_GAME_CONSTANT(Static, loadScreenPrefix, "loadScreenPrefix", "");




	SET_GAME_CONSTANT_RANGE(Static, costumeIndex, "costumeIndex", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, disableMoviePlayer, "disablemovie", false);




	SET_GAME_CONSTANT(Static, killMovieWhenLoadingDone, "killmovie", false);




	SET_GAME_CONSTANT(Static, allowUserSkipMovie, "allowskipmovie", true);




	SET_GAME_CONSTANT(Static, allowGameSkipMovie, "allowgameskipmovie", false);




	SET_GAME_CONSTANT(Static, movie_listPlayed, "alreadyPlayedMovieList", "");




	SET_GAME_CONSTANT(Static, strLanguage, "language", "english");




	SET_GAME_CONSTANT_RANGE(Static, setPackMode, "pack", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, createPakMode, "createPack", "");




	SET_GAME_CONSTANT(Static, createGlobalPak, "createGlobalPack", false);




	SET_GAME_CONSTANT(Static, exitBeforePaks, "exitBeforePaks", false);




	SET_GAME_CONSTANT(Static, genBinaryXML, "genBinaryXML", false);




	SET_GAME_CONSTANT(Static, forceGenBinaryXML, "forceGenBinaryXML", false);




	SET_GAME_CONSTANT(Static, enableBinaryXML, "enableBinaryXML", false);




	SET_GAME_CONSTANT(Static, rebootBetweenLevels, "rebootBetweenLevels", false);











	SET_GAME_CONSTANT(Static, vsync, "vsync", true);




	SET_GAME_CONSTANT_RANGE(Static, vsyncInterval, "vsyncInterval", 1, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, soundEnabled, "sound", true);




	SET_GAME_CONSTANT(Static, audioDiagnosticsEnabled, "audioDiagnostics", false);




	SET_GAME_CONSTANT(Static, dialogueEnabled, "Dialogue", true);




	SET_GAME_CONSTANT(Static, minimizeWarnings, "minwarn", false);
	SET_GAME_CONSTANT(Static, ignoreAborts, "ignoreAborts", false);



	SET_GAME_CONSTANT(Static, preserveBackBuffer, "preservebackbuffer", false);




	SET_GAME_CONSTANT(Static, logLock, "loglock", false);




	SET_GAME_CONSTANT(Static, logMusic, "logMusic", false);




	SET_GAME_CONSTANT(Static, soundCompensation, "soundCompensation", true);




	SET_GAME_CONSTANT(Static, logAnims, "loganims", false);




	SET_GAME_CONSTANT(Static, logTransitions, "logtransitions", false);




	SET_GAME_CONSTANT(Static, logSounds, "logsounds", false);




	SET_GAME_CONSTANT(Static, logLoad, "logload", false);




	SET_GAME_CONSTANT_RANGE(Static, variations, "variations", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, startPaused, "pause", false);





	SET_GAME_CONSTANT_RANGE(Static, restrictorGroup, "restrictorGroup", -1, INT_MIN + 2, INT_MAX);


	// The original registers this unsigned seed through the signed range overload.
	IStandard->base.pIF->pStaticParams->restrictorSeed = 0;
	m_constants.AddConstant("restrictorSeed", reinterpret_cast<int*>(&IStandard->base.pIF->pStaticParams->restrictorSeed), INT_MIN + 2, INT_MAX);





	SET_GAME_CONSTANT(Static, milesSound, "milesSound", false);




	SET_GAME_CONSTANT(Static, pSound3DDevice, "sound3d", "");




	SET_GAME_CONSTANT(Static, execParams, "execParams", "");




	SET_GAME_CONSTANT(Static, cutScene, "cutscene", true);




	SET_GAME_CONSTANT(Static, disableNPC, "disablenpc", false);




	SET_GAME_CONSTANT(Static, useSelectScreen, "useSelectScreen", false);




	SET_GAME_CONSTANT(Static, assertScriptErrors, "scriptErrors", false);




	SET_GAME_CONSTANT(Static, logClassUsage, "logclassusage", false);




	SET_GAME_CONSTANT(Static, noControl, "nocontrol", false);




	SET_GAME_CONSTANT(Static, cinematicCaptureMode, "cinematicCapture", false);




	SET_GAME_CONSTANT_RANGE(Static, cinematicCaptureFrameTime, "cinematicCaptureTime", 0.033333f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, cinematicCaptureScreenHeight, "cinematicCaptureScreenHeight", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, enableStreaming, "enablestreaming", true);




	SET_GAME_CONSTANT(Static, testLoadAllStreamGroups, "testLoadAllStreamGroups", false);




	SET_GAME_CONSTANT(Static, emulateStreaming, "emulatestreaming", false);




	SET_GAME_CONSTANT_RANGE(Static, streamingGlobalBudget, "streamingglobalbudget", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT(Static, measureStreamingUsage, "measurestreaming", false);




	SET_GAME_CONSTANT(Static, playLicenseMovie, "playlicensemovie", false);




	SET_GAME_CONSTANT(Static, detectDirectLaunch, "detectDirectLaunch", false);





	SET_GAME_CONSTANT(Static, rootDir, "root", "");




	SET_GAME_CONSTANT(Static, gameName, "game", "");




	SET_GAME_CONSTANT(Static, bindAllAnims, "allanims", false);




	SET_GAME_CONSTANT(Static, screenFadeColor, "screenfadeexitcolor", "");




	SET_GAME_CONSTANT_RANGE(Static, screenFadeTime, "screenfadeexittime", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT(Static, useDirectInputAPI, "useDirectInputAPI", false);




	SET_GAME_CONSTANT(Static, useLiveMode, "uselivemode", false);




	SET_GAME_CONSTANT(Static, bDisablePrecache, "disableprecache", false);






	SET_GAME_CONSTANT(Static, optionalSequences, "optionalanims", false);




	SET_GAME_CONSTANT_RANGE(Static, antiAlias, "antiAlias", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, rpeCopyDir, "rpecopy", "");




	SET_GAME_CONSTANT(Static, noLog, "nolog", false);




	SET_GAME_CONSTANT(Dynamic, showNoText, "notext", true);




	SET_GAME_CONSTANT(Static, strPreviousLevelName, "previousmap", "");




	SET_GAME_CONSTANT(Static, executableName, "executable", "");




	SET_GAME_CONSTANT(Static, disableKatmai, "noKatmai", false);




	SET_GAME_CONSTANT(Static, quit, "quit", false);




	SET_GAME_CONSTANT(Static, resourceManagerLoad, "resmgrload", "");




	SET_GAME_CONSTANT(Static, packfileName, "packfilename", "");




	SET_GAME_CONSTANT(Static, bLoadInventory, "loadInventory", false);




	SET_GAME_CONSTANT_RANGE(Static, idxMemoryUnit, "memoryunit", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, idxController, "controller", -1, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, spawnIndex, "spawnindex", -1, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, preserveLogFile, "preservelogfile", false);




	SET_GAME_CONSTANT(Static, sessionName, "session", "");




	SET_GAME_CONSTANT(Static, loadPersistentData, "loadpersistentdata", false);




	SET_GAME_CONSTANT_RANGE(Static, precacheCharacters, "precachecharacters", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, precacheWeapons, "precacheweapons", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, delayInit, "delayInit", true);




	SET_GAME_CONSTANT(Static, makePrecacheItemsList, "makePrecacheItemsList", false);




	SET_GAME_CONSTANT(Static, usePrecacheItemsList, "usePrecacheItemsList", true);




	SET_GAME_CONSTANT(Static, dumpStrings, "dumpStrings", false);




	SET_GAME_CONSTANT_RANGE(Static, checkpoint, "checkpoint", -1, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, debugInputStream1, "stream1", -2, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, debugInputStream2, "stream2", -2, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, spawnEntities, "spawn", "");




	SET_GAME_CONSTANT(Static, remoteDebug, "remoteDebug", false);




	SET_GAME_CONSTANT(Static, bResetHealth, "resetHealth", false);




	SET_GAME_CONSTANT(Static, allowSkippableLevelIntroMovies, "allowSkippableLevelIntroMovies", true);




	SET_GAME_CONSTANT(Static, forceVolumeTextures, "forcevolumetextures", false);




	SET_GAME_CONSTANT(Static, dumpData, "dumpData", true);




	SET_GAME_CONSTANT(Static, logPS2emissionMesh, "logPS2emissionMesh", false);




	SET_GAME_CONSTANT_RANGE(Static, resurrected, "resurrected", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, profile, "profile", "");





	SET_GAME_CONSTANT_RANGE(Static, demoTimeout, "demoTimeout", 3.1536e+07f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, attractTriggerTime, "attractTriggerTime", 6e+01f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, timeSinceInput, "timesinceinput", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, demoTimeTotal, "demoTimeTotal", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT(Static, autoSave, "autosave", true);




	SET_GAME_CONSTANT(Static, precacheMusic, "precachemusic", "");




	SET_GAME_CONSTANT(Static, debugAnims, "debuganims", false);




	SET_GAME_CONSTANT(Static, toShellWhenDone, "transtoshell", false);




	SET_GAME_CONSTANT_RANGE(Static, maxActiveCharacter, "maxactivechar", 6, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, funcTimer, "funcTimer", false);




	SET_GAME_CONSTANT_RANGE(Static, funcTimerFrames, "funcTimerFrames", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, preferredWindowRes, "preferredWindowRes", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, preferredFullscreenRes, "preferredFullscreenRes", 0, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT_RANGE(Static, preferredBitDepth, "preferredBitDepth", 16, INT_MIN + 2, INT_MAX);




	SET_GAME_CONSTANT(Static, inToolMode, "inToolMode", false);




	SET_GAME_CONSTANT(Static, bindAllAnims, "bindAllAnims", false);




	SET_GAME_CONSTANT(Static, toShellWhenDone, "toShellWhenDone", false);




	SET_GAME_CONSTANT_RANGE(Static, objRampLow, "objRampLow", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, objRampHigh, "objRampHigh", 0.3f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, tileRampLow, "tileRampLow", 0.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, tileRampHigh, "tileRampHigh", 0.9f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, objLightFactor, "objLightFactor", 2.0f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT_RANGE(Static, tileLightFactor, "tileLightFactor", 0.6f, -1e+38f, 1e+38f);




	SET_GAME_CONSTANT(Static, logResourceLocks, "logResourceLocks", false);




	SET_GAME_CONSTANT(Static, display, "Display", "");




	SET_GAME_CONSTANT(Static, completedMapNames, "completedMaps", "");




	SET_GAME_CONSTANT(Static, selectableMapNames, "selectableMaps", "");




	SET_GAME_CONSTANT(Static, startingLoadout, "startingLoadout", "");




	SET_GAME_CONSTANT(Static, strDebugPrecacheResource, "dbgPrecacheResource", "");




	SET_GAME_CONSTANT(Static, strDebugLoadResource, "dbgLoadResource", "");




	SET_GAME_CONSTANT(Static, strLooseAssetFiles, "looseAssetFiles", "");





	SET_GAME_CONSTANT(Static, strLevelAudioConfig, "levelAudioConfig", "");


	SET_GAME_CONSTANT_RANGE(Static, minFileSizeforCompression, "minFileSizeforCompression", INT_MAX, INT_MIN + 2, INT_MAX);
	SET_GAME_CONSTANT(Static, totallySweetHack_CamX, "totallySweetHack_CamX", false);
	SET_GAME_CONSTANT(Static, totallySweetHack_CamY, "totallySweetHack_CamY", false);
}
#undef SET_GAME_CONSTANT_RANGE
#undef SET_GAME_CONSTANT
TConstantContainer::TConstantContainer() // FUNCTION: SHH 0x10f65020
{
}
// Deletes the registered constants, but not the parameters that they refer to.
TConstantContainer::~TConstantContainer() // FUNCTION: SHH 0x10f65120
{
	m_Constants.ClearAndDelete();
}
// Sets a constant, or keeps the value until a constant of that name is registered.
void TConstantContainer::Add(const char* const name, const char* const value) // FUNCTION: SHH 0x10f65190
{
	cvar* constant = m_Constants.Find(name);
	if (constant)
		constant->setstring(TString(value));
	else
		m_Unprocessed.Insert(name, value);

}
// Registers a bool under a name. Returns false if the name is taken.
bool TConstantContainer::AddConstant(const char* const name, bool* varRef) // FUNCTION: SHH 0x10f65240
{


	if (m_Constants.Find(name))
		return false;

	cvbool* constant = new cvbool(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}
// Registers a string under a name. Returns false if the name is taken.
bool TConstantContainer::AddConstant(const char* const name, TString* varRef) // FUNCTION: SHH 0x10f65300
{


	if (m_Constants.Find(name))
		return false;

	cvstring* constant = new cvstring(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}
// Registers a float under a name. The limits are stored but not enforced.
bool TConstantContainer::AddConstant(const char* const name, float* varRef, const float low, const float high) // FUNCTION: SHH 0x10f653c0
{


	if (m_Constants.Find(name))
		return false;

	cvfloat* constant = new cvfloat(varRef);
	constant->m_rMin = low;
	constant->m_rMax = high;
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;



}
// Registers an int under a name. The limits are stored but not enforced.
bool TConstantContainer::AddConstant(const char* const name, int* varRef, const int low, const int high) // FUNCTION: SHH 0x10f654c0
{


	if (m_Constants.Find(name))
		return false;

	cvint* constant = new cvint(varRef);
	constant->m_iMin = low;
	constant->m_iMax = high;
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;



}
// Applies the value that Add() kept for this name, if there is one.
void TConstantContainer::SetDelayed(const char* const name, cvar* constant) // FUNCTION: SHH 0x10f655b0
{
	TString* initializer;
	if (m_Unprocessed.Find(initializer, name))
	{
		constant->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
}






































































// Logs the values that were given for constants that do not exist, and forgets them.
void TConstantContainer::ReportUnprocessed() // FUNCTION: SHH 0x10f65600
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (!names.IsEmpty())
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);
		ASSERTMSG(names.Length()==values.Length(), "This really should not happen!  -KB-");
		Log(TString("You have %d initialization constants that couldn't be parsed:", names.Length()));
		for (int i = 0; i < names.Length(); ++i)
		{
			Log(TString("\t%s:%s", names[i], *values[i]));
		}
		m_Unprocessed.Clear();
	}
}
// Tells whether a value waits for a constant that does not exist, not whether the constant exists.
bool TConstantContainer::Exists(const char* const name) // FUNCTION: SHH 0x10f65950
{
	return m_Unprocessed.Find(name) != static_cast<const char*>(0);
}
// Sets a constant. An unknown name is ignored, unlike in Add().
void TConstantContainer::SetValue(const char* const name, const char* const value) // FUNCTION: SHH 0x10f659d0
{
	cvar* constant = m_Constants.Find(name);
	if (constant)
		constant->setstring(TString(value));

}
// Reads startup parameters from default_pc.cfg. Lines that start with [ go to a separate list.
void TGameManager::LoadConstants() // FUNCTION: SHH 0x10f65a50
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, "default_pc.cfg", false);
	if (StdFile::GetError(fileHandle))
		return;
	unsigned int size = StdFile::Length(fileHandle);
	char* pBuffer = new char[size + 1];
	StdFile::Serialize(fileHandle, size, pBuffer);
	StdFile::Close(fileHandle);
	pBuffer[size] = 0;
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = true;
	TTextReader reader(pBuffer, size, params);
	delete pBuffer;
	for (unsigned int i = 0; i < reader.nLines; ++i)
	{
		if (!reader.dLine[i].indexStringCount)
			continue;
		if (!StrNCmp(reader.GetString(reader.dLine[i].indexFirstString), "[", 1))
		{
			TString str("%s", reader.GetLineString(i, 0));
			for (unsigned int j = 1; j < reader.dLine[i].indexStringCount; ++j)
			{
				str.Append(TString(" %s", reader.GetLineString(i, j)));
			}
			m_dCustomConstantCommand.Add(str);
			continue;
		}
		if (reader.dLine[i].indexStringCount >= 3)
		{
			const char* name = reader.GetString(reader.dLine[i].indexFirstString);
			const char* value = reader.GetString(reader.dLine[i].indexFirstString + 2);
			m_constants.Add(name, value);
		}
	}
}













// Reads startup parameters of the form name=value or name:value from the command line. Arguments without a
// separator, and those that contain .exe, are skipped.
void TGameManager::ParseConstantParams(const TArray<TString>& dArg) // FUNCTION: SHH 0x10f65d60
{
	char* pSep;
	char* pEqual;
	char separator;

	for (int i = 0; i < dArg.Length(); i++)
	{
		const TString& arg = dArg.At(i);
		bool bIsExecutable = false;
		for (int j = 0; (*arg)[j]; j++)
		{
			if (!StrNICmp(*arg + j, ".exe", 4))
			{
				bIsExecutable = true;
				break;
			}
		}

		if (bIsExecutable)
			continue;

		char str[1024];
		StrCpy(str, *arg);
		pSep = strchr(str, ':');
		pEqual = strchr(str, '=');
		if (pEqual && (!pSep || (int)pEqual < (int)pSep))
			pSep = pEqual;

		if (!pSep)
			continue;

		separator = *pSep;
		*pSep = 0;
		m_constants.Add(str, pSep + 1);
		*pSep = separator;
		m_constants.SetValue(str, pSep + 1);
	}




}
// FUNCTION: SHH 0x10f66c90 ?Find@?$THashString@UTString@@$0CF@@@QBE?AUTString@@PBD@Z // The missing-key path constructs a TString from a null narrow string.
