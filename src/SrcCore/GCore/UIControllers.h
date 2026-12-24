#ifndef UICONTROLLERS_H
#define UICONTROLLERS_H

#include "IUIManager.h"
#include "GSound.h"
#include "StdMathVector.h"
#include "StdColor.h"
#include "StdGlobalResource.h"

struct TRndMovieFile;
struct TRndPlaybackInterface;
struct TRndTexture;
namespace _UI
{
struct TUIStreamingScreenItem;
// An input command and the controller it triggers. Owned by an input listener.
struct TUIInputTrigger : public TUIElement
{
	TUIInputTrigger(TUIScreen* pScreen);
	UI_XML_DECLARE("InputTrigger") // FUNCTION: SHH 0x107f5c60
	RTTI_DECLARE(TUIInputTrigger, TUIElement) // FUNCTION: SHH 0x107f5c80 // FUNCTION: SHH 0x107f5cb0 // FUNCTION: SHH 0x107f5d30 // FUNCTION: SHH 0x107f5d60
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	bool ProcessInput();
	unsigned char GetInputStream() const;
	unsigned char GetCommand() const { return static_cast<unsigned char>(m_eCommand); }
	TIDString GetTriggerItem() const { return m_triggerItem; } // FUNCTION: SHH 0x107f5f90
	float GetTimeUntilNextScan() const { return m_timeToWaitBetweenScans; }
private:
	TUIScreen* m_pScreen;
	TIDString m_triggerItem;
	TIDString m_cursorBounds;
	int m_eCommand;
	float m_timeToWaitBetweenScans;
	bool m_bIgnoreUntilReleased;
};
// Base of the invisible UI elements that make something happen. Controllers can have child controllers.
struct TUIController : public TUIElement
{
	TUIController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIController();








	UI_XML_DECLARE("Controller") // FUNCTION: SHH 0x107f3bf0
	RTTI_DECLARE(TUIController, TUIElement) // FUNCTION: SHH 0x107f3c10 // FUNCTION: SHH 0x107f3c40 // FUNCTION: SHH 0x107f3cc0 // FUNCTION: SHH 0x107f3cf0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual TUIElement* Find(const TIDString& name);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();


	// Gives a controller the chance to free what belongs to the level. Does nothing by default.
	virtual void FreeLevelData() {} // FUNCTION: SHH 0x107f3d10
	void GetChildren(TArray<TUIController *>& dChildren, bool bIncludeRoot);
	TUIController* GetChild(TIDString) const;


	TUIScreen* GetScreen() const { return m_pScreen; }
	TUIController* GetParent() const { return m_pParent; }
private:
	TArray<TUIController *> m_dChildren;
	TArray<TIDString> m_dAdditionalTriggerItemList;
	TUIScreen* m_pScreen;
	TUIController* m_pParent;
};
// Base for controllers that act on one screen item, found by name.
struct TUIControllerScreenItemModifier : public TUIController
{
	TUIControllerScreenItemModifier(TUIController* pParent, TUIScreen* pScreen);


















	RTTI_DECLARE(TUIControllerScreenItemModifier, TUIController) // FUNCTION: SHH 0x107f4110 // FUNCTION: SHH 0x107f4140 // FUNCTION: SHH 0x107f41c0 // FUNCTION: SHH 0x107f41f0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);


	void SetTargetScreenItemName(TIDString name) { m_targetScreenItemName = name; }
	TIDString GetTargetScreenItemName() const { return m_targetScreenItemName; } // FUNCTION: SHH 0x107f4290
	TUIScreenItem* GetTargetScreenItem() const;
private:
	TIDString m_targetScreenItemName;
};
// Base for controllers that adjust how a screen item is drawn while they are attached to it.
struct TUIControllerComponent : public TUIControllerScreenItemModifier
{
	TUIControllerComponent(TUIController* pParent, TUIScreen* pScreen);




