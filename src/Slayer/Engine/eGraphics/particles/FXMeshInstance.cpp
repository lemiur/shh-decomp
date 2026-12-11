// FXMeshInstance.cpp -- mesh effect instance state and rendering

#include "FXMeshInstance.h"
#include "FXMeshTemplate.h"
#include "../Geometry/rndModel.h"
#include "StdMathQuat.h"
#include "../material/RndMaterial.h"
#include "../material/RndTexture.h"









// TFXMeshInstance::TFXMeshInstance
TFXMeshInstance::TFXMeshInstance() // FUNCTION: SHH 0x10ffc9b0
{
}
// TFXMeshInstance::~TFXMeshInstance
TFXMeshInstance::~TFXMeshInstance() // FUNCTION: SHH 0x10ffca00
{
	FreeData();





}
// TFXMeshInstance::Init
bool TFXMeshInstance::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffcaf0
{
	m_fAge = 0.0f;
	m_aColor.Set(1.0f, 1.0f, 1.0f, 1.0f);
	m_vScale.Set(1.0f, 1.0f, 1.0f);
	m_tmObject.Identity();
	m_vTextureCoordsCur.Set(0.0f, 0.0f);
	return SetTemplate(pTemplate);
}

// TFXMeshInstance::SetTemplate
bool TFXMeshInstance::SetTemplate(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffcbe0
{
	if (!TFXInstance::SetTemplate(pTemplate))
		return false;

	TResource<TFXMeshTemplate>& pMeshTemplate = reinterpret_cast<TResource<TFXMeshTemplate>&>(m_pTemplate);
	if (pMeshTemplate->m_pModelTemplate.IsPtrValid() && !m_pModel.IsPtrValid())
	{
		m_pModel.Allocate(RESOURCETYPE_MODEL);
		m_pModel->CreateFromTemplate(pMeshTemplate->m_pModelTemplate, 0);
	}
	m_pModelTemplate = pMeshTemplate->m_pModelTemplate;
	return true;
}


// TFXMeshInstance::Reset
void TFXMeshInstance::Reset(const TMatrix4& ptmParent) // FUNCTION: SHH 0x10ffccd0
{
	TFXInstance::Reset(ptmParent);

	m_fAge = 0.0f;
}
// TFXMeshInstance::SetRenderOptions
void TFXMeshInstance::SetRenderOptions(unsigned int flgOptions) // FUNCTION: SHH 0x10ffcd00
{
}
// TFXMeshInstance::Finish
void TFXMeshInstance::Finish(float fTimeToFinish) // FUNCTION: SHH 0x10ffcd10
{
	FreeData();

}


// TFXMeshInstance::IsFinished
bool TFXMeshInstance::IsFinished() const // FUNCTION: SHH 0x10ffcd30
{ return TFXInstance::IsFinished(); }


// TFXMeshInstance::ChangeState
void TFXMeshInstance::ChangeState(unsigned char aState, float fTimeToChange) // FUNCTION: SHH 0x10ffcd50
{ TFXInstance::ChangeState(aState, fTimeToChange); }


// TFXMeshInstance::IsActive
bool TFXMeshInstance::IsActive() const // FUNCTION: SHH 0x10ffcd70
{
	return GetState() == FXACTIVE || m_aNextState == FXACTIVATE;
}
int TFXMeshInstance::Tick(float fTimeElapsed, const TMatrix4& ptmParent) // STUB: SHH 0x10ffcdb0 // /Ob1 budget: ours calls the three TAxisAngle::SetAxis (nested in the TAxisAngle constructors at 150-152) that retail expands; the deeper-level charges of the later sites (the texture loop at 176-179, op*= at 163, the operator-> explorations) leave ours too little
{
	TFXInstance::Tick(fTimeElapsed, ptmParent);

	unsigned char aState = UpdateState(fTimeElapsed);

	if (m_aNextState == FXCHANGED)
	{
		if (aState == FXACTIVE)
		{
			m_fAge = 0.0f;
		}

		m_aNextState = FXNONE;
	}

	TResource<TFXMeshTemplate> pTemplate = m_pTemplate.m_pResBase;

	if (pTemplate.IsPtrValid() && (aState == FXACTIVE || m_bPropUpdated))
	{
		m_fAge += fTimeElapsed;
		float fNormalizedAge;
		if (m_bPropUpdated)
		{


			fNormalizedAge = 0.0f;
		}
		else
		{


			fNormalizedAge = m_fAge / pTemplate->m_fLifetime;
		}


		TFXModMapper::SetModAge(m_fAge);
		TFXModMapper::SetModNormalizedAge(fNormalizedAge);
		TVector vRotation;
		m_aColor.a = pTemplate->m_anOpacity.Result();
		m_fDistortion = pTemplate->m_aDistortion.Result();
		pTemplate->m_aColor.Result(m_aColor);
		pTemplate->m_aScale.Result(m_vScale);
		pTemplate->m_aRotation.Result(vRotation);
		pTemplate->m_aTextureCoords.Result(m_vTextureCoordsCur);


		TMatrix4 tmScale(true);
		TMatrix4 tmRot(false);


		tmScale.rx.x *= m_vScale.x * m_fScale;
		tmScale.ry.y *= m_vScale.y * m_fScale;
		tmScale.rz.z *= m_vScale.z * m_fScale;


		TQuat spinx(TAxisAngle(m4Identity.rx, vRotation.x * 0.017453292f));
		TQuat spiny(TAxisAngle(m4Identity.ry, vRotation.y * 0.017453292f));
		TQuat spinz(TAxisAngle(m4Identity.rz, vRotation.z * 0.017453292f));
		spinx = spinx * spiny * spinz;
		spinx.MakeMatrix(tmRot);
		m_tmObject = tmScale * tmRot;


		pTemplate->m_aOffset.Result(m_tmObject.rl);


		if (m_ptmOffset)
		{
			m_tmObject *= *m_ptmOffset;
		}

		if (IsActive())
		{
			TResource<TRndModel>& pModel = reinterpret_cast<TResource<TFXMeshTemplate>&>(m_pTemplate)->m_pModelTemplate;

			if (pModel.IsPtrValid())
			{
				for (int i = 0; i < pModel->m_numModelMaterials; i++)
				{
					for (int j = 0; j < pModel->m_pModelMaterials[i]->GetNumTextures(); j++)
					{
						TResource<TRndTexture>& pTexture = pModel->m_pModelMaterials[i]->GetTexture(j);
						float fps = pTexture->m_fps;
						unsigned int frames = pTexture->NumFrames();
						pTexture->SetFrame(static_cast<unsigned int>(pTexture->m_fps * m_fAge) % pTexture->NumFrames());
					}
				}
			}
		}

		if (m_fAge > pTemplate->m_fLifetime)
		{
			ChangeState(FXDEACTIVATE, 0.0f);
		}

		m_bPropUpdated = false;
	}


	return 0;
}


int TFXMeshInstance::Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade) // FUNCTION: SHH 0x10ffd6b0
{
	TResource<TFXMeshTemplate> pTemplate = m_pTemplate.m_pResBase;
	if (pTemplate.IsPtrValid() && !m_bHidden)
	{
		if (GetState() != FXACTIVE)
			return 1;
		if (m_aColor.a < 0.00001f)
			return 1;

		TMatrix4 tmLocalToWorld;
		if (!m_ptmFrozen)
			tmLocalToWorld = m_tmObject * tmObject;
		else
			tmLocalToWorld = m_tmObject * m_tmActive;

		TRGB color(m_aColor.r, m_aColor.g, m_aColor.b);
		float fOpacity = m_aColor.a * fFade;
		if (m_pModel.IsPtrValid())
		{
			m_pModel->VisualHint_Tint(fOpacity, color, TRGB(0.0f, 0.0f, 0.0f), false);
			m_pModel->SetWorldTransform(tmLocalToWorld, TVector::ZERO);
			m_pModel->VisualHint_UVMod(m_vTextureCoordsCur, 0, TResource<TRndMaterial>::Null);
			m_pModel->SetAsStatic();
			m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
		}
	}
	return 1;
}







































