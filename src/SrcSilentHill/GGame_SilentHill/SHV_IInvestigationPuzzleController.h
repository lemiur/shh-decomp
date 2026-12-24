#ifndef SHV_IINVESTIGATIONPUZZLECONTROLLER_H
#define SHV_IINVESTIGATIONPUZZLECONTROLLER_H
#include "GO.h"
#include "SHV_IInvestigationFocusPointGrid.h"
#include "StdRtti.h"
#include "StdMathMatrix.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GObjects/IEntity.h"
// Base of the messages that a puzzle controller sends to the states of its focus points.
struct TPuzzleControllerMessage : public TRTTI
{
	RTTI_DECLARE_NO_ID(TPuzzleControllerMessage, TRTTI) // FUNCTION: SHH 0x10e64390 // FUNCTION: SHH 0x10e643c0 // FUNCTION: SHH 0x10e64460 // FUNCTION: SHH 0x10e64490
};
// Tells a focus point its location in the puzzle grid.
struct TFocusPointGridLocationMessage : public TPuzzleControllerMessage
{
	RTTI_DECLARE_NO_ID(TFocusPointGridLocationMessage, TPuzzleControllerMessage) // FUNCTION: SHH 0x10e644b0 // FUNCTION: SHH 0x10e644e0 // FUNCTION: SHH 0x10e64560 // FUNCTION: SHH 0x10e64590
	TXML2DGridLocation m_location;
};
// The puzzle data read from an XML file. Each puzzle type adds its own data to the focus point grid.
struct TXMLPuzzleControllerData
{
protected:
	TXMLFocusPointGrid m_focusPointGrid;
	EFocusPointTypes m_eFocusPointType;

public:
	virtual ~TXMLPuzzleControllerData() {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual bool ValidatePuzzleData();
	virtual void PreCacheDataFromXML();
	virtual void CreateXMLAssets();
	virtual bool Init() { return true; }
	virtual void Clear();
	virtual void DebugRender();
	virtual bool CreateFocusPoints(IInvestigation* pInvestigationObject);
	virtual void SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat);
	void SetFocusPointParent(IObject* pParent);
	TXMLFocusPointGrid& GetFocusPointGrid() { return m_focusPointGrid; }
	void SetFocusPointType(EFocusPointTypes eFocusPointType) { m_eFocusPointType = eFocusPointType; }
	EFocusPointTypes GetFocusPointType() { return m_eFocusPointType; }
	void SetShowArrow(bool bShowArrow) { m_focusPointGrid.SetShowArrow(bShowArrow); }
};
// Interface for drawing a puzzle's own debug information.
struct TXMLPuzzleControllerDebugInfo
{
	virtual void DrawDebugInfo() = 0;
};