	RTTI_DECLARE(TUIControllerComponent, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f42e0 // FUNCTION: SHH 0x107f4310 // FUNCTION: SHH 0x107f4390 // FUNCTION: SHH 0x107f43c0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Trigger(TUIElement* pCaller);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Untrigger();

	// Called when the controller has been attached to a screen item. Does nothing by default.
	virtual void OnComponentAdded(TUIScreenItem* pScreenItem) {} // FUNCTION: SHH 0x107f43e0
	virtual void OnComponentRemoved(TUIScreenItem* pScreenItem) {} // FUNCTION: SHH 0x107f43f0
	// Each Adjust function lets the controller change one value of its item. None does anything by default.
	virtual void AdjustPosition(TVector& position) {} // FUNCTION: SHH 0x107f4400
	virtual void AdjustScale(float& xScale, float& yScale) {} // FUNCTION: SHH 0x107f4410
	virtual void AdjustAlpha(float& alpha) {} // FUNCTION: SHH 0x107f4420
	virtual void AdjustColor(TColor& color) {} // FUNCTION: SHH 0x107f4430
	virtual void AdjustRotation(int& rotation) {} // FUNCTION: SHH 0x107f4440
	virtual void AdjustLerp(float& lerpPercent) {} // FUNCTION: SHH 0x107f4450
};
// Calls a function of the UI script.
struct TUIControllerScriptTrigger : public TUIController
{
	TUIControllerScriptTrigger(TUIController* pParent, TUIScreen* pScreen);






