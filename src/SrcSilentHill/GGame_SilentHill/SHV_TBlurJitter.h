#ifndef SHV_TBLURJITTER_H
#define SHV_TBLURJITTER_H

#include "StdMathMatrix.h"
#include "TOnOffCycle.h"

struct IObject;
struct TGMMesh;

struct TBlurJitter
{
	TBlurJitter();
	void SetMesh(IObject* pIMesh) { m_pIMesh = pIMesh; m_pTGMMesh = 0; }
	void SetMesh(TGMMesh* pTGMMesh) { m_pTGMMesh = pTGMMesh; m_pIMesh = 0; } // shv_tblurjitter.h:24
	void SetAxisX(const TVector&);
	void SetAxisY(const TVector&);
	void SetAxisZ(const TVector&);
	TMatrix3 OrientationMtx() const;
	void OrientationMtx(const TMatrix3&);
	bool OrientToCamera() const;
	void OrientToCamera(bool);
	void AxisDepth(float, float, float);
	void AxisDepth(float val) { m_AxisDepth.x = val; m_AxisDepth.y = val; m_AxisDepth.z = val; } // shv_tblurjitter.h:39
	void AxisDepth(const TVector&);
	float AxisXDepth() const;
	void AxisXDepth(float);
	float AxisYDepth() const;
	void AxisYDepth(float);
	float AxisZDepth() const;
	void AxisZDepth(float);
	void Reset();
	void Start(IObject* pIMesh) { SetMesh(pIMesh); Start(); }
	void Start(TGMMesh* pTGMMesh) { SetMesh(pTGMMesh); Start(); } // shv_tblurjitter.h:53
	void Start();
	void Stop(IObject* pIMesh);
	void Stop(TGMMesh* pTGMMesh);
	void Stop();
	bool IsManagingMesh(IObject* pIMesh);
	bool IsManagingMesh(TGMMesh* pTGMMesh);
	bool IsRunning();
	void Tick(float fElapsed);
	const TOnOffCycle& BlurOnOff() { return m_BlurOnOff; }
	void BlurOnOff(const TOnOffCycle& val) { m_BlurOnOff = val; }
	bool UseWeaponGlow() const;
	void UseWeaponGlow(bool);
private:
	TGMMesh* GetTGMMesh();
	IObject* m_pIMesh;
	TGMMesh* m_pTGMMesh;
	TMatrix3 m_OrientationMtx;
	TOnOffCycle m_BlurOnOff;
	bool m_bOrientToCamera;
	TVector m_AxisDepth;
	bool m_bDoNotTint;
	bool m_bUseWeaponGlow;
	bool m_bUseWeaponGlowTint;
};

#endif
