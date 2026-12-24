// include: c:\slayer\pc
#include "RenderAPI.h"
#include <slayer\stdglobal\StdGlobalResource.h>
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "UIControllers.h"
#include "UIScreenItems.h"
#include "TXMLPropertyFormatter.hpp"
#include "TOptionsList.h"
#include "StdDynArray.hpp"
#include <limits.h>
#include "GObjects/GO.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "bindstrings.h"
#include "MouseCursor.h"

#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "GObjects/DialogueEngine.h"
#include "GObjects/XMLSpecialFXManager.h"
#include "Geometry/RndImm.h"
using namespace _UI;
// Belongs to the given screen. The parent is null for a controller at the top level.
_UI::TUIController::TUIController(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9460
	: m_pScreen(pScreen), m_pParent(pParent)
{

}
// Deletes the child controllers.
_UI::TUIController::~TUIController() // FUNCTION: SHH 0x107e94e0
{
	ClearAndDelete(m_dChildren);
}
// Reads or writes the child controllers and the names of other controllers to trigger along with this one.
void _UI::TUIController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9560
{
	TUIElement::XML_Serialize(f);
	f.XML_ElementInstanceList(TUIControllerSerializer(this, m_pScreen, m_pScreen->GetManager()), m_dChildren, INT_MAX);
	f.XML_ChildValueList("AdditionalTriggerItem", m_dAdditionalTriggerItemList);
}
// Offers the list of additional trigger items for editing.
void _UI::TUIController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e95f0
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDStringArray("AdditionalTriggerItems", m_dAdditionalTriggerItemList, 0);
}
// Lets the child controllers precache their resources.
void _UI::TUIController::PreCache() // FUNCTION: SHH 0x107e9640
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->PreCache();
	}
}
// Initializes the child controllers.
void _UI::TUIController::Init() // FUNCTION: SHH 0x107e96a0
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Init();
	}
}
// Tells the child controllers that the level has started.
void _UI::TUIController::InitInLevel() // FUNCTION: SHH 0x107e9700
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->InitInLevel();
	}
}
// Updates the child controllers.
void _UI::TUIController::Tick(float elapsed) // FUNCTION: SHH 0x107e9760
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Tick(elapsed);
	}
}
// Returns this controller or the first descendant with the given name, or null.
_UI::TUIElement* _UI::TUIController::Find(const TIDString& name) // FUNCTION: SHH 0x107e97d0
{
	TUIElement* pElement = TUIElement::Find(name);
	if (pElement)
	{
		return pElement;
	}
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		pElement = m_dChildren[i]->Find(name);
		if (pElement)
		{
			return pElement;
		}
	}
	return 0;
}
// Triggers all child controllers, then the controllers named as additional trigger items.
void _UI::TUIController::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9860
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Trigger(this);
	}
	
	for (int i = 0, nItems = m_dAdditionalTriggerItemList.Length(); i < nItems; ++i)
	{
		GetScreen()->GetScreenList()->TriggerController(m_dAdditionalTriggerItemList[i], this);
	}









}
// Untriggers all child controllers, then the controllers named as additional trigger items.
void _UI::TUIController::Untrigger() // FUNCTION: SHH 0x107e9920
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Untrigger();
	}
	
	for (int i = 0, nItems = m_dAdditionalTriggerItemList.Length(); i < nItems; ++i)
	{
		GetScreen()->GetScreenList()->UntriggerController(m_dAdditionalTriggerItemList[i], this);
	}
}
// Adds all descendants to the array, children before their parent, and this controller last if asked.
void _UI::TUIController::GetChildren(TArray<_UI::TUIController *>& dChildren, bool bIncludeRoot) // FUNCTION: SHH 0x107e99e0
{
	int n = m_dChildren.Length();
	for (int i = 0; i < n; ++i)
	{
		m_dChildren[i]->GetChildren(dChildren, true);
	}
	if (bIncludeRoot)
		dChildren.Add(this);
}
// Returns the direct child with the given name, or null. Does not look further down.
TUIController* TUIController::GetChild(TIDString name) const // FUNCTION: SHH 0x107e9a50
{
	int n = m_dChildren.Length();
	for (int i = 0; i < n; ++i)
	{
		if (m_dChildren[i]->GetName() == name)
			return m_dChildren[i];
	}
	return 0;


}


















































// Calls a script function of the UI manager with a message when it is triggered.
_UI::TUIControllerScriptTrigger::TUIControllerScriptTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9ba0
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the script function and the message to send.
void _UI::TUIControllerScriptTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9c10
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("ScriptFunctionName", m_scriptFunctionName);
	f.XML_Attr("ScriptMessage", m_scriptMessage);
}
// Offers the script function and its message for editing.
void _UI::TUIControllerScriptTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e9c60
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("ScriptFunctionName", m_scriptFunctionName, 0);
	aOptionsList.Opt_AddIDString("ScriptMessage", m_scriptMessage, 0);
}
// Triggers the children, then calls the script function. Its result is ignored.
void _UI::TUIControllerScriptTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9cd0
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->GetManager()->TriggerScript(m_scriptFunctionName, m_scriptMessage);
}



// Calls a script function and triggers one of two controllers, depending on the result.
_UI::TUIControllerConditionalTrigger::TUIControllerConditionalTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9d60
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the script function, its message and the controllers for success and failure.
void _UI::TUIControllerConditionalTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9df0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("ScriptFunctionName", m_scriptFunctionName);
	f.XML_Attr("ScriptMessage", m_scriptMessage);
	f.XML_Attr("TriggerOnSuccess", m_triggerOnSuccess);
	f.XML_Attr("TriggerOnFailure", m_triggerOnFailure);
}
// Offers the script function and the two follow-up controllers for editing, but not the script message.
void _UI::TUIControllerConditionalTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e9e60
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("ScriptFunctionName", m_scriptFunctionName, 0);
	aOptionsList.Opt_AddIDString("TriggerOnSuccess", m_triggerOnSuccess, 0);
	aOptionsList.Opt_AddIDString("TriggerOnFailure", m_triggerOnFailure, 0);
}
// Calls the script function, then triggers the success controller if it returned true, or the failure one.
void _UI::TUIControllerConditionalTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9f00
{
	TUIController::Trigger(pCaller);
	
	if (GetScreen()->GetScreenList()->GetManager()->TriggerScript(m_scriptFunctionName, m_scriptMessage) == true)
	{
		GetScreen()->GetScreenList()->TriggerController(m_triggerOnSuccess, this);
	}
	else
	{
		GetScreen()->GetScreenList()->TriggerController(m_triggerOnFailure, this);
	}








}



// Base for controllers that change one screen item, which they find by name.
_UI::TUIControllerScreenItemModifier::TUIControllerScreenItemModifier(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9fe0
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the name of the screen item to change.
void _UI::TUIControllerScreenItemModifier::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea050
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetScreenItem", m_targetScreenItemName);
}
// Offers the name of the target screen item for editing.
void _UI::TUIControllerScreenItemModifier::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea090
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TargetScreenItem", m_targetScreenItemName, 0);
}
// Finds the target by name on the screens in use first, then on this controller's own screen. May be null.
_UI::TUIScreenItem* _UI::TUIControllerScreenItemModifier::GetTargetScreenItem() const // FUNCTION: SHH 0x107ea0e0
{
	TUIScreenItem* pScreenItem = GetScreen()->GetScreenList()->GetScreenItem(GetTargetScreenItemName());
	if (pScreenItem)
		return pScreenItem;
	pScreenItem = GetScreen()->GetScreenItem(GetTargetScreenItemName());
	return pScreenItem;



}



// Base for controllers that attach to a screen item and change how it is drawn for as long as they run.
_UI::TUIControllerComponent::TUIControllerComponent(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea1b0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes only the inherited settings, such as the name of the target screen item.
void _UI::TUIControllerComponent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea1e0
{ TUIControllerScreenItemModifier::XML_Serialize(f); }


// Offers only the inherited options, such as the name of the target screen item.
void _UI::TUIControllerComponent::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea200
{ TUIControllerScreenItemModifier::GetOptions(aOptionsList); }


// Triggers the children and attaches to the target screen item, if it exists.
void _UI::TUIControllerComponent::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea220
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		pScreenItem->AddComponent(this);
	}
}
// Untriggers the children and detaches from the target screen item, which then loses the adjustment.
void _UI::TUIControllerComponent::Untrigger() // FUNCTION: SHH 0x107ea260
{
	TUIController::Untrigger();
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		pScreenItem->RemoveComponent(this);
	}
}




// Counts down and triggers another controller at the end. Takes one second unless set otherwise.
_UI::TUIControllerTimer::TUIControllerTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea2a0
	: TUIControllerComponent(pParent, pScreen), m_originalTime(1.0f), m_timeRemaining(1.0f), m_bTriggered(false)
{
}
// Reads or writes the duration and the controller to trigger at the end.
void _UI::TUIControllerTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea330
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("Time", m_originalTime);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
}
// Offers the duration and the follow-up controller for editing.
void _UI::TUIControllerTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea380
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("Time", m_originalTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIDString("TriggerWhenFinished", m_triggerWhenFinished, 0);
}
// Attaches to the screen item and starts the countdown again from the full time.
void _UI::TUIControllerTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea450
{
	TUIControllerComponent::Trigger(pCaller);
	m_bTriggered = true;
	m_timeRemaining = m_originalTime;
}
// Stops the countdown and detaches from the screen item. The follow-up controller is not triggered.
void _UI::TUIControllerTimer::Untrigger() // FUNCTION: SHH 0x107ea480
{
	TUIControllerComponent::Untrigger();
	m_bTriggered = false;
}
// Counts down while the timer runs. When the time is up, stops it and then runs the finish step.
void _UI::TUIControllerTimer::Tick(float elapsed) // FUNCTION: SHH 0x107ea4a0
{
	TUIController::Tick(elapsed);
	
	if (!IsTriggered())
		return;
	
	m_timeRemaining -= elapsed;
	if (m_timeRemaining < 0.0f)
	{
		Untrigger();
		OnTimerFinished();
	}

}
// Triggers the follow-up controller, if one is set.
void _UI::TUIControllerTimer::OnTimerFinished() // FUNCTION: SHH 0x107ea520
{ GetScreen()->GetScreenList()->TriggerController(m_triggerWhenFinished, this); }