// TFXMeshInstance::toString
TString TFXMeshInstance::toString() const // FUNCTION: SHH 0x10ffda90
{
	TString str("Instance = TFXMeshInstance (0x%x)\n");
	str = str + TFXInstance::toString();
	return str;
}
// TFXMeshInstance::GetNormalizedAge
float TFXMeshInstance::GetNormalizedAge() // FUNCTION: SHH 0x10ffdb60 // The typed resource conversion produces a different frame.
{
	TResource<TFXMeshTemplate> pMeshTemplate = m_pTemplate.m_pResBase;
	if (pMeshTemplate.IsPtrValid())
	{
		return m_fAge / pMeshTemplate->m_fLifetime;
	}
	else
		return 0.0f;
}



// TFXMeshInstance::FreeData
void TFXMeshInstance::FreeData() // FUNCTION: SHH 0x10ffca60
{
	Cleanup();
	if (m_pModel.IsPtrValid())
	{
		if (m_pModel.GetResourceBase()->m_flags & 0x8000)
			m_pModel.Free(false);
	}
	m_pModelTemplate = TResource<TRndModel>::Null;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ffe1a0 ??_GTFXMeshInstance@@UAEPAXI@Z

// STUB: SHH 0x10ffe1e0 ?Duplicate@TRndVisualHint_UVMod@@UAEPAUTRndVisualHint@@XZ // Retail emits a public Duplicate, while the existing UV hint declares it protected.
// FUNCTION: SHH 0x10ffe280 ??1TRndVisualHint@@UAE@XZ // The visual-hint destructor and its emitting caller are unresolved.
// STUB: SHH 0x10ffe2a0 ?Init@TRndVisualHint_Tint@@QAEXMABUTRGBA@@0_N@Z // Retail emits a public Init, while the existing tint hint declares it private.
// FUNCTION: SHH 0x10ffe410 ?SetOpacityStateFlag@TRndRenderable@@QAEXMI@Z
