#ifndef IRUMBLERECORDER_H
#define IRUMBLERECORDER_H

#include "IEntity.h"
#include "StdString.h"
#include "StdDynArray.h"

struct TRecordedRumble
{
	// vfptr /* +0x000 */, 1-slot vtable
	TRecordedRumble(); // irumblerecorder.cpp:407
	virtual void Clear(); // vtbl slot 0, irumblerecorder.cpp:413
private:
	friend struct IRumbleRecorder;

	TString m_name; /* +0x004 */
	TArray<unsigned char> m_left; /* +0x008 */
	TArray<unsigned char> m_right; /* +0x028 */
	float m_sampleResolution; /* +0x048 */
}; // sizeof 0x4C

enum RR_State
{
	RR_None = 0,
	RR_Record = 1,
	RR_Recording = 2,
	RR_Playing = 3,
}; // sizeof 0x4

struct IRumbleRecorder : public IEntity
{
	INSTANCE_DECLARE(IRumbleRecorder, IEntity, false) // FUNCTION: SHH 0x1037cd80 // FUNCTION: SHH 0x1037cdb0 // FUNCTION: SHH 0x1037ce40 // FUNCTION: SHH 0x1037ce70 // FUNCTION: SHH 0x1037ce90
	IRumbleRecorder(); // irumblerecorder.cpp:35
	virtual void PreCache(); // override, irumblerecorder.cpp:41
	virtual bool Init(); // override, irumblerecorder.cpp:47
	virtual bool PlayRumble(unsigned char stream, const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range); // vtbl slot 130, irumblerecorder.cpp:251
	virtual bool StopRumble(unsigned char stream, const char* pName); // vtbl slot 131, irumblerecorder.cpp:274
	virtual bool Read(int index, float time, float timeToPlay, float& left, float& right); // vtbl slot 132, irumblerecorder.cpp:175
	virtual void StartRecording(unsigned char stream, const char* pName); // vtbl slot 133, irumblerecorder.cpp:279
	virtual void StopRecording(); // vtbl slot 134, irumblerecorder.cpp:301
	virtual void Tick(const TGTickParams& params); // override, irumblerecorder.cpp:306
	virtual void Event_Delete(); // override, irumblerecorder.cpp:135
	virtual void LogData(); // vtbl slot 135, irumblerecorder.cpp:143
	virtual void Quit(); // vtbl slot 136, irumblerecorder.cpp:130
	virtual void SetResolution(float resolution); // vtbl slot 137, irumblerecorder.cpp:167
	virtual void SetTestString(const char* pString) { m_testString = pString; } // FUNCTION: SHH 0x1037cea0
	virtual TString GetTestString() { return m_testString; } // FUNCTION: SHH 0x1037ced0
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, irumblerecorder.cpp:246
private:
	bool GetData(const char* pName, TRecordedRumble& data); // irumblerecorder.cpp:288
	void SaveRecord(); // irumblerecorder.cpp:350
	void NewRecord(); // irumblerecorder.cpp:373
	void Record(float deltaTime); // irumblerecorder.cpp:314
	void RecordSample(float left, float right); // irumblerecorder.cpp:384
	float LeftMotorInput(); // irumblerecorder.cpp:397
	float RightMotorInput(); // irumblerecorder.cpp:402
	TArray<TRecordedRumble> m_dRecordedRumble; /* +0x210 */
	TRecordedRumble m_recordData; /* +0x230 */
	RR_State m_state; /* +0x27C */
	float m_recordResolution; /* +0x280 */
	int m_lastInterestingIndex; /* +0x284 */
	float m_timeNoInput; /* +0x288 */
	float m_timeRecordingSample; /* +0x28C */
	bool m_bLogOut; /* +0x290 */
	unsigned char m_stream; /* +0x294 */
	TString m_testString; /* +0x298 */
};

#endif
