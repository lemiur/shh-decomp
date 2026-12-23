#ifndef COMMANDMANAGER_H
#define COMMANDMANAGER_H

#include "StdMathTrig.h"
#include "IEntity.h"
#include "input.h"
#include "GO.h"
// State of one game command: its value, how long it has been on or off, key repeat and the device behind it.
struct TCommandState
{
	union
	{
		unsigned int m_dwordData[4];
		struct
		{
			float m_value;
			float m_Time;
			float m_TimeTillRepeat;
			unsigned char m_on : 1;
			unsigned char m_repeated : 1;
			unsigned char m_FirstOn : 1;
			unsigned char m_device;
		} m_Info;
	};

	TCommandState();
	void Clear();
	void Pressed(float Elapsed, float RepeatDelay);
	void Released(float Elapsed);
};
// One entry of a control configuration: the command, the input it is bound to, the accepted range and a scale.
struct TCommandConfigRecord
{
	TCommandConfigRecord();
	TCommandConfigRecord(unsigned char cmd, unsigned char device, unsigned char inputObj,
		unsigned char binding, float minRange, float maxRange, float scalar);

	unsigned char m_cmd;
	unsigned char m_device;
	unsigned char m_inputObj;
	unsigned char m_binding;
	float m_minRange;
	float m_maxRange;
	float m_scalar;
};
// Binds one button, key or axis of a device to a command, and holds the resulting live and buffered states.
struct TCommandBinding
{
	struct _input
	{
		unsigned char device;
		unsigned char bDevID;
		unsigned char object;
		unsigned char binding;
	};

	_input input;
	float minrange;
	float maxrange;
	float scaler;
	unsigned char unk10 : 1;
	unsigned char unk10_1 : 1;
	TCommandState m_BoundCommandState;
	TCommandState m_BoundCommandStateBuffered;

	TCommandBinding();
	bool IsValid(float test) const;
};
// Starts released, with no device assigned.
inline TCommandState::TCommandState()
{
	Clear();
}
// Resets the command to released, with no value, no timers and no device.
inline void TCommandState::Clear() // FUNCTION: SHH 0x101134f0
{
	m_Info.m_value = 0.0f;
	m_Info.m_Time = 0.0f;
	m_Info.m_TimeTillRepeat = 0.0f;
	m_Info.m_on = 0;
	m_Info.m_repeated = 0;
	m_Info.m_FirstOn = 0;
	m_Info.m_device = 3;
}
// Marks the command as held and times it. Sets the repeat flag each time RepeatDelay seconds have passed.
inline void TCommandState::Pressed(float Elapsed, float RepeatDelay) // FUNCTION: SHH 0x10113d50
{
	m_Info.m_FirstOn = 0;
	if (!m_Info.m_on)
	{
		m_Info.m_Time = 0.0f;
		m_Info.m_FirstOn = 1;
	}
	m_Info.m_on = 1;
	m_Info.m_Time += Elapsed;
	m_Info.m_TimeTillRepeat += Elapsed;
	m_Info.m_repeated = 0;
	if (m_Info.m_TimeTillRepeat >= RepeatDelay)
	{
		m_Info.m_TimeTillRepeat = 0.0f;
		m_Info.m_repeated = 1;
	}
}
// Marks the command as released. The timer restarts on release and then counts the time since.
inline void TCommandState::Released(float Elapsed) // FUNCTION: SHH 0x10113e60
{
	if (m_Info.m_on)
	{
		m_Info.m_Time = 0.0f;
		m_Info.m_TimeTillRepeat = 0.0f;
		m_Info.m_repeated = 0;
		m_Info.m_device = 3;
	}
	m_Info.m_FirstOn = 0;
	m_Info.m_on = 0;
	m_Info.m_value = 0.0f;
	m_Info.m_Time += Elapsed;
}

