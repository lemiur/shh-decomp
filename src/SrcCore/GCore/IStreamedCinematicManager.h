#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"

struct ICharacter;
struct IObject;
struct TGMMesh;
struct TGMAnimMesh;
struct TFXRecord;
struct TTextureHintRecord;
struct TStreamedCinematicObject {
	ICharacter* m_pCharacter; /* +0x000 */
	IObject* m_pObject; /* +0x004 */
	TGMMesh* m_mesh; /* +0x008 */
	TGMAnimMesh* m_pAnimMesh; /* +0x00C */
	short m_idxAnim; /* +0x010 */
	bool m_startGhosted; /* +0x012 */
	bool m_startAnimGhosted; /* +0x013 */
	bool m_endGhosted; /* +0x014 */
	bool m_renderDisabled; /* +0x015 */
	bool m_loadedFromFile; /* +0x016 */
	bool m_setPositionAtStartup; /* +0x017 */
	float m_savedScale; /* +0x018 */
	int m_headerIndex; /* +0x01C */
	void* m_hAnim; /* +0x020 */
	TIDString m_name; /* +0x024 */
	TArray<TFXRecord> m_fxList; /* +0x030 */
	TArray<TTextureHintRecord> m_textureHints; /* +0x050 */
	TStreamedCinematicObject(); // istreamedcinematicmanager.cpp:113
	~TStreamedCinematicObject(); // istreamedcinematicmanager.cpp:117
}; // sizeof 0x70

#endif
