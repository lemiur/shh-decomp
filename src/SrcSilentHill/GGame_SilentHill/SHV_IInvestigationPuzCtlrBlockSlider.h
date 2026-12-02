#ifndef SHV_IINVESTIGATIONPUZCTLRBLOCKSLIDER_H
#define SHV_IINVESTIGATIONPUZCTLRBLOCKSLIDER_H

#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"

enum EBlockSliderPieceOrientation
{
	DEG0,
	DEG90,
	DEG180,
	DEG270,
	INVALID_ORIENTATION
};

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

struct TXMLBlockSliderPuzzleControllerData;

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
protected:
	void HighlightPiece(const TGTickParams& params);
	void DisplayActions();
	TXMLBlockSliderPuzzleControllerData* GetPuzzleControllerData();
	void MovePiece(TXMLBlockSliderPiece* pPiece, const TXML2DGridLocation& to);
	void ProcessPieceMovement(float elapsed);
	TXMLBlockSliderPiece* pMovingPiece;
	TXML2DGridLocation m_movingto;
	int m_nDisplayState;
	TVector2 m_cursorOffset; // PC editor and mouse controls
	TGMMesh* m_pDraggedMesh;
};

struct TBlockSliderMessageDoneMoving : public TPuzzleControllerMessage /* +0x0 */ {
	RTTI_DECLARE(TBlockSliderMessageDoneMoving, TPuzzleControllerMessage) // shv_iinvestigationpuzctlrblockslider.h:14
}; // sizeof 0x4

#endif