inline TCommandConfigRecord::TCommandConfigRecord(unsigned char cmd, unsigned char device,
	unsigned char inputObj, unsigned char binding, float minRange, float maxRange, float scalar)
	: m_cmd(cmd), m_device(device), m_inputObj(inputObj), m_binding(binding),
	  m_minRange(minRange), m_maxRange(maxRange), m_scalar(scalar)
{
}
// Starts bound to no device, with a scale of 1.
inline TCommandBinding::TCommandBinding() // FUNCTION: SHH 0x10113960
	: minrange(0.0f), maxrange(0.0f), scaler(1.0f), unk10(0), unk10_1(0)
{
	input.device = 3;
	input.bDevID = 0xFF;
	input.object = 3;
	input.binding = 0;
}
// Returns true if the input value is not practically zero and lies inside the binding's range.
inline bool TCommandBinding::IsValid(float test) const // FUNCTION: SHH 0x10113f30
{
	return test != 0.0f && MAbs(test) > 0.0001f && test >= minrange && test <= maxrange;
}

enum { COMMAND_COUNT = 93 };
// State of a command in one frame of the input history.
struct TCommandFrame
{
	TCommandState m_CommandState;
};
// Current state of a command, its frame-by-frame history and the indices of up to four bindings that drive it.
struct TCommandStateContainer
{
	enum { MAX_BINDINGS = 4 };

	unsigned char m_CommandStateIndex[MAX_BINDINGS];
	TCommandState m_CommandState;
	TCommandFrame m_CommandFrame[MAX_INPUT_FRAMES];
};
// Input of one player: the device in use, the object that receives it, all bindings, command states and locks.
struct TInputStream
{
	bool m_fBufferedTriggerThisFrame;
	bool m_fUnbufferedTriggerThisFrame;
	bool m_fRumbling;
	bool m_CommandLocks[COMMAND_COUNT];
	bool m_buttonIgnore[COMMAND_COUNT];
	unsigned char m_bDevID;
	float m_rLastUnbufferedTriggerTime;
	float m_rLastBufferedTriggerTime;
	INPUT_DEVICE m_device;
	IObject* m_pConsumer;
	TArray<TCommandBinding> m_CommandBinds;
	TCommandStateContainer m_CommandBindsIndex[COMMAND_COUNT];

	struct TStickState
	{
		float m_StickAngle;
		float m_StickSpeed;
		void SetAngleSpeed(float Angle, float Speed);
	};
	TStickState m_StickStateArray[MAX_INPUT_FRAMES];

	TInputStream();
};
// Starts with no device and no receiver, and with every command unlocked and unbound.
inline TInputStream::TInputStream() // FUNCTION: SHH 0x10113a30
	: m_fBufferedTriggerThisFrame(false), m_fUnbufferedTriggerThisFrame(false), m_fRumbling(false),
	  m_bDevID(0xFF), m_rLastUnbufferedTriggerTime(0.0f), m_rLastBufferedTriggerTime(0.0f),
	  m_device(INPUT_DEVICE_COUNT), m_pConsumer(0)
{
	MemSet(m_CommandLocks, 0, sizeof(m_CommandLocks));
	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		m_buttonIgnore[i] = false;
		for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			m_CommandBindsIndex[i].m_CommandStateIndex[j] = 0xFF;
	}
}
// Base of all controller vibration effects: a force with a duration, a fade in and out and a left/right pan.
struct TRumble
{
	friend struct TCommandManager; // PlayRumble binds an effect to its stream and device.
protected:
	INPUT_DEVICE m_device;
	unsigned char m_bDevID;
	unsigned char m_stream; // The PC build stores the input stream in a byte.
	float m_rForce;
	float m_rMag;
	float m_rMotor1;
	float m_rMotor2;
	unsigned int m_ulAttackStep;
	unsigned int m_ulFadeStep;

public:
	float m_rMagnitude;
	float m_rPan;
	unsigned int m_ulDuration;
	unsigned int m_ulSamplePeriod;
	float m_rAttackLevel;
	unsigned int m_ulAttackTime;
	float m_rFadeLevel;
	unsigned int m_ulFadeTime;
	TString m_name;
	bool m_bPaused;