// A timer that picks its duration at random between two limits each time it starts.
_UI::TUIControllerRandomTimer::TUIControllerRandomTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea560
	: TUIControllerTimer(pParent, pScreen), m_minRandomTime(0.0f), m_maxRandomTime(1.0f)
{
}
// Reads or writes the shortest and longest random time, besides the normal timer settings.
void _UI::TUIControllerRandomTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea5b0
{
	TUIControllerTimer::XML_Serialize(f);
	f.XML_Attr("MinTime", m_minRandomTime);
	f.XML_Attr("MaxTime", m_maxRandomTime);
}
// Offers the shortest and longest random time for editing.
void _UI::TUIControllerRandomTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea600
{
	TUIControllerTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("MinTime", m_minRandomTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("MaxTime", m_maxRandomTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Starts the timer with a random time between the two limits. The fixed duration is not used.
void _UI::TUIControllerRandomTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea710
{
	TUIControllerTimer::Trigger(pCaller);
	SetTimeRemaining(TGO::Rand(m_maxRandomTime - m_minRandomTime) + m_minRandomTime);
}




// Base for timers that move a value from start to end along a curve. The curve is linear by default.
_UI::TUIControllerInterpolationTimer::TUIControllerInterpolationTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea770
	: TUIControllerTimer(pParent, pScreen), m_eInterpolationType(UIInterpolation_Linear)
{
}
// Reads or writes the curve type. "Movement", "Transition" and "Interpolation" all name the same setting.
void _UI::TUIControllerInterpolationTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea7b0
{
	TUIControllerTimer::XML_Serialize(f);
	f.XML_EnumAttr("Movement", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
	f.XML_EnumAttr("Transition", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
	f.XML_EnumAttr("Interpolation", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
}
// Offers only the timer's options. The curve type cannot be edited here.
void _UI::TUIControllerInterpolationTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea820
{ TUIControllerTimer::GetOptions(aOptionsList); }

// Moves the value along its curve (linear, sine, squared or logarithmic) while the timer runs. The logarithmic
// curve is ln(10 * t), so it starts far below 0 and ends at 2.3 instead of 1.
void _UI::TUIControllerInterpolationTimer::Tick(float elapsed) // FUNCTION: SHH 0x107ea840
{
	TUIControllerTimer::Tick(elapsed);
	if (!IsTriggered())
		return;
	float timePercentage = GetElapsedPercent();
	switch (m_eInterpolationType)
	{
	case UIInterpolation_Linear:
		InterpolateValue(timePercentage);
		break;
	case UIInterpolation_Sinewave:
		InterpolateValue(MSin(timePercentage * 1.5707964f));
		break;
	case UIInterpolation_Exponential:
		InterpolateValue(timePercentage * timePercentage);
		break;
	case UIInterpolation_Logarithmic:
		InterpolateValue(logf(timePercentage * 10.0f));
		break;
	}
}
// Fades a screen item. By default the item's own alpha and visibility stay as they are.
_UI::TUIControllerAlphaTimer::TUIControllerAlphaTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea990
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startAlpha(0.0f), m_endAlpha(0.0f), m_currentAlpha(1.0f), m_bSetAlphaWhenStarted(false), m_bSetAlphaWhenFinished(false), m_bSetVisibleWhenStarted(false), m_bSetInvisibleWhenFinished(false)
{
}
// Reads or writes the start and end alpha, and what to set on the item when the fade starts and finishes.
void _UI::TUIControllerAlphaTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eaa20
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartAlpha", m_startAlpha);
	f.XML_Attr("EndAlpha", m_endAlpha);
	f.XML_Attr("SetAlphaWhenStarted", m_bSetAlphaWhenStarted);
	f.XML_Attr("SetAlphaWhenFinished", m_bSetAlphaWhenFinished);
	f.XML_Attr("SetVisibleWhenStarted", m_bSetVisibleWhenStarted);
	f.XML_Attr("SetInvisibleWhenFinished", m_bSetInvisibleWhenFinished);
}
// Offers the start and end alpha for editing, but not the options for the start and finish.
void _UI::TUIControllerAlphaTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eaad0
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartAlpha", m_startAlpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndAlpha", m_endAlpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Starts the fade. If asked, first gives the item the end alpha as its own and makes it visible.
void _UI::TUIControllerAlphaTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eabe0
{
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		if (m_bSetAlphaWhenStarted)
			pScreenItem->SetBaseAlpha(m_endAlpha);
		if (m_bSetVisibleWhenStarted)
			pScreenItem->SetVisible(true);
	}
	m_currentAlpha = m_startAlpha;
	TUIControllerTimer::Trigger(pCaller);




}
// Stops the fade and detaches from the item, which is then drawn with its own alpha again.
void _UI::TUIControllerAlphaTimer::Untrigger() // FUNCTION: SHH 0x107eac60
{
	m_currentAlpha = m_endAlpha;
	TUIControllerTimer::Untrigger();
}
// Multiplies the item's alpha by the current value of the fade.
void _UI::TUIControllerAlphaTimer::AdjustAlpha(float& alpha) // FUNCTION: SHH 0x107eac90
{
	alpha *= m_currentAlpha;
}
// Sets the alpha that lies the given fraction of the way from start to end.
void _UI::TUIControllerAlphaTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eacc0
{
	m_currentAlpha = m_startAlpha + (m_endAlpha - m_startAlpha) * percentage;
}
// If asked, leaves the item with the end alpha or hides it, then triggers the follow-up controller.
void _UI::TUIControllerAlphaTimer::OnTimerFinished() // FUNCTION: SHH 0x107ead10
{
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		if (m_bSetAlphaWhenFinished)
			pScreenItem->SetBaseAlpha(m_endAlpha);
		if (m_bSetInvisibleWhenFinished)
			pScreenItem->SetVisible(false);
	}
	TUIControllerTimer::OnTimerFinished();



}




// Moves a screen item by an offset that changes over time.
_UI::TUIControllerMovementTimer::TUIControllerMovementTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ead80
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startOffset(0.0f, 0.0f, 0.0f), m_endOffset(0.0f, 0.0f, 0.0f)
{
}
// Reads or writes the start and end offset. They are called positions but are added to the item's position.
void _UI::TUIControllerMovementTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eae20
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartPositionX", m_startOffset.x);
	f.XML_Attr("StartPositionY", m_startOffset.y);
	f.XML_Attr("StartPositionZ", m_startOffset.z);
	f.XML_Attr("EndPositionX", m_endOffset.x);
	f.XML_Attr("EndPositionY", m_endOffset.y);
	f.XML_Attr("EndPositionZ", m_endOffset.z);
}
// Offers the start and end offset for editing.
void _UI::TUIControllerMovementTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eaed0
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartPositionX", m_startOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("StartPositionY", m_startOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("StartPositionZ", m_startOffset.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionX", m_endOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionY", m_endOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionZ", m_endOffset.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Starts the movement at the start offset.
void _UI::TUIControllerMovementTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eb180
{
	m_currentOffset = m_startOffset;
	TUIControllerTimer::Trigger(pCaller);
}
// Stops the movement and detaches from the item, which then goes back to its own position.
void _UI::TUIControllerMovementTimer::Untrigger() // FUNCTION: SHH 0x107eb1c0
{
	m_currentOffset = m_endOffset;
	TUIControllerTimer::Untrigger();
}
// Adds the current offset to the item's position.
void _UI::TUIControllerMovementTimer::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107eb200
{
	position += m_currentOffset;
}
// Sets the offset that lies the given fraction of the way from start to end.
void _UI::TUIControllerMovementTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eb220
{
	m_currentOffset = m_startOffset + (m_endOffset - m_startOffset) * percentage;
}








// Scales a text or heavy texture item over time, with separate values for width and height. Plain texture items
// cannot be scaled.
_UI::TUIControllerScaleTimer::TUIControllerScaleTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eb2a0
	: TUIControllerInterpolationTimer(pParent, pScreen), globalStartScale(0.0f), globalEndScale(0.0f), m_startScaleX(1.0f), m_startScaleY(1.0f), m_endScaleX(1.0f), m_endScaleY(1.0f), m_bSetStartScaleWhenStarted(false), m_bSetEndScaleWhenFinished(false)
{
}
// Reads or writes the scales. When reading, a nonzero StartScale or EndScale is the default for both axes.
void _UI::TUIControllerScaleTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eb350
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartScale", globalStartScale);
	f.XML_Attr("EndScale", globalEndScale);
	if (f.XML_IsReading())
	{
		if (globalStartScale != 0.0f)
		{
			m_startScaleX = globalStartScale;
			m_startScaleY = globalStartScale;
		}
		if (globalEndScale != 0.0f)
		{
			m_endScaleX = globalEndScale;
			m_endScaleY = globalEndScale;
		}
	}
	f.XML_Attr("StartScaleX", m_startScaleX);
	f.XML_Attr("EndScaleX", m_endScaleX);
	f.XML_Attr("StartScaleY", m_startScaleY);
	f.XML_Attr("EndScaleY", m_endScaleY);
	f.XML_Attr("SetWhenFinished", m_bSetEndScaleWhenFinished);
	f.XML_Attr("SetWhenStarted", m_bSetStartScaleWhenStarted);
}








// Offers the start and end scale for editing. Only the width values are edited; the height values keep what was
// loaded.
void _UI::TUIControllerScaleTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eb4d0
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartScale", m_startScaleX, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndScale", m_endScaleX, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Starts the scaling, both axes at the width's start scale. If asked, first gives the item the end scale.
void _UI::TUIControllerScaleTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eb5e0
{
	if (m_bSetStartScaleWhenStarted)
	{
		TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
		if (pText)
		{
			pText->SetHeightScale(m_endScaleY);
			pText->SetWidthScale(m_endScaleX);
		}
		else
		{
			TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
			if (pTexture)
			{
				pTexture->SetHeightScale(m_endScaleY);
				pTexture->SetWidthScale(m_endScaleX);
			}
		}
	}
	m_currentScaleX = m_startScaleX;
	m_currentScaleY = m_startScaleX;
	TUIControllerTimer::Trigger(pCaller);




}
// Stops the scaling and detaches from the item, which then goes back to its own scale.
void _UI::TUIControllerScaleTimer::Untrigger() // FUNCTION: SHH 0x107eb6f0
{
	m_currentScaleX = m_endScaleX;
	m_currentScaleY = m_endScaleY;
	TUIControllerTimer::Untrigger();

}
// Multiplies the item's width and height scale by the current values.
void _UI::TUIControllerScaleTimer::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107eb730
{
	xScale *= m_currentScaleX;
	yScale *= m_currentScaleY;
}
// Sets the width and height scale that lie the given fraction of the way from start to end.
void _UI::TUIControllerScaleTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eb780
{
	m_currentScaleX = m_startScaleX + (m_endScaleX - m_startScaleX) * percentage;
	m_currentScaleY = m_startScaleY + (m_endScaleY - m_startScaleY) * percentage;
}
// Triggers the follow-up controller and, if asked, leaves the text or texture item at the end scale.
void _UI::TUIControllerScaleTimer::OnTimerFinished() // FUNCTION: SHH 0x107eb810
{
	TUIControllerTimer::OnTimerFinished();
	if (m_bSetEndScaleWhenFinished)
	{
		TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
		if (pText)
		{
			pText->SetHeightScale(m_endScaleY);
			pText->SetWidthScale(m_endScaleX);
		}
		else
		{
			TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
			if (pTexture)
			{
				pTexture->SetHeightScale(m_endScaleY);
				pTexture->SetWidthScale(m_endScaleX);
			}
		}
	}



}



// Turns a heavy texture item over time. It has no effect on other items. Makes one full turn, from 0 to 360
// degrees, unless set otherwise.
_UI::TUIControllerRotationTimer::TUIControllerRotationTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eb8f0
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startRotation(0), m_endRotation(360)
{
}
// Reads or writes the start and end angle.
void _UI::TUIControllerRotationTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eb940
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartRotation", m_startRotation);
	f.XML_Attr("EndRotation", m_endRotation);
}
// Offers the start and end angle for editing.
void _UI::TUIControllerRotationTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eb990
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("StartRotation", m_startRotation, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("EndRotation", m_endRotation, -2147483646, 2147483647, 0);
}
// Starts the rotation at the start angle.
void _UI::TUIControllerRotationTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eba20
{
	m_currentRotation = m_startRotation;
	TUIControllerTimer::Trigger(pCaller);
}
// Stops the rotation and detaches from the item, which then goes back to its own angle.
void _UI::TUIControllerRotationTimer::Untrigger() // FUNCTION: SHH 0x107eba50
{
	TUIControllerTimer::Untrigger();
}
// Adds the current angle to the item's rotation in degrees.
void _UI::TUIControllerRotationTimer::AdjustRotation(int& rotation) // FUNCTION: SHH 0x107eba70
{
	rotation += m_currentRotation;
}
// Sets the angle that lies the given fraction of the way from start to end, in whole degrees.
void _UI::TUIControllerRotationTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eba90
{
	m_currentRotation = static_cast<int>(m_startRotation + (m_endRotation - m_startRotation) * percentage);
}




