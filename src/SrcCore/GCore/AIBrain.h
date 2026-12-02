#ifndef AIBRAIN_H
#define AIBRAIN_H

#include "../../Slayer/Standard/StdMathTrig.h"

struct TAIBrain
{
	void Set_Confidence(float fConfidence) // STUB: SHH 0x10a01240
	{
		m_fConfidence = fConfidence;
		m_fConfidence = MClamp(m_fConfidence, 0.0f, 200.0f);
	}
	void Add_Confidence(float fChange)
	{
		m_fConfidence += fChange;
		m_fConfidence = MClamp(m_fConfidence, 0.0f, 200.0f);
	}

	unsigned char unk00[0x6c];
	float m_fConfidence;
};

#endif