	TRumble();
	float GetForce() { return (m_rForce); }
	unsigned char GetStream() { return m_stream; }
	virtual bool Tick();
	virtual void Init();
	virtual void Play();
	virtual void ApplyEnvelope();
	virtual void ComputeForce() = 0;
};
// Starts without force, duration or fades, and tied to no device or input stream.
inline TRumble::TRumble() // FUNCTION: SHH 0x10114000 // Verify PC member initializers and constructor emission.
	: m_device(INPUT_DEVICE_COUNT), m_stream(INPUT_STREAM_COUNT),
	  m_rForce(0.0f), m_rMag(0.0f), m_rMotor1(0.0f), m_rMotor2(0.0f),
	  m_ulAttackStep(0), m_ulFadeStep(0), m_rMagnitude(0.0f), m_rPan(0.0f),
	  m_ulDuration(0), m_ulSamplePeriod(1), m_rAttackLevel(0.0f), m_ulAttackTime(0),
	  m_rFadeLevel(0.0f), m_ulFadeTime(0), m_bPaused(false)
{
}
// Vibration of constant strength, shaped only by its fade in and fade out.
struct TRumbleConstant : public TRumble
{
	virtual void ComputeForce();
};
// Vibration whose strength moves in even steps from a start value to an end value.
struct TRumbleRamp : public TRumble
{
protected:
	float m_rForceStep;
	unsigned int m_ulSampleTick;

public:
	float m_rStart;
	float m_rEnd;

	TRumbleRamp() : m_rForceStep(0.0f), m_ulSampleTick(0), m_rStart(0.0f), m_rEnd(0.0f) {}
	virtual void Init();
	virtual void ComputeForce();
};
// Plays back a recorded vibration, optionally looped, that weakens with the player's distance from its source.
struct TRumbleRecorded : public TRumble
{
	TRumbleRecorded(const char* pName, int index, float time, float fadeUpTime, float fadeDownTime,
		bool bLoop, int rumbleSource, float range);
	virtual bool Tick();
	virtual void ComputeForce();
	virtual void Play();

private:
	int m_index;
	float m_readRight;
	float m_readLeft;
	float m_timeElapsed;
	float m_timeToPlay;
	float m_fadeUpTime;
	float m_fadeDownTime;
	int m_rumbleSource;
	bool m_bLoop;
	float m_range;
};
// Base of the vibrations that repeat a waveform; keeps track of the phase within the period.
struct TRumblePeriodic : public TRumble
{
protected:
	float m_rForceStep;
	float m_rAngle;
	unsigned int m_ulPeriodStep;

public:
	unsigned int m_ulPeriod;