// Changes the lerp value of a mesh item over time, from 0 to 1 unless set otherwise.
_UI::TUIControllerLerpTimer::TUIControllerLerpTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ebae0
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startLerp(0.0f), m_endLerp(1.0f)
{
}
// Reads or writes the start and end lerp value.
void _UI::TUIControllerLerpTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ebb30
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartLerp", m_startLerp);
	f.XML_Attr("EndLerp", m_endLerp);
}
// Offers the start and end lerp value for editing.
void _UI::TUIControllerLerpTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ebb80
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartLerp", m_startLerp, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndLerp", m_endLerp, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Starts at the start lerp value.
void _UI::TUIControllerLerpTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ebc90
{
	m_currentLerp = m_startLerp;
	TUIControllerTimer::Trigger(pCaller);
}
// Stops the timer and detaches from the item, whose lerp value then goes back to 0.
void _UI::TUIControllerLerpTimer::Untrigger() // FUNCTION: SHH 0x107ebcc0
{
	m_currentLerp = m_endLerp;
	TUIControllerTimer::Untrigger();
}
// Replaces the item's lerp value with the current one.
void _UI::TUIControllerLerpTimer::AdjustLerp(float& lerpPercent) // FUNCTION: SHH 0x107ebcf0
{
	lerpPercent = m_currentLerp;
}
// Sets the lerp value that lies the given fraction of the way from start to end.
void _UI::TUIControllerLerpTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107ebd10
{
	m_currentLerp = m_startLerp + (m_endLerp - m_startLerp) * percentage;
}



// Changes the color of a heavy texture item over time. The item gets its own color back at the end by default.
// Plain texture items have no color.
_UI::TUIControllerColorTimer::TUIControllerColorTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ebd60
	: TUIControllerInterpolationTimer(pParent, pScreen), m_bSetColorWhenFinished(false)
{
}
// Reads or writes the start and end color, and whether the item keeps the end color.
void _UI::TUIControllerColorTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ebda0
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartRed", m_startColor.r);
	f.XML_Attr("StartGreen", m_startColor.g);
	f.XML_Attr("StartBlue", m_startColor.b);
	f.XML_Attr("EndRed", m_endColor.r);
	f.XML_Attr("EndGreen", m_endColor.g);
	f.XML_Attr("EndBlue", m_endColor.b);
	f.XML_Attr("SetWhenFinished", m_bSetColorWhenFinished);
}
// Offers only the timer's options. The colors cannot be edited here.
void _UI::TUIControllerColorTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ebe60
{ TUIControllerInterpolationTimer::GetOptions(aOptionsList); }


// Starts the color change at the start color.
void _UI::TUIControllerColorTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ebe80
{
	m_currentColor = m_startColor;
	TUIControllerTimer::Trigger(pCaller);
}
// Stops the color change and detaches from the item, which then shows its own color again.
void _UI::TUIControllerColorTimer::Untrigger() // FUNCTION: SHH 0x107ebeb0
{
	m_currentColor = m_endColor;
	TUIControllerTimer::Untrigger();
}
// Replaces the item's color with the current one.
void _UI::TUIControllerColorTimer::AdjustColor(TColor& color) // FUNCTION: SHH 0x107ebee0
{
	color = m_currentColor;
}
// Sets the color that lies the given fraction of the way from start to end.
void _UI::TUIControllerColorTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107ebf00
{
	TRGB startColor(m_startColor);
	TRGB endColor(m_endColor);
	TRGB currentColor;
	currentColor = startColor + (endColor - startColor) * percentage;
	m_currentColor = TColor(currentColor);
}


// Triggers the follow-up controller and, if asked, gives the texture item the end color for good.
void _UI::TUIControllerColorTimer::OnTimerFinished() // FUNCTION: SHH 0x107ebfc0
{
	TUIControllerTimer::OnTimerFinished();
	if (m_bSetColorWhenFinished)
	{
		TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
		if (pItem)
			pItem->SetColor(m_endColor);
	}




}




// Shows or hides a screen item when triggered. Shows it by default.
_UI::TUIControllerOnOffSwitch::TUIControllerOnOffSwitch(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec010
	: TUIControllerScreenItemModifier(pParent, pScreen), m_bSetVisible(true)
{
}
// Reads or writes whether the item is shown or hidden.
void _UI::TUIControllerOnOffSwitch::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec040
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("TurnOn", m_bSetVisible);
}
// Offers the choice between showing and hiding the item for editing.
void _UI::TUIControllerOnOffSwitch::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec080
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("TurnOn", m_bSetVisible, 0);
}
// Triggers the children, then shows or hides the target item.
void _UI::TUIControllerOnOffSwitch::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec0d0
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetVisible(m_bSetVisible);


}




// Sets the alpha of a screen item at once when triggered. Fully opaque by default.
_UI::TUIControllerAlphaChanger::TUIControllerAlphaChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec110
	: TUIControllerScreenItemModifier(pParent, pScreen), m_alphaValue(1.0f)
{
}
// Reads or writes the new alpha.
void _UI::TUIControllerAlphaChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec150
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("Alpha", m_alphaValue);
}
// Offers the new alpha for editing.
void _UI::TUIControllerAlphaChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec190
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("Alpha", m_alphaValue, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Triggers the children, then gives the target item the new alpha.
void _UI::TUIControllerAlphaChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec230
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBaseAlpha(m_alphaValue);


}




// Sets the width and height scale of a text or heavy texture item at once when triggered.
_UI::TUIControllerScaleChanger::TUIControllerScaleChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec270
	: TUIControllerScreenItemModifier(pParent, pScreen), m_heightScale(1.0f), m_widthScale(1.0f)
{
}
// Reads or writes the new width and height scale.
void _UI::TUIControllerScaleChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec2c0
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
}
// Offers only the target item for editing, not the scales.
void _UI::TUIControllerScaleChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec310
{ TUIControllerScreenItemModifier::GetOptions(aOptionsList); }


// Triggers the children, then sets the scale of the target. Only text and heavy texture items can be scaled.
void _UI::TUIControllerScaleChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec330
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
	{
		pText->SetHeightScale(m_heightScale);
		pText->SetWidthScale(m_widthScale);
	}
	else
	{
		TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
		if (pTexture)
		{
			pTexture->SetHeightScale(m_heightScale);
			pTexture->SetWidthScale(m_widthScale);
		}
	}



}




// Moves a screen item to a fixed position at once when triggered.
_UI::TUIControllerPositionChanger::TUIControllerPositionChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec400
	: TUIControllerScreenItemModifier(pParent, pScreen), m_position(0.0f, 0.0f, 0.0f)
{
}
// Reads or writes the new position.
void _UI::TUIControllerPositionChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec470
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("X", m_position.x);
	f.XML_Attr("Y", m_position.y);
	f.XML_Attr("Z", m_position.z);
}
// Offers the new position for editing.
void _UI::TUIControllerPositionChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec4d0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("X", m_position.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Y", m_position.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Z", m_position.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Triggers the children, then moves the target item to the new position.
void _UI::TUIControllerPositionChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec640
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBasePosition(m_position);


}





// Ties one input command to the controller it triggers. The next scan waits a quarter second by default.
TUIInputTrigger::TUIInputTrigger(TUIScreen* pScreen) // FUNCTION: SHH 0x107ec690
	: m_pScreen(pScreen), m_timeToWaitBetweenScans(0.25f), m_bIgnoreUntilReleased(false)
{
}
// Reads or writes the command, the controller to trigger, the delay and the item the cursor must be over.
void _UI::TUIInputTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec720
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("TriggerItem", m_triggerItem);
	f.XML_Attr("TimeBetweenScans", m_timeToWaitBetweenScans);
	f.XML_Attr("IgnoreUntilReleased", m_bIgnoreUntilReleased);
	f.XML_EnumAttr("Command", m_eCommand, GetInpuCommandsStringArray());
	f.XML_Attr("CursorBounds", m_cursorBounds);
}
// Offers the command, its target, the scan delay and the cursor bounds for editing.
void _UI::TUIInputTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec7b0
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TriggerItem", m_triggerItem, 0);
	aOptionsList.Opt_AddFloat("TimeBetweenScans", m_timeToWaitBetweenScans, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("IgnoreUntilReleased", m_bIgnoreUntilReleased, 0);
	aOptionsList.Opt_AddIntDropList("Command", m_eCommand, GetInpuCommandsStringArray(), 0);
	aOptionsList.Opt_AddIDString("CursorBounds", m_cursorBounds, 0);
}
// Returns the input stream that the game currently listens to.
unsigned char TUIInputTrigger::GetInputStream() const // FUNCTION: SHH 0x107ec900
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
}























