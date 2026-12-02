#ifndef SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H
#define SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H

#include "SHV_IInvestigationFocusPointGrid.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "SHV_IInvestigationPuzzleController.h"

struct TGMMesh;
struct TRndTexture;

struct TXMLWirePuzzleMeshData
{
	TString m_meshName;
	int m_xDifference;
	TGMMeshSpec m_meshSpec;
	void XML_Serialize(TXMLPropertyFormatter& f);
	void CreateXMLAssets();
	void PreCacheDataFromXML();
	void Init();
};

struct TXMLWirePuzzleWireData
{
	TString m_textureName;
	TXML2DGridLocation m_from;
	TXML2DGridLocation m_to;
	TXML2DGridLocation m_solution;
	bool m_bHidden;
	TGMMesh* m_pMesh;
	TResource<TRndTexture> m_texture;

	TXMLWirePuzzleWireData() : m_bHidden(false), m_pMesh(0) {}
	~TXMLWirePuzzleWireData() {}
	void XML_Serialize(TXMLPropertyFormatter& f);
	void CreateXMLAssets();
	void PreCacheDataFromXML();
	void Clear();
};

struct TXMLWirePuzzleConnectorData
{
	TXML2DGridLocation m_location;
	TString m_meshName;
	TGMMesh* m_pMesh;
	TGMMeshSpec m_meshSpec;

	TXMLWirePuzzleConnectorData() : m_pMesh(0) {}
	~TXMLWirePuzzleConnectorData();
	void XML_Serialize(TXMLPropertyFormatter& f);
	void CreateXMLAssets();
	void PreCacheDataFromXML();
	void Clear();
};

struct TXMLWirePuzzleOnOffData
{
	TXML2DGridLocation m_location;
	TString m_meshNameOn;
	TString m_meshNameOff;
	TGMMesh* m_pOnMesh;
	TGMMesh* m_pOffMesh;
	TGMMeshSpec m_meshSpec_On;
	TGMMeshSpec m_meshSpec_Off;
	TString m_OnTextureName;
	TString m_OffTextureName;
	TResource<TRndTexture> m_NormalTexture;
	TResource<TRndTexture> m_OnTexture;
	TResource<TRndTexture> m_OffTexture;

	TXMLWirePuzzleOnOffData() : m_meshNameOn(""), m_meshNameOff(""), m_pOnMesh(0), m_pOffMesh(0) {}
	~TXMLWirePuzzleOnOffData();
	void XML_Serialize(TXMLPropertyFormatter& f);
	void CreateXMLAssets();
	void PreCacheDataFromXML();
	void Clear();
};

struct TWireSwapMessageUnhideWire : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE(TWireSwapMessageUnhideWire, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:294
	int nWireIdx; /* +0x004 */
}; // sizeof 0x8

struct TWireSwapMessageTestSolution : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE(TWireSwapMessageTestSolution, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:289
}; // sizeof 0x4

struct TWireSwapMessageActionOver : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE(TWireSwapMessageActionOver, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:284
}; // sizeof 0x4

#endif
