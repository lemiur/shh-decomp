#ifndef WPNCOMHIGHLIGHT_H
#define WPNCOMHIGHLIGHT_H
#include "VariableOperationNames.h"
#include "IWeapon.h"
#include "StdIDString.hpp"
#include "TOnOffCycle.h"

struct TWeaponComponentHighlight : public TWeaponComponentBase
{









	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	RTTI_DECLARE(TWeaponComponentHighlight, TWeaponComponentBase)
	static const char* XML_GetName() { return "GlowSubMesh"; }
private:
	float m_fFadeDistance;
	float m_fFadeDistanceSq;
	bool m_bWithinFadeDist;
	TIDString m_highlightMeshName;
	unsigned short m_meshIDX;
	bool m_bOn;
	bool m_bUseGhosting;
	bool m_bUseTinting;
	bool m_bFirstTick;
	float m_fScale;
	TOnOffCycle m_FadeControl;
	float m_fFadeScale;
	bool m_bLastState;
	bool m_bAlreadyRemoved;
public:
	TWeaponComponentHighlight();
	virtual ~TWeaponComponentHighlight();
	virtual void PreCache(TXMLPropertyFormatter& f);
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData);
	virtual bool BeginAction(const int actionToFulfill, void* actionData);
	virtual bool EndAction(const int actionToFinish);
	virtual void Tick(const TGTickParams& params);
private:
	void CreateAssets();
	void DisplayHighlight(bool bOneTick);
	void RemoveHighlight();
	void SetTint();
	void FadeOn();
	void FadeOff();
	void TickFade(float elapsed);
};

struct TWpnComMsgSetHighlightScale
{
	float fScale;
};

#endif
