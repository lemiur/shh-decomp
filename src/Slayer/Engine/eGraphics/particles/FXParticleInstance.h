#ifndef FXPARTICLEINSTANCE_H
#define FXPARTICLEINSTANCE_H

#include "FXInstance.h"
#include "FXParticleTemplate.h"
#include "StdColor.h"

enum EParticleList
{
	EPL_Main,
	EPL_Normal
};

struct TParticleSimulationVars
{
	int m_nCollisionFrequency;
	int m_nCollisionCounter;
	TParticleSimulationVars();
};

struct TTypeInfoPrim;
struct TParticlePage;
struct TFXParticleEmitter;
struct TRndParticleGeom;
struct TParticleRenderAttributes;
struct TFXModAttribute;
struct TRGB;
struct TMatrix4;
template <class T> struct TResource;
struct TFXTemplate;
struct TFXParticleTemplate;
struct TRndCamera;
struct IFXGroup;
struct TFXMeshInstance;
template <class T> struct TArray;
struct TParticle;
struct TOptionsList;

struct TParticlePageManager
{
	TParticlePage* m_pageList;
	TParticlePage* m_freePageList;
	int m_numPages;

	void Init(int numPages);
	void FreePage(TParticlePage* pPage);
	void ClearList(TParticlePage** ppFirstPage);
	TParticle* AddParticle(TParticlePage** ppPage);
	void DeleteParticle(TParticlePage* pPage, TParticle* pParticle);
	void Reset();
	void Shutdown();
};

float LENGTH_RECIPROCAL(const TVector& vec);
void InitializeParticles(int numberOfParticles);
void ShutdownParticles();
int GetNumberOfActiveParticles();
int GetNumberOfActivePages();
int GetTotalNumberOfPages();
int GetTotalNumberOfParticles();
struct TFXParticleInstance : public TFXInstance
{
	RTTI_DECLARE_NO_ID(TFXParticleInstance, TFXInstance) // FUNCTION: SHH 0x110092a0 // FUNCTION: SHH 0x110092d0 // FUNCTION: SHH 0x11009350 // FUNCTION: SHH 0x11009380
	TColor m_colorMod;
protected:
	TParticlePage* m_pPageList;
	TParticlePage* m_pNormalPageList;
	TVector m_systemCenter;
	float m_systemRadius;
	float m_liveUntilUntriggerCountdown;
	float m_liveUntilUntriggerFakeAge;
	bool m_livingAfterUntriggter;
	static bool sm_processAttributeUsingLUTTime;
	int m_nRenderedParticleCount;
	unsigned int m_maxNumberOfParticlesAllowed;
	TFXParticleEmitter* m_pEmitter;
	TFXParticleCommonParams m_CommonParams;
	TParticleSimulationVars m_aSimVars;
	float m_Age;
	float m_NormalizedAge;
	float m_EmissionRemainder;
	int m_TotalParticlesCreated;
	short m_nNormalLiving;
	short m_nLivingParticleCount;
	float m_fTimeSinceLastCreate;
	short m_nTickIter;
	short m_nBoneIndex;
	unsigned char m_miscFlags;
	TRndParticleGeom* m_pParticleGeom;
	static TParticleRenderAttributes sm_RenderAttribs;
	int Process_ModBehavior_None(TParticlePage* pParticleList, float* ageList);
	int Process_ModBehavior_Continue(TParticlePage* pParticleList, float recipPeriod, float* ageList);
	int Process_ModBehavior_Loop(TParticlePage* pParticleList, float recipPeriod, float* ageList);
	int Process_ModBehavior_PingPong(TParticlePage* pParticleList, float recipPeriod, float* ageList);
	void ProcessAttribute(TParticlePage* pParticleList, TFXModAttribute* pModAttr, float* resultList, float* tempList);
	TRGB CalcColor(float fColorPosition);
	void UpdateParticles(float aElapsedTime, EParticleList aList, const TVector& vMovementDiff, const TVector& vMovementNorm);
	void ShowParticleLog();
	int CreateParticles(float aElapsedTime, const TMatrix4& tmParent);
	void CleanUpParticleGeom();
	TRndParticleGeom* GetParticleGeom() { return m_pParticleGeom; }
public:
	TFXParticleInstance();
	TFXParticleInstance(TResource<TFXTemplate>& pTemplate);
	virtual ~TFXParticleInstance();
	static void OnMapUnload();
	virtual TFXType GetType() const { return FXPARTICLE; } // FUNCTION: SHH 0x110093a0
	virtual bool Init(TResource<TFXTemplate>& pTemplate);
	virtual void UpdateEmitter(TResource<TFXParticleTemplate>);
	virtual bool SetTemplate(TResource<TFXTemplate>& pTemplate);
	virtual void Reset(const TMatrix4& ptmParent);
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const;
	virtual void FreeDependents();
	virtual int Tick(float fElapsedTime, const TMatrix4& tmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty);
	virtual int Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade) // FUNCTION: SHH 0x110093c0
	{
		return Render(tmCamera, tmObject, fFade, 0);
	}
	virtual int Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade, unsigned int groupFlags);
	void RenderPages(TRndCamera* pCamera, TParticlePage* pPages, int maxParticles);
	void PostRenderPages();
	void DefaultInstance();
	void FreeParticles();
	void ResetAge();
	TParticlePage* GetParticleList() const { return m_pPageList; }
	TParticlePage* GetNormalList() const;
	void GetDimensions(TVector& center, float& radius);
	IFXGroup* GetIFXGroup();
	TParticleRenderAttributes* GetRenderAttribs(EParticleList aList);
	TFXParticleEmitter* GetEmitter();
	int GetLivingParticleCount() const;
	int GetCreatedParticleCount() const;
	int GetLivingNormalParticleCount() const;
	bool HasLivingParticles() const;
	void ResetEmitter(bool bIsReplacingTemplate);
	void ClearEmitter() { m_pEmitter = 0; }
	void SetMesh(TFXMeshInstance* pFXMeshInstance);
	void SetMesh();
	void Attach_Chunks(TArray<TMatrix4 *>* pdEmissionArray);
	void SetBone(short nBoneIndex);
	bool TestParticle(TParticle& particleTest, TParticle* pOtherParticle, TFXParticleTemplate* pTemplate, float aElapsedTime, const TVector& vMovementDiff, const TVector& vMovementNorm);
	void SetCommonParams(TFXParticleCommonParams);
	void SetScale(float);
	virtual void GetOptionsList(TOptionsList& aOptionsList);
	virtual float GetAge() { return m_Age; } // FUNCTION: SHH 0x11009400
	virtual float GetNormalizedAge() { return m_NormalizedAge; } // FUNCTION: SHH 0x11009420
};

#endif