	TRumblePeriodic() : m_rForceStep(0.0f), m_rAngle(0.0f), m_ulPeriodStep(0), m_ulPeriod(0) {}
	virtual void Init();
	virtual bool Tick();
};
// Vibration that is at full strength for the first half of each period and off for the second.
struct TRumbleSquare : public TRumblePeriodic
{
	virtual void ComputeForce();
};
// Vibration that falls evenly from full strength to zero and rises again within each period.
struct TRumbleTriangle : public TRumblePeriodic
{
	virtual void ComputeForce();
};
// Vibration that climbs from zero to full strength in each period and then drops back.
struct TRumbleSawToothUp : public TRumblePeriodic
{
	virtual void ComputeForce();
};
// Vibration that starts each period at full strength and fades to zero.
struct TRumbleSawToothDown : public TRumblePeriodic
{
	virtual void ComputeForce();
};
// Vibration that swings around half strength within each period; straight lines stand in for the sine curve.
struct TRumbleSine : public TRumblePeriodic
{
	virtual void ComputeForce();
};
// Turns device input into game commands for up to four players, and plays controller vibration.
struct TCommandManager : public IObject
{
	INSTANCE_DECLARE(TCommandManager, IObject, false) // commandmanager.h:443
private:
	bool m_lastRumbleState; /* +0x220 */
	unsigned int m_ulFrame; /* +0x224 */
	TInputStream* m_InputStream[4]; /* +0x228 */
	TArray<TRumble *> m_dEffects; /* +0x238 */
	TInputFrame* m_rgFrames; /* +0x258 */
	float m_rRepeatDelay; /* +0x25C */
	float m_rRepeatRate; /* +0x260 */
	float m_lastGameSpeed; /* +0x264 */
	TCommandState m_BlankCommandState; /* +0x268 */
	float m_TicksElapsed[60]; /* +0x278 */
	enum
	{
		MaxDeviceUIDs = 5,
		MaxConfigs = 10,
	};
protected:
	TArray<TCommandConfigRecord> m_bindConfigs[5][10]; /* +0x368 */
public:
	TCommandManager(); // commandmanager.cpp:70
	virtual ~TCommandManager(); // override, commandmanager.cpp:80
	void Reset(); // commandmanager.cpp:455
	unsigned int TicksNow(float);
	void Update(float elapsed); // commandmanager.cpp:101
	void Tick(float elapsed); // commandmanager.cpp:90
	bool GetActive(unsigned char stream); // commandmanager.cpp:464
	void SetConfigBinding(int deviceUID, int configID, unsigned char cmd, unsigned char device, unsigned char inputObj, unsigned char binding, float minRange, float maxRange, float scalar); // commandmanager.cpp:623
	void ActivateConfig(unsigned char inputStream, int deviceUID, int configID); // commandmanager.cpp:630
	const TCommandState& GetCommandState(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1494
	const TCommandState& GetCommandStateDirect(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1472
	void AddBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler); // commandmanager.cpp:534
	void SetBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler); // commandmanager.cpp:478
	void BindToStream(ICharacter* pPlayer, unsigned char stream); // commandmanager.cpp:1085
	void BindToStream(IObject* pChar, unsigned char stream); // commandmanager.cpp:1119
	bool GetStreamDeviceInfo(unsigned char stream, unsigned char* pDevice, unsigned char* pbDevID); // commandmanager.cpp:2067
	void SetStreamDeviceID(unsigned char stream, unsigned char device, unsigned char bDevID); // commandmanager.cpp:667
	void FlushStream(unsigned char stream, bool fBlock); // commandmanager.cpp:1158
	void FlushCommand(unsigned char stream, unsigned char command, bool fBlock); // commandmanager.cpp:1196
	void LockCommand(unsigned char stream, unsigned char command, bool fLock); // commandmanager.cpp:1215
	void LockInputStream(unsigned char stream, bool fLock, bool fBlock); // commandmanager.cpp:427
	bool IsInputStreamLocked(unsigned char stream); // commandmanager.cpp:413
	void IgnoreCommandUntilRelease(unsigned char stream, unsigned char command, bool ignore); // commandmanager.cpp:955
	void SetRumbleDirect(unsigned char stream, float motor1, float motor2); // commandmanager.cpp:1233
	void TickRumble(); // commandmanager.cpp:1241
	bool PlayRumble(unsigned char stream, TRumble* pRumble); // commandmanager.cpp:1021
	bool StopRumble(unsigned char stream, const char* pName); // commandmanager.cpp:1057
	bool LoopRumble(unsigned char, TRumble*);
	void StopAllRumble(); // commandmanager.cpp:1072
	bool StringToInputDevice(unsigned char* pid, const char* pszBuf); // commandmanager.cpp:2107
	bool StringToCommand(unsigned char* pcmd, const char* pszBuf); // commandmanager.cpp:2130
	bool StringToBindTarget(unsigned char* pbBind, unsigned char* pObject, unsigned char device, const char* pszBuf); // commandmanager.cpp:2153
	const char* InputDeviceToString(unsigned char eDevice); // commandmanager.cpp:2123
	const char* CommandToString(unsigned char cmd); // commandmanager.cpp:2146
	const char* BindTargetToString(unsigned char eObject, unsigned char bBind); // commandmanager.cpp:2207
	const char* GetObjectBindString(unsigned char eObject, unsigned char bBinding); // PC only
	const char* GetPrettyObjectBindString(unsigned char eObject, unsigned char bBinding); // PC only
	bool CommandWasOn(unsigned char stream, unsigned char Command, bool Buffered, unsigned int BackTicks); // commandmanager.cpp:1652
	unsigned int CommandOn(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1517
	bool IsMouseMovingLeft();
	bool IsMouseMovingRight();
	unsigned int CommandOff(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1529
	unsigned int CommandRepeats(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1541
	bool CommandRepeated(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1552
	float CommandAmount(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks); // commandmanager.cpp:1563
	unsigned int CommandTaps(unsigned char stream, unsigned char command, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd); // commandmanager.cpp:1574
	unsigned int CommandTaps(unsigned char stream, unsigned char command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset); // commandmanager.cpp:1985
	void UpdateStickAngle(TInputStream* pStream); // commandmanager.cpp:348
	unsigned int StickTaps(unsigned char stream, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int TickBegin, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset); // commandmanager.cpp:1767
	bool StickTaps(unsigned char stream, int TapAmount, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset); // commandmanager.cpp:1961
	float GetRepeatDelay();
	float GetRepeatRate();
	void SetRepeatDelay(float);
	void SetRepeatRate(float);
	void OffsetPosition(int BackTicks, int FrameOffset, int& NumberOfFrames, int& InputFrame); // commandmanager.cpp:1421
	void GetCommandFrame(unsigned int);
	void UpdateCommands(float elapsed); // commandmanager.cpp:135
	void UpdateBufferedCommands(float elapsed); // commandmanager.cpp:237
	unsigned int GetSector(float rAngle); // commandmanager.cpp:2082
	bool GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, TCommandState* pCommandState, float elapsed); // commandmanager.cpp:687
	TInputStream* GetInputStream(unsigned char stream) { return m_InputStream[stream]; } // commandmanager.h:549
	unsigned int GetInputFrame() const { return m_ulFrame; } // commandmanager.h:550
	void SetSaturationZone(float SaturationZone); // commandmanager.cpp:2512
	static void SetSaturationZone(void* pFloat); // commandmanager.cpp:2540
	void SetDeadZone(float DeadZone); // commandmanager.cpp:2526
	static void SetDeadZone(void* pFloat); // commandmanager.cpp:2551
	const TInputData& GetInputFrameData(unsigned char, int) const;
	void ClearLockedInputStream();
	bool IsAnyMouseButtonDown();
	unsigned char GetMouseButtonDown(unsigned char& bDevID);
	bool IsAnyControllerButtonDown();
	unsigned char GetControllerButtonDown(unsigned char& bDevID);
	bool IsAnyControllerAxisMoving();
	unsigned char GetControllerAxisMoving(unsigned char& bDevID);
	bool IsKeyBoardKeyDown(unsigned char key);
	bool IsAnyKeyboardKeyDown();
	unsigned char GetKeyboardKeyDown(unsigned char& bDevID);
	void ModifyBinding(unsigned char stream, unsigned char command, unsigned char oldDevice, unsigned char newDevice, unsigned char oldDevID, unsigned char newDevID, unsigned char oldObject, unsigned char newObject, unsigned char oldBinding, unsigned char newBinding);
}; // sizeof 0x9B0
struct IToggleCharacterInputDisable : public IEntity
{
	INSTANCE_DECLARE(IToggleCharacterInputDisable, IEntity, true) // commandmanager.h:565
	IToggleCharacterInputDisable(); // commandmanager.cpp:2568
	virtual bool Init(); // override, commandmanager.cpp:2573
	virtual void Trigger(); // override, commandmanager.cpp:2584
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 130, commandmanager.cpp:2633
	virtual void Prop_Serialize(); // override, commandmanager.cpp:2616
	virtual const char* SlayEd_QueryDrawSpriteID(); // vtbl slot 131, commandmanager.cpp:2641
protected:
	void ToggleCharacterInput(); // commandmanager.cpp:2590
private:
	IInstancePtr<IObject> m_pTarget; /* +0x220 */
	bool m_bUsePlayerAsTarget; /* +0x224 */
	bool m_bLockInput; /* +0x225 */
}; // sizeof 0x230

#endif
