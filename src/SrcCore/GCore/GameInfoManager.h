#ifndef GAMEINFOMANAGER_H
#define GAMEINFOMANAGER_H
#include "XMLHeader.h"
#include "StdDynArray.h"
#include "StdString.h"

#include "TXMLPropertyFormatter.h"
// Gives a sound cue path a global name.
struct TGlobalCue
{
	TGlobalCue() // FUNCTION: SHH 0x108387b0
	{
		mCue = "";
		mPath = "";
	}
	void XML_Serialize(TXMLPropertyFormatter& propFormatter); // gameinfomanager.cpp:7
	TString mCue; /* +0x000 */
	TString mPath; /* +0x004 */
}; // sizeof 0x8
// The global sound files: the cue hierarchy and the audio configuration that is loaded for every map.
struct TGlobalAudioInfo
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108372a0
	static const char* XML_GetName() { return "StdAudio"; }
	TString GlobalHierarchyXML; /* +0x004 */
	TString GlobalConfigSAC; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& propFormatter)
	{
		propFormatter.XML_Attr("GlobalHierarchyXML", GlobalHierarchyXML);
		propFormatter.XML_Attr("GlobalConfig", GlobalConfigSAC);
	}
}; // sizeof 0xC
// Looks up sound cue paths by their global name.
struct TGlobalAudioCues
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108372c0
	static const char* XML_GetName() { return "GlobalCues"; }
	TArray<TGlobalCue> m_GlobalSounds; /* +0x004 */
	void XML_Serialize(TXMLPropertyFormatter& propFormatter); // gameinfomanager.cpp:13
	TString GetCue(const TString& Cue); // gameinfomanager.h:61
}; // sizeof 0x24
// Settings from GameInfo.xml that hold for the whole game. Loaded when GetSingleton is first called.
struct TGameInfoManager
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108372e0
	static const char* XML_GetName() { return "GameInfoData"; }
	static TGameInfoManager* GetSingleton()
	{
		static TGameInfoManager sgManager;
		return &sgManager;
	}
	void XML_Serialize(TXMLPropertyFormatter& propFormatter); // gameinfomanager.cpp:60
	TGlobalAudioInfo Audio; /* +0x004 */
	TGlobalAudioCues GlobalAudioCues; /* +0x010 */
	float m_DEBUG_Camera_MoveSpeed; /* +0x034 */
	float m_DEBUG_Camera_RotateSpeed; /* +0x038 */
	TString m_GammaTexture; /* +0x03C */
	int m_CHEATWINDOW_Start1; /* +0x040 */
	int m_CHEATWINDOW_Start2; /* +0x044 */
	int m_CHEATWINDOW_Start3; /* +0x048 */
	int m_CHEATWINDOW_Start4; /* +0x04C */
	int m_DEBUG_CameraCommand_Forward; /* +0x050 */
	int m_DEBUG_CameraCommand_Back; /* +0x054 */
	int m_DEBUG_CameraCommand_Left; /* +0x058 */
	int m_DEBUG_CameraCommand_Right; /* +0x05C */
	int m_DEBUG_CameraCommand_MoveUp; /* +0x060 */
	int m_DEBUG_CameraCommand_MoveDown; /* +0x064 */
	int m_DEBUG_CameraCommand_CameraX; /* +0x068 */
	int m_DEBUG_CameraCommand_CameraY; /* +0x06C */
	int m_DEBUG_CameraCommand_PauseGame; /* +0x070 */
	int m_DEBUG_CameraCommand_SpeedUp; /* +0x074 */
	int m_DEBUG_CameraCommand_SpeedDown; /* +0x078 */
	int m_DEBUG_CameraCommand_WiredOrShaded; /* +0x07C */
	int m_DEBUG_CameraCommand_ShowCollision; /* +0x080 */
	int m_DEBUG_CameraCommand_LightToggle; /* +0x084 */
	int m_DEBUG_CameraCommand_ShowLightSplitting; /* +0x088 */
	int m_DEBUG_CameraCommand_ShowSectors; /* +0x08C */
	int m_DEBUG_CameraCommand_ShowPortals; /* +0x090 */
	int m_DEBUG_CameraCommand_ShowRealTimeLights; /* +0x094 */
private:
	TGameInfoManager(); // gameinfomanager.cpp:46
}; // sizeof 0x98
// Returns the path of the cue with the given global name, or an empty string if there is none.
inline TString TGlobalAudioCues::GetCue(const TString& Cue) // FUNCTION: SHH 0x10437b80
{
	for (int i = 0; i < m_GlobalSounds.Length(); i++)
	{
		if (m_GlobalSounds[i].mCue == Cue)
			return m_GlobalSounds[i].mPath;
	}
	return "";
}

#endif
