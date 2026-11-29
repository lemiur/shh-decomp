#ifndef FXMESHINSTANCE_H
#define FXMESHINSTANCE_H

#include "FXInstance.h"
#include "StdColor.h"

struct TRndModel;

struct TFXMeshInstance : public TFXInstance
{
	RTTI_DECLARE_NO_ID(TFXMeshInstance, TFXInstance) // FUNCTION: SHH 0x10ffe050 // FUNCTION: SHH 0x10ffe080 // FUNCTION: SHH 0x10ffe100 // FUNCTION: SHH 0x10ffe130
protected:
	TMatrix4 m_tmObject;
	TVector m_vScale;
	TRGBA m_aColor;
	float m_fDistortion;
	TVector2 m_vTextureCoordsCur;
	float m_fAge;
	TResource<TRndModel> m_pModel;
	TResource<TRndModel> m_pModelTemplate;
public:
	TFXMeshInstance();

	virtual ~TFXMeshInstance();
	virtual void FreeData();
	virtual TFXType GetType() const { return FXMESH; } // FUNCTION: SHH 0x10ffe150
	virtual bool Init(TResource<TFXTemplate>& pTemplate);
	virtual bool SetTemplate(TResource<TFXTemplate>& pTemplate);
	virtual void Reset(const TMatrix4& ptmParent);
	virtual void SetRenderOptions(unsigned int flgOptions);
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const;
	virtual int Tick(float fTimeElapsed, const TMatrix4& ptmParent);
	virtual int Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade);
	virtual TString toString() const;
	TResource<TRndModel>& GetModelTemplate();
	float GetAge() const { return m_fAge; }
	virtual float GetAge() { return m_fAge; } // FUNCTION: SHH 0x10ffe180
	float GetAlpha() const;
	TRGB GetColor() const;
	TVector GetScale() const;
	const TMatrix4& GetMatrix() const;
	virtual void GetOptionsList(TOptionsList&) {} // FUNCTION: SHH 0x10ffe170
	virtual float GetNormalizedAge();



};

#endif