float TUIControllerInputListener::m_sTimeSinceLastScan; // GLOBAL: SHH 0x11aa2dcc
float TUIControllerInputListener::m_sTimeUntilNextScan = 0.0f; // GLOBAL: SHH 0x11aa2dd0
int TUIControllerInputListener::m_sInputDisableCount = 0; // GLOBAL: SHH 0x11aa2dd4
unsigned char TUIControllerInputListener::m_seLastValidCommand = 93; // GLOBAL: SHH 0x118e8ea8
// Returns whether the command is active and, if bounds are set, the mouse cursor is over that screen item.
bool _UI::TUIInputTrigger::ProcessInput() // FUNCTION: SHH 0x107ec920
{
	unsigned char inputStream = GetInputStream();
	unsigned char command = GetCommand();
	if (!m_cursorBounds.IsEmpty())
	{
		TUIScreenItem* pItem = m_pScreen->GetScreenList()->GetScreenItem(m_cursorBounds);
		if (pItem)
		{
			TRectangle bounds;
			pItem->GetRenderBounds(bounds);
			if (!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(bounds))
				return false;
		}
	}
	if (m_bIgnoreUntilReleased == true)
	{
		if (TGO::GetButton(command, inputStream, m_bIgnoreUntilReleased) == true)
			return true;
		return false;
	}
	if (MAbs(TGO::GetControl(command, inputStream)) > 0.5f)
		return true;
	return false;
}
// Adds or removes one lock on UI input. No listener reads input while any lock is held.
void _UI::TUIControllerInputListener::DisableInput(bool bDisable) // FUNCTION: SHH 0x107eca60
{
	if (bDisable)
		++m_sInputDisableCount;
	else
		--m_sInputDisableCount;
	
	if (m_sInputDisableCount < 0)
	{
		Log(TString("UIERROR: Input Disable Count reduced below 0"));
		m_sInputDisableCount = 0;
	}


}
// Reacts to input while it has its screen's focus. Pauses during cutscenes but not during movies by default.
_UI::TUIControllerInputListener::TUIControllerInputListener(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ecb50
	: TUIController(pParent, pScreen), m_bDisableDuringCinematics(true), m_bDisableDuringMovies(false)
{
}
// Deletes the input triggers.
_UI::TUIControllerInputListener::~TUIControllerInputListener() // FUNCTION: SHH 0x107ecbf0
{
	ClearAndDelete(m_dInputTriggerList);
}
// Reads or writes the input triggers, the controllers for focus changes, and when input is ignored.
void _UI::TUIControllerInputListener::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ecc80
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("OnLostInputFocus", m_triggerOnLostInputFocus);
	f.XML_Attr("OnGainedInputFocus", m_triggerOnGainedInputFocus);
	f.XML_Attr("DisableDuringCinematics", m_bDisableDuringCinematics);
	f.XML_Attr("DisableDuringMovies", m_bDisableDuringMovies);
	f.XML_ElementInstanceList(TUIInputTriggerSerializer(GetScreen(), GetScreen()->GetScreenList()->GetManager()), m_dInputTriggerList, INT_MAX);
}
// Offers the controllers to trigger when the input focus is gained or lost for editing.
void _UI::TUIControllerInputListener::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ecd40
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("OnLostInputFocus", m_triggerOnLostInputFocus, 0);
	aOptionsList.Opt_AddIDString("OnGainedInputFocus", m_triggerOnGainedInputFocus, 0);
}
// Returns the seconds since an input was last detected, counted while a listener has the focus.
float _UI::TUIControllerInputListener::GetTimeSinceLastScan() // FUNCTION: SHH 0x107ecdb0
{
	return m_sTimeSinceLastScan;
}
// Returns the input command that last triggered a controller, or 93 if there has been none.
unsigned char TUIControllerInputListener::GetLastValidCommand() // FUNCTION: SHH 0x107ecdc0
{
	return m_seLastValidCommand;
}
// Returns whether this listener has the input focus of its screen.
bool _UI::TUIControllerInputListener::IsCurrentInputFocus() const // FUNCTION: SHH 0x107ecdd0
{
	if (GetScreen()->GetCurrentInputFocus() == GetName())
		return true;
	return false;

}
// Looks for input while this listener has the focus. Does not update the child controllers.
void _UI::TUIControllerInputListener::Tick(float elapsed) // FUNCTION: SHH 0x107eced0
{
	if (IsCurrentInputFocus())
	{
		m_sTimeSinceLastScan += elapsed;
		m_sTimeUntilNextScan -= elapsed;
		ScanInput();
	}






}
// Triggers the controller of the first active input, unless input is locked, paused or in the scan delay.
void _UI::TUIControllerInputListener::ScanInput() // FUNCTION: SHH 0x107ecf30
{
	if (IsInputDisabled() == true)
		return;
	if (IsDisabledDuringCinematics() && TGO::Cine_IsCutsceneRunning())
		return;
	if (IsDisabledDuringMovies() && TRndPlaybackInterface::GetFullscreenPlaybackInterface())
		return;
	if (m_sTimeUntilNextScan > 0.0f)
		return;
	int count = m_dInputTriggerList.Length();
	for (int i = 0; i < count; ++i)
	{
		TUIInputTrigger* pInputTrigger = m_dInputTriggerList[i];
		if (pInputTrigger->ProcessInput())
		{
			if (OnInputDetected(pInputTrigger) == true)
			{
				SetLastValidCommand(pInputTrigger->GetCommand());
				GetScreen()->GetScreenList()->TriggerController(pInputTrigger->GetTriggerItem(), this);
			}
			m_sTimeSinceLastScan = 0.0f;
			SetTimeUntilNextScane(pInputTrigger->GetTimeUntilNextScan());
			break;
		}
	}





















}
// Triggers the controller that is set for gaining the focus.
void _UI::TUIControllerInputListener::OnGainedInputFocus() // FUNCTION: SHH 0x107ed0d0
{ GetScreen()->GetScreenList()->TriggerController(m_triggerOnGainedInputFocus, this); }
// Triggers the controller that is set for losing the focus.
void _UI::TUIControllerInputListener::OnLostInputFocus() // FUNCTION: SHH 0x107ed110
{ GetScreen()->GetScreenList()->TriggerController(m_triggerOnLostInputFocus, this); }





// Locks or unlocks UI input when triggered. Locks it by default.
_UI::TUIControllerInputDisable::TUIControllerInputDisable(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed150
	: TUIController(pParent, pScreen), m_bDisableInput(true)
{
}
// Reads or writes whether input is locked or unlocked.
void _UI::TUIControllerInputDisable::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed180
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Disable", m_bDisableInput);
}
// Offers the choice between locking and unlocking input for editing.
void _UI::TUIControllerInputDisable::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed1c0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Disable", m_bDisableInput, 0);
}
// Triggers the children, then adds or removes one lock on UI input.
void _UI::TUIControllerInputDisable::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed210
{
	TUIController::Trigger(pCaller);
	TUIControllerInputListener::DisableInput(m_bDisableInput);
}




// Moves the screen's input focus to another listener when triggered.
_UI::TUIControllerInputFocusChanger::TUIControllerInputFocusChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed240
	: TUIController(pParent, pScreen), m_bForceRefresh(false)
{
}
// Reads or writes the new listener, and whether it is told again if it already has the focus.
void _UI::TUIControllerInputFocusChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed2b0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("NewFocus", m_newFocus);
	f.XML_Attr("ForceRefresh", m_bForceRefresh);
}
// Offers the name of the new listener for editing.
void _UI::TUIControllerInputFocusChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed300
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewFocus", m_newFocus, 0);
}
// Triggers the children, then moves the focus. A name that is not a listener leaves the screen without focus.
void _UI::TUIControllerInputFocusChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed350
{
	TUIController::Trigger(pCaller);
	GetScreen()->ChangeInputFocus(m_newFocus, m_bForceRefresh);
}



// Switches the UI to another screen when triggered.
_UI::TUIControllerScreenChanger::TUIControllerScreenChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed3a0
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the name of the new screen.
void _UI::TUIControllerScreenChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed410
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("NewScreen", m_newScreen);
}
// Offers the name of the new screen for editing.
void _UI::TUIControllerScreenChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed450
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewScreen", m_newScreen, 0);
}
// Switches to the new screen first, so the children are triggered after the change.
void _UI::TUIControllerScreenChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed4a0
{

	GetScreen()->GetScreenList()->ChangeCurrentScreen(m_newScreen);

	TUIController::Trigger(pCaller);

}




// Plays a sound cue when triggered. Starts it again if it is still playing, unless set otherwise.
_UI::TUIControllerSound::TUIControllerSound(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed4f0
	: TUIController(pParent, pScreen), m_bStopWhenTriggered(true)
{
}
// Reads or writes the sound cue, and whether it restarts when triggered again.
void _UI::TUIControllerSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed570
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("SoundCueName", m_soundCueName);
	f.XML_Attr("StopWhenTriggered", m_bStopWhenTriggered);
}
// Offers the sound cue and the restart option for editing.
void _UI::TUIControllerSound::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed5c0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("SoundCueName", m_soundCueName, 0);
	aOptionsList.Opt_AddBool("StopWhenTriggered", m_bStopWhenTriggered, 0);
}

// Sets up the cue as a sound without a position in the world.
void _UI::TUIControllerSound::InitInLevel() // FUNCTION: SHH 0x107ed630
{
	TUIController::InitInLevel();
	
	m_sound.Set3D(false);
	m_sound.Init("none", *m_soundCueName);
}
// Plays the cue. If it is already playing, restarts it or lets it go on, depending on the settings.
void _UI::TUIControllerSound::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed670
{
	TUIController::Trigger(pCaller);
	
	if (m_bStopWhenTriggered == true)
	{
		m_sound.Restart(1.0f);
	}
	else if (!m_sound.IsPlaying())
	{
		m_sound.Play();
	}
}
// Stops the sound if it is playing. The child controllers are not untriggered.
void _UI::TUIControllerSound::Untrigger() // FUNCTION: SHH 0x107ed6d0
{
	if (m_sound.IsPlaying())
		m_sound.Stop();
}




// Plays a line of dialogue when triggered.
_UI::TUIControllerDialogue::TUIControllerDialogue(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed700
	: TUIController(pParent, pScreen), m_playingThread(0), m_bPlayAsUnmanaged(false)
{
}
// Reads or writes which dialogue line or recording to play, and whether to play it unmanaged.
void _UI::TUIControllerDialogue::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed7a0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("DialogueType", m_dialogueType);
	f.XML_Attr("DialogueTag", m_dialogueTag);
	f.XML_Attr("LineID", m_lineID);
	f.XML_Attr("RecordingID", m_recordingID);
	f.XML_Attr("PlayAsUnmanaged", m_bPlayAsUnmanaged);
}
// Offers the dialogue line, the recording and the unmanaged option for editing.
void _UI::TUIControllerDialogue::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed820
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("DialogueType", m_dialogueType, 0);
	aOptionsList.Opt_AddString("DialogueTag", m_dialogueTag, 0);
	aOptionsList.Opt_AddString("LineID", m_lineID, 0);
	aOptionsList.Opt_AddString("RecordingID", m_recordingID, 0);
	aOptionsList.Opt_AddBool("PlayAsUnmanaged", m_bPlayAsUnmanaged, 0);
}
// Triggers the children, then plays the recording unmanaged or the line through the dialogue engine.
void _UI::TUIControllerDialogue::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed910
{
	TUIController::Trigger(pCaller);
	if (m_bPlayAsUnmanaged)
		PlayDialogueAsUnmanaged();
	else
		PlayDialogue();

}



// Plays the dialogue line without a speaker or listener, unless the last one it started is still playing.
void _UI::TUIControllerDialogue::PlayDialogue() // FUNCTION: SHH 0x107ed950
{
	if (TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread))
		return;
	TString listenerTag;
	TString speakerTag;
	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(0, m_dialogueType, m_dialogueTag, listenerTag, speakerTag, m_lineID);
}


// Plays the recording as a plain 2D sound, without text or lip sync. Does nothing while an earlier one started
// this way is still playing.
void _UI::TUIControllerDialogue::PlayDialogueAsUnmanaged() // FUNCTION: SHH 0x107eda00
{
	TGO::Interface_DialogueEngine()->PlayDialogAsUnmanagedSound(*m_recordingID);
}



// Shows another localized text in a text item when triggered.
_UI::TUIControllerTextSwitcher::TUIControllerTextSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eda30
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes the tag of the new text.
void _UI::TUIControllerTextSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edaa0
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewText", m_newText);
}
// Offers the tag of the new text for editing.
void _UI::TUIControllerTextSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edae0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewText", m_newText, 0);
}
// Triggers the children, then shows the new text if the target is a text item.
void _UI::TUIControllerTextSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edb30
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetText(m_newText);


}



// Gives a text item another named text color when triggered.
_UI::TUIControllerTextColorSwitcher::TUIControllerTextColorSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edb90
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes the name of the new text color.
void _UI::TUIControllerTextColorSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edc00
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewTextColor", m_newTextColor);
}
// Offers the name of the new text color for editing.
void _UI::TUIControllerTextColorSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edc40
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewTextColor", m_newTextColor, 0);
}
// Triggers the children, then changes the text color if the target is a text item.
void _UI::TUIControllerTextColorSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edc90
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetTextColorName(m_newTextColor);


}




// Gives a text item another font when triggered.
_UI::TUIControllerTextFontSwitcher::TUIControllerTextFontSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edd30
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes the name of the new font.
void _UI::TUIControllerTextFontSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edda0
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewFont", m_newFont);
}
// Offers the name of the new font for editing.
void _UI::TUIControllerTextFontSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edde0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewFont", m_newFont, 0);
}
// Triggers the children, then changes the font if the target is a text item.
void _UI::TUIControllerTextFontSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ede30
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetFontName(m_newFont);


}




// Scrolls a word-wrapped text item by a number of lines when triggered.
_UI::TUIControllerStartingLineChanger::TUIControllerStartingLineChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edec0
	: TUIControllerScreenItemModifier(pParent, pScreen), m_startingLineDiff(0)
{
}
// Reads or writes how many lines to scroll. Negative values scroll up.
void _UI::TUIControllerStartingLineChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edf00
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("ChangeAmount", m_startingLineDiff);
}
// Offers the number of lines to scroll for editing.
void _UI::TUIControllerStartingLineChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edf40
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("ChangeAmount", m_startingLineDiff, -2147483646, 2147483647, 0);
}
// Scrolls the text. Jumps to the last line if less than a full view would remain, even when scrolling up.
void _UI::TUIControllerStartingLineChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edf90
{
	TUIController::Trigger(pCaller);
	TUIWordWrappedTextScreenItem* pItem = rtti_cast<TUIWordWrappedTextScreenItem>(GetTargetScreenItem());
	if (pItem)
	{
		int startingLine = pItem->GetStartingLine();
		int maxLines = pItem->GetMaxLines();
		startingLine += m_startingLineDiff;
		if (startingLine < 0)
			startingLine = 0;
		else if (startingLine + maxLines > pItem->GetNumberLines())
			startingLine = pItem->GetNumberLines() - 1;
		pItem->SetStartingLine(startingLine);
	}


}




