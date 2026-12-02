#ifndef SHV_IINVESTIGATIONPUZZLECONTROLLER_H
#define SHV_IINVESTIGATIONPUZZLECONTROLLER_H

#include "SHV_IInvestigationFocusPointGrid.h"
#include "StdRTTI.h"
#include "StdMathMatrix.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GObjects/IEntity.h"

struct TPuzzleControllerMessage : public TRTTI
{
	RTTI_DECLARE_NO_ID(TPuzzleControllerMessage, TRTTI)
};

struct TFocusPointGridLocationMessage : public TPuzzleControllerMessage
{
	RTTI_DECLARE_NO_ID(TFocusPointGridLocationMessage, TPuzzleControllerMessage)
	TXML2DGridLocation m_location;
};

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

struct TXMLPuzzleControllerDebugInfo
{
	virtual void DrawDebugInfo() = 0;
};

struct TGMMesh;
struct TBoundBox;
struct TPuzzleStateMachineMessage;

struct IInvestigationPuzzleController : public IEntity
{
	INSTANCE_DECLARE(IInvestigationPuzzleController, IEntity, true) // STUB: SHH 0x10e7caf0 // FUNCTION: SHH 0x10e7c580 // STUB: SHH 0x10e7cb20 // STUB: SHH 0x10e7cb50 // STUB: SHH 0x10e7cb70 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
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
	virtual void UpdateFPLocations(const TMatrix4& input) {} // STUB: SHH 0x10e7cb80 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	virtual void SendActivateFPTriggers();
	virtual void SendDeactivateFPTriggers();
	virtual void SendSuccessTriggers();
	virtual void SendAllTriggers();
	virtual void SelectFocusPoint(IInstancePtr<IInvestigationFocusPoint>);
	virtual void PerformSelectionAction();
	virtual void DisplaySelection();
	virtual bool IsSolved();
	virtual bool TestForSolution() { return false; } // STUB: SHH 0x10e7cb90 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input) { return false; } // STUB: SHH 0x10e7cba0 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	virtual bool DoesThisInputCauseAction(TInvestigationInputEnum input) { return false; } // STUB: SHH 0x10e7cbc0 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	virtual void ActionStart() {} // STUB: SHH 0x10e7cbe0 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	virtual bool ActionTick(float elapsed) { return false; } // STUB: SHH 0x10e7cbf0 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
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
	bool AMeshIsMoving();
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
	bool AMeshIsFading();
	void SetFadePaused(bool);
	bool GetFadePaused();
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) {} // STUB: SHH 0x10e7cc10 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
	void SetInvestigationObject(IInstancePtr<IInvestigation> pInvestigation);
	static void ConvertToScreenBounds(TBoundBox& bounds, TVector2& min, TVector2& max);
	IInstancePtr<IInvestigation> GetInvestigationPtr();
	virtual void SetFocusPoints(const TArray<IInstancePtr<IInvestigationFocusPoint> >& dPuzzleFPList);
	virtual bool IsCursorInBounds(IInvestigationFocusPoint*) { return false; } // STUB: SHH 0x10e7cc20 // Open. The block-slider controller-data constructor is needed to emit the retail copy.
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

#endif
