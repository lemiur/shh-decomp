#ifndef FXINSTANCE_H
#define FXINSTANCE_H

#include "FXTemplate.h"
#include "StdMatrixList.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TFXInstance : public TRTTI
{
	RTTI_DECLARE_NO_ID(TFXInstance, TRTTI) // FUNCTION: SHH 0x10ffa8f0 // FUNCTION: SHH 0x10ffa920 // FUNCTION: SHH 0x10ffa950
	typedef unsigned char TFXState;
	enum
	{
		FXNONE = 0,
		FXCHANGED,
		FXACTIVATE,
		FXDEACTIVATE,
		FXFINISH,
		FXACTIVE,
		FXINACTIVE,
		FXFINISHED
	};
protected:
	TResource<TFXTemplate> m_pTemplate;
	TMatrix4* m_ptmOffset;
	TMatrix4 m_tmActive;
	TMatrix4List::TMatrix4Data* m_ptmFrozen;
private:
	unsigned char m_aCurrentState;
protected:
	unsigned char m_aNextState;
	float m_fNextStateTime;
	float m_fScale;
	float m_fTimeToFreeze;
	bool m_bPropUpdated;
	bool m_bHidden;
	unsigned char UpdateState(float fTimeElapsed);
public:
	TFXInstance();

	virtual ~TFXInstance();
	void Cleanup();
	virtual void FreeData() {}
	virtual TFXType GetType() const = 0;
	virtual bool Init(TResource<TFXTemplate>&) { return true; } // FUNCTION: SHH 0x10ffa970
	unsigned char GetState() const { return m_aCurrentState; }
	virtual bool SetTemplate(TResource<TFXTemplate>& pTemplate);
	virtual void Reset(const TMatrix4& ptmParent);
	virtual void SetRenderOptions(unsigned int) {}
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const = 0;
	virtual void FreeDependents() {}
	virtual int Tick(float fTimeElapsed, const TMatrix4& ptmParent);
	virtual int Render(const TMatrix4&, const TMatrix4&, float) = 0;
	void SetActiveMatrix(const TMatrix4&);
	const TMatrix4& GetActiveMatrix() const;
	void SetOffset(TMatrix4* ptmOffset) { m_ptmOffset = ptmOffset; m_bPropUpdated = true; }
	TMatrix4* GetOffset();
	void Scale(float fScaleAmount, bool bAbsolute);
	void SetLockInstanceTime(float fTime) { m_fTimeToFreeze = fTime; }
	TResource<TFXTemplate>& GetTemplate();
	const TResource<TFXTemplate>& GetTemplate() const;
	static const char* GetStateName(unsigned char aState);
	virtual TString toString() const;
	void Hide();
	void Unhide();
	virtual void GetOptionsList(TOptionsList&) = 0;
	virtual float GetAge() = 0;
	virtual float GetNormalizedAge() = 0;
private:
	void ApplyNextState(unsigned char state);
protected:
	unsigned short m_sPrevIndex;
	unsigned short m_sNextIndex;
public:
	void SetIndices(unsigned short sPrev, unsigned short sNext);
	unsigned short GetPrev();
	unsigned short GetNext();



};

inline TResource<TFXTemplate>& TFXInstance::GetTemplate() { return m_pTemplate; }
inline const TResource<TFXTemplate>& TFXInstance::GetTemplate() const { return m_pTemplate; }

inline void TFXInstance::Scale(float fScaleAmount, bool bAbsolute)
{
	m_fScale = bAbsolute ? fScaleAmount : m_fScale * fScaleAmount;
	m_bPropUpdated = true;
}

#endif