// Turns the foreground screen on or off when triggered. Turns it on by default.
_UI::TUIControllerForegroundScreenTrigger::TUIControllerForegroundScreenTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee030
	: TUIController(pParent, pScreen), m_bEnable(true)
{
}
// Reads or writes whether the foreground screen is turned on or off.
void _UI::TUIControllerForegroundScreenTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee060
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Enable", m_bEnable);
}
// Offers the foreground screen's on/off choice for editing.
void _UI::TUIControllerForegroundScreenTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee0a0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Enable", m_bEnable, 0);
}
// Triggers the children, then turns the foreground screen on or off. While off, it is not updated or drawn.
void _UI::TUIControllerForegroundScreenTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee0f0
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->SetForegroundScreenEnabled(m_bEnable);
}




// Turns the background screen on or off when triggered. Turns it on by default.
_UI::TUIControllerBackgroundScreenTrigger::TUIControllerBackgroundScreenTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee140
	: TUIController(pParent, pScreen), m_bEnable(true)
{
}
// Reads or writes whether the background screen is turned on or off.
void _UI::TUIControllerBackgroundScreenTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee170
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Enable", m_bEnable);
}
// Offers the background screen's on/off choice for editing.
void _UI::TUIControllerBackgroundScreenTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee1b0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Enable", m_bEnable, 0);
}
// Triggers the children, then turns the background screen on or off. While off, it is not updated or drawn.
void _UI::TUIControllerBackgroundScreenTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee200
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->SetBackgroundScreenEnabled(m_bEnable);
}




// Shows another texture in a texture item when triggered. Loads it up front by default.
_UI::TUIControllerTextureSwitcher::TUIControllerTextureSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee250
	: TUIControllerScreenItemModifier(pParent, pScreen), m_bDelayLockUntilTrigger(false)
{
}
// Releases the lock on the new texture if it was loaded.
_UI::TUIControllerTextureSwitcher::~TUIControllerTextureSwitcher() // FUNCTION: SHH 0x107ee300
{
	if (m_pTexture.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pTexture.m_pResBase, false, false);


}
// Reads or writes the texture names and the load option. The names for each platform are never used.
void _UI::TUIControllerTextureSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee3f0
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewTextureFileName", m_newTextureFileName);
	f.XML_Attr("DelayLockUntilTrigger", m_bDelayLockUntilTrigger);
	f.XML_Attr("NewTexturePCFileName", m_newPCTextureFileName);
	f.XML_Attr("NewTextureXboxFileName", m_newXBOX360TextureFileName);
	f.XML_Attr("NewTexturePS3FileName", m_newPS3TextureFileName);
}
// Offers the general texture name for editing.
void _UI::TUIControllerTextureSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee470
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("NewTextureFileName", m_newTextureFileName, 0);
}
// Precaches the new texture, but flags it to be skipped when all precached resources are loaded together.
void _UI::TUIControllerTextureSwitcher::PreCache() // FUNCTION: SHH 0x107ee4c0
{
	TUIController::PreCache();
	TResource_Base* pResBase = IStandard->base.pIF->pRes->PreCache(m_newTextureFileName, RESOURCETYPE_TEXTURE, 0);
	if (pResBase)
		pResBase->m_flags |= 0x2000;



}
// Loads and locks the new texture, unless that is put off until the trigger.
void _UI::TUIControllerTextureSwitcher::Init() // FUNCTION: SHH 0x107ee550
{
	TUIController::Init();
	if (!m_bDelayLockUntilTrigger)
	{
		IStandard->base.pIF->pRes->GetResource(m_pTexture, m_newTextureFileName, RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_pTexture.m_pResBase, 0);

	}
}
// Triggers the children, then shows the new texture. Logs an error if the target is not a texture item.
void _UI::TUIControllerTextureSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee620
{
	TUIController::Trigger(pCaller);
	TUITextureScreenItem* pTexture = rtti_cast<TUITextureScreenItem>(GetTargetScreenItem());
	if (pTexture)
		pTexture->SetTexture(m_newTextureFileName);
	else
		Log(TString("UIError: Texture Switcher's Target Screen Item not found."));





}


// Shows another model in a mesh item when triggered.
_UI::TUIControllerMeshSwitcher::TUIControllerMeshSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee700
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes the file name of the new model.
void _UI::TUIControllerMeshSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee770
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewMeshFileName", m_newMeshFileName);
}
// Offers the file name of the new model for editing.
void _UI::TUIControllerMeshSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee7b0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("NewMeshFileName", m_newMeshFileName, 0);
}
// Precaches the new model.
void _UI::TUIControllerMeshSwitcher::Init() // FUNCTION: SHH 0x107ee800
{
	TUIController::Init();
	IStandard->base.pIF->pRes->PreCache(m_newMeshFileName, RESOURCETYPE_MODEL, 0);


}
// Triggers the children, then shows the new model in a mesh item, unless the old one outlives the level.
void _UI::TUIControllerMeshSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee870
{
	TUIController::Trigger(pCaller);
	TUIMeshScreenItem* pItem = rtti_cast<TUIMeshScreenItem>(GetTargetScreenItem());
	if (pItem)
		pItem->SetMesh(m_newMeshFileName);


}



// Gives a heavy texture item another color when triggered. Plain texture items have no color.
_UI::TUIControllerTextureColorSwitcher::TUIControllerTextureColorSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee8c0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}
// Reads or writes the new color. Its alpha has no effect, because the item is drawn with its own alpha.
void _UI::TUIControllerTextureColorSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee8f0
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Alpha", m_color.a);
}
// Offers the new color for editing.
void _UI::TUIControllerTextureColorSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee960
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("Color", m_color, 0);
}
// Has nothing of its own to set up.
void _UI::TUIControllerTextureColorSwitcher::Init() // FUNCTION: SHH 0x107ee9b0
{ TUIController::Init(); }


// Triggers the children, then sets the color if the target is a heavy texture item.
void _UI::TUIControllerTextureColorSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee9d0
{
	TUIController::Trigger(pCaller);
	TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
	if (pItem)
		pItem->SetColor(m_color);


}





// Pauses or resumes the game, sound, dialogue and music when triggered. Resumes all of them by default.
_UI::TUIControllerGameFreezeTrigger::TUIControllerGameFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eea20
	: TUIController(pParent, pScreen), m_bFreezeGame(false), m_bFreezeSound(false), m_bFreezeDialog(false), m_bFreezeMusic(false)
{
}
// Reads or writes which parts are paused: game, sound, music and dialogue.
void _UI::TUIControllerGameFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eea70
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("FreezeGame", m_bFreezeGame);
	f.XML_Attr("FreezeSound", m_bFreezeSound);
	f.XML_Attr("FreezeMusic", m_bFreezeMusic);
	f.XML_Attr("FreezeDialog", m_bFreezeDialog);
}
// Offers a pause switch each for the game, sound, music and dialogue.
void _UI::TUIControllerGameFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eeae0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("FreezeGame", m_bFreezeGame, 0);
	aOptionsList.Opt_AddBool("FreezeSound", m_bFreezeSound, 0);
	aOptionsList.Opt_AddBool("FreezeMusic", m_bFreezeMusic, 0);
	aOptionsList.Opt_AddBool("FreezeDialog", m_bFreezeDialog, 0);
}
// Triggers the children, then pauses or resumes each part. The earlier state is not remembered.
void _UI::TUIControllerGameFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eeba0
{

	TUIController::Trigger(pCaller);

	TGO::FreezeGame(m_bFreezeGame, m_bFreezeSound, m_bFreezeDialog, m_bFreezeMusic);

}





// Like the freeze trigger, but the earlier pause state is remembered and can be brought back.
_UI::TUIControllerGameOverrideFreezeTrigger::TUIControllerGameOverrideFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eebe0
	: TUIController(pParent, pScreen), m_bFreezeGame(false), m_bFreezeSound(false), m_bFreezeDialog(false), m_bFreezeMusic(false)
{
}
// Reads or writes which parts are paused while the override is in effect.
void _UI::TUIControllerGameOverrideFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eec30
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("FreezeGame", m_bFreezeGame);
	f.XML_Attr("FreezeSound", m_bFreezeSound);
	f.XML_Attr("FreezeMusic", m_bFreezeMusic);
	f.XML_Attr("FreezeDialog", m_bFreezeDialog);
}
// Offers the pause switches of the override for editing.
void _UI::TUIControllerGameOverrideFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eeca0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("FreezeGame", m_bFreezeGame, 0);
	aOptionsList.Opt_AddBool("FreezeSound", m_bFreezeSound, 0);
	aOptionsList.Opt_AddBool("FreezeMusic", m_bFreezeMusic, 0);
	aOptionsList.Opt_AddBool("FreezeDialog", m_bFreezeDialog, 0);
}
// Triggers the children, remembers what is paused now, then applies the new pauses.
void _UI::TUIControllerGameOverrideFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eed60
{
	TUIController::Trigger(pCaller);
	TGO::OverrideFreezeState(m_bFreezeGame, m_bFreezeSound, m_bFreezeDialog, m_bFreezeMusic);
}




// Brings back the pause state from before the last override when triggered.
_UI::TUIControllerGameResumeFreezeTrigger::TUIControllerGameResumeFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) : TUIController(pParent, pScreen) // FUNCTION: SHH 0x107eeda0
{
}
// Has no settings of its own.
void _UI::TUIControllerGameResumeFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eedd0
{
	TUIController::XML_Serialize(f);
}
// Has no options of its own.
void _UI::TUIControllerGameResumeFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eedf0
{
	TUIController::GetOptions(aOptionsList);
}
// Triggers the children, then undoes the last freeze override. Does nothing more if there is none.
void _UI::TUIControllerGameResumeFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eee10
{
	TUIController::Trigger(pCaller);
	TGO::ResumeFreezeState();
}





// Starts another map, or the current one again, when triggered.
_UI::TUIControllerMapLaunchTrigger::TUIControllerMapLaunchTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eee30
	: TUIController(pParent, pScreen), m_bClearCheckPoint(false), m_bRelaunchCurrentMap(false)
{
}
// Reads or writes the map name, and whether to restart the current map and to clear the spawn index.
void _UI::TUIControllerMapLaunchTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eeea0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("MapToLaunch", m_mapToLaunch);
	f.XML_Attr("RelaunchCurrentMap", m_bRelaunchCurrentMap);
	f.XML_Attr("ClearCheckPoint", m_bClearCheckPoint);

}
// Offers the map name, the restart option and the checkpoint option for editing.
void _UI::TUIControllerMapLaunchTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eef00
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("MapToLaunch", m_mapToLaunch, 0);
	aOptionsList.Opt_AddBool("RelaunchCurrentMap", m_bRelaunchCurrentMap, 0);
	aOptionsList.Opt_AddBool("ClearCheckPoint", m_bClearCheckPoint, 0);
}
// Queues the map change. Can first clear the spawn point, and take the current map instead of the set one.
void _UI::TUIControllerMapLaunchTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eefa0
{
	TUIController::Trigger(pCaller);
	TParamsMapSet params;
	TString mapName(m_mapToLaunch);
	if (m_bClearCheckPoint)
		IStandard->base.pIF->pStaticParams->spawnIndex = -1;
	if (m_bRelaunchCurrentMap == true)
		TGO::Map_QueryName(mapName);
	params.pNewName = *mapName;
	params.nextInSequence = false;
	TGO::Map_Set(params);
}














