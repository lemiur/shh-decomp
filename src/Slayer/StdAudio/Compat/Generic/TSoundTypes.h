#ifndef TSOUNDTYPES_H
#define TSOUNDTYPES_H

#include "../../../Standard/StdMathMatrix.h"
#include "../../../../SrcCore/GCore/GObjects/GOTypes.h"

struct TSoundCone {};
struct X3DAUDIO_EMITTER;
struct X3DAUDIO_CONE;
struct X3DAUDIO_DSP_SETTINGS;
struct X3DAUDIO_LISTENER;

struct TSoundEmitterParams : public TPropertyGroupInterface
{
	TSoundEmitterParams();
	float fVolumeRange;
	virtual void Prop_Serialize(TPropertySystem* pPropSystem);
};

struct TSoundListener_Base
{
	virtual void SetPositionMatrix(const TMatrix4& mat) { position = mat; } // FUNCTION: SHH 0x10c8b1b0
	virtual const TMatrix4& GetPositionMatrix() const { return position; } // FUNCTION: SHH 0x10c8b1e0
	virtual void SetVelocity(const TVector& vel) { velocity = vel; } // FUNCTION: SHH 0x10c8b200
	virtual const TVector& GetVelocity() const { return velocity; } // FUNCTION: SHH 0x10c8b240
protected:
	TMatrix4 position;
	TVector velocity;
};

struct TSoundListener : public TSoundListener_Base
{
	TSoundListener();
	~TSoundListener();
	virtual void SetPositionMatrix(const TMatrix4& position);
	virtual void SetVelocity(const TVector& velocity);
	X3DAUDIO_LISTENER* pXactListener;
};

struct TSoundEmitter_Base
{
	virtual void SetPositionMatrix(const TMatrix4& position) { mPosition = position; } // FUNCTION: SHH 0x10c8b0f0
	virtual TMatrix4& GetPositionMatrix() { return mPosition; } // FUNCTION: SHH 0x10c8b120
	virtual void GetHeading(TVector& v) {} // FUNCTION: SHH 0x10c8b140
	virtual TSoundCone* GetCone() { return 0; } // FUNCTION: SHH 0x10c8b150
	virtual void SetVelocity(const TVector&) = 0;
	virtual void Reset() = 0;
	virtual void SetEmitterParams(const TSoundEmitterParams& params) { m_Params = params; } // FUNCTION: SHH 0x10c8b160
	virtual void GetEmitterParams(TSoundEmitterParams& params) { params = m_Params; } // FUNCTION: SHH 0x10c8b190

	TMatrix4 mPosition;
	TSoundEmitterParams m_Params;
};

struct TSoundEmitter : public TSoundEmitter_Base
{
	TSoundEmitter();
	~TSoundEmitter();
	virtual void SetPositionMatrix(const TMatrix4& position);
	virtual void GetHeading(TVector& v);
	virtual void SetVelocity(const TVector& velocity);
	virtual void Reset();
	virtual void SetEmitterParams(const TSoundEmitterParams& params);
	X3DAUDIO_EMITTER* pX3daudioEmitter;
	X3DAUDIO_CONE* pX3daudioCone;
	X3DAUDIO_DSP_SETTINGS* pX3daudioDSPSettings;
};

#endif
