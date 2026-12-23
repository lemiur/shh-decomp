#ifndef SHV_IINVESTIGATIONPUZCTLRBLOCKSLIDER_H
#define SHV_IINVESTIGATIONPUZCTLRBLOCKSLIDER_H

#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_TBlurJitter.h"
#include "../../SrcCore/GCore/GSound.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"

enum EBlockSliderPieceOrientation
{
	DEG0,
	DEG90,
	DEG180,
	DEG270,
	INVALID_ORIENTATION
};
static const char* g_pBlockSliderPieceOrientationStrings[] = { "Forward", "Right", "Backward", "Left", 0 };
struct TXMLBlockSliderPiece
{
	TXML2DGridLocation m_location;
	TXML2DGridLocation m_solution;
	TXMLFocusPointGrid m_shape;
	TString m_meshName;
	TGMMeshSpec m_meshSpec;
	TGMMesh* m_pMesh;
	EBlockSliderPieceOrientation m_eOrientation;
	TVector m_rotationOffset;
	TMatrix4 m_renderMatrix;
	TIDString m_tidDescription;
	float m_fDescriptionTime;
	TString orientationString;
	TVector rotationOffset;
	void XML_Serialize(TXMLPropertyFormatter& f);
	void PreCacheDataFromXML();
	void CreateXMLAssets();
	bool ValidateXMLData();
	bool ThisPieceOccupiesThisPosition(const TXML2DGridLocation& location);
	static EBlockSliderPieceOrientation GetOrientationFromString(const char* orientation);
	void GetMyGridLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& dMyLocations);
	bool IsSolved();
	TMatrix4& GetRenderMatrix() { return m_renderMatrix; }
	void GetMyMiddleLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& MyMiddleLocation);
	void Display_DescriptionTID();
	void Remove_DescriptionTID();
	TXMLBlockSliderPiece()
		: m_pMesh(0), m_eOrientation(INVALID_ORIENTATION), m_rotationOffset(0.0f, 0.0f, 0.0f),
		  m_renderMatrix(true), m_tidDescription(""), m_fDescriptionTime(0.0f), rotationOffset(0.0f, 0.0f, 0.0f)
	{
	}
	~TXMLBlockSliderPiece();
	void Clear();
};

struct TXMLBlockSliderPuzzleControllerData : public TXMLPuzzleControllerData
{
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void PreCacheDataFromXML();
	virtual void CreateXMLAssets();
	virtual bool ValidatePuzzleData();
	TXMLBlockSliderPiece* CanMovePiece(const TXML2DGridLocation& from, const TXML2DGridLocation& to);
	TXMLBlockSliderPiece* GetPiece(const TXML2DGridLocation& location);
	bool TestForSolution();
	void ActivateFocusPoints(TXMLBlockSliderPiece* pPiece);
	void DeactivateFocusPoints(TXMLBlockSliderPiece* pPiece);
	void TickPieceHighlight(float elapsed, const TXML2DGridLocation& location);
	TXMLBlockSliderPuzzleControllerData() : m_highlightColor(1.0f, 1.0f, 1.0f, 1.0f) // FUNCTION: SHH 0x10e7cc80
	{
		m_lastPosition.SetInvalidLocation();
		m_lastHighlightLocation.SetInvalidLocation();
	}
	virtual void Clear();
private:
	TBlurJitter m_PieceBlurJitter;
	TXML2DGridLocation m_lastHighlightLocation;
	TArray<TXMLBlockSliderPiece> m_dPuzzlePieces;
	float m_movementTime;
	TString m_movementSound;
	TString m_blockedSound;
	GSound m_SndMove;
	GSound m_SndBlocked;
	TXML2DGridLocation m_lastPosition;
	TRGBA m_highlightColor;
protected: friend struct TBlockSliderDebugInfo;
	void DisplayPieceDescription(const TXML2DGridLocation& location);
	void RemovePieceDescription();
	friend struct IInvestigationPuzzle_BlockSlider; // IInvestigationPuzzle_BlockSlider::Tick removes the piece description
};

struct IInvestigationPuzzle_BlockSlider;

struct TBlockSliderDebugInfo : public TXMLPuzzleControllerDebugInfo
{
	TBlockSliderDebugInfo(IInvestigationPuzzle_BlockSlider* pController) : m_pPuzzleController(pController) {}
	IInvestigationPuzzle_BlockSlider* m_pPuzzleController;
	virtual void DrawDebugInfo();
	TXML2DGridLocation m_highlightLocation;
};

struct IInvestigationPuzzle_BlockSlider : public IInvestigationPuzzleController
{
	INSTANCE_DECLARE(IInvestigationPuzzle_BlockSlider, IInvestigationPuzzleController, true) // FUNCTION: SHH 0x10e7c4b0 // FUNCTION: SHH 0x10e7c4e0 // FUNCTION: SHH 0x10e7c610 // FUNCTION: SHH 0x10e7c640 // FUNCTION: SHH 0x10e7c660
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputCauseAction(TInvestigationInputEnum input);
	virtual void ActionStart();
	virtual bool ActionTick(float elapsed);
	virtual bool ProcessInterrupt();
	virtual void Prop_Serialize();
	virtual bool TestForSolution();
	virtual void End();
	virtual void UpdateFPLocations(const TMatrix4& input);
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void SlayEd_Init();
	virtual bool IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint);
	IInvestigationPuzzle_BlockSlider();
	virtual ~IInvestigationPuzzle_BlockSlider();
protected: friend struct TBlockSliderDebugInfo;
	void HighlightPiece(const TGTickParams& params);
	void DisplayActions();
	TXMLBlockSliderPuzzleControllerData* GetPuzzleControllerData() { return (TXMLBlockSliderPuzzleControllerData*)m_pXMLData; }
	void MovePiece(TXMLBlockSliderPiece* pPiece, const TXML2DGridLocation& to);
	void ProcessPieceMovement(float elapsed);
	TXMLBlockSliderPiece* pMovingPiece;
	TXML2DGridLocation m_movingto;
	int m_nDisplayState;
	TVector2 m_cursorOffset; // PC editor and mouse controls
	TGMMesh* m_pDraggedMesh;
};

struct TBlockSliderMessageDoneMoving : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TBlockSliderMessageDoneMoving, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrblockslider.h:14
}; // sizeof 0x4

#endif