// Plays the frames of a texture item once when triggered, at 30 frames per second by default.
_UI::TUIControllerAnimatedTexture::TUIControllerAnimatedTexture(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ef070
	: TUIController(pParent, pScreen), m_framesPerSecond(30), m_currentFrame(0), m_bTriggered(false)
{
}
// Reads or writes the texture item, the frame rate and the controller to trigger at the end.
void _UI::TUIControllerAnimatedTexture::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ef100
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetScreenItem", m_targetTextureScreenItem);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
	f.XML_Attr("FramesPerSecond", m_framesPerSecond);
}
// Offers the texture item, the frame rate and the follow-up controller for editing.
void _UI::TUIControllerAnimatedTexture::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ef160
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TargetScreenItem", m_targetTextureScreenItem, 0);
	aOptionsList.Opt_AddIDString("TriggerWhenFinished", m_triggerWhenFinished, 0);
	aOptionsList.Opt_AddInteger("FramesPerSecond", m_framesPerSecond, -2147483646, 2147483647, 0);
}
// Shows the next frame when it is due, at most one per tick. Stops after the last frame.
void _UI::TUIControllerAnimatedTexture::Tick(float elapsed) // FUNCTION: SHH 0x107ef200
{
	TUIController::Tick(elapsed);
	if (!m_bTriggered)
		return;
	
	TUITextureScreenItem* pTexture = rtti_cast<TUITextureScreenItem>(GetScreen()->GetScreenList()->GetScreenItem(m_targetTextureScreenItem));
	if (!pTexture)
		return;
	
	m_elapsedSinceLastFrame += elapsed;
	float timePerFrame = 1.0f / m_framesPerSecond;
	if (m_elapsedSinceLastFrame > timePerFrame)
	{
		m_elapsedSinceLastFrame = 0.0f;
		++m_currentFrame;
	}
	if (static_cast<unsigned int>(m_currentFrame) > pTexture->GetNumberOfTextureFrames() - 1)
		Untrigger();
	else
		pTexture->SetTextureFrame(m_currentFrame);








}
// Stops the animation and triggers the follow-up controller, also when stopped early.
void _UI::TUIControllerAnimatedTexture::Untrigger() // FUNCTION: SHH 0x107ef310
{
	if (!m_bTriggered)
		return;
	TUIController::Untrigger();
	m_bTriggered = false;
	GetScreen()->GetScreenList()->TriggerController(m_triggerWhenFinished, this);



}
// Starts the animation at the first frame. Does nothing while it is already playing.
void _UI::TUIControllerAnimatedTexture::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ef360
{
	if (m_bTriggered)
		return;
	TUIController::Trigger(pCaller);
	m_elapsedSinceLastFrame = 0.0f;
	m_currentFrame = 0;
	m_bTriggered = true;


}






// Plays a movie on a texture item or on the full screen. Loops the whole movie by default.
_UI::TUIControllerMovie::TUIControllerMovie(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ef3b0
	: TUIController(pParent, pScreen), m_pMovieInterface(0), m_firstFrame(1), m_lastFrame(-1), m_bLooping(true), m_bFullScreen(false), m_bBackground(false), m_bMemoryFile(false)
{
}
// Frees the movie and releases its memory file.
_UI::TUIControllerMovie::~TUIControllerMovie() // FUNCTION: SHH 0x107ef490
{
	if (IsMovieLoaded())
		UnloadMovie();
	if (m_pMemoryFile.GetPtr())
		IStandard->base.pIF->Res()->Unlock(m_pMemoryFile.m_pResBase, false, false);

}
// Reads or writes the movie, its frame range and playback options, and where it is shown.
void _UI::TUIControllerMovie::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ef590
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("MovieName", m_movieName);
	f.XML_Attr("FirstFrame", m_firstFrame);
	f.XML_Attr("LastFrame", m_lastFrame);
	f.XML_Attr("Looping", m_bLooping);
	f.XML_Attr("FullScreen", m_bFullScreen);
	f.XML_Attr("Background", m_bBackground);
	f.XML_Attr("MemoryFile", m_bMemoryFile);
	f.XML_Attr("TargetScreenItem", m_targetHeavyTextureScreenItem);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
}
// Has no options of its own, so the movie cannot be edited here.
void _UI::TUIControllerMovie::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ef670
{
	TUIController::GetOptions(aOptionsList);
}
// Precaches the movie if it plays from memory.
void _UI::TUIControllerMovie::PreCache() // FUNCTION: SHH 0x107ef690
{
	TUIController::PreCache();
	if (IsMemoryFile())
	{
		IStandard->base.pIF->pRes->PreCache(m_movieName, RESOURCETYPE_BINK_MOVIE, 0);

	}
}

#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndMovieFile.h"
// For a movie that plays from memory, loads and locks the file and prepares it for playback.
void _UI::TUIControllerMovie::Init() // FUNCTION: SHH 0x107ef710
{
	TUIController::Init();
	if (IsMemoryFile())
	{
		IStandard->base.pIF->pRes->GetResource(m_pMemoryFile, m_movieName, RESOURCETYPE_BINK_MOVIE);
		IStandard->base.pIF->Res()->Lock(m_pMemoryFile.m_pResBase, 0);
		TRndPlaybackInterface::PrepareMemoryFileMovie(m_pMemoryFile->m_pMovieFileData, m_pMemoryFile->m_movieFileSize);
	}
}
// Triggers the children, then starts the movie.
void _UI::TUIControllerMovie::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ef810
{
	TUIController::Trigger(pCaller);
	PlayMovie();
}
// Untriggers the children, then stops and frees the movie. The follow-up controller is not triggered.
void _UI::TUIControllerMovie::Untrigger() // FUNCTION: SHH 0x107ef840
{
	TUIController::Untrigger();
	StopMovie();
}
// Shows the current frame, jumps back at the end of the loop, and frees the movie when it is finished.
void _UI::TUIControllerMovie::Tick(float elapsed) // FUNCTION: SHH 0x107ef860
{
	TUIController::Tick(elapsed);
	if (!IsMovieLoaded())
		return;
	if (IsMovieFinished())
	{
		FinishMovie();
		StopMovie();
		return;
	}
	if (m_bLooping == true && m_lastFrame == (int)m_pMovieInterface->GetCurrentFrameNumber())
	{
		m_pMovieInterface->Seek((unsigned int)m_firstFrame);
	}
	if (IsFullScreen())
	{
		TRndPlaybackInterface::GetFullscreenQuadGeometry()->AddToRenderList(GetScreen()->GetScreenList()->GetManager()->Get2DRenderList(false), -1);
	}
	else if (!m_targetHeavyTextureScreenItem.IsEmpty())
	{
		TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetScreen()->GetScreenItem(m_targetHeavyTextureScreenItem));
		if (pTexture)
		{
			pTexture->SetTextureOverride(m_pMovieInterface->GetCurrentFrame());
		}
	}
}



// Frees the movie when the level is unloaded.
void _UI::TUIControllerMovie::FreeLevelData() // FUNCTION: SHH 0x107ef9e0
{

	UnloadMovie();
}
// Opens the movie from memory or from its file. Frees the old one first. Has sound only if audio is available.
void _UI::TUIControllerMovie::LoadMovie() // FUNCTION: SHH 0x107efa00
{
	if (IsMovieLoaded())
		UnloadMovie();

	if (IsMemoryFile())
	{
		m_pMovieInterface = TRndPlaybackInterface::LoadMovieFromMemoryFile(m_pMemoryFile->m_pMovieFileData, m_bFullScreen, m_bBackground);
	}
	else
	{
		m_pMovieInterface = TRndPlaybackInterface::LoadMovie(*m_movieName, m_bFullScreen, m_bBackground);
	}

	bool bSoundEnabled = TSoundAPI::GetSingleton()->GetContext() != 0;
	m_pMovieInterface->SetSoundEnabled(bSoundEnabled);
}

// Closes the movie if one is open.
void _UI::TUIControllerMovie::UnloadMovie() // FUNCTION: SHH 0x107efac0
{
	if (IsMovieLoaded())
	{
		TRndPlaybackInterface::Free(m_pMovieInterface);
		m_pMovieInterface = 0;
	}
}
// Returns whether a movie is open, playing or not.
bool _UI::TUIControllerMovie::IsMovieLoaded() const // FUNCTION: SHH 0x107efb00
{
	return m_pMovieInterface != 0;
}
// Starts the movie, and opens it first if needed. Skips ahead if the first frame is not frame 1.
void _UI::TUIControllerMovie::PlayMovie() // FUNCTION: SHH 0x107efb20
{
	if (!IsMovieLoaded())
		LoadMovie();
	m_pMovieInterface->Loop(m_bLooping);
	if (m_firstFrame != 1)
		m_pMovieInterface->Seek(static_cast<unsigned int>(m_firstFrame));
	m_pMovieInterface->Play();



}
// Closes the movie and gives the target item its own texture back.
void _UI::TUIControllerMovie::StopMovie() // FUNCTION: SHH 0x107efba0
{
	UnloadMovie();
	if (!m_targetHeavyTextureScreenItem.IsEmpty())
	{
		TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetScreen()->GetScreenItem(m_targetHeavyTextureScreenItem));
		if (pItem)
			pItem->SetTextureOverride(0);
	}


}
// Triggers the follow-up controller, if one is set and it exists on this screen.
void _UI::TUIControllerMovie::FinishMovie() // FUNCTION: SHH 0x107efc20
{
	if (!m_triggerWhenFinished.IsEmpty())
	{
		TUIController* pController = GetScreen()->GetController(m_triggerWhenFinished);
		if (pController)
			pController->Trigger(this);
	}

}
// Pauses the movie, if one is open.
void _UI::TUIControllerMovie::PauseMovie() // FUNCTION: SHH 0x107efca0
{
	if (IsMovieLoaded())
		m_pMovieInterface->Pause();
}


// Lets a paused movie play on, if one is open.
void _UI::TUIControllerMovie::ResumeMovie() // FUNCTION: SHH 0x107efcd0
{
	if (IsMovieLoaded())
		m_pMovieInterface->Play();
}

