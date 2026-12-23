#ifndef STDAUDIOFILTER_H
#define STDAUDIOFILTER_H

#include "Lib/Common/StdAudioEmitter.h"

namespace StdAudio
{















































































































struct StdAudioTrimmer : public StdAudioEmitter
{
	StdAudioTrimmer();

	virtual ~StdAudioTrimmer();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c645d0
	static const char* XML_GetName() { return "StdAudioTrimmer"; }
	virtual SA_ERROR CreatePossessions();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR BecomeBusProcess();
	virtual float Get();
	virtual void Set(float newValue);
	virtual void SetInstantly(float newValue);
	virtual bool IsSlewing();
	virtual float GetTarget();
	virtual float GetVelocity();
	virtual void SetVelocity(float newVelocity);
	float m_fValue;
	float m_fTarget;
	float m_fVelocity;



};

























const float csafStereoCoeffCenter = 0.7071f;
const float csafStereoCoeffDirect = 1.0f;
const float csafStereoCoeffRear = 0.8165f;
const float csafStereoCoeffRearAlternate = 0.4472f;
const float csafStereoDownmixScale = 1.0 / (csafStereoCoeffCenter + csafStereoCoeffDirect + csafStereoCoeffRear + csafStereoCoeffRearAlternate);


const float csafStereoDownmixLeft[] =
{
	csafStereoCoeffCenter * csafStereoDownmixScale, csafStereoCoeffDirect * csafStereoDownmixScale, 0.0 * csafStereoDownmixScale,
	-csafStereoCoeffRear * csafStereoDownmixScale,
	-csafStereoCoeffRearAlternate * csafStereoDownmixScale, 0.0f

};



const float csafStereoDownmixRight[] =
{
	0.0 * csafStereoDownmixScale, csafStereoCoeffDirect * csafStereoDownmixScale, csafStereoCoeffCenter * csafStereoDownmixScale,
	-csafStereoCoeffRearAlternate * csafStereoDownmixScale,
	-csafStereoCoeffRear * csafStereoDownmixScale, 0.0f


};
}

#endif
