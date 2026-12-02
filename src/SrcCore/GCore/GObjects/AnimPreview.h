#ifndef ANIMPREVIEW_H
#define ANIMPREVIEW_H

#include "StdString.h"
#include "StdDynArray.h"

struct TScriptDef;

struct TAnimPreviewData {
	TAnimPreviewData(); // animpreview.cpp:15
	void Clear(); // animpreview.cpp:20
	void Tick(float fElapsed); // animpreview.cpp:30
	TString m_strAnimPreview; /* +0x000 */
	int m_nAnimPreviewLength; /* +0x004 */
	int m_nAnimPreviewFrame; /* +0x008 */
	float m_fAnimPreviewElapsed; /* +0x00C */
	float m_fAnimScaleSpeed; /* +0x010 */
	unsigned int m_nAnimPreviewMode; /* +0x014 */
}; // sizeof 0x18

struct TAnimPreview : public TAnimPreviewData
{
	TAnimPreview();
	void Tick(float fElapsed);
	void Prop_Serialize(TScriptDef* pDef, const TString& scriptName);

	TArray<TString> m_dAnimPreviewList;
	unsigned int m_nPreviewMode;
	bool m_bEnableAnimation;
};

#endif
