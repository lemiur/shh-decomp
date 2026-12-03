#ifndef SHV_IINVESTIGATIONPUZCTLRKEYPAD_H
#define SHV_IINVESTIGATIONPUZCTLRKEYPAD_H

#include "SHV_IInvestigationPuzzleController.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GSound.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "../../SrcCore/GMesh/GMMesh.h"

struct TGMMesh;

struct TXMLKeypadButton
{
	TXML2DGridLocation m_location;
	TString m_meshName;
	TString m_soundName;
	int m_buttonValue;
	TGMMeshSpec m_meshSpec;
	TGMMesh* m_pMesh;
	TGMMesh* m_pGlowMesh;
	GSound m_sound;

	TXMLKeypadButton() : m_soundName(""), m_buttonValue(-1), m_pMesh(0) {}
	~TXMLKeypadButton()
	{
		if (m_pMesh)
			delete m_pMesh;
	}
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool ValidateData();
	void PreCacheDataFromXML();
	void CreateXMLAssets();
	void Init();
};

struct TRndTexture;

struct TXMLKeypadPuzzleControllerData : public TXMLPuzzleControllerData
{
	float m_buttonPressTime;
	float m_buttonDepressedTime;
	float m_successSoundDelay;
	float m_fFontAlpha;
	TString m_fontName;
	TString m_failureFontName;
	TString m_solution;
	TString m_successSoundName;
	TString m_failureSoundName;
	GSound m_successSound;
	GSound m_failureSound;
	TArray<TXMLKeypadButton> m_buttons;
	float m_offsetDistance;
	int m_maxNumberOfEntries;
	float m_failureTextColorTimer;
	TString m_normalTextureSpec;
	TString m_normalTextureDiff;
	TString m_hightlightTextureSpec;
	TString m_hightlightTextureDiff;
	TResource<TRndTexture> m_textureNSpec;
	TResource<TRndTexture> m_textureNDiff;
	TResource<TRndTexture> m_textureHSpec;
	TResource<TRndTexture> m_textureHDiff;
	virtual ~TXMLKeypadPuzzleControllerData() {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void PreCacheDataFromXML();
	virtual void CreateXMLAssets();
	virtual bool ValidatePuzzleData();
	virtual void Clear();
	virtual bool Init();
	TXMLKeypadButton* GetButton(const TXML2DGridLocation& location);
	TXMLKeypadPuzzleControllerData()
		: m_buttonPressTime(0.0f), m_buttonDepressedTime(0.0f), m_successSoundDelay(0.0f), m_fFontAlpha(100.0f),
		  m_fontName(""), m_solution(""), m_successSoundName(""), m_failureSoundName(""),
		  m_offsetDistance(0.0f), m_maxNumberOfEntries(0), m_failureTextColorTimer(0.0f),
		  m_normalTextureSpec(""), m_normalTextureDiff(""), m_hightlightTextureSpec(""), m_hightlightTextureDiff("")
	{
	}
	void HighlightButtons(TXMLKeypadButton* m_pHighlighted);
};

struct IInvestigationPuzzle_Keypad : public IInvestigationPuzzleController
{
	INSTANCE_DECLARE(IInvestigationPuzzle_Keypad, IInvestigationPuzzleController, true) // FUNCTION: SHH 0x10e897f0 // FUNCTION: SHH 0x10e89820 // FUNCTION: SHH 0x10e898c0 // FUNCTION: SHH 0x10e898f0 // FUNCTION: SHH 0x10e89910
	IInvestigationPuzzle_Keypad();
	virtual ~IInvestigationPuzzle_Keypad();
	virtual void Start();
	virtual void Prop_Serialize();
	virtual bool TestForSolution();
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage);
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual bool IsThisInputConsumed(TInvestigationInputEnum input);
	virtual bool DoesThisInputCauseAction(TInvestigationInputEnum input);
	virtual void ActionStart();
	virtual bool ActionTick(float elapsed);
	virtual void Ghost();
	virtual void UnGhost();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual bool IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint);
protected:
	static TArray<TString> s_dVariableArray;
	TVector m_textOffset;
	float m_textHeightScale;
	float m_textWidthScale;
	TString m_UpperdigitsVariable;
	TString m_LowerdigitsVariable;
	TIDString m_upperDigitsVarTID;
	TIDString m_lowerDigitsVarTID;
	TString m_solutionEntered;
	TXMLKeypadButton* m_pHighlightedButton;
	TXMLKeypadButton* m_pButton;
	bool m_bButtonDown;
	float m_timer;
	bool m_bSolutionTimerStarted;
	bool m_bInAction;
	bool m_bColorTextForFailure;
	float m_ActionTimer;
	TString m_secretCodeTracker;
	void GhostButtons(bool bHidden);
	void SetSolutionFromVariables();
	void PressButton(const TXML2DGridLocation& location);
	void UnpressButton();
	float GetTextHeight();
	float GetTextWidth();
	TXMLKeypadPuzzleControllerData* GetPuzzleControllerData() { return (TXMLKeypadPuzzleControllerData*)m_pXMLData; }
	void HightlightButtons();
};

#endif
