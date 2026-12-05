#ifndef TMESHINFO_H
#define TMESHINFO_H
#include "StdAssert.h"
struct TGMMeshSpec;

struct TMeshReference {
	char* m_Description;
	char* m_pMeshNameHR;
	char* m_pMeshNameLR;
	char* m_pDialogueTag;
	char* m_pTexturePrefix;
	char* m_ragdollName;
};
#define MAX_MESHES 10
struct TCharacterInformation {
	char* m_ScriptName;
	int m_characterBoundDefaultHeight;
	int m_characterBoundDefaultRadius;
	int m_combatBoundDefualtHeight;
	int m_combatBoundDefualtRadius;
	int m_characterPhantomRadius;
	char* m_textureSet[6];
	TMeshReference m_dMeshData[10];
	char* m_globalTexturePrefix;
	int Get_StringList(const char** dst); // tmeshinfo.h:39
	const char* GetCurrentDescription(int meshIndex); // tmeshinfo.h:49
	void CreateMeshSpec(TGMMeshSpec& spec, const char* pPath, int identifier, bool lowres); // tmeshinfo.h:55
	char* Get_MeshName(int index, bool preferLowRes); // tmeshinfo.h:90
	char* Get_RagdollName(int index); // tmeshinfo.h:98
	char* Get_DialogueTag(int index); // tmeshinfo.h:106
	char* Get_CharacterName(int);
	char* Get_TextureSuffix(int);
};














inline const char* TCharacterInformation::GetCurrentDescription(int meshIndex) // FUNCTION: SHH 0x105c78d0
{
	ASSERTMSG(meshIndex >= 0 && meshIndex < MAX_MESHES, TString("Error - meshIndex not set properly."));
	return m_dMeshData[meshIndex].m_Description;
}

// tmeshinfo.h:90
inline char* TCharacterInformation::Get_MeshName(int index, bool preferLowRes) // STUB: SHH 0x101333e0
{
	for (int i = 0; m_dMeshData[i].m_Description; i++)
	{
		if (i == index)
			return (preferLowRes && m_dMeshData[index].m_pMeshNameLR) ? m_dMeshData[index].m_pMeshNameLR : m_dMeshData[index].m_pMeshNameHR;
	}
	return 0;
}
#endif
