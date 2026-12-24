#ifndef TMESHINFO_H
#define TMESHINFO_H
#include "StdAssert.h"
#include "../../GMesh/GMMeshSpec.h"
// One mesh a character can use, with its low-resolution version, dialogue tag and ragdoll.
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



// Fills dst with the descriptions of the character's meshes, followed by a 0, and returns how many there are.
// The caller must provide enough room.
inline int TCharacterInformation::Get_StringList(const char** dst)
{
	int count = 0;
	for (; m_dMeshData[count].m_Description; ++count)
		dst[count] = m_dMeshData[count].m_Description;
	dst[count] = 0;
	return count;
}
// Returns the description of the given mesh. The index must be below MAX_MESHES (10).
inline const char* TCharacterInformation::GetCurrentDescription(int meshIndex) // FUNCTION: SHH 0x105c78d0
{
	ASSERTMSG(meshIndex >= 0 && meshIndex < MAX_MESHES, TString("Error - meshIndex not set properly."));
	return m_dMeshData[meshIndex].m_Description;
}

// tmeshinfo.h:90
inline char* TCharacterInformation::Get_MeshName(int index, bool preferLowRes) // FUNCTION: SHH 0x101333e0
{
	for (int i = 0; m_dMeshData[i].m_Description; i++)
	{
		if (i == index)
			return (preferLowRes && m_dMeshData[index].m_pMeshNameLR) ? m_dMeshData[index].m_pMeshNameLR : m_dMeshData[index].m_pMeshNameHR;
	}
	return 0;
}
// Returns the speaker tag used for the given mesh in dialogue, or 0 if there is no such mesh.
inline char* TCharacterInformation::Get_DialogueTag(int index)
{
	for (int i = 0; m_dMeshData[i].m_Description; i++)
	{
		if (i == index)
			return m_dMeshData[index].m_pDialogueTag;
	}
	return 0;
}
// Returns the ragdoll name of the given mesh, or 0 if there is no such mesh.
inline char* TCharacterInformation::Get_RagdollName(int index)
{
	for (int i = 0; m_dMeshData[i].m_Description; i++)
	{
		if (i == index)
			return m_dMeshData[index].m_ragdollName;
	}
	return 0;
}
// Points the spec at the given mesh in pPath (low-resolution if wanted and available) and at its ragdoll.
inline void TCharacterInformation::CreateMeshSpec(TGMMeshSpec& spec, const char* pPath, int identifier, bool lowres) // FUNCTION: SHH 0x1053a970
{
	spec.m_file.SetPath(pPath);
	spec.m_baseMeshName = TIDString();
	spec.m_file.SetFile(Get_MeshName(identifier, lowres));
	spec.m_ragdollName = Get_RagdollName(identifier);
}
// Returns the suffix of a texture set, counted from 1, or 0 for index 0.
inline char* TCharacterInformation::Get_TextureSuffix(int index)
{
	return index ? m_textureSet[index - 1] : 0;
}
#endif
