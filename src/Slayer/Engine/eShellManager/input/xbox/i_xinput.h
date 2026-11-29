#ifndef I_XINPUT_H
#define I_XINPUT_H

#include "../i_xnainput.h"

struct TIF_Input_Implement : public TIF_Input
{
	virtual ~TIF_Input_Implement();
	virtual bool Init(void* lpvWindowHandle);
	virtual void Update(int lMinFrames);
	virtual bool SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2);
	virtual unsigned int GetDebugKeys(unsigned char** lplpcKeys);
	virtual void GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals);
	virtual void GetControllerState(unsigned int* lpulState);
};

#endif