struct TGMMesh;
struct TBoundBox;
struct TPuzzleStateMachineMessage;
// Base of the puzzles inside an investigation: focus points, solved state, mesh animation and triggers.
struct IInvestigationPuzzleController : public IEntity
{
	INSTANCE_DECLARE(IInvestigationPuzzleController, IEntity, true) // FUNCTION: SHH 0x10e7caf0 // FUNCTION: SHH 0x10e7c580 // FUNCTION: SHH 0x10e7cb20 // FUNCTION: SHH 0x10e7cb50 // FUNCTION: SHH 0x10e7cb70
	IInvestigationPuzzleController();
	virtual ~IInvestigationPuzzleController();
	virtual void PreCache();
	virtual void LoadXML();
	virtual bool ValidateXML();
	virtual void PreCacheDataFromXML();
	virtual void CreateXMLAssets();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Reset();
	virtual void Tick() {} // FUNCTION: SHH 0x10e7c480
	virtual void Tick(const TGTickParams& params);
	virtual void Start();
	virtual void End();
	virtual bool IsThisControllerActive();
	virtual bool ProcessInterrupt();
	virtual bool ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual int SlayEd_Tick(float elapsed);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies);
	virtual void UpdateFPLocations(const TMatrix4& input) {} // FUNCTION: SHH 0x10e7cb80
	virtual void SendActivateFPTriggers();
	virtual void SendDeactivateFPTriggers();
	virtual void SendSuccessTriggers();
	virtual void SendAllTriggers();
	virtual void SelectFocusPoint(IInstancePtr<IInvestigationFocusPoint>);
	virtual void PerformSelectionAction();
	virtual void DisplaySelection();
	virtual bool IsSolved();
	virtual bool TestForSolution() { return false; } // FUNCTION: SHH 0x10e7cb90
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input) { return false; } // FUNCTION: SHH 0x10e7cba0
	virtual bool DoesThisInputCauseAction(TInvestigationInputEnum input) { return false; } // FUNCTION: SHH 0x10e7cbc0
	virtual void ActionStart() {} // FUNCTION: SHH 0x10e7cbe0
	virtual bool ActionTick(float elapsed) { return false; } // FUNCTION: SHH 0x10e7cbf0
	bool m_bSolved;
	bool m_bDisableOnSuccess;
	bool m_bTickAlways;
	bool m_bAlreadySolved;
	TInvestigationInputEnum m_LastInput;
	bool m_bPuzzleValid;
	TXMLPuzzleControllerData* m_pXMLData;
	struct TMeshMovementData
	{
		TGMMesh* m_pCurrentlyMovingMesh;
		float m_meshMovementTime;
		float m_meshMovementTimer;
		TMatrix4 m_meshFrom;
		TMatrix4 m_meshTo;
	};
	TArray<IInvestigationPuzzleController::TMeshMovementData> m_dMeshMovementData;
	bool m_bMeshMovementPaused;
	void MoveMesh(TGMMesh* pMesh, const TMatrix4& from, const TMatrix4& to, float moveTime);
	void ProcessMeshMovement(float elapsed);
	bool MeshMoving(TGMMesh* pMesh);
	bool AMeshIsMoving() { return m_dMeshMovementData.Length() > 0; } // shv_iinvestigationpuzzlecontroller.h:219
	void SetMeshMovementPaused(bool bPaused);
	bool GetMeshMovementPaused();
	struct TMeshFadeData
	{
		TGMMesh* m_pCurrentlyFadingOutMesh;
		float m_meshFadeOutTime;
		float m_meshFadeOutTimer;
		bool m_bFadingOut;
	};
	TArray<IInvestigationPuzzleController::TMeshFadeData> m_dMeshFadeData;
	bool m_bMeshFadeOutPaused;
	void FadeMesh(TGMMesh* pMesh, bool bFadeOut, float fadeOutTime);
	void ProcessMeshFade(float elapsed);
	bool MeshFading(TGMMesh* pMesh);
	bool AMeshIsFading() { return m_dMeshFadeData.Length() > 0; } // shv_iinvestigationpuzzlecontroller.h:240
	void SetFadePaused(bool);
	bool GetFadePaused();
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) {} // FUNCTION: SHH 0x10e7cc10
	void SetInvestigationObject(IInstancePtr<IInvestigation> pInvestigation);
	static void ConvertToScreenBounds(TBoundBox& bounds, TVector2& min, TVector2& max);
	IInstancePtr<IInvestigation> GetInvestigationPtr() { return m_pInvestigation; } // FUNCTION: SHH 0x10e7c6b0
	virtual void SetFocusPoints(const TArray<IInstancePtr<IInvestigationFocusPoint> >& dPuzzleFPList);
	virtual bool IsCursorInBounds(IInvestigationFocusPoint*) { return false; } // FUNCTION: SHH 0x10e7cc20
protected:
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dSelectedFPList;
	int m_nNumSelectForAction;
	float m_puzzleScaleX;
	float m_puzzleScaleY;
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dPuzzleFPList;
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dSuccessActivateFPList;
	TArray<IInstancePtr<IInvestigationFocusPoint> > m_dSuccessDeactivateFPList;
	TArray<IInstancePtr<IObject> > m_dSuccessTriggerList;
	TString m_puzzleXMLFile;
	bool m_bDrawArrow;
	TString m_puzzleXMLDirectory;
	bool unk330;
	bool unk331;
	IInstancePtr<IInvestigation> m_pInvestigation;
	virtual const char* GetIconName() { return "Director"; } // FUNCTION: SHH 0x10e7c490
public:
	static bool m_bDrawDebug;
	TXMLPuzzleControllerDebugInfo* m_pDebugInfo;
};
// Starts as an unsolved puzzle at normal scale that disables its focus points once it is solved.
inline IInvestigationPuzzleController::IInvestigationPuzzleController() // FUNCTION: SHH 0x10e7c880
	: m_bSolved(false), m_bDisableOnSuccess(true), m_bTickAlways(false),
	  m_bAlreadySolved(false), m_bPuzzleValid(false), m_pXMLData(0),
	  m_bMeshMovementPaused(false), m_bMeshFadeOutPaused(false),
	  m_nNumSelectForAction(2), m_puzzleScaleX(1.0f), m_puzzleScaleY(1.0f),
	  m_puzzleXMLFile(""), m_bDrawArrow(true), m_puzzleXMLDirectory("gameinfo\\puzzles"),
	  unk330(false), unk331(false), m_pInvestigation(0), m_pDebugInfo(0)
{
	managerFlags |= 0x80000;
	m_dMeshMovementData.Clear();
	m_dontAssignToStreamGroup = true;
}

#endif