// Returns whether the movie has reached its set last frame or its real end. A looping movie never finishes, and
// no movie at all counts as finished.
bool _UI::TUIControllerMovie::IsMovieFinished() const // FUNCTION: SHH 0x107efd00
{
	if (!IsMovieLoaded())
		return true;
	if (m_bLooping == true)
		return false;
	if (m_lastFrame == m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	if (m_pMovieInterface->GetNumFrames() == m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	return false;




}



// Starts a visual effect when triggered and ends it when untriggered.
_UI::TUIControllerVisualEffectTrigger::TUIControllerVisualEffectTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107efd90
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the type and name of the effect, and the channel it plays on.
void _UI::TUIControllerVisualEffectTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107efe00
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("EffectTypeName", m_effectTypeName);
	f.XML_Attr("EffectName", m_effectName);
	f.XML_Attr("Channel", m_channel);
}
// Has no options of its own, so the effect cannot be edited here.
void _UI::TUIControllerVisualEffectTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107efe60
{
	TUIController::GetOptions(aOptionsList);
}
// Triggers the children, then starts the effect on its channel.
void _UI::TUIControllerVisualEffectTrigger::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107efe80
{
	TUIController::Trigger(pCaller);
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect(*m_effectTypeName, *m_effectName, m_channel);
}
// Untriggers the children, then clears all effects on the channel. Channel 0 is never cleared.
void _UI::TUIControllerVisualEffectTrigger::Untrigger() // FUNCTION: SHH 0x107efed0
{
	TUIController::Untrigger();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(m_channel);
}



// Triggers one controller, picked at random from a list.
_UI::TUIControllerTriggerRandom::TUIControllerTriggerRandom(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eff00
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the list of controllers to choose from.
void _UI::TUIControllerTriggerRandom::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eff70
{
	TUIController::XML_Serialize(f);
	f.XML_ChildValueList("Trigger", m_dRandomTriggerList);
}
// Has no options of its own, so the list cannot be edited here.
void _UI::TUIControllerTriggerRandom::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107effc0
{
	TUIController::GetOptions(aOptionsList);
}
// Triggers all children, then one controller from the random list. An empty list is allowed.
void _UI::TUIControllerTriggerRandom::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107effe0
{
	TUIController::Trigger(pCaller);
	int randomIndex = TGO::RandInt(m_dRandomTriggerList.Length());
	if (randomIndex < m_dRandomTriggerList.Length())
		GetScreen()->GetScreenList()->TriggerController(m_dRandomTriggerList[randomIndex], this);
// FUNCTION: SHH 0x107f4620 ??1TUIControllerComponent@_UI@@UAE@XZ
// FUNCTION: SHH 0x107f4680 ??_GTUIControllerTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4850 ??_GTUIControllerRandomTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4a00 ??_ETUIControllerInterpolationTimer@_UI@@UAEPAXI@Z
}



// Untriggers another controller when this one is triggered.
_UI::TUIControllerUntrigger::TUIControllerUntrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0060
	: TUIController(pParent, pScreen)
{
}
// Reads or writes the name of the controller to stop.
void _UI::TUIControllerUntrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f00d0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetController", m_targetController);
}
// Has no options of its own, so the target cannot be edited here.
void _UI::TUIControllerUntrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0110
{
	TUIController::GetOptions(aOptionsList);
}
// Triggers the children, then untriggers the target controller.
void _UI::TUIControllerUntrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107f0130
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->UntriggerController(m_targetController, this);
}





// Moves and scales a screen item when the UI runs in one particular language.
_UI::TUIControllerAdjustForLanguage::TUIControllerAdjustForLanguage(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0170
	: TUIControllerComponent(pParent, pScreen), m_languageOffset(0.0f, 0.0f, 0.0f), m_languageScale(1.0f)
{
}
// Reads or writes the language, and the offset and scale to use for it.
void _UI::TUIControllerAdjustForLanguage::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f01f0
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_languageOffset.x);
	f.XML_Attr("YOffset", m_languageOffset.y);
	f.XML_Attr("Scale", m_languageScale);
	f.XML_EnumAttr("Language", reinterpret_cast<int&>(m_eLanguage), UI_LANGUAGES);
}
// Offers the language, the offset and the scale for editing.
void _UI::TUIControllerAdjustForLanguage::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0270
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_languageOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_languageOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_languageScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIntDropList("Language", reinterpret_cast<int&>(m_eLanguage), UI_LANGUAGES, 0);
}
// Attaches to the screen item at once if the UI is in the chosen language.
void _UI::TUIControllerAdjustForLanguage::Init() // FUNCTION: SHH 0x107f0410
{
	TUIController::Init();
	if (GetScreen()->GetScreenList()->GetManager()->GetUILanguage() == m_eLanguage)
		Trigger(this);
// FUNCTION: SHH 0x107f6750 ??_GTUIControllerDialogue@_UI@@UAEPAXI@Z
}
// Adds the offset for the language to the item's position.
void _UI::TUIControllerAdjustForLanguage::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0470
{
	position += m_languageOffset;
}
// Multiplies both scales of the item by the scale for the language.
void _UI::TUIControllerAdjustForLanguage::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f0490
{
	xScale *= m_languageScale;
	yScale *= m_languageScale;
}





// Moves and scales a screen item for one aspect ratio. Nothing ever sets which ratio that is.
_UI::TUIControllerAdjustForAspectRatio::TUIControllerAdjustForAspectRatio(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f04e0
	: TUIControllerComponent(pParent, pScreen), m_aspectRatioOffset(0.0f, 0.0f, 0.0f), m_aspectRatioScale(1.0f)
{
}
// Reads or writes the offset and the scale, but not the aspect ratio they are meant for.
void _UI::TUIControllerAdjustForAspectRatio::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0560
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_aspectRatioOffset.x);
	f.XML_Attr("YOffset", m_aspectRatioOffset.y);
	f.XML_Attr("Scale", m_aspectRatioScale);
}
// Offers the offset and scale for the aspect ratio for editing.
void _UI::TUIControllerAdjustForAspectRatio::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f05c0
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_aspectRatioOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_aspectRatioOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_aspectRatioScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Attaches to the screen item at once if the UI's aspect ratio is the one stored here.
void _UI::TUIControllerAdjustForAspectRatio::Init() // FUNCTION: SHH 0x107f0730
{
	TUIController::Init();
	if (GetScreen()->GetScreenList()->GetManager()->GetUIAspectRatio() == m_eAspectRatio)
		Trigger(this);
// FUNCTION: SHH 0x107f7090 ??_GTUIControllerForegroundScreenTrigger@_UI@@UAEPAXI@Z
}
// Adds the offset for the aspect ratio to the item's position.
void _UI::TUIControllerAdjustForAspectRatio::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0790
{
	position += m_aspectRatioOffset;
}
// Multiplies both scales of the item by the scale for the aspect ratio.
void _UI::TUIControllerAdjustForAspectRatio::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f07b0
{
	xScale *= m_aspectRatioScale;
	yScale *= m_aspectRatioScale;
}





// Meant to move and scale a screen item on one platform. Nothing ever sets which platform that is.
_UI::TUIControllerAdjustForPlatform::TUIControllerAdjustForPlatform(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0800
	: TUIControllerComponent(pParent, pScreen), m_platformOffset(0.0f, 0.0f, 0.0f), m_platformScale(1.0f)
{
}
// Reads or writes the offset and the scale, but not the platform they are meant for.
void _UI::TUIControllerAdjustForPlatform::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0880
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_platformOffset.x);
	f.XML_Attr("YOffset", m_platformOffset.y);
	f.XML_Attr("Scale", m_platformScale);
}
// Offers the offset and scale for the platform for editing.
void _UI::TUIControllerAdjustForPlatform::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f08e0
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_platformOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_platformOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_platformScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
}




bool TUIControllerStreamGroup::m_sbCallbackInitRegistered = false;
// Attaches to the screen item if the platform value equals the UI's aspect ratio, not its platform.
void _UI::TUIControllerAdjustForPlatform::Init() // FUNCTION: SHH 0x107f0a50
{
	TUIController::Init();
	if (static_cast<int>(GetScreen()->GetScreenList()->GetManager()->GetUIAspectRatio()) == m_ePlatform)
		Trigger(this);
// FUNCTION: SHH 0x107f7ad0 ??_ETUIControllerGameResumeFreezeTrigger@_UI@@UAEPAXI@Z
}



TUIControllerStreamGroup* TUIControllerStreamGroup::m_spCurrentGroup = 0;
// Adds the offset for the platform to the item's position.
void _UI::TUIControllerAdjustForPlatform::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0ab0
{
	position += m_platformOffset;
}
// Multiplies both scales of the item by the scale for the platform.
void _UI::TUIControllerAdjustForPlatform::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f0ad0
{
	xScale *= m_platformScale;
	yScale *= m_platformScale;
}
// Loads the resources of a group of screen items together. Has no stream group until it is registered.
_UI::TUIControllerStreamGroup::TUIControllerStreamGroup(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0b20
	: TUIController(pParent, pScreen), m_streamGroupIndex(-1)
{
}
// Makes sure that no deleted group stays the current one.
_UI::TUIControllerStreamGroup::~TUIControllerStreamGroup() // FUNCTION: SHH 0x107f0ba0
{
	if (m_spCurrentGroup == this)
		m_spCurrentGroup = 0;
// FUNCTION: SHH 0x107f82b0 ??_GTUIControllerTriggerRandom@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8450 ??_ETUIControllerUntrigger@_UI@@UAEPAXI@Z
}
// Reads or writes the controller to trigger once the group is loaded.
void _UI::TUIControllerStreamGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0c20
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TriggerWhenLoaded", m_triggerWhenLoaded);
}
// Offers the controller to trigger after loading for editing.
void _UI::TUIControllerStreamGroup::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0c60
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TriggerWhenLoaded", m_triggerWhenLoaded, 0);
}
// Precaches the children and registers the stream group.
void _UI::TUIControllerStreamGroup::PreCache() // FUNCTION: SHH 0x107f0cb0
{
	TUIController::PreCache();
	RegisterStreamGroup();
}
// Registers the stream group, and the callback that reports when a group has loaded.
void _UI::TUIControllerStreamGroup::Init() // FUNCTION: SHH 0x107f0cd0
{
	TUIController::Init();
	RegisterStreamGroup();
	RegisterCallback();
}
// Adds a screen item that is told when the group is loaded or unloaded.
void _UI::TUIControllerStreamGroup::AddStreamingScreenItem(_UI::TUIStreamingScreenItem* pItem) // FUNCTION: SHH 0x107f0d00
{
	m_dStreamingScreenItemList.Add(pItem);
}
// Makes this the current group in place of the old one, and loads it. The children are not triggered.
void _UI::TUIControllerStreamGroup::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107f0d20
{
	if (m_spCurrentGroup != this && m_spCurrentGroup)
		m_spCurrentGroup->Untrigger();
	if (IStandard->base.pIF->pStreamMgr)
	{
		if (!IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(m_streamGroupIndex))
			IStandard->base.pIF->pStreamMgr->LoadStreamGroup(m_streamGroupIndex);
		else
			OnStreamGroupLoaded();
	}
	m_spCurrentGroup = this;
// FUNCTION: SHH 0x107f8f80 ??0?$TArray@PAUTUIInputTrigger@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107f9000 ??1?$TArray@PAUTUIInputTrigger@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107f90f0 ?OnHeapSwitch@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f9130 ?OnHeapReset@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f91f0 ??0?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAE@XZ
}
// Lets go of this group when the level is unloaded, if it is the current one.
void _UI::TUIControllerStreamGroup::FreeLevelData() // FUNCTION: SHH 0x107f0db0
{
// FUNCTION: SHH 0x107f9360 ?OnHeapSwitch@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f93a0 ?OnHeapReset@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ
	if (m_spCurrentGroup == this && m_spCurrentGroup)
// FUNCTION: SHH 0x107f9460 ?Add@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEHABQAUTUIStreamingScreenItem@_UI@@@Z
		m_spCurrentGroup->Untrigger();
}
// If this is the current group, tells its screen items that it is unloaded. The children are not told.
void _UI::TUIControllerStreamGroup::Untrigger() // FUNCTION: SHH 0x107f0df0
{
	if (m_spCurrentGroup == this)
	{
		m_spCurrentGroup = 0;
		for (int i = 0; i < m_dStreamingScreenItemList.Length(); ++i)
		{
			m_dStreamingScreenItemList[i]->OnStreamGroupUnloaded();
		}
	}
// FUNCTION: SHH 0x107f9630 ??$rtti_cast@UTUIHeavyTextureScreenItem@_UI@@@@YAPAUTUIHeavyTextureScreenItem@_UI@@PAUTRTTI@@@Z
}
// Returns whether the group has an index in the streaming system.
bool _UI::TUIControllerStreamGroup::IsRegistered() const // FUNCTION: SHH 0x107f0e60
{
	return m_streamGroupIndex != -1;
}
// Registers the group by this controller's name in the UI's streaming bucket. Does so only once.
void _UI::TUIControllerStreamGroup::RegisterStreamGroup() // FUNCTION: SHH 0x107f0e80
{
	if (IsRegistered())
		return;
	
	if (IStandard->base.pIF->pStreamMgr)
		m_streamGroupIndex = IStandard->base.pIF->pStreamMgr->RegisterStreamGroup(
			GetName(), GetScreen()->GetScreenList()->GetManager()->GetUIStreamingBucketName(), 4);
// FUNCTION: SHH 0x107f9930 ??$rtti_cast@UTUITextureScreenItem@_UI@@@@YAPAUTUITextureScreenItem@_UI@@PAUTRTTI@@@Z
}
// Registers one callback for loaded groups, shared by all stream group controllers.
void _UI::TUIControllerStreamGroup::RegisterCallback() // FUNCTION: SHH 0x107f0f90
{
	if (m_sbCallbackInitRegistered)
		return;
	m_sbCallbackInitRegistered = true;
	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RegisterStreamingCallback(StreamGroupCallback, 0);
// FUNCTION: SHH 0x107f9a10 ??_E?$TArray@PAUTUIInputTrigger@_UI@@@@UAEPAXI@Z
}