	UI_XML_DECLARE("ScriptTrigger") // FUNCTION: SHH 0x107f3d60
	RTTI_DECLARE(TUIControllerScriptTrigger, TUIController) // FUNCTION: SHH 0x107f3d80 // FUNCTION: SHH 0x107f3db0 // FUNCTION: SHH 0x107f3e30 // FUNCTION: SHH 0x107f3e60
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	TIDString GetScriptFunctionName() const;
private:
	TIDString m_scriptFunctionName;
	TIDString m_scriptMessage;
};
// Calls a function of the UI script and triggers one of two controllers, depending on the answer.
struct TUIControllerConditionalTrigger : public TUIController
{
	TUIControllerConditionalTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("ConditionalTrigger") // FUNCTION: SHH 0x107f3f10
	RTTI_DECLARE(TUIControllerConditionalTrigger, TUIController) // FUNCTION: SHH 0x107f3f30 // FUNCTION: SHH 0x107f3f60 // FUNCTION: SHH 0x107f3fe0 // FUNCTION: SHH 0x107f4010
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	TIDString GetScriptFunctionName() const;
private:
	TIDString m_scriptFunctionName;
	TIDString m_scriptMessage;
	TIDString m_triggerOnSuccess;
	TIDString m_triggerOnFailure;
};
// Triggers a random controller from a list.
struct TUIControllerTriggerRandom : public TUIController
{
	TUIControllerTriggerRandom(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("TriggerRandom") // FUNCTION: SHH 0x107f8190
	RTTI_DECLARE(TUIControllerTriggerRandom, TUIController) // FUNCTION: SHH 0x107f81b0 // FUNCTION: SHH 0x107f81e0 // FUNCTION: SHH 0x107f8260 // FUNCTION: SHH 0x107f8290
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TArray<TIDString> m_dRandomTriggerList;
};
// Untriggers another controller.
struct TUIControllerUntrigger : public TUIController
{
	TUIControllerUntrigger(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("Untrigger") // FUNCTION: SHH 0x107f8330
	RTTI_DECLARE(TUIControllerUntrigger, TUIController) // FUNCTION: SHH 0x107f8350 // FUNCTION: SHH 0x107f8380 // FUNCTION: SHH 0x107f8400 // FUNCTION: SHH 0x107f8430
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_targetController;
};
// Triggers another controller after a set time. Also the base of all animated adjustments.
struct TUIControllerTimer : public TUIControllerComponent
{
	TUIControllerTimer(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("Timer") // FUNCTION: SHH 0x107f44e0
	RTTI_DECLARE(TUIControllerTimer, TUIControllerComponent) // FUNCTION: SHH 0x107f4500 // FUNCTION: SHH 0x107f4530 // FUNCTION: SHH 0x107f45b0 // FUNCTION: SHH 0x107f45e0
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	virtual void OnTimerFinished();


	float GetTimeRemaining() const { return m_timeRemaining; }
	float GetOriginalTime() const { return m_originalTime; }
	void SetOriginalTime(float time) { m_originalTime = time; }
	float GetElapsedPercent() const { return 1.0f - GetTimeRemaining() / GetOriginalTime(); }
	// Returns whether the countdown is running.
	virtual bool IsTriggered() const { return m_bTriggered; } // FUNCTION: SHH 0x107f4600
	void SetTriggerWhenFinished(TIDString);
protected:


	void SetTimeRemaining(float time) { m_timeRemaining = time; }
private:
	float m_originalTime;
	float m_timeRemaining;
	TIDString m_triggerWhenFinished;
	bool m_bTriggered;
};
// A timer with a random duration.
struct TUIControllerRandomTimer : public TUIControllerTimer
{
	TUIControllerRandomTimer(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("RandomTimer") // FUNCTION: SHH 0x107f4720
	RTTI_DECLARE(TUIControllerRandomTimer, TUIControllerTimer) // FUNCTION: SHH 0x107f4740 // FUNCTION: SHH 0x107f4770 // FUNCTION: SHH 0x107f4800 // FUNCTION: SHH 0x107f4830
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_minRandomTime;
	float m_maxRandomTime;
};

enum UIInterpolationType
{
	UIInterpolation_Linear = 0,
	UIInterpolation_Sinewave = 1,
	UIInterpolation_Exponential = 2,
	UIInterpolation_Logarithmic = 3,
	UIInterpolation_Count = 4
};
// Base for timers that move one value of a screen item from start to end.
struct TUIControllerInterpolationTimer : public TUIControllerTimer
{
	TUIControllerInterpolationTimer(TUIController* pParent, TUIScreen* pScreen);
	RTTI_DECLARE(TUIControllerInterpolationTimer, TUIControllerTimer) // FUNCTION: SHH 0x107f48f0 // FUNCTION: SHH 0x107f4920 // FUNCTION: SHH 0x107f49b0 // FUNCTION: SHH 0x107f49e0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	virtual void InterpolateValue(float) = 0;
private:
	UIInterpolationType m_eInterpolationType;
};
// Fades a screen item in or out.
struct TUIControllerAlphaTimer : public TUIControllerInterpolationTimer
{
	TUIControllerAlphaTimer(TUIController* pParent, TUIScreen* pScreen);
	UI_XML_DECLARE("AlphaTimer") // FUNCTION: SHH 0x107f4aa0
	RTTI_DECLARE(TUIControllerAlphaTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4ac0 // FUNCTION: SHH 0x107f4af0 // FUNCTION: SHH 0x107f4b90 // FUNCTION: SHH 0x107f4bc0
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustAlpha(float& alpha);
	virtual void OnTimerFinished();
	void SetStartAlpha(float);
	void SetEndAlpha(float);
private:
	float m_startAlpha;
	float m_endAlpha;
	float m_currentAlpha;
	bool m_bSetAlphaWhenStarted;
	bool m_bSetAlphaWhenFinished;
	bool m_bSetVisibleWhenStarted;
	bool m_bSetInvisibleWhenFinished;
};
// Slides a screen item from one offset to another.
struct TUIControllerMovementTimer : public TUIControllerInterpolationTimer
{
	TUIControllerMovementTimer(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("MovementTimer") // FUNCTION: SHH 0x107f4c80
	RTTI_DECLARE(TUIControllerMovementTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4ca0 // FUNCTION: SHH 0x107f4cd0 // FUNCTION: SHH 0x107f4d70 // FUNCTION: SHH 0x107f4da0
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustPosition(TVector& position);


	void SetStartOffset(const TVector& startOffset) { m_startOffset = startOffset; }
	void SetEndOffset(const TVector& endOffset) { m_endOffset = endOffset; }
private:
	TVector m_startOffset;
	TVector m_endOffset;
	TVector m_currentOffset;
};
// Grows or shrinks a text or texture item over time.
struct TUIControllerScaleTimer : public TUIControllerInterpolationTimer
{
	TUIControllerScaleTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("ScaleTimer") // FUNCTION: SHH 0x107f4e60
	RTTI_DECLARE(TUIControllerScaleTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4e80 // FUNCTION: SHH 0x107f4eb0 // FUNCTION: SHH 0x107f4f50 // FUNCTION: SHH 0x107f4f80
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustScale(float& xScale, float& yScale);
	virtual void OnTimerFinished();
	float globalStartScale;
	float globalEndScale;
private:
	float m_startScaleX;
	float m_startScaleY;
	float m_endScaleX;
	float m_endScaleY;
	float m_currentScaleX;
	float m_currentScaleY;
	bool m_bSetStartScaleWhenStarted;
	bool m_bSetEndScaleWhenFinished;
};
// Rotates a screen item over time.
struct TUIControllerRotationTimer : public TUIControllerInterpolationTimer
{
	TUIControllerRotationTimer(TUIController* pParent, TUIScreen* pScreen);







	UI_XML_DECLARE("RotationTimer") // FUNCTION: SHH 0x107f5040
	RTTI_DECLARE(TUIControllerRotationTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5060 // FUNCTION: SHH 0x107f5090 // FUNCTION: SHH 0x107f5130 // FUNCTION: SHH 0x107f5160
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustRotation(int& rotation);
private:
	int m_startRotation;
	int m_endRotation;
	int m_currentRotation;
};
// Changes the lerp value of a mesh item over time.
struct TUIControllerLerpTimer : public TUIControllerInterpolationTimer
{
	TUIControllerLerpTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("LerpTimer") // FUNCTION: SHH 0x107f5220
	RTTI_DECLARE(TUIControllerLerpTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5240 // FUNCTION: SHH 0x107f5270 // FUNCTION: SHH 0x107f5310 // FUNCTION: SHH 0x107f5340
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustLerp(float& lerpPercent);
private:
	float m_startLerp;
	float m_endLerp;
	float m_currentLerp;
};
// Changes the color of a texture item over time.
struct TUIControllerColorTimer : public TUIControllerInterpolationTimer
{
	TUIControllerColorTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("ColorTimer") // FUNCTION: SHH 0x107f5400
	RTTI_DECLARE(TUIControllerColorTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5420 // FUNCTION: SHH 0x107f5450 // FUNCTION: SHH 0x107f54f0 // FUNCTION: SHH 0x107f5520
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustColor(TColor& color);
	virtual void OnTimerFinished();
private:
	TColor m_startColor;
	TColor m_endColor;
	TColor m_currentColor;
	bool m_bSetColorWhenFinished;
};
// Replaces the text of a text item.
struct TUIControllerTextSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextSwitcher(TUIController* pParent, TUIScreen* pScreen);










	UI_XML_DECLARE("TextSwitcher") // FUNCTION: SHH 0x107f6830
	RTTI_DECLARE(TUIControllerTextSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6850 // FUNCTION: SHH 0x107f6880 // FUNCTION: SHH 0x107f6900 // FUNCTION: SHH 0x107f6930
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newText;
};
// Changes the text color of a text item to another named color.
struct TUIControllerTextColorSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextColorSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextColorSwitcher") // FUNCTION: SHH 0x107f6a50
	RTTI_DECLARE(TUIControllerTextColorSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6a70 // FUNCTION: SHH 0x107f6aa0 // FUNCTION: SHH 0x107f6b20 // FUNCTION: SHH 0x107f6b50
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newTextColor;
};
// Changes the font of a text item.
struct TUIControllerTextFontSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextFontSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextFontSwitcher") // FUNCTION: SHH 0x107f6c10
	RTTI_DECLARE(TUIControllerTextFontSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6c30 // FUNCTION: SHH 0x107f6c60 // FUNCTION: SHH 0x107f6ce0 // FUNCTION: SHH 0x107f6d10
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newFont;
};
// Scrolls a word-wrapped text item by a number of lines.
struct TUIControllerStartingLineChanger : public TUIControllerScreenItemModifier
{
	TUIControllerStartingLineChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("StartingLineChanger") // FUNCTION: SHH 0x107f6dd0
	RTTI_DECLARE(TUIControllerStartingLineChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6df0 // FUNCTION: SHH 0x107f6e20 // FUNCTION: SHH 0x107f6ea0 // FUNCTION: SHH 0x107f6ed0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	int m_startingLineDiff;
};
// Shows or hides a screen item.
struct TUIControllerOnOffSwitch : public TUIControllerScreenItemModifier
{
	TUIControllerOnOffSwitch(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("OnOffSwitch") // FUNCTION: SHH 0x107f55e0
	RTTI_DECLARE(TUIControllerOnOffSwitch, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5600 // FUNCTION: SHH 0x107f5630 // FUNCTION: SHH 0x107f56b0 // FUNCTION: SHH 0x107f56e0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetTurnOn(bool);
private:
	bool m_bSetVisible;
};
// Sets the alpha of a screen item at once.
struct TUIControllerAlphaChanger : public TUIControllerScreenItemModifier
{
	TUIControllerAlphaChanger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("AlphaChanger") // FUNCTION: SHH 0x107f5780
	RTTI_DECLARE(TUIControllerAlphaChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f57a0 // FUNCTION: SHH 0x107f57d0 // FUNCTION: SHH 0x107f5850 // FUNCTION: SHH 0x107f5880
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_alphaValue;
};
// Sets the scale of a text or texture item at once.
struct TUIControllerScaleChanger : public TUIControllerScreenItemModifier
{
	TUIControllerScaleChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ScaleChanger") // FUNCTION: SHH 0x107f5920
	RTTI_DECLARE(TUIControllerScaleChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5940 // FUNCTION: SHH 0x107f5970 // FUNCTION: SHH 0x107f59f0 // FUNCTION: SHH 0x107f5a20
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_heightScale;
	float m_widthScale;
};
// Sets the position of a screen item at once.
struct TUIControllerPositionChanger : public TUIControllerScreenItemModifier
{
	TUIControllerPositionChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("PositionChanger") // FUNCTION: SHH 0x107f5ac0
	RTTI_DECLARE(TUIControllerPositionChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5ae0 // FUNCTION: SHH 0x107f5b10 // FUNCTION: SHH 0x107f5b90 // FUNCTION: SHH 0x107f5bc0
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	void SetPosition(TVector&);
private:
	TVector m_position;
};
// Replaces the texture of a texture item.
struct TUIControllerTextureSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextureSwitcher(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerTextureSwitcher();




	UI_XML_DECLARE("TextureSwitcher") // FUNCTION: SHH 0x107f7230
	RTTI_DECLARE(TUIControllerTextureSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f7250 // FUNCTION: SHH 0x107f7280 // FUNCTION: SHH 0x107f7300 // FUNCTION: SHH 0x107f7330
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
	void SetNewTextureFilename(const TString&);


	const char* GetNewTextureFilename() const { return *m_newTextureFileName; }
private:
	TResource<TRndTexture> m_pTexture;
	TString m_newTextureFileName;
	TString m_newPCTextureFileName;
	TString m_newXBOX360TextureFileName;
	TString m_newPS3TextureFileName;
	bool m_bDelayLockUntilTrigger;
};
// Replaces the model of a mesh item.
struct TUIControllerMeshSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerMeshSwitcher(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("MeshSwitcher") // FUNCTION: SHH 0x107f7390
	RTTI_DECLARE(TUIControllerMeshSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f73b0 // FUNCTION: SHH 0x107f73e0 // FUNCTION: SHH 0x107f7460 // FUNCTION: SHH 0x107f7490
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
private:
	TString m_newMeshFileName;
};
// Sets the color of a texture item at once.
struct TUIControllerTextureColorSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextureColorSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextureColorSwitcher") // FUNCTION: SHH 0x107f7550
	RTTI_DECLARE(TUIControllerTextureColorSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f7570 // FUNCTION: SHH 0x107f75a0 // FUNCTION: SHH 0x107f7620 // FUNCTION: SHH 0x107f7650
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
private:
	TColor m_color;
};
// Adjusts the position and scale of a screen item for one language.
struct TUIControllerAdjustForLanguage : public TUIControllerComponent
{
	TUIControllerAdjustForLanguage(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("AdjustForLanguage") // FUNCTION: SHH 0x107f84d0
	RTTI_DECLARE(TUIControllerAdjustForLanguage, TUIControllerComponent) // FUNCTION: SHH 0x107f84f0 // FUNCTION: SHH 0x107f8520 // FUNCTION: SHH 0x107f85a0 // FUNCTION: SHH 0x107f85d0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_languageOffset;
	float m_languageScale;
	UILanguage m_eLanguage;
};
// Adjusts the position and scale of a screen item for one aspect ratio.
struct TUIControllerAdjustForAspectRatio : public TUIControllerComponent
{
	TUIControllerAdjustForAspectRatio(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AdjustForAspectRatio") // FUNCTION: SHH 0x107f8670
	RTTI_DECLARE(TUIControllerAdjustForAspectRatio, TUIControllerComponent) // FUNCTION: SHH 0x107f8690 // FUNCTION: SHH 0x107f86c0 // FUNCTION: SHH 0x107f8740 // FUNCTION: SHH 0x107f8770
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_aspectRatioOffset;
	float m_aspectRatioScale;
	UIAspectRatio m_eAspectRatio;
};
// Meant to adjust the position and scale of a screen item for one platform.
struct TUIControllerAdjustForPlatform : public TUIControllerComponent
{
	TUIControllerAdjustForPlatform(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AdjustForPlatform") // FUNCTION: SHH 0x107f8810
	RTTI_DECLARE(TUIControllerAdjustForPlatform, TUIControllerComponent) // FUNCTION: SHH 0x107f8830 // FUNCTION: SHH 0x107f8860 // FUNCTION: SHH 0x107f88e0 // FUNCTION: SHH 0x107f8910
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_platformOffset;
	float m_platformScale;
	UIPlatform m_ePlatform;
};
// Watches a list of inputs while it has its screen's input focus, and triggers controllers for them.
struct TUIControllerInputListener : public TUIController
{
	TUIControllerInputListener(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerInputListener();









	UI_XML_DECLARE("InputListener") // FUNCTION: SHH 0x107f5e10
	RTTI_DECLARE(TUIControllerInputListener, TUIController) // FUNCTION: SHH 0x107f5e30 // FUNCTION: SHH 0x107f5e60 // FUNCTION: SHH 0x107f5ee0 // FUNCTION: SHH 0x107f5f10
	static float GetTimeSinceLastScan();
	static unsigned char GetLastValidCommand();

	static bool IsInputDisabled() { return m_sInputDisableCount > 0; }

	static void SetLastValidCommand(unsigned char eCommand) { m_seLastValidCommand = eCommand; }
	static void DisableInput(bool bDisable);
	static void SetTimeUntilNextScane(float time) { m_sTimeUntilNextScan = time; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	bool IsCurrentInputFocus() const;


	bool IsDisabledDuringCinematics() const { return m_bDisableDuringCinematics; }
	bool IsDisabledDuringMovies() const { return m_bDisableDuringMovies; }
	void ScanInput();
	void OnLostInputFocus();
	void OnGainedInputFocus();
protected:







	// Lets a listener react to an input or reject it. Returning false stops the input from triggering anything.
	virtual bool OnInputDetected(TUIInputTrigger* pInputTrigger) { return true; } // FUNCTION: SHH 0x107f5f30
private:
	TArray<TUIInputTrigger *> m_dInputTriggerList;
	TIDString m_triggerOnLostInputFocus;
	TIDString m_triggerOnGainedInputFocus;
	bool m_bDisableDuringCinematics;
	bool m_bDisableDuringMovies;
	static float m_sTimeSinceLastScan;
	static float m_sTimeUntilNextScan;
	static int m_sInputDisableCount;
	static unsigned char m_seLastValidCommand;
};
// Locks or unlocks input for the whole UI.
struct TUIControllerInputDisable : public TUIController
{
	TUIControllerInputDisable(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("InputDisable") // FUNCTION: SHH 0x107f5fe0
	RTTI_DECLARE(TUIControllerInputDisable, TUIController) // FUNCTION: SHH 0x107f6000 // FUNCTION: SHH 0x107f6030 // FUNCTION: SHH 0x107f60b0 // FUNCTION: SHH 0x107f60e0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bDisableInput;
};
// Gives the input focus of the screen to another listener.
struct TUIControllerInputFocusChanger : public TUIController
{
	TUIControllerInputFocusChanger(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("InputFocusChanger") // FUNCTION: SHH 0x107f6140
	RTTI_DECLARE(TUIControllerInputFocusChanger, TUIController) // FUNCTION: SHH 0x107f6160 // FUNCTION: SHH 0x107f6190 // FUNCTION: SHH 0x107f6210 // FUNCTION: SHH 0x107f6240
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	TIDString m_newFocus;
	bool m_bForceRefresh;
};
// Switches to another UI screen.
struct TUIControllerScreenChanger : public TUIController
{
	TUIControllerScreenChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ScreenChanger") // FUNCTION: SHH 0x107f62e0
	RTTI_DECLARE(TUIControllerScreenChanger, TUIController) // FUNCTION: SHH 0x107f6300 // FUNCTION: SHH 0x107f6330 // FUNCTION: SHH 0x107f63b0 // FUNCTION: SHH 0x107f63e0
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	TIDString m_newScreen;
};
// Turns the foreground screen, which is drawn over the current one, on or off.
struct TUIControllerForegroundScreenTrigger : public TUIController
{
	TUIControllerForegroundScreenTrigger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ForegroundScreenTrigger") // FUNCTION: SHH 0x107f6f70
	RTTI_DECLARE(TUIControllerForegroundScreenTrigger, TUIController) // FUNCTION: SHH 0x107f6f90 // FUNCTION: SHH 0x107f6fc0 // FUNCTION: SHH 0x107f7040 // FUNCTION: SHH 0x107f7070
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bEnable;
};
// Turns the background screen, which is drawn behind the current one, on or off.
struct TUIControllerBackgroundScreenTrigger : public TUIController
{
	TUIControllerBackgroundScreenTrigger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("BackgroundScreenTrigger") // FUNCTION: SHH 0x107f70d0
	RTTI_DECLARE(TUIControllerBackgroundScreenTrigger, TUIController) // FUNCTION: SHH 0x107f70f0 // FUNCTION: SHH 0x107f7120 // FUNCTION: SHH 0x107f71a0 // FUNCTION: SHH 0x107f71d0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bEnable;
};
// Plays or stops a sound cue.
struct TUIControllerSound : public TUIController
{
	TUIControllerSound(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("Sound") // FUNCTION: SHH 0x107f6480
	RTTI_DECLARE(TUIControllerSound, TUIController) // FUNCTION: SHH 0x107f64a0 // FUNCTION: SHH 0x107f64d0 // FUNCTION: SHH 0x107f6550 // FUNCTION: SHH 0x107f6580
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InitInLevel();
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
private:
	TString m_soundCueName;
	GSound m_sound;
	bool m_bStopWhenTriggered;
};
// Plays a line of dialogue.
struct TUIControllerDialogue : public TUIController
{
	TUIControllerDialogue(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("Dialogue") // FUNCTION: SHH 0x107f6630
	RTTI_DECLARE(TUIControllerDialogue, TUIController) // FUNCTION: SHH 0x107f6650 // FUNCTION: SHH 0x107f6680 // FUNCTION: SHH 0x107f6700 // FUNCTION: SHH 0x107f6730
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
protected:
	void PlayDialogue();
	void PlayDialogueAsUnmanaged();
private:
	TString m_dialogueType;
	TString m_dialogueTag;
	TString m_lineID;
	TString m_recordingID;
	int m_playingThread;
	bool m_bPlayAsUnmanaged;
};
// Pauses or resumes the game, sound, dialogue and music.
struct TUIControllerGameFreezeTrigger : public TUIController
{
	TUIControllerGameFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("GameFreezeTrigger") // FUNCTION: SHH 0x107f76f0
	RTTI_DECLARE(TUIControllerGameFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f7710 // FUNCTION: SHH 0x107f7740 // FUNCTION: SHH 0x107f77c0 // FUNCTION: SHH 0x107f77f0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetFreezeGame(bool);
private:
	bool m_bFreezeGame;
	bool m_bFreezeSound;
	bool m_bFreezeDialog;
	bool m_bFreezeMusic;
};
// Undoes the last override of the pause state.
struct TUIControllerGameResumeFreezeTrigger : public TUIController
{
	TUIControllerGameResumeFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("GameResumeFreezeTrigger") // FUNCTION: SHH 0x107f79b0
	RTTI_DECLARE(TUIControllerGameResumeFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f79d0 // FUNCTION: SHH 0x107f7a00 // FUNCTION: SHH 0x107f7a80 // FUNCTION: SHH 0x107f7ab0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
};
// Overrides the pause state until a resume trigger brings the old one back.
struct TUIControllerGameOverrideFreezeTrigger : public TUIController
{
	TUIControllerGameOverrideFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("GameOverrideFreezeTrigger") // FUNCTION: SHH 0x107f7850
	RTTI_DECLARE(TUIControllerGameOverrideFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f7870 // FUNCTION: SHH 0x107f78a0 // FUNCTION: SHH 0x107f7920 // FUNCTION: SHH 0x107f7950
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetFreezeGame(bool);
private:
	bool m_bFreezeGame;
	bool m_bFreezeSound;
	bool m_bFreezeDialog;
	bool m_bFreezeMusic;
};
// Starts a map or restarts the current one.
struct TUIControllerMapLaunchTrigger : public TUIController
{
	TUIControllerMapLaunchTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("MapLaunchTrigger") // FUNCTION: SHH 0x107f7b10
	RTTI_DECLARE(TUIControllerMapLaunchTrigger, TUIController) // FUNCTION: SHH 0x107f7b30 // FUNCTION: SHH 0x107f7b60 // FUNCTION: SHH 0x107f7be0 // FUNCTION: SHH 0x107f7c10
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TString m_mapToLaunch;
	bool m_bClearCheckPoint;
	bool m_bRelaunchCurrentMap;
};
// Plays the frames of an animated texture once.
struct TUIControllerAnimatedTexture : public TUIController
{
	TUIControllerAnimatedTexture(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AnimatedTextureController") // FUNCTION: SHH 0x107f7cb0
	RTTI_DECLARE(TUIControllerAnimatedTexture, TUIController) // FUNCTION: SHH 0x107f7cd0 // FUNCTION: SHH 0x107f7d00 // FUNCTION: SHH 0x107f7d80 // FUNCTION: SHH 0x107f7db0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void Tick(float elapsed);
	// Returns whether the animation is playing.
	virtual bool IsTriggered() const { return m_bTriggered; } // FUNCTION: SHH 0x107f7dd0
private:
	TIDString m_targetTextureScreenItem;
	TIDString m_triggerWhenFinished;
	int m_framesPerSecond;
	int m_currentFrame;
	float m_elapsedSinceLastFrame;
	bool m_bTriggered;
};
// Plays a movie on the full screen or on a texture item.
struct TUIControllerMovie : public TUIController
{
	TUIControllerMovie(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerMovie();





	UI_XML_DECLARE("Movie") // FUNCTION: SHH 0x107f7e80
	RTTI_DECLARE(TUIControllerMovie, TUIController) // FUNCTION: SHH 0x107f7ea0 // FUNCTION: SHH 0x107f7ed0 // FUNCTION: SHH 0x107f7f50 // FUNCTION: SHH 0x107f7f80
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void FreeLevelData();
	void PlayMovie();
	void StopMovie();
protected:
	void LoadMovie();
	void UnloadMovie();
	void PauseMovie();
	void ResumeMovie();
	void FinishMovie();
	bool IsMovieFinished() const;
	bool IsMovieLoaded() const;






	bool IsFullScreen() const { return m_bFullScreen; }
	bool IsMemoryFile() const { return m_bMemoryFile; }
private:
	TString m_movieName;
	TRndPlaybackInterface* m_pMovieInterface;
	TResource<TRndMovieFile> m_pMemoryFile;
	TIDString m_targetHeavyTextureScreenItem;
	TIDString m_triggerWhenFinished;
	int m_firstFrame;
	int m_lastFrame;
	bool m_bLooping;
	bool m_bFullScreen;
	bool m_bBackground;
	bool m_bMemoryFile;
};
// Starts and ends a visual effect.
struct TUIControllerVisualEffectTrigger : public TUIController
{
	TUIControllerVisualEffectTrigger(TUIController* pParent, TUIScreen* pScreen);







	UI_XML_DECLARE("VisualEffectTrigger") // FUNCTION: SHH 0x107f7fe0
	RTTI_DECLARE(TUIControllerVisualEffectTrigger, TUIController) // FUNCTION: SHH 0x107f8000 // FUNCTION: SHH 0x107f8030 // FUNCTION: SHH 0x107f80b0 // FUNCTION: SHH 0x107f80e0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
private:
	TString m_effectTypeName;
	TString m_effectName;
	unsigned int m_channel;
};
// Streams in the resources of a group of screen items. Only one group is current at a time.
struct TUIControllerStreamGroup : public TUIController
{
	TUIControllerStreamGroup(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerStreamGroup();







	UI_XML_DECLARE("StreamGroup") // FUNCTION: SHH 0x107f89b0
	RTTI_DECLARE(TUIControllerStreamGroup, TUIController) // FUNCTION: SHH 0x107f89d0 // FUNCTION: SHH 0x107f8a00 // FUNCTION: SHH 0x107f8a80 // FUNCTION: SHH 0x107f8ab0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void FreeLevelData();


	int GetStreamGroupIndex() const { return m_streamGroupIndex; }
	void AddStreamingScreenItem(TUIStreamingScreenItem* pItem);
	bool IsRegistered() const;
	void RegisterStreamGroup();
protected:
	void RegisterCallback();
	void OnStreamGroupLoaded();
private:
	static void StreamGroupCallback(int groupIndex, void* pData);
	static bool m_sbCallbackInitRegistered;
	static TUIControllerStreamGroup* m_spCurrentGroup;
	TArray<TUIStreamingScreenItem *> m_dStreamingScreenItemList;
	int m_streamGroupIndex;
	TIDString m_triggerWhenLoaded;
};
// Makes a screen item follow the mouse cursor.
struct TUICursorController : public TUIControllerScreenItemModifier
{
	TUICursorController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUICursorController();
	UI_XML_DECLARE("CursorController") // FUNCTION: SHH 0x107f8b60
	// BUG: Retail uses the stream-group controller's RTTI name for the cursor controller.
	RTTI_DECLARE(TUIControllerStreamGroup, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f8b80 // FUNCTION: SHH 0x107f8bb0 // FUNCTION: SHH 0x107f8c30 // FUNCTION: SHH 0x107f8c60
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void Tick(float elapsed);
private:
	float m_xOffset;
	float m_yOffset;
};
// Watches whether the mouse cursor is over a screen item.
struct TUICursorHoverController : public TUIControllerScreenItemModifier
{
	TUICursorHoverController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUICursorHoverController();
	UI_XML_DECLARE("CursorHoverController") // FUNCTION: SHH 0x107f8cc0
	RTTI_DECLARE(TUICursorHoverController, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f8ce0 // FUNCTION: SHH 0x107f8d10 // FUNCTION: SHH 0x107f8d90 // FUNCTION: SHH 0x107f8dc0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	bool IsHovering() const { return m_bHovering; }
private:
	TUIScreenItem* m_pScreenItem;
	TIDString m_enterTrigger;
	TIDString m_exitTrigger;
	bool m_bHovering;
	float m_overrideWidth;
	float m_overrideHeight;
};

extern const char* UI_INTERPOLATION_TYPES[];

} // namespace _UI

#endif
