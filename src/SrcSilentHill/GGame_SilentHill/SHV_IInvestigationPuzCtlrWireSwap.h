#ifndef SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H
#define SHV_IINVESTIGATIONPUZCTLRWIRESWAP_H

#include "SHV_IInvestigationFocusPointGrid.h"
#include "SHV_TBlurJitter.h"
#include "../../SrcCore/GCore/GSound.h"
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
	TXMLWirePuzzleMeshData() : m_xDifference(0) {}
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
	RTTI_DECLARE_NO_ID(TWireSwapMessageUnhideWire, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:294
	int nWireIdx; /* +0x004 */
}; // sizeof 0x8

struct TWireSwapMessageTestSolution : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TWireSwapMessageTestSolution, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:289
	bool unk4; /* +0x004 */
}; // sizeof 0x4

struct TWireSwapMessageActionOver : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TWireSwapMessageActionOver, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrwireswap.h:284
}; // sizeof 0x4

struct TXMLWireSwapPuzzleControllerData : public TXMLPuzzleControllerData
{
	enum ESWITCHSTATE
	{
		SWITCH_START_OFF = 0,
		SWITCH_OFF = 1,
		SWITCH_ON = 2,
		SWITCH_TURN_OFF = 3,
		SWITCH_TURN_ON = 4
	};
	TArray<TArray<TXMLWirePuzzleMeshData> > m_meshData;
	TArray<TXMLWirePuzzleWireData> m_wires;
	TArray<TXMLWirePuzzleConnectorData> m_Connectors;
	TArray<TXMLWirePuzzleOnOffData> m_Lights;
	TXMLWirePuzzleOnOffData m_Switch;
	TArray<TArray<TGMMesh *> > m_dMeshPool;
	float m_meshFadeTime;
	TRGBA m_highlightColor;
	TString m_wireAttachSound;
	TString m_wireSwapSound;
	TString m_lightOnSound;
	TString m_powerUpSound;
	TString m_powerFailSound;
	TString m_SwitchOnSound;
	TString m_SwitchOffSound;
	TArray<TIDString> m_SparkFXIDs;
	GSound m_SndWireAttach;
	GSound m_SndWireSwap;
	GSound m_SndLightOn;
	GSound m_SndPowerSuccess;
	GSound m_SndPowerFail;
	GSound m_SndSwitchOn;
	GSound m_SndSwitchOff;
	bool unk344; // PC only: the TWireSwapMessageTestSolution result, read by HighlightSwitch and HighlightLights
	ESWITCHSTATE m_nSwitchState;
	TXMLFocusPointref* m_pSwithFPRef;
	float m_fSwitchtimer;
	float m_fTotalSwitchTime;
	float m_fSwitchOnTime;
	int m_lightClickCounter;
	TArray<TXMLWirePuzzleMeshData> meshData;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual bool Init();
	virtual void CreateXMLAssets();
	virtual void PreCacheDataFromXML();
	virtual void Clear();
	virtual bool CreateFocusPoints(IInvestigation* pInvestigationObject);
	void ProcessMeshData(const TArray<TXMLWirePuzzleMeshData>& meshData);
	void GetMeshLocation(TMatrix4& dst, const TXML2DGridLocation& from, const TXML2DGridLocation& to);
	int GetWireVariation(int wireindex);
	TGMMesh* GetMesh(int xDifference, int ExcludeVariation, bool bHidden);
	void ReleaseMesh(TGMMesh* finishedMesh, int xDifference);
	int GetWireIndex(TXMLWirePuzzleWireData* pWireData);
	TXMLWirePuzzleWireData* GetWire(const TXML2DGridLocation& location);
	TXMLWirePuzzleWireData* GetWireByToLocation(const TXML2DGridLocation& toLocation);
	TXML2DGridLocation GetFirstOpenLocation(const TXML2DGridLocation& startLocation);
	void FlipFlopActiveFocusPoints();
	bool IsSolved();
	int GetSolutionCount();
	void HighlightWire(const TXML2DGridLocation& location);
	void HighlightActiveConnector(float fElapsed, const TXML2DGridLocation& location);
	void HighlightSwitch(float elapsed, bool bHighlight);
	void HighlightLights();
	void PlaySuccessSound(const TMatrix4& loc);
	void PlayFailSound(const TMatrix4& loc);
	TXMLWirePuzzleConnectorData* GetConnector(const TXML2DGridLocation& location);
	TXMLWireSwapPuzzleControllerData();
	virtual ~TXMLWireSwapPuzzleControllerData();
private:
	TBlurJitter m_PieceBlurJitter;
	TBlurJitter m_WireBlurJitter;
};

struct IInvestigationPuzzle_WireSwap : public IInvestigationPuzzleController
{
	INSTANCE_DECLARE(IInvestigationPuzzle_WireSwap, IInvestigationPuzzleController, true)
	IInvestigationPuzzle_WireSwap();
	virtual ~IInvestigationPuzzle_WireSwap();
	virtual void InitInLevel();
	virtual void Tick() {} // FUNCTION: SHH 0x10e96600
	virtual void Tick(const TGTickParams& params);
	virtual bool ProcessInterrupt();
	virtual void Prop_Serialize();
	virtual bool TestForSolution();
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage);
	virtual void End();
	virtual bool IsSolved();
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputCauseAction(TInvestigationInputEnum input);
	virtual void ActionStart();
	virtual bool ActionTick(float elapsed);
	virtual bool IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint);
	enum EWireSwapMoveState
	{
		MOVE_STATE_DISPLAY_INVITE = 0,
		MOVE_STATE_WAITING = 1,
		MOVE_STATE_STARTED_MOVE = 2,
		MOVE_STATE_INVITE_CONNECT = 3,
		MOVE_STATE_WAITING_FOR_MOVE = 4,
		MOVE_STATE_FADING_OUT_ALREADY_ATTACHED = 5,
		MOVE_STATE_FADING_IN_NEW_ATTACHED = 6,
		MOVE_STATE_SWITCH_ON = 7
	};
protected:
	int m_nDisplayState;
	float m_ActionTimer;
	TArray<TXML2DGridLocation> m_Snapshot;
	TXML2DGridLocation m_startLocation;
	TXML2DGridLocation m_startingLocationTo;
	TXML2DGridLocation LastSwapFrom;
	TXML2DGridLocation LastSwapTo;
	IInstancePtr<IObject> m_pWiringBox;
	TArray<IInstancePtr<IObject> > m_dSwitchFailTriggerList;
	TArray<IInstancePtr<IObject> > m_dSwitchSuccessTriggerList;
	EWireSwapMoveState m_eMoveState;
	void SelectNextConnector();
	void SwitchToUpperConnectors();
	void ResetCurrentToUpperConnector();
	bool StartMove(const TXML2DGridLocation& from);
	bool Move(const TXML2DGridLocation& to);
	void GrabSnapshot();
	bool Swap(const TXML2DGridLocation& from, const TXML2DGridLocation& to);
	bool ProcessMove(float elapsed);
	void DisplayActions();
	TXMLWireSwapPuzzleControllerData* GetPuzzleControllerData() { return (TXMLWireSwapPuzzleControllerData*)m_pXMLData; }
};

struct IInvestigationPuzzle_WireUnhide : public IEntity
{
	INSTANCE_DECLARE(IInvestigationPuzzle_WireUnhide, IEntity, true)
	IInvestigationPuzzle_WireUnhide();
	virtual void Trigger();
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	IInstancePtr<IInvestigationPuzzle_WireSwap> m_pPuzController;
	int m_nWireIdx;
};

#endif