// Tells the screen items that their resources are loaded, then triggers the follow-up controller.
void _UI::TUIControllerStreamGroup::OnStreamGroupLoaded() // FUNCTION: SHH 0x107f0fe0
{
	for (int i = 0; i < m_dStreamingScreenItemList.Length(); ++i)
	{
		m_dStreamingScreenItemList[i]->OnStreamGroupLoaded();
	}
	
	GetScreen()->GetScreenList()->TriggerController(m_triggerWhenLoaded, this);
}
// Called when any stream group has loaded. Only the current UI group reacts, and only to its own index.
void _UI::TUIControllerStreamGroup::StreamGroupCallback(int groupIndex, void* pData) // FUNCTION: SHH 0x107f1060
{
	if (!m_spCurrentGroup)
		return;
	
	Mem_PushCategory("Stream_UICallback", MEMORYGROUP_PROGRAMMING);
	if (m_spCurrentGroup->GetStreamGroupIndex() == groupIndex)
		m_spCurrentGroup->OnStreamGroupLoaded();
	Mem_PopCategory("Stream_UICallback");
// FUNCTION: SHH 0x107f9b10 ?At@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEAAPAUTUIInputTrigger@_UI@@H@Z
// FUNCTION: SHH 0x107f9c00 ?At@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEAAPAUTUIStreamingScreenItem@_UI@@H@Z
}
// Makes a screen item follow the mouse cursor, without an offset by default.
TUICursorController::TUICursorController(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107f10b0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
	m_yOffset = 0.0f;
	m_xOffset = 0.0f;
}
// Nothing to release beyond the members.
TUICursorController::~TUICursorController() // FUNCTION: SHH 0x107f1100
{
}
// Reads or writes the offset between the item and the cursor.
void TUICursorController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f1160
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("XOffset", m_xOffset);
	f.XML_Attr("YOffset", m_yOffset);
}
// Offers the offset from the cursor for editing.
void TUICursorController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f11b0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_xOffset, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_yOffset, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Turns the mouse cursor on if the game listens to input stream 0. Otherwise a cursor that is off stays off.
void TUICursorController::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107f12c0
{
	TUIController::Trigger(pCaller);
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(true);
	}
}
// Untriggers the children, then turns the mouse cursor off.
void TUICursorController::Untrigger() // FUNCTION: SHH 0x107f1320
{
	TUIController::Untrigger();
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(false);
}
// Puts the item at the cursor, on a screen of 1280 by 720 units, even when the cursor is turned off.
void TUICursorController::Tick(float elapsed) // FUNCTION: SHH 0x107f1350
{
	TVector position(0.0f, 0.0f, 0.0f);
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(position.x, position.y);
	position.x *= 1280.0f;
	position.y *= 720.0f;
	position.x -= m_xOffset;
	position.y -= m_yOffset;
	
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBasePosition(position);
}
// Triggers controllers when the mouse cursor moves onto a screen item and off it again.
TUICursorHoverController::TUICursorHoverController(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107f1450
	: TUIControllerScreenItemModifier(pParent, pScreen), m_pScreenItem(0), m_bHovering(false), m_overrideWidth(0.0f), m_overrideHeight(0.0f)
{
}
// Nothing to release. The screen item is not owned.
TUICursorHoverController::~TUICursorHoverController() // FUNCTION: SHH 0x107f1500
{
}
// Reads or writes the controllers for entering and leaving, and an optional size for the hover area.
void TUICursorHoverController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f1580
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("EnterTrigger", m_enterTrigger);
	f.XML_Attr("ExitTrigger", m_exitTrigger);
	f.XML_Attr("OverrideWidth", m_overrideWidth);
	f.XML_Attr("OverrideHeight", m_overrideHeight);
}
// Offers the controllers for entering and leaving and the size of the hover area for editing.
void TUICursorHoverController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f15f0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("EnterTrigger", m_enterTrigger, 0);
	aOptionsList.Opt_AddIDString("ExitTrigger", m_exitTrigger, 0);
	aOptionsList.Opt_AddFloat("OverrideWidth", m_overrideWidth, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("OverrideHeight", m_overrideHeight, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Only triggers the children. Hovering is watched all the time, without a trigger.
void TUICursorHoverController::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107f1750
{
	TUIController::Trigger(pCaller);
}
// Only untriggers the children. Hovering is still watched afterwards.
void TUICursorHoverController::Untrigger() // FUNCTION: SHH 0x107f1770
{
	TUIController::Untrigger();
}
// Looks up the screen item once at the start of the level. The children are not told.
void TUICursorHoverController::InitInLevel() // FUNCTION: SHH 0x107f1790
{
	m_pScreenItem = GetTargetScreenItem();
}
// Triggers the enter or exit controller when the cursor crosses the item. Hiding the item triggers nothing.
void TUICursorHoverController::Tick(float elapsed) // FUNCTION: SHH 0x107f17b0
{
	TUIScreenItem* pItem = m_pScreenItem;
	if (pItem && pItem->IsVisible())
	{
		TRectangle bounds;
		pItem->GetRenderBounds(bounds);
		if (m_overrideWidth > 0.0f)
		{
			bounds.x += (bounds.width - m_overrideWidth) * 0.5f;
			bounds.width = m_overrideWidth;
		}
		if (m_overrideHeight > 0.0f)
		{
			bounds.y += (bounds.height - m_overrideHeight) * 0.5f;
			bounds.height = m_overrideHeight;
		}
		if (static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(bounds))
		{
			if (!m_bHovering)
			{
				GetScreen()->GetScreenList()->TriggerController(m_enterTrigger, this);
				m_bHovering = true;
			}
		}
		else if (m_bHovering)
		{
			GetScreen()->GetScreenList()->TriggerController(m_exitTrigger, this);
			m_bHovering = false;
		}
	}
	else
	{
		m_bHovering = false;
	}
}






















































































































// FUNCTION: SHH 0x107f1940 static ValidateName // XML-name validation helper from TXMLPropertyFormatter.h.

// FUNCTION: SHH 0x107f3d20 ??_GTUIController@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f3e80 ??_GTUIControllerScriptTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4030 ??_ETUIControllerConditionalTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4070 ??1TUIControllerConditionalTrigger@_UI@@UAE@XZ
// FUNCTION: SHH 0x107f4210 ??_GTUIControllerScreenItemModifier@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4460 ??_ETUIControllerComponent@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4be0 ??_GTUIControllerAlphaTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4dc0 ??_GTUIControllerMovementTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f4fa0 ??_ETUIControllerScaleTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5180 ??_GTUIControllerRotationTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5360 ??_ETUIControllerLerpTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5540 ??_ETUIControllerColorTimer@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5700 ??_GTUIControllerOnOffSwitch@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f58a0 ??_ETUIControllerAlphaChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5a40 ??_GTUIControllerScaleChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5be0 ??_GTUIControllerPositionChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5d80 ??_ETUIInputTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f5f50 ??_GTUIControllerInputListener@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6100 ??_ETUIControllerInputDisable@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6260 ??_ETUIControllerInputFocusChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6400 ??_ETUIControllerScreenChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f65a0 ??_ETUIControllerSound@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6790 ??1TUIControllerDialogue@_UI@@UAE@XZ
// FUNCTION: SHH 0x107f6950 ??1TUIControllerScreenItemModifier@_UI@@UAE@XZ
// FUNCTION: SHH 0x107f69b0 ??_GTUIControllerTextSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6b70 ??_ETUIControllerTextColorSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6d30 ??_GTUIControllerTextFontSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f6ef0 ??_GTUIControllerStartingLineChanger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f71f0 ??_ETUIControllerBackgroundScreenTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7350 ??_GTUIControllerTextureSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f74b0 ??_ETUIControllerMeshSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7670 ??_ETUIControllerTextureColorSwitcher@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7810 ??_ETUIControllerGameFreezeTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7970 ??_ETUIControllerGameOverrideFreezeTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7c30 ??_GTUIControllerMapLaunchTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7df0 ??_GTUIControllerAnimatedTexture@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f7fa0 ??_GTUIControllerMovie@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8100 ??_GTUIControllerVisualEffectTrigger@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f85f0 ??_GTUIControllerAdjustForLanguage@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8790 ??_ETUIControllerAdjustForAspectRatio@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8930 ??_ETUIControllerAdjustForPlatform@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8ad0 ??_ETUIControllerStreamGroup@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8c80 ??_GTUICursorController@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8de0 ??_ETUICursorHoverController@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f9270 ??1?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107f95c0 ??$rtti_cast@UTUITextScreenItem@_UI@@@@YAPAUTUITextScreenItem@_UI@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x107f96a0 ??$ClearAndDelete@U?$TArray@PAUTUIInputTrigger@_UI@@@@@@YAXAAU?$TArray@PAUTUIInputTrigger@_UI@@@@@Z
// FUNCTION: SHH 0x107f98c0 ??$rtti_cast@UTUIWordWrappedTextScreenItem@_UI@@@@YAPAUTUIWordWrappedTextScreenItem@_UI@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x107f99a0 ??$rtti_cast@UTUIMeshScreenItem@_UI@@@@YAPAUTUIMeshScreenItem@_UI@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x107f9a50 ??_G?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107f9a90 ?Clear@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107f9cf0 ?Expand@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107f9d90 ?MoveToNewBuffer@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107fa380 ?Add@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEHABQAUTUIInputTrigger@_UI@@@Z
// FUNCTION: SHH 0x107fa4e0 ?SetAllocLength@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107fa690 ?Allocate@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@CAPAPAUTUIStreamingScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107fa6e0 ?Expand@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107fa780 ?MoveToNewBuffer@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107fa830 ?Erase@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXPAPAUTUIStreamingScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107fa910 ?SetAllocLength@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107faac0 ?Allocate@?$TArray@PAUTUIInputTrigger@_UI@@@@CAPAPAUTUIInputTrigger@_UI@@H@Z
// FUNCTION: SHH 0x107fab10 ?Erase@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXPAPAUTUIInputTrigger@_UI@@0@Z
// FUNCTION: SHH 0x107f8e20 ??C?$TResource@UTRndMovieFile@@@@QAEPAUTRndMovieFile@@XZ
// FUNCTION: SHH 0x107f9760 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z
// FUNCTION: SHH 0x107f9e40 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // Template body or instantiation still needed.
// FUNCTION: SHH 0x107f9f30 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // Template body or instantiation still needed.
// FUNCTION: SHH 0x107fa050 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z
// FUNCTION: SHH 0x107fa250 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z
