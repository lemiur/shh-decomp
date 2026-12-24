#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "Slayer\Engine\eShellManager\input\input.h"
#include "CommandManager.h"
#include "InstanceManager.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "bindstrings.h"
#include "StdSimple.h"
#include "CharScriptImplement.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}
#define MAX_BUFFERED_EVENTS MAX_INPUT_FRAMES
#include "IRumbleRecorder.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"

float autoValue1 = 0.0f;
float autoValue2 = 0.0f;

// The PC command assertions use the past-the-end values for the stream, device and command indices.
#define INPUT_STREAM_INVALID INPUT_STREAM_COUNT
#define INPUT_DEVICE_INVALID INPUT_DEVICE_COUNT
#define COMMAND_INVALID COMMAND_COUNT
// include: c:\slayer\PC
// flags: /D RND_EXTERNAL
// Retail's object also holds the constants of these headers' classes.
#include "AIAStarNavMeshFace.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial_LerpMaskNormalMap.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial_LerpMaskSkin.h"
#include "../../Slayer/Engine/eGraphics/ViewportFX/RndVFXHeatHaze.h"
#include "Scene/RndDecalInterface.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "VariableOperationNames.h"





















INSTANCE_IMPLEMENT(TCommandManager, IObject) // FUNCTION: SHH 0x10108970 // FUNCTION: SHH 0x10108980 // FUNCTION: SHH 0x10108990 // FUNCTION: SHH 0x101089a0 // FUNCTION: SHH 0x101089b0






// Starts as a singleton without any input streams. The repeat delay of 500 is compared with a time in seconds,
// so a held command practically never auto-repeats.
TCommandManager::TCommandManager() // FUNCTION: SHH 0x101089f0
	: m_lastRumbleState(false), m_ulFrame(0), m_rgFrames(0), m_rRepeatDelay(500.0f),
	  m_rRepeatRate(125.0f), m_lastGameSpeed(-1.0f)
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	MemSet(m_InputStream, 0, sizeof(m_InputStream));
	for (int i = 0; i < static_cast<int>(sizeof(m_TicksElapsed) / sizeof(m_TicksElapsed[0])); i++)
		m_TicksElapsed[i] = 1.0f;
}
// Deletes the input streams.
TCommandManager::~TCommandManager() // FUNCTION: SHH 0x10108b40 // Verify input-stream destruction before member teardown.
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		delete m_InputStream[i];
		m_InputStream[i] = 0;
	}
}

// Updates the controller rumble, and adds a frame to the command history unless no game time has passed.
void TCommandManager::Tick(float elapsed) // FUNCTION: SHH 0x10108c40
{
	TickRumble();
	if (elapsed > 0.0f)
	{
		UpdateBufferedCommands(elapsed);
	}
}





// Reads this frame's input and updates the state of every command. On stream 1 it also builds the camera axes
// from the separate turn and look commands when those are bound, and scales the camera vector so that diagonal
// movement is not faster than movement along one axis.
void TCommandManager::Update(float elapsed) // FUNCTION: SHH 0x10108c80
{
	unsigned int frames = IEngine()->Input()->GetInput(&m_rgFrames);
	ASSERT(frames != 0);
	UpdateCommands(elapsed);
	if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX) {
		TCommandState& rCamX = const_cast<TCommandState&>(GetCommandState(1, 0x13, false, 0));
		const TCommandState& rCamLeft = GetCommandState(1, 0x59, false, 0);
		const TCommandState& rCamRight = GetCommandState(1, 0x5a, false, 0);
		rCamX.m_Info.m_value = -rCamLeft.m_Info.m_value + rCamRight.m_Info.m_value;
		rCamX.m_Info.m_FirstOn = rCamLeft.m_Info.m_FirstOn | rCamRight.m_Info.m_FirstOn;
		rCamX.m_Info.m_on = rCamLeft.m_Info.m_on | rCamRight.m_Info.m_on;
		rCamX.m_Info.m_device = rCamLeft.m_Info.m_device != INPUT_DEVICE_COUNT ? rCamLeft.m_Info.m_device : rCamRight.m_Info.m_device;
	}
	if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY) {
		TCommandState& yState = const_cast<TCommandState&>(GetCommandState(1, 0x14, false, 0));
		const TCommandState& upState = GetCommandState(1, 0x5b, false, 0);
		const TCommandState& downState = GetCommandState(1, 0x5c, false, 0);
		yState.m_Info.m_value = upState.m_Info.m_value + (-downState.m_Info.m_value);
		yState.m_Info.m_FirstOn = upState.m_Info.m_FirstOn | downState.m_Info.m_FirstOn;
		yState.m_Info.m_on = upState.m_Info.m_on | downState.m_Info.m_on;
		yState.m_Info.m_device = upState.m_Info.m_device != INPUT_DEVICE_COUNT ? upState.m_Info.m_device : downState.m_Info.m_device;
	}
	TCommandState& rCamX = const_cast<TCommandState&>(GetCommandState(1, 0x13, false, 0));
	TCommandState& rY = const_cast<TCommandState&>(GetCommandState(1, 0x14, false, 0));
	if (rCamX.m_Info.m_value != 0.0f || rY.m_Info.m_value != 0.0f) {
		float fScale = MathMax(fabsf(rCamX.m_Info.m_value), fabsf(rY.m_Info.m_value)) / MSqrt(rCamX.m_Info.m_value * rCamX.m_Info.m_value + rY.m_Info.m_value * rY.m_Info.m_value);
		rCamX.m_Info.m_value *= fScale; rY.m_Info.m_value *= fScale;
	}
}
// Updates the current state of every command on every stream from the first of its bindings that is in use.
void TCommandManager::UpdateCommands(float elapsed) // FUNCTION: SHH 0x10109060
{
	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{
		bool bInput = false;
		bool bActive = false;

		if (!m_InputStream[ulStream])
			continue;

		TInputStream* pStream = m_InputStream[ulStream];
		TCommandBinding* pCurBind = pStream->m_CommandBinds.Begin();
		TCommandBinding* pLast = pStream->m_CommandBinds.End();
		for (; pCurBind != pLast; ++pCurBind)
		{
			bool bHit = false;
			TCommandBinding& rBind = *pCurBind;
			TCommandState* pState = &rBind.m_BoundCommandState;
			if (rBind.input.device < INPUT_DEVICE_COUNT && rBind.input.bDevID != 0xFF)
			{
				bHit = GenericTrigger(pStream, rBind, pState, elapsed);
				if (bHit)
				{
					bInput = true;
					if (rBind.input.object != INPUT_OBJECT_AXIS)
						bActive = true;
				}
			}
			rBind.input.bDevID = pStream->m_bDevID;
		}

		if (bInput)
			pStream->m_rLastUnbufferedTriggerTime = TGO::GetTotalElapsedGameTimeWithPause();

		if (bActive)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_fUnbufferedTriggerThisFrame = true;
		}
		else
		{
			pStream->m_fUnbufferedTriggerThisFrame = false;
		}

		for (unsigned int ulCmd = 0; ulCmd < COMMAND_COUNT; ++ulCmd)
		{
			TCommandStateContainer* pCmdCont = &pStream->m_CommandBindsIndex[ulCmd];
			TCommandState* pCmdState = &pCmdCont->m_CommandState;
			for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
			{
				unsigned char bindIndex = pCmdCont->m_CommandStateIndex[i];
				if (bindIndex == 0xFF)
					break;
				TCommandBinding* pBind = &pStream->m_CommandBinds.At(bindIndex);
				TCommandState* pCurState = &pBind->m_BoundCommandState;
				*pCmdState = *pCurState;
				if (pCurState->m_Info.m_device < INPUT_DEVICE_COUNT)
					break;
			}

			if (pStream->m_buttonIgnore[ulCmd] && !pCmdState->m_Info.m_on)
			{
				pStream->m_buttonIgnore[ulCmd] = false;
				FlushCommand(static_cast<unsigned char>(ulStream), static_cast<unsigned char>(ulCmd), true);
			}
		}
	}
}
// Stores this frame's command states and stick direction in the history ring. Skips streams of dead players.
void TCommandManager::UpdateBufferedCommands(float elapsed) // FUNCTION: SHH 0x101092c0
{
	unsigned int ulFrameLast = m_ulFrame;
	m_ulFrame++;
	if (m_ulFrame >= MAX_BUFFERED_EVENTS)
		m_ulFrame = 0;
	m_TicksElapsed[ulFrameLast] = elapsed;

	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{
		if (!m_InputStream[ulStream])
			continue;

		TInputStream* pStream = m_InputStream[ulStream];
		ICharacter* pPlayer = rtti_cast<ICharacter>(pStream->m_pConsumer);
		if (pPlayer && pPlayer->m_health.isDead)
			continue;

		bool fValidNonAxis = false;
		TCommandBinding* index = pStream->m_CommandBinds.Begin();
		TCommandBinding* end = pStream->m_CommandBinds.End();
		for (unsigned int i = 0; index != end; ++index, ++i)
		{
			bool fTriggered = false;
			TCommandBinding& CommandBinding = *index;
			TCommandState& CommandState = CommandBinding.m_BoundCommandStateBuffered;
			if (CommandBinding.input.device < INPUT_DEVICE_COUNT && CommandBinding.input.bDevID != 0xFF)
			{
				fTriggered = GenericTrigger(pStream, CommandBinding, &CommandState, elapsed);
				if (fTriggered && CommandBinding.input.object != INPUT_OBJECT_AXIS)
					fValidNonAxis = true;
			}
		}
		if (fValidNonAxis)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_rLastBufferedTriggerTime = TGO::TimeGetTotalElapsed();
			pStream->m_fBufferedTriggerThisFrame = true;
		}
		else
		{
			pStream->m_fBufferedTriggerThisFrame = false;
		}

		TCommandState* pCamXState = 0;
		TCommandState* pYState = 0;
		for (unsigned int ulCommand = 0; ulCommand < COMMAND_COUNT; ++ulCommand)
		{
			TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[ulCommand];
			TCommandFrame& CommandFrame = CommandMap.m_CommandFrame[m_ulFrame];
			TCommandState& CommandStateBuffered = CommandFrame.m_CommandState;
			if (ulStream == 1 && ulCommand == 0x13 && !pCamXState)
			{
				pCamXState = &CommandStateBuffered;
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX) { CommandStateBuffered.Clear(); continue; }
			}
			if (ulStream == 1 && ulCommand == 0x14 && !pYState)
			{
				pYState = &CommandStateBuffered;
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY) { CommandStateBuffered.Clear(); continue; }
			}
			for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			{
				unsigned char CommandBindIndex = CommandMap.m_CommandStateIndex[j];
				if (CommandBindIndex == 0xFF) break;
				TCommandBinding& CommandBinding = pStream->m_CommandBinds.At(CommandBindIndex);
				TCommandState& BindCommandState = CommandBinding.m_BoundCommandStateBuffered;
				CommandStateBuffered = BindCommandState;
				if (BindCommandState.m_Info.m_device < INPUT_DEVICE_COUNT) break;
			}
			if (ulStream == 1)
			{
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamX)
				{
					if (ulCommand == 0x59 && pCamXState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pCamXState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pCamXState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pCamXState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pCamXState->m_Info.m_value += -CommandStateBuffered.m_Info.m_value;
						}
					} else if (ulCommand == 0x5a && pCamXState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pCamXState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pCamXState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pCamXState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pCamXState->m_Info.m_value += CommandStateBuffered.m_Info.m_value;
						}
					}
				}
				if (IStandard->base.pIF->pStaticParams->totallySweetHack_CamY)
				{
					if (ulCommand == 0x5b && pYState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pYState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pYState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pYState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pYState->m_Info.m_value += CommandStateBuffered.m_Info.m_value;
						}
					} else if (ulCommand == 0x5c && pYState) {
						if (CommandStateBuffered.m_Info.m_device != INPUT_DEVICE_COUNT) {
							pYState->m_Info.m_device = CommandStateBuffered.m_Info.m_device;
							pYState->m_Info.m_FirstOn |= CommandStateBuffered.m_Info.m_FirstOn;
							pYState->m_Info.m_on |= CommandStateBuffered.m_Info.m_on;
							pYState->m_Info.m_value += -CommandStateBuffered.m_Info.m_value;
						}
					}
				}
			}
			if (pStream->m_buttonIgnore[ulCommand] && !CommandStateBuffered.m_Info.m_on)
				pStream->m_buttonIgnore[ulCommand] = false;
		}
		if (ulStream == 1 && pCamXState && pYState)
		{
			if (pCamXState->m_Info.m_value != 0.0f || pYState->m_Info.m_value != 0.0f)
			{
				float fScale = MathMax(fabsf(pCamXState->m_Info.m_value), fabsf(pYState->m_Info.m_value)) / MSqrt(pCamXState->m_Info.m_value * pCamXState->m_Info.m_value + pYState->m_Info.m_value * pYState->m_Info.m_value);
				pCamXState->m_Info.m_value *= fScale; pYState->m_Info.m_value *= fScale;
			}
		}
		UpdateStickAngle(pStream);
	}
}
// Turns the stick input into a world direction with the camera, and stores angle and deflection in the history.
void TCommandManager::UpdateStickAngle(TInputStream* pStream) // FUNCTION: SHH 0x10109aa0
{
	if (!pStream->m_pConsumer)
		return;

	TCommandStateContainer* pUpCont = &pStream->m_CommandBindsIndex[0];
	TCommandState* pUp = &pUpCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pDownCont = &pStream->m_CommandBindsIndex[1];
	TCommandState* pDown = &pDownCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pRightCont = &pStream->m_CommandBindsIndex[3];
	TCommandState* pRight = &pRightCont->m_CommandFrame[m_ulFrame].m_CommandState;
	TCommandStateContainer* pLeftCont = &pStream->m_CommandBindsIndex[2];
	TCommandState* pLeft = &pLeftCont->m_CommandFrame[m_ulFrame].m_CommandState;

	float fX = 0.0f;
	float fY = 0.0f;

	if (pUp->m_Info.m_on)
		fY = pUp->m_Info.m_value;
	else if (pDown->m_Info.m_on)
	{
		if (pLeft->m_Info.m_value > 0.0f)
			fY = -pDown->m_Info.m_value;
		else
			fY = pDown->m_Info.m_value;
	}

	if (pRight->m_Info.m_on)
		fX = pRight->m_Info.m_value;
	else if (pLeft->m_Info.m_on)
	{
		if (pLeft->m_Info.m_value > 0.0f)
			fX = -pLeft->m_Info.m_value;
		else
			fX = pLeft->m_Info.m_value;
	}

	float fAngle = 0.0f;
	float fSpeed = 0.0f;

	if (MAbs(fX) > 0.0f || MAbs(fY) > 0.0f)
	{
		fSpeed = MSqrt(fX * fX + fY * fY);
		TVector vInput(fX, 0.0f, fY);
		const TMatrix4& rCamMtx = TGO::GetCamera()->Mtx_GetWorld();
		TVector vWorld;
		Matrix3Transform(&vWorld, rCamMtx.Get_Matrix3(), &vInput);
		fAngle = MATan(vWorld.x, vWorld.z) * 57.295780181884766f;
	}

	TInputStream::TStickState* pStick = &pStream->m_StickStateArray[m_ulFrame];
	pStick->m_StickAngle = fAngle;
	pStick->m_StickSpeed = fSpeed;
}
// Returns true if the character that uses the stream has its commands locked.
bool TCommandManager::IsInputStreamLocked(unsigned char stream) // FUNCTION: SHH 0x10109e70
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[stream]->m_pConsumer);



	if (pCharacter && pCharacter->pScriptData->lCommandLockCount > 0)
		return true;


	return false;
}
// Adds or removes one command lock on the stream's character. Unlocking can also block all held buttons.
void TCommandManager::LockInputStream(unsigned char stream, bool fLock, bool fFlushDevice) // FUNCTION: SHH 0x10109ec0
{
	if (stream >= 0 && stream < INPUT_STREAM_COUNT && m_InputStream[stream] && m_InputStream[stream]->m_pConsumer)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[stream]->m_pConsumer);
		if (pCharacter)
		{
			if (fLock)
			{
				pCharacter->pScriptData->lCommandLockCount++;
			}
			else if (pCharacter->pScriptData->lCommandLockCount > 0)
			{
				pCharacter->pScriptData->lCommandLockCount--;

				// Optionally ignore buttons held through the lock until they are released.
				if (fFlushDevice)
					IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_COUNT);
			}
		}
	}
}
// Removes every command lock from the characters that use the input streams.
void TCommandManager::ClearLockedInputStream() // FUNCTION: SHH 0x10109fe0
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (!m_InputStream[i])
			continue;

		ICharacter* pCharacter = rtti_cast<ICharacter>(m_InputStream[i]->m_pConsumer);

		if (pCharacter && pCharacter->pScriptData)
			pCharacter->pScriptData->lCommandLockCount = 0;
	}
}
// Detaches the character or object from every input stream. The bindings stay.
void TCommandManager::Reset() // FUNCTION: SHH 0x1010a060 // Verify the stream reset loop.
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i])
			m_InputStream[i]->m_pConsumer = 0;
	}
}
// Returns true if the stream has an input device and that device is enabled.
bool TCommandManager::GetActive(unsigned char stream) // FUNCTION: SHH 0x1010a0b0 // Verify the device guards and enabled query.
{
	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream] ||
		m_InputStream[stream]->m_device >= INPUT_DEVICE_COUNT || m_InputStream[stream]->m_bDevID == 0xFF)
	{
		return false;
	}

	TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID);
	return pDevice && pDevice->IsEnabled();
}
























































































































































































// Adds a key, button or axis to a command, creating the stream if needed. Earlier bindings of the command stay;
// it warns when all 4 slots are taken. On the first stream, the inventory and stalk commands also stay on after
// a short tap.
void TCommandManager::SetBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler) // FUNCTION: SHH 0x1010a190
{
	ASSERT(stream < INPUT_STREAM_INVALID);

	if (stream == INPUT_STREAM_INVALID)
		return;


	if (!m_InputStream[stream])
	{
		Mem_PushCategory("Input", MEMORYGROUP_PROGRAMMING);
		m_InputStream[stream] = new TInputStream();
		Mem_PopCategory("Input");
		ASSERT(m_InputStream[stream]);
	}

	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
	{
		pStream->m_device = device;
		pStream->m_bDevID = bDevID;
	}

	TCommandBinding CommandBind;
	CommandBind.input.device = device;
	CommandBind.input.object = object;
	CommandBind.input.bDevID = bDevID;
	CommandBind.input.binding = bBinding;
	CommandBind.minrange = rMinRange;
	CommandBind.maxrange = rMaxRange;
	CommandBind.scaler = rScaler;

	// COMMAND_INVENTORY and COMMAND_STALK on the first stream.
	if ((command == 11 || command == 7) && stream == INPUT_STREAM_0)
		CommandBind.unk10 = 1;

	pStream->m_CommandBinds.Add(CommandBind);

	bool bSlotFound = false;
	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] == 0xFF)
		{
			bSlotFound = true;
			pBindIndex[i] = pStream->m_CommandBinds.Length() - 1;
			break;
		}
	}

	if (!bSlotFound)
		Warning(WARNING_Scripting, TString("Too many command bindings for command %s, max bindings is %i", CommandToString(command), TCommandStateContainer::MAX_BINDINGS));
}






// Adds a key, button or axis to a command, creating the stream if needed. Unlike SetBinding(), it never makes
// the inventory and stalk commands stay on after a short tap.
void TCommandManager::AddBinding(unsigned char stream, unsigned char command, unsigned char device, unsigned char bDevID, unsigned char object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler) // FUNCTION: SHH 0x1010a4c0
{
	ASSERT(stream < INPUT_STREAM_INVALID);

	if (stream == INPUT_STREAM_INVALID)
		return;

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();
		ASSERT(m_InputStream[stream]);
	}

	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
	{
		pStream->m_device = device;
		pStream->m_bDevID = bDevID;
	}

	TCommandBinding CommandBind;
	CommandBind.input.device = device;
	CommandBind.input.object = object;
	CommandBind.input.bDevID = bDevID;
	CommandBind.input.binding = bBinding;
	CommandBind.minrange = rMinRange;
	CommandBind.maxrange = rMaxRange;
	CommandBind.scaler = rScaler;
	pStream->m_CommandBinds.Add(CommandBind);

	bool bSlotFound = false;
	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] == 0xFF)
		{
			bSlotFound = true;
			pBindIndex[i] = pStream->m_CommandBinds.Length() - 1;
			break;
		}
	}

	if (!bSlotFound)
		Warning(WARNING_Scripting, TString("Too many command bindings for command %s, max bindings is %i", CommandToString(command), TCommandStateContainer::MAX_BINDINGS));
}

// Moves an existing binding to another key, button or axis. Does nothing if the binding number is the same.
void TCommandManager::ModifyBinding(unsigned char stream, unsigned char command, unsigned char oldDevice, unsigned char newDevice, unsigned char oldDevID, unsigned char newDevID, unsigned char oldObject, unsigned char newObject, unsigned char bOldBinding, unsigned char bNewBinding) // FUNCTION: SHH 0x1010a7b0
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	if (stream >= INPUT_STREAM_INVALID)
		return;

	if (!m_InputStream[stream])
		return;

	TInputStream* pStream = m_InputStream[stream];
	if (pStream->m_device >= INPUT_DEVICE_COUNT)
		return;

	if (bNewBinding == bOldBinding)
		return;

	unsigned char* pBindIndex = pStream->m_CommandBindsIndex[command].m_CommandStateIndex;
	bool bSlotFound = false;
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; i++)
	{
		if (pBindIndex[i] != 0xFF)
		{
			bSlotFound = true;
			int bindIndex = pBindIndex[i];
			TCommandBinding& rBinding = pStream->m_CommandBinds.At(bindIndex);
			if (rBinding.input.binding == bOldBinding && rBinding.input.device == oldDevice && rBinding.input.bDevID == oldDevID && rBinding.input.object == oldObject)
			{
				rBinding.input.binding = bNewBinding;
				rBinding.input.device = newDevice;
				rBinding.input.bDevID = newDevID;
				rBinding.input.object = newObject;
				return;
			}
		}
	}
}
















// Adds one binding to a controller layout, identified by device type and layout number. Only ActivateConfig()
// applies a layout to a stream, and nothing calls it.
void TCommandManager::SetConfigBinding(int deviceUID, int configID, unsigned char cmd, unsigned char device, unsigned char inputObj, unsigned char binding, float minRange, float maxRange, float scalar) // FUNCTION: SHH 0x1010a930
{

	ASSERTMSG(deviceUID >= 0 && deviceUID < MaxDeviceUIDs, TErrorString("%d device id's are not supported, only %d", deviceUID, MaxDeviceUIDs)); ASSERTMSG(configID >= 0 && configID < MaxConfigs, TErrorString("%d configurations are not supported, only %d", configID, MaxConfigs));

	m_bindConfigs[deviceUID][configID].Add(TCommandConfigRecord(cmd, device, inputObj, binding, minRange, maxRange, scalar));

}
// Applies a stored layout to a stream. Each command in the layout loses its old bindings and gets the new one.
void TCommandManager::ActivateConfig(unsigned char inputStream, int deviceUID, int configID) // FUNCTION: SHH 0x1010aaa0
{	ASSERTMSG(deviceUID >= 0 && deviceUID < MaxDeviceUIDs, TErrorString("%d device id's are not supported, only %d", deviceUID, MaxDeviceUIDs)); ASSERTMSG(configID >= 0 && configID < MaxConfigs, TErrorString("%d configurations are not supported, only %d", configID, MaxConfigs));
	if (m_bindConfigs[deviceUID][configID].IsEmpty())
	{
		Warning(WARNING_Programming, TString("Could not set control configuration %d : %d because there are no bindings", deviceUID, configID));
		return;
	}

	TInputStream* pStream = m_InputStream[inputStream];
	if (!pStream)
		return;

	const TArray<TCommandConfigRecord>& rConfig = m_bindConfigs[deviceUID][configID];
	for (int i = 0; i < rConfig.Length(); ++i)
	{
		const TCommandConfigRecord& rRecord = rConfig.At(i);
		TCommandBinding cmdBinding;
		cmdBinding.input.device = rRecord.m_device;
		cmdBinding.input.object = rRecord.m_inputObj;
		cmdBinding.input.bDevID = pStream->m_bDevID;
		cmdBinding.input.binding = rRecord.m_binding;
		cmdBinding.minrange = rRecord.m_minRange;
		cmdBinding.maxrange = rRecord.m_maxRange;
		cmdBinding.scaler = rRecord.m_scalar;

		int nBindIdx = pStream->m_CommandBinds.Add(cmdBinding);
		TCommandStateContainer* pState = &pStream->m_CommandBindsIndex[rRecord.m_cmd];
		for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			pState->m_CommandStateIndex[j] = 0xFF;
		pState->m_CommandStateIndex[0] = static_cast<unsigned char>(nBindIdx);
	}
}



// Assigns a device to the stream, and redirects the stream's bindings for that type of device to it.
void TCommandManager::SetStreamDeviceID(unsigned char stream, unsigned char device, unsigned char bDevID) // FUNCTION: SHH 0x1010ade0
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	ASSERT(device < INPUT_DEVICE_INVALID);
	if (!m_InputStream[stream])
		return;
	for (int i = 0; i < m_InputStream[stream]->m_CommandBinds.Length(); i++)
		if (m_InputStream[stream]->m_CommandBinds[i].input.device == device)
			m_InputStream[stream]->m_CommandBinds[i].input.bDevID = bDevID;
	m_InputStream[stream]->m_device = device;
	m_InputStream[stream]->m_bDevID = bDevID;
}
bool TCommandManager::IsAnyMouseButtonDown() // FUNCTION: SHH 0x1010af30
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.ulButtons)
			return true;
	} while (bDevID++ < numDevices);

	return false;
}
// Returns the first mouse button that is down, or 0xFF if none is; without a mouse it returns 0, like button 0.
unsigned char TCommandManager::GetMouseButtonDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010b010
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		for (unsigned char button = 0; button < 4; button++)
		{
			if ((1 << button) & data.MOUSE.ulButtons)
				return button;
		}
	} while (bDevID++ < numDevices);

	return 0xFF;
}
// Returns true if any button is down on any connected controller.
bool TCommandManager::IsAnyControllerButtonDown() // FUNCTION: SHH 0x1010b140
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		for (unsigned char button = 0; button < CONTROLLER_BUTTONS; button++)
		{
			if (data.CONTROLLER.m_rgrButtons[button])
				return true;
		}
	} while (bDevID++ < numDevices);

	return false;
}
static inline bool IsControllerButtonPressed(const TInputData& data, int button) { float value = data.GetControllerButtonValue(button); return MAbs(value) > 0.0001f; }
unsigned char TCommandManager::GetControllerButtonDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010b250
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;

	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		for (unsigned char button = 0; button < CONTROLLER_BUTTONS; button++)
		{
			if (IsControllerButtonPressed(data, button))
				return button;
		}
	} while (bDevID++ < numDevices);

	return 0xFF;
}

// Returns true if any controller axis moved by more than 10 units since the previous input frame.
bool TCommandManager::IsAnyControllerAxisMoving() // FUNCTION: SHH 0x1010b3d0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER].Length() - 1 < bDevID)
			return false;

		const TInputData& prevData = pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		const TInputData& curData = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		if (MAbs(prevData.CONTROLLER.m_rJoyLX - curData.CONTROLLER.m_rJoyLX) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLY - curData.CONTROLLER.m_rJoyLY) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLZ - curData.CONTROLLER.m_rJoyLZ) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRX - curData.CONTROLLER.m_rJoyRX) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRY - curData.CONTROLLER.m_rJoyRY) > 10)
			return true;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRZ - curData.CONTROLLER.m_rJoyRZ) > 10)
			return true;
	} while (bDevID++ < numDevices);

	return false;
}
// Returns the index (0-5) of a controller axis that moved, CONTROLLER_AXES if none, or 0 without a controller.
unsigned char TCommandManager::GetControllerAxisMoving(unsigned char& bDevID) // FUNCTION: SHH 0x1010b6f0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_CONTROLLER);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, bDevID);
		if (!pDevice)
			continue;

		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER].Length() - 1 < bDevID)
			return false;

		const TInputData& prevData = pLastFrame->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		const TInputData& curData = m_rgFrames->m_rgdEvents[INPUT_DEVICE_CONTROLLER][bDevID];
		if (MAbs(prevData.CONTROLLER.m_rJoyLX - curData.CONTROLLER.m_rJoyLX) > 10)
			return 0;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLY - curData.CONTROLLER.m_rJoyLY) > 10)
			return 1;
		else if (MAbs(prevData.CONTROLLER.m_rJoyLZ - curData.CONTROLLER.m_rJoyLZ) > 10)
			return 2;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRX - curData.CONTROLLER.m_rJoyRX) > 10)
			return 3;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRY - curData.CONTROLLER.m_rJoyRY) > 10)
			return 4;
		else if (MAbs(prevData.CONTROLLER.m_rJoyRZ - curData.CONTROLLER.m_rJoyRZ) > 10)
			return 5;
	} while (bDevID++ < numDevices);

	return CONTROLLER_AXES;
}










// Returns true if any mouse is moving left in this input frame.
bool TCommandManager::IsMouseMovingLeft() // FUNCTION: SHH 0x1010ba40
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;

		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_MOUSE].Length() - 1 < bDevID)
			return false;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.lAxisX < 0)
			return true;
	} while (bDevID++ < numDevices);

	return false;
}
// Returns true if any mouse is moving right in this input frame.
bool TCommandManager::IsMouseMovingRight() // FUNCTION: SHH 0x1010bb70
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_MOUSE);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_MOUSE, bDevID);
		if (!pDevice)
			continue;

		TInputFrame* pLastFrame = &IEngine()->Input()->m_previousFrame;
		if (pLastFrame->m_rgdEvents[INPUT_DEVICE_MOUSE].Length() - 1 < bDevID)
			return false;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_MOUSE][bDevID];
		if (data.MOUSE.lAxisX > 0)
			return true;
	} while (bDevID++ < numDevices);

	return false;
}
// Returns true if the given key is down on any keyboard.
bool TCommandManager::IsKeyBoardKeyDown(unsigned char key) // FUNCTION: SHH 0x1010bca0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		if (data.IsKeyDown(key))
			return true;
	} while (bDevID++ < numDevices);

	return false;
}
// Returns true if any key is down on any keyboard.
bool TCommandManager::IsAnyKeyboardKeyDown() // FUNCTION: SHH 0x1010bdc0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	unsigned char bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		for (unsigned char i = 0; i < 32; i++)
		{
			if (data.KEYBOARD.m_rgcKeys[i])
				return true;
		}
	} while (bDevID++ < numDevices);

	return false;
}
// Returns the first key that is down. Never returns if no key is down, so check IsAnyKeyboardKeyDown() first.
unsigned char TCommandManager::GetKeyboardKeyDown(unsigned char& bDevID) // FUNCTION: SHH 0x1010bec0
{
	unsigned char numDevices = IEngine()->Input()->GetPortCount(INPUT_DEVICE_KEYBOARD);
	if (!numDevices)
		return false;
	if (!m_rgFrames)
		return false;

	bDevID = 0;
	do
	{
		TInputDevice* pDevice = IEngine()->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, bDevID);
		if (!pDevice)
			continue;

		const TInputData& data = m_rgFrames->m_rgdEvents[INPUT_DEVICE_KEYBOARD][bDevID];
		// An unsigned char key is always below MAX_NUM_KEYS, so this loop only ends through the return.
		for (unsigned char key = 0; key < MAX_NUM_KEYS; key++)
		{
			if (data.IsKeyDown(key))
				return key;
		}
	} while (bDevID++ < numDevices);

	return 0xFF;
}


























































































// Tests one binding against this frame's input and sets the command state to pressed or released. Returns true
// if the binding is active. A binding for any device is tied to the device that triggered it. After a tap
// shorter than half a second, inventory and stalk on the first stream stay pressed until the button is pressed
// and released again.
bool TCommandManager::GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, TCommandState* pCommandState, float elapsed) // FUNCTION: SHH 0x1010c010
{
	ASSERT(pCommandState);

	if (!m_rgFrames)
		return false;

	pCommandState->m_Info.m_value = 0.0f;

	unsigned char bCount = IEngine()->Input()->GetPortCount(CommandBinding.input.device);
	if (!bCount)
		return false;

	float x;
	float y;
	TRndDeviceManager::GetDisplayResolution(x, y, 0);

	unsigned char bDevID = (CommandBinding.input.bDevID == 0xFE) ? 0 : CommandBinding.input.bDevID;
	do
	{
		if (!IEngine()->Input()->GetDevice(CommandBinding.input.device, bDevID))
			continue;

		const TInputData& ie = m_rgFrames->m_rgdEvents[CommandBinding.input.device][bDevID];

		bool fBindTriggered = false;
		bool triggered = false; // Original dead store on controller buttons 0 and 8.

		switch (CommandBinding.input.device)
		{
		case INPUT_DEVICE_KEYBOARD:
			if (ie.IsKeyDown(CommandBinding.input.binding))
			{
				pCommandState->m_Info.m_value = 1.0f;
				fBindTriggered = true;
			}
			break;

		case INPUT_DEVICE_CONTROLLER:
			switch (CommandBinding.input.object)
			{
			case INPUT_OBJECT_AXIS:
				switch (CommandBinding.input.binding)
				{
				case 0:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyLX);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				case 1:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyLY);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				case 2:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyLZ);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				case 3:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyRX);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				case 4:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyRY);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				case 5:
				{
					float v = TInputData::MapChar(ie.CONTROLLER.m_rJoyRZ);
					if (CommandBinding.IsValid(v))
					{
						pCommandState->m_Info.m_value = v;
						fBindTriggered = true;
					}
					break;
				}
				}
				break;

			case INPUT_OBJECT_BUTTON:
				if (CommandBinding.IsValid(ie.GetControllerButtonValue(CommandBinding.input.binding)))
				{
					pCommandState->m_Info.m_value = ie.GetControllerButtonValue(CommandBinding.input.binding);
					fBindTriggered = true;
					if (CommandBinding.input.binding == 8 || CommandBinding.input.binding == 0)
						triggered = true;
				}
				break;
			}
			break;

		case INPUT_DEVICE_MOUSE:
			switch (CommandBinding.input.object)
			{
			case INPUT_OBJECT_AXIS:
				switch (CommandBinding.input.binding)
				{
				case 0:
					if (ie.MOUSE.lAxisX != 0 || autoValue1 != 0.0)
					{
						if (autoValue1 != 0.0)
							pCommandState->m_Info.m_value = autoValue1;
						else
							pCommandState->m_Info.m_value = static_cast<float>(ie.MOUSE.lAxisX) * (1.0f / x) * IStandard->base.pIF->pDynamicParams->rMouseSpeed;

						if (pCommandState->m_Info.m_value < -1.0)
							pCommandState->m_Info.m_value = -1.0f;
						else if (pCommandState->m_Info.m_value > 1.0)
							pCommandState->m_Info.m_value = 1.0f;

						fBindTriggered = true;
					}
					break;
				case 1:
					if (ie.MOUSE.lAxisY != 0 || autoValue2 != 0.0)
					{
						if (autoValue2 != 0.0)
							pCommandState->m_Info.m_value = autoValue2;
						else
							pCommandState->m_Info.m_value = static_cast<float>(ie.MOUSE.lAxisY) * (1.0f / y) * IStandard->base.pIF->pDynamicParams->rMouseSpeed;

						if (pCommandState->m_Info.m_value < -1.0)
							pCommandState->m_Info.m_value = -1.0f;
						else if (pCommandState->m_Info.m_value > 1.0)
							pCommandState->m_Info.m_value = 1.0f;

						fBindTriggered = true;
					}
					break;
				}
				break;

			case INPUT_OBJECT_BUTTON:
				if ((1 << CommandBinding.input.binding) & ie.MOUSE.ulButtons)
				{
					pCommandState->m_Info.m_value = 1.0f;
					fBindTriggered = true;
				}
				break;
			}
			break;
		}

		if (fBindTriggered)
		{
			if (CommandBinding.unk10 && CommandBinding.unk10_1)
				CommandBinding.unk10_1 = 0;

			pCommandState->Pressed(elapsed, m_rRepeatDelay);
			pCommandState->m_Info.m_device = CommandBinding.input.device;
			pCommandState->m_Info.m_value *= CommandBinding.scaler;

			if (CommandBinding.input.device == INPUT_DEVICE_CONTROLLER && pStream->m_pConsumer == TGO::GetPlayer())
				IStandard->base.pIF->pStaticParams->idxController = bDevID;

			CommandBinding.input.bDevID = bDevID;
			pStream->m_bDevID = bDevID;
			pStream->m_device = CommandBinding.input.device;
			return true;
		}
	} while (CommandBinding.input.bDevID == 0xFE && bDevID++ < bCount);

	if (CommandBinding.unk10)
	{
		if (!CommandBinding.unk10_1 && CommandBinding.m_BoundCommandState.m_Info.m_on && CommandBinding.m_BoundCommandState.m_Info.m_Time < 0.5)
			CommandBinding.unk10_1 = 1;

		if (CommandBinding.unk10_1)
		{
			pCommandState->Pressed(elapsed, m_rRepeatDelay);
			return true;
		}
	}

	pCommandState->Released(elapsed);
	return false;
}






















































































































// Makes a command read as off until its button is released, or cancels that. It also affects every other
// command with the same binding number, except the movement, camera and mouse axes.
void TCommandManager::IgnoreCommandUntilRelease(unsigned char stream, unsigned char command, bool ignore) // FUNCTION: SHH 0x1010c8c0
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	pInputStream->m_buttonIgnore[command] = ignore;

	unsigned char rgBindings[TCommandStateContainer::MAX_BINDINGS];
	int nBindings = 0;

	TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[command];
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		if (pState->m_CommandStateIndex[i] != 0xFF)
		{
			int bindIndex = pState->m_CommandStateIndex[i];
			TCommandBinding* pCur = &pInputStream->m_CommandBinds.At(bindIndex);
			rgBindings[i] = pCur->input.binding;
			++nBindings;
		}
	}

	for (int j = 0; j < nBindings; ++j)
	{
		for (int cmd = 0; cmd < COMMAND_COUNT; ++cmd)
		{
			TCommandStateContainer* pOtherState = &pInputStream->m_CommandBindsIndex[cmd];
			for (int k = 0; k < TCommandStateContainer::MAX_BINDINGS; ++k)
			{
				if (pOtherState->m_CommandStateIndex[k] != 0xFF)
				{
					int bindIndex = pOtherState->m_CommandStateIndex[k];
					TCommandBinding* pCur = &pInputStream->m_CommandBinds.At(bindIndex);
					if (pCur->input.binding == rgBindings[j])
					{
						if (cmd == 0 || cmd == 1 || cmd == 2 || cmd == 3 || cmd == 0x13 || cmd == 0x14 || cmd == 0x4d || cmd == 0x4e)
							;
						else
							pInputStream->m_buttonIgnore[cmd] = ignore;
					}
				}
			}
		}
	}
}









// Starts a rumble effect on the stream's device and takes ownership of it. Returns false, without taking it, if
// rumble is switched off or the stream number is too high.
bool TCommandManager::PlayRumble(unsigned char stream, TRumble* pRumble) // FUNCTION: SHH 0x1010ca90
{
	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale == 0.0f || stream >= INPUT_STREAM_COUNT)
		return false;


	ASSERT(pRumble);

	unsigned char device = m_InputStream[stream]->m_device;
	unsigned char bDevID = m_InputStream[stream]->m_bDevID;

	pRumble->m_stream = stream;
	pRumble->m_device = device;
	pRumble->m_bDevID = bDevID;
	pRumble->Init();

	m_dEffects.Add(pRumble);
	return true;
}
// Deletes every rumble effect with this name, on all streams. Always returns true.
bool TCommandManager::StopRumble(unsigned char stream, const char* pName) // FUNCTION: SHH 0x1010cb80
{
	for (int i = m_dEffects.Length() - 1; i >= 0; --i)
	{
		if (!StrICmp(*m_dEffects[i]->m_name, pName))
		{
			delete m_dEffects[i];
			m_dEffects.Remove(i);
		}
	}

	return true;
}
// Deletes every rumble effect and stops the motors of all streams.
void TCommandManager::StopAllRumble() // FUNCTION: SHH 0x1010cc60
{
	ClearAndDelete(m_dEffects);
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i])
		{
			IEngine()->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);


		}
	}
}



// Makes the character the receiver of an input stream, releasing its previous one. An invalid stream number
// only detaches the character.
void TCommandManager::BindToStream(ICharacter* pPlayer, unsigned char stream) // FUNCTION: SHH 0x1010cd00
{
	if (stream >= INPUT_STREAM_COUNT)
	{
		if (pPlayer->inputId < INPUT_STREAM_COUNT && m_InputStream[pPlayer->inputId])
			m_InputStream[pPlayer->inputId]->m_pConsumer = 0;
		pPlayer->inputId = INPUT_STREAM_COUNT;
		return;
	}

	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pPlayer)
		{
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();

		ASSERT(m_InputStream[stream]);
	}

	m_InputStream[stream]->m_pConsumer = pPlayer;
	pPlayer->inputId = stream;
}



// Makes any object the receiver of an input stream, releasing its previous one. An invalid stream number only
// detaches the object; a null object leaves the stream without a receiver.
void TCommandManager::BindToStream(IObject* pChar, unsigned char stream) // FUNCTION: SHH 0x1010ceb0
{
	if (stream >= INPUT_STREAM_COUNT && pChar)
	{
		if (pChar->m_nInputID < INPUT_STREAM_COUNT && m_InputStream[pChar->m_nInputID])
			m_InputStream[pChar->m_nInputID]->m_pConsumer = 0;
		pChar->m_nInputID = INPUT_STREAM_COUNT;
		return;
	}

	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pChar && m_InputStream[i]->m_pConsumer)
		{
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}

	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream();


		ASSERT(m_InputStream[stream]);
	}

	m_InputStream[stream]->m_pConsumer = pChar;
	if (pChar)
		pChar->m_nInputID = stream;
}



// Clears the state and the history of every command on the stream. With fBlock set, input on all devices is
// also blocked until the buttons are released.
void TCommandManager::FlushStream(unsigned char stream, bool fBlock) // FUNCTION: SHH 0x1010d090
{
	if (stream >= INPUT_STREAM_COUNT)
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	TCommandBinding* it = pInputStream->m_CommandBinds.Begin();
	TCommandBinding* itEnd = pInputStream->m_CommandBinds.End();
	for (; it != itEnd; ++it)
	{
		TCommandBinding* pCur = it;
		pCur->m_BoundCommandState.Clear();
		pCur->m_BoundCommandStateBuffered.Clear();
	}

	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[i];
		TCommandFrame* pFrame = pState->m_CommandFrame;
		pState->m_CommandState.Clear();

		for (int j = 0; j < MAX_INPUT_FRAMES; ++j, ++pFrame)
			pFrame->m_CommandState.Clear();
	}

	if (fBlock)
		IEngine()->Input()->BlockAllDevicesUntilRelease(INPUT_DEVICE_COUNT);
}
// Clears the current state and the history of one command. The fBlock argument is ignored.
void TCommandManager::FlushCommand(unsigned char stream, unsigned char command, bool fBlock) // FUNCTION: SHH 0x1010d1d0
{
	if (stream >= INPUT_STREAM_COUNT)
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	TCommandStateContainer* pState = &pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pFrame = pState->m_CommandFrame;
	pState->m_CommandState.Clear();

	for (int i = 0; i < MAX_INPUT_FRAMES; ++i, ++pFrame)
		pFrame->m_CommandState.Clear();
}
// Sets or clears a command's lock flag. Nothing reads the flag, so the command keeps working.
void TCommandManager::LockCommand(unsigned char stream, unsigned char command, bool fLock) // FUNCTION: SHH 0x1010d260 // Verify bounds and the stream's command lock flag.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
		return;
	if (!m_InputStream[stream])
		return;
	m_InputStream[stream]->m_CommandLocks[command] = fLock;
}
// Sorts rumble effects by force, strongest first.
int SortEffectsByForce(TRumble* const* pOne, TRumble* const* pTwo) // FUNCTION: SHH 0x1010d2b0
{
	if ((*pOne)->GetForce() > (*pTwo)->GetForce())
		return -1;
	if ((*pOne)->GetForce() < (*pTwo)->GetForce())
		return 1;
	return 0;
}
// Sets both motor speeds of the stream's controller directly, unless rumble is switched off.
void TCommandManager::SetRumbleDirect(unsigned char stream, float motor1, float motor2) // FUNCTION: SHH 0x1010d320
{
	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale <= 0.0)
		return;

	IEngine()->pInput->SetMotorSpeed(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID, motor1, motor2);
}



























// Advances the rumble effects, deletes finished ones and plays the strongest one on each stream. Effects that
// are running when the game freezes stay silent until it goes on, but their time runs on. The motors stop when
// nothing is playing, and once when rumble is switched off.
void TCommandManager::TickRumble() // FUNCTION: SHH 0x1010d3d0
{
	bool rumbleState = IStandard->base.pIF->pDynamicParams->rumble;
	if (m_lastRumbleState != rumbleState)
	{
		m_lastRumbleState = rumbleState;
		if (!rumbleState)
		{
			for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
			{
				if (m_InputStream[i])
					IEngine()->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
			return;
		}
	}

	float currentGameSpeed = TGO::IsGameFrozen() ? 0.0f : 1.0f;
	if (currentGameSpeed == 0.0f && m_lastGameSpeed != 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = true;
	}
	else if (currentGameSpeed != 0.0f && m_lastGameSpeed == 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = false;
	}
	m_lastGameSpeed = currentGameSpeed;

	if (m_dEffects.Length() != 0)
	{
		for (int i = 0; i < m_dEffects.Length(); ++i)
		{
			if (!m_dEffects[i]->Tick())
			{
				delete m_dEffects[i];
				m_dEffects.Remove(i--);
				continue;
			}
			m_dEffects[i]->ApplyEnvelope();
			m_dEffects[i]->ComputeForce();


		}
	}

	TArray<TRumble*> dTemp;
	if (!TGO::GetPlayer())
	{
		for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
		{
			if (!m_InputStream[i])
				continue;
			m_InputStream[i]->m_fRumbling = false;
			for (int x = 0; x < m_dEffects.Length(); ++x)
			{
				if (m_dEffects[x]->m_bPaused)
					continue;
				if (m_dEffects[x]->GetStream() == i)
				{
					m_InputStream[i]->m_fRumbling = true;
					dTemp.Add(m_dEffects[x]);
				}
			}
			if (dTemp.Length() != 0)
			{
				dTemp.Sort(SortEffectsByForce);
				dTemp[0]->Play();
			}
			else
			{
				IEngine()->Input()->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
		}
	}
	else
	{
		static int tempHack = 0;
		for (int curStream = 0; curStream < INPUT_STREAM_COUNT; ++curStream)
		{
			int useRumble = 0;
			if (!m_InputStream[curStream])
				continue;
			if (m_dEffects.Length() != 0)
			{
				m_dEffects.Sort(SortEffectsByForce);
				while (useRumble < m_dEffects.Length())
				{
					if (m_dEffects[useRumble]->m_bPaused || m_dEffects[useRumble]->m_bDevID != m_InputStream[curStream]->m_bDevID || m_dEffects[useRumble]->m_device != m_InputStream[curStream]->m_device)
						useRumble++;
					else
						break;
				}
			}
			if (useRumble < m_dEffects.Length())
			{
				m_dEffects[useRumble]->Play();
				ASSERTMSG(m_dEffects[useRumble]->GetStream() >= 0 && m_dEffects[useRumble]->GetStream() < INPUT_STREAM_COUNT, TErrorString("Bad stream!"));
				m_InputStream[m_dEffects[useRumble]->GetStream()]->m_fRumbling = true;
			}
			else
			{
				if (!m_InputStream[curStream] || !m_InputStream[curStream]->m_fRumbling)
					continue;
				if (IEngine()->Input()->SetMotorSpeed(m_InputStream[curStream]->m_device, m_InputStream[curStream]->m_bDevID, 0.0f, 0.0f))
					m_InputStream[curStream]->m_fRumbling = false;
			}
		}
		if (TGO::GetPlayer())
		{
			unsigned char playerInputStream = static_cast<unsigned char>(static_cast<ICharacter*>(TGO::GetPlayer())->inputId);
			if (playerInputStream >= 0 && playerInputStream < INPUT_STREAM_COUNT && m_InputStream[playerInputStream])
			{
				tempHack++;
				if (tempHack > 30)
				{
					tempHack = 0;
					if (!m_InputStream[playerInputStream]->m_fRumbling)
						IEngine()->Input()->SetMotorSpeed(m_InputStream[playerInputStream]->m_device, m_InputStream[playerInputStream]->m_bDevID, 0.0f, 0.0f);
				}
			}
		}
	}
}































// Finds the part of the input history that covers the last BackTicks ticks of 1/60 second. InputFrame receives
// the oldest entry and NumberOfFrames the length. FrameOffset moves the end of that window back, also in 1/60
// second.
void TCommandManager::OffsetPosition(int BackTicks, int FrameOffset, int& NumberOfFrames, int& InputFrame) // FUNCTION: SHH 0x1010de70
{
	ASSERT(( BackTicks < MAX_BUFFERED_EVENTS ) && ( BackTicks >= 0.0f ));

	int InputFrameEnd = m_ulFrame;

	if (FrameOffset != 0)
	{
		float OffsetTime = FrameOffset * (1.0f / 60.0f);

		while (OffsetTime > 0.0f)
		{

			ASSERT(InputFrameEnd < MAX_BUFFERED_EVENTS);
			OffsetTime -= m_TicksElapsed[InputFrameEnd];
			if (--InputFrameEnd < 0)
				InputFrameEnd = MAX_BUFFERED_EVENTS - 1;
		}
	}

	float BackTime = BackTicks * (1.0f / 60.0f);
	InputFrame = InputFrameEnd;

	while (BackTime > 0.0f)
	{

		ASSERT(InputFrame < MAX_BUFFERED_EVENTS);
		BackTime -= m_TicksElapsed[InputFrame];
		InputFrame--;
		if (InputFrame < 0)
			InputFrame = MAX_BUFFERED_EVENTS - 1;
	}

	NumberOfFrames = InputFrameEnd - InputFrame + 1;
	if (NumberOfFrames < 0)
		NumberOfFrames += MAX_BUFFERED_EVENTS;
	if (NumberOfFrames > MAX_BUFFERED_EVENTS - 1)
		NumberOfFrames = MAX_BUFFERED_EVENTS - 1;


	ASSERT(InputFrame < MAX_BUFFERED_EVENTS);
	ASSERT(NumberOfFrames < MAX_BUFFERED_EVENTS);
}






// Returns a command's state even while the command is being ignored. For the buffered state, ulBackTicks counts
// recorded frames back, not units of time.
const TCommandState& TCommandManager::GetCommandStateDirect(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e0b0
{
	ASSERT(( stream < INPUT_STREAM_INVALID ) && ( command < COMMAND_INVALID ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (fBuffered)
	{
		int historyIndex = m_ulFrame - ulBackTicks;
		while (historyIndex < 0)
			historyIndex += MAX_INPUT_FRAMES;
		while (historyIndex >= MAX_INPUT_FRAMES)
			historyIndex -= MAX_INPUT_FRAMES;

		return commandState.m_CommandFrame[historyIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}

// Returns a command's state, or a blank one while it is ignored until release. For the buffered state,
// ulBackTicks is a time in 1/60 second.
const TCommandState& TCommandManager::GetCommandState(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e190
{
	ASSERT(( stream < INPUT_STREAM_INVALID ) && ( command < COMMAND_INVALID ) && m_InputStream[stream] && ( ulBackTicks < MAX_BUFFERED_EVENTS ));

	TInputStream& inputStream = *m_InputStream[stream];
	TCommandStateContainer& commandState = inputStream.m_CommandBindsIndex[command];

	if (inputStream.m_buttonIgnore[command])
		return m_BlankCommandState;

	if (fBuffered)
	{
		int NumberOfFrames;
		int HistoryIndex;
		OffsetPosition(ulBackTicks, 0, NumberOfFrames, HistoryIndex);

		return commandState.m_CommandFrame[HistoryIndex].m_CommandState;
	}
	return commandState.m_CommandState;
}
// Returns 1 if the command is on. Returns 0 if it is off or ignored, or if the arguments are invalid.
unsigned int TCommandManager::CommandOn(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e270 // Verify the query bounds and on-bit return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	if (state.m_Info.m_on)
		return 1;
	return 0;
}
// Returns 1 if the command is off or ignored. Returns 0 if it is on or the arguments are invalid.
unsigned int TCommandManager::CommandOff(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e2e0 // Verify the query bounds and off-bit return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	if (state.m_Info.m_on)
		return 0;
	return 1;
}
// Returns how long the command has been on, or has been off, in units of 1/60 second.
unsigned int TCommandManager::CommandRepeats(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e350 // Verify the tick conversion.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return static_cast<unsigned int>(state.m_Info.m_Time * 60.0);
}
// Returns true in the frame in which a held command auto-repeats, which takes 500 seconds of holding.
bool TCommandManager::CommandRepeated(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e3d0 // Verify the repeat flag return.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return false;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return state.m_Info.m_repeated != 0;
}
// Returns the command's analog value: 1 times the binding's scale for a key, or the scaled axis position.
float TCommandManager::CommandAmount(unsigned char stream, unsigned char command, bool fBuffered, unsigned int ulBackTicks) // FUNCTION: SHH 0x1010e440 // Verify the bounded analog value query.
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0.0f;

	const TCommandState& state = GetCommandState(stream, command, fBuffered, ulBackTicks);
	return state.m_Info.m_value;
}







// Returns the longest run of quick taps of a command within the last ulTickBegin ticks of 1/60 second. A press
// or a pause of ulTapTicks or longer ends a run. The end of the window is always now: ulTickEnd is only
// checked, not used.
unsigned int TCommandManager::CommandTaps(unsigned char stream, unsigned char command, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd) // FUNCTION: SHH 0x1010e4a0
{
	ASSERT(ulTickBegin <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickEnd <= MAX_BUFFERED_EVENTS);
	ASSERT(ulTickBegin >= ulTickEnd);

	TInputStream* pInputStream = m_InputStream[stream];
	if (stream >= INPUT_STREAM_COUNT || !pInputStream)
		return 0;

	float TapTime = static_cast<float>(ulTapTicks) * (1.0f / 60.0f);
	unsigned int ulTaps = 0;
	unsigned int ulHiTaps = 0;
	float ulLastOn = 0.0f;

	int ulTicks;
	int ulTick;
	OffsetPosition(ulTickBegin, 0, ulTicks, ulTick);

	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[ulTick];

	while (ulTicks)
	{
		TCommandState& CommandState = pCommandFrame->m_CommandState;
		if (CommandState.m_Info.m_on)
		{
			if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = CommandState.m_Info.m_Time;
		}
		else
		{
			if (ulLastOn != 0.0f && ulLastOn < TapTime)
				++ulTaps;
			else if (CommandState.m_Info.m_Time >= TapTime)
			{
				if (ulHiTaps < ulTaps)
					ulHiTaps = ulTaps;
				ulTaps = 0;
			}
			ulLastOn = 0.0f;
		}

		++ulTick;
		++pCommandFrame;
		if (ulTick == MAX_BUFFERED_EVENTS)
		{
			ulTick = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[ulTick];
		}
		--ulTicks;
	}

	if (ulHiTaps < ulTaps)
		ulHiTaps = ulTaps;
	return ulHiTaps;
}























// Returns true if the command was newly pressed, now or, when buffered, within the last BackTicks ticks of 1/60
// second. Returns false if it is on but being ignored until release.
bool TCommandManager::CommandWasOn(unsigned char stream, unsigned char Command, bool Buffered, unsigned int BackTicks) // FUNCTION: SHH 0x1010e6e0
{
	if (stream >= INPUT_STREAM_COUNT || Command >= COMMAND_COUNT)
		return false;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return false;

	TCommandStateContainer* pContainer = &pInputStream->m_CommandBindsIndex[Command];
	bool* pButtonIgnore = &pInputStream->m_buttonIgnore[Command];

	if (Buffered)
	{
		int NumberOfFrames;
		int HistoryIndex;
		OffsetPosition(BackTicks, 0, NumberOfFrames, HistoryIndex);

		HistoryIndex = m_ulFrame;
		TCommandFrame* pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
		while (NumberOfFrames > 0)
		{
			ASSERT(( HistoryIndex >= 0 ) && ( HistoryIndex < MAX_BUFFERED_EVENTS ));
			TCommandState* pState = &pCurFrame->m_CommandState;
			if (pState->m_Info.m_on && *pButtonIgnore)
				return false;
			if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
				return true;
			--pCurFrame;
			--HistoryIndex;
			--NumberOfFrames;
			if (HistoryIndex < 0)
			{
				HistoryIndex += MAX_BUFFERED_EVENTS;
				pCurFrame = &pContainer->m_CommandFrame[HistoryIndex];
			}
		}
	}
	else
	{
		TCommandState* pState = &pContainer->m_CommandState;
		if (pState->m_Info.m_on && *pButtonIgnore)
			return false;
		if (pState->m_Info.m_on && pState->m_Info.m_FirstOn)
			return true;
	}
	return false;
}























































// Counts how often the stick was flicked in a direction relative to the way the character faces, in degrees. A
// flick must last between HoldTicks and MaxHoldTicks. A pause of MaxReleaseTicks or longer restarts the count.
// All ticks are 1/60 second.
unsigned int TCommandManager::StickTaps(unsigned char stream, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int TickBegin, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH 0x1010e8b0
{
	ASSERT(TickBegin < MAX_BUFFERED_EVENTS);

	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream])
		return 0;

	TInputStream* pInputStream = m_InputStream[stream];

	ASSERT(pInputStream->m_pConsumer && pInputStream->m_pConsumer->IsTypeOf( GETID( ICharacter ) ));
	ICharacter* pCharacter = static_cast<ICharacter*>(pInputStream->m_pConsumer);

	const TVector& Facing = pCharacter->Mtx_GetWorld().rz;
	float FacingAngle = MATan(Facing.x, Facing.z) * 57.295780181884766f;
	float TapAngle = FacingAngle + Angle;

	if (TapAngle > 360.0f)
		TapAngle -= 360.0f;
	else if (TapAngle < 0.0f)
		TapAngle += 360.0f;

	bool WasOn = false;
	bool FoundOff = CountHeldButtonAtBegin;
	unsigned int NumberOfTaps = 0;

	int NumberOfFrames;
	int InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);

	float TicksStickAngleCorrect = 0.0f;
	float TicksSincePress = 0.0f;
	float RealHoldTicks = HoldTicks * (1.0f / 60.0f);
	float RealMaxHoldTicks = MaxHoldTicks * (1.0f / 60.0f);
	float RealMaxReleaseTicks = MaxReleaseTicks * (1.0f / 60.0f);

	const TInputStream::TStickState* pStickState = &pInputStream->m_StickStateArray[InputFrame];
	const float* pTicksElapsed = &m_TicksElapsed[InputFrame];

	if (CountHeldButtonAtEnd)
		NumberOfFrames--;

	while (NumberOfFrames > 0)
	{
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;

		bool StickCorrect = false;
		if (StickSpeed > 0.9f)
		{
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;

			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;
		}

		if (StickCorrect)
		{
			if (FoundOff)
			{
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks)
					WasOn = true;
				if (TicksStickAngleCorrect > RealMaxHoldTicks)
					WasOn = false;
			}
		}
		else if (StickSpeed < 0.8f)
		{
			TicksStickAngleCorrect = 0.0f;
			if (!FoundOff)
				FoundOff = true;

			if (WasOn)
			{
				TicksSincePress = 0.0f;
				NumberOfTaps++;
				WasOn = false;
			}

			TicksSincePress += *pTicksElapsed;
			if (TicksSincePress >= RealMaxReleaseTicks)
				NumberOfTaps = 0;
		}

		NumberOfFrames--;
		InputFrame++;
		pStickState++;
		pTicksElapsed++;

		if (InputFrame >= MAX_BUFFERED_EVENTS)
		{
			InputFrame = 0;
			pStickState = &pInputStream->m_StickStateArray[InputFrame];
			pTicksElapsed = &m_TicksElapsed[InputFrame];
		}
	}

	if (CountHeldButtonAtEnd)
	{
		const float& StickAngle = pStickState->m_StickAngle;
		const float& StickSpeed = pStickState->m_StickSpeed;

		if (StickSpeed > 0.01f)
		{
			float AngleDiff = MAbs(StickAngle - TapAngle);
			if (AngleDiff > 180.0f)
				AngleDiff = 360.0f - AngleDiff;

			bool StickCorrect = false;
			if (MAbs(AngleDiff) < AngleRange)
				StickCorrect = true;

			if (StickCorrect)
			{
				TicksStickAngleCorrect += *pTicksElapsed;
				if (TicksStickAngleCorrect >= RealHoldTicks && TicksStickAngleCorrect <= RealMaxHoldTicks)
					NumberOfTaps++;
			}
		}
	}

	return NumberOfTaps;
}
// Returns true if the stick was flicked in the given direction exactly TapAmount times.
bool TCommandManager::StickTaps(unsigned char stream, int TapAmount, float Angle, float AngleRange, int HoldTicks, int MaxHoldTicks, int MaxReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH 0x1010ef10 // Verify the count overload and argument order.
{
	return TapAmount == StickTaps(stream, Angle, AngleRange, HoldTicks, MaxHoldTicks, MaxReleaseTicks, BackTicks, CountHeldButtonAtBegin, CountHeldButtonAtEnd, FrameOffset);
}





















































































// Counts the presses of a command within the last TickBegin ticks of 1/60 second. A press counts when it was
// held for at least HoldTicks and then released for at least ReleaseTicks. A button that was already down when
// the window begins is ignored; one still held at the end counts only with CountHeldButton.
unsigned int TCommandManager::CommandTaps(unsigned char stream, unsigned char command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset) // FUNCTION: SHH 0x1010ef60
{
	ASSERT(TickBegin <= MAX_BUFFERED_EVENTS);
	if (stream >= INPUT_STREAM_COUNT || !m_InputStream[stream])
		return 0;

	TCommandState* pComandState = 0;
	bool WasOn = false;
	bool FoundOff = false;
	unsigned int NumberOfTaps = 0;

	float HoldTime = HoldTicks * (1.0f / 60.0f);
	float ReleaseTime = ReleaseTicks * (1.0f / 60.0f);

	int NumberOfFrames;
	int InputFrame;
	OffsetPosition(TickBegin, FrameOffset, NumberOfFrames, InputFrame);

	TInputStream* pInputStream = m_InputStream[stream];
	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];

	if (CountHeldButton)
		--NumberOfFrames;

	while (NumberOfFrames > 0)
	{
		pComandState = &pCommandFrame->m_CommandState;
		if (pComandState->m_Info.m_on)
		{
			if (FoundOff && pComandState->m_Info.m_Time >= HoldTime)
				WasOn = true;
		}
		else
		{
			if (!FoundOff)
				FoundOff = true;
			if (pComandState->m_Info.m_Time >= ReleaseTime && WasOn)
			{
				++NumberOfTaps;
				WasOn = false;
			}
		}
		--NumberOfFrames;
		++InputFrame;
		++pCommandFrame;
		if (InputFrame >= MAX_BUFFERED_EVENTS)
		{
			InputFrame = 0;
			pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];
		}
	}

	if (CountHeldButton && pComandState && pComandState->m_Info.m_on && WasOn)
		++NumberOfTaps;
	return NumberOfTaps;
}











// The eight 45-degree stick sectors GetSector sorts an angle into; sector 0 wraps through zero degrees.
struct TSector
{
	float rAngleMin;
	float rAngleMax;
};

// GLOBAL: SHH 0x118e2ef0
static TSector g_rgSectorTable[8] =
{
	{ 337.5f, 22.5f }, { 22.5f, 67.5f }, { 67.5f, 112.5f }, { 112.5f, 157.5f },
	{ 157.5f, 202.5f }, { 202.5f, 247.5f }, { 247.5f, 292.5f }, { 292.5f, 337.5f },
};
// Reads which device the stream uses. Returns false and leaves the outputs alone if the stream does not exist.
bool TCommandManager::GetStreamDeviceInfo(unsigned char stream, unsigned char* pDevice, unsigned char* pbDevID) // FUNCTION: SHH 0x1010f150
{
	ASSERT(pDevice);
	ASSERT(pbDevID);
	ASSERT(stream < INPUT_STREAM_COUNT);

	if (!m_InputStream[stream])
		return false;

	*pDevice = m_InputStream[stream]->m_device;
	*pbDevID = m_InputStream[stream]->m_bDevID;

	return true;
}
// Returns which of eight 45-degree sectors an angle falls in. Sector 0 is centered on 0 degrees.
unsigned int TCommandManager::GetSector(float rAngle) // FUNCTION: SHH 0x1010f240
{

	if (rAngle > g_rgSectorTable[0].rAngleMin)
		return 0;

	for (int i = 0; i < 8; ++i)
	{
		if (rAngle <= g_rgSectorTable[i].rAngleMax)
			return i;
	}

	// Every angle from 0 to 360 falls in a sector, so only a bad angle gets here.

	ASSERT(0);
	return 0;
}



// Looks up an input device by name, ignoring case. Returns false if the name is unknown.
bool TCommandManager::StringToInputDevice(unsigned char* pid, const char* pszBuf) // FUNCTION: SHH 0x1010f2d0 // Verify the PC string-table search.
{
	int count = GetSizeOfInpuDevicesStringArray() / sizeof(const char*);
	for (int i = 0; i < count; ++i)
	{
		if (StrICmp(pszBuf, GetInpuDevicesStringArray()[i]) == 0)
		{
			*pid = static_cast<unsigned char>(i);
			return true;
		}
	}
	return false;
}
// Returns the device's name, or null if the device number is invalid.
const char* TCommandManager::InputDeviceToString(unsigned char eDevice) // FUNCTION: SHH 0x1010f330 // Verify the PC input-device bound.
{
	if (eDevice < INPUT_DEVICE_COUNT)
		return GetInpuDevicesStringArray()[eDevice];
	return 0;
}
// Looks up a command by name, ignoring case. Returns false if the name is unknown.
bool TCommandManager::StringToCommand(unsigned char* pcmd, const char* pszBuf) // FUNCTION: SHH 0x1010f360 // Verify the PC string-table search.
{
	int count = GetSizeOfInpuCommandsStringArray() / sizeof(const char*);
	for (int i = 0; i < count; ++i)
	{
		if (StrICmp(pszBuf, GetInpuCommandsStringArray()[i]) == 0)
		{
			*pcmd = static_cast<unsigned char>(i);
			return true;
		}
	}
	return false;
}
// Always returns null: no command number can pass the range check, so the name is never looked up.
const char* TCommandManager::CommandToString(unsigned char cmd) // FUNCTION: SHH 0x1010f3c0 // Verify the two retail bounds checks.
{
	// Retail checks both strict bounds against COMMAND_COUNT, so no command enters this branch.
	if (cmd > COMMAND_COUNT && cmd < COMMAND_COUNT)
		return GetInpuCommandsStringArray()[cmd];
	return 0;
}
// Each binding-name table ends in an invalid entry, which an out-of-range binding reads.
const char* TCommandManager::GetObjectBindString(unsigned char eObject, unsigned char bBinding) // FUNCTION: SHH 0x1010f3f0
{
	if (eObject == INPUT_OBJECT_KEY)
	{
		if (bBinding >= 222)
			return GetBindKeysStringArray()[222];
		return GetBindKeysStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_AXIS)
	{
		if (bBinding >= CONTROLLER_AXES)
			return GetBindAxesStringArray()[CONTROLLER_AXES];
		return GetBindAxesStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_BUTTON)
	{
		if (bBinding >= CONTROLLER_BUTTONS)
			return GetBindButtonsStringArray()[CONTROLLER_BUTTONS];
		return GetBindButtonsStringArray()[bBinding];
	}

	return 0;
}
// Returns the display name of a key, axis or button. A number out of range gives the table's "invalid" entry.
const char* TCommandManager::GetPrettyObjectBindString(unsigned char eObject, unsigned char bBinding) // FUNCTION: SHH 0x1010f490
{
	if (eObject == INPUT_OBJECT_KEY)
	{
		if (bBinding >= 222)
			return GetBindPrettyKeysStringArray()[222];
		return GetBindPrettyKeysStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_AXIS)
	{
		if (bBinding >= CONTROLLER_AXES)
			return GetBindPrettyAxesStringArray()[CONTROLLER_AXES];
		return GetBindPrettyAxesStringArray()[bBinding];
	}
	else if (eObject == INPUT_OBJECT_BUTTON)
	{
		if (bBinding >= CONTROLLER_BUTTONS)
			return GetBindPrettyButtonsStringArray()[CONTROLLER_BUTTONS];
		return GetBindPrettyButtonsStringArray()[bBinding];
	}

	return 0;
}
// Finds the key, axis or button with this name on the given type of device. Returns false if there is none.
bool TCommandManager::StringToBindTarget(unsigned char* pbBind, unsigned char* pObject, unsigned char device, const char* pszBuf) // FUNCTION: SHH 0x1010f530
{
	int count;
	switch (device)
	{
	case INPUT_DEVICE_KEYBOARD:
		count = GetSizeOfBindKeysStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (GetBindKeysStringArray()[i] && StrICmp(pszBuf, GetBindKeysStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_KEY;
				return true;
			}
		}
		break;
	case INPUT_DEVICE_MOUSE:
	case INPUT_DEVICE_CONTROLLER:
		count = GetSizeOfBindAxesStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (StrICmp(pszBuf, GetBindAxesStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_AXIS;
				return true;
			}
		}
		count = GetSizeOfBindButtonsStringArray() / sizeof(const char*);
		for (int i = 0; i < count; ++i)
		{
			if (StrICmp(pszBuf, GetBindButtonsStringArray()[i]) == 0)
			{
				*pbBind = static_cast<unsigned char>(i);
				*pObject = INPUT_OBJECT_BUTTON;
				return true;
			}
		}
		break;
	}
	return false;
}
// Returns the config name of a key, axis or button, or null for an invalid axis or button.
const char* TCommandManager::BindTargetToString(unsigned char eObject, unsigned char bBind) // FUNCTION: SHH 0x1010f680 // Verify the switch and per-device bounds.
{
	switch (eObject)
	{
	case INPUT_OBJECT_KEY:
		return GetBindKeysStringArray()[bBind];
	case INPUT_OBJECT_BUTTON:
		if (bBind < CONTROLLER_BUTTONS)
			return GetBindButtonsStringArray()[bBind];
		break;
	case INPUT_OBJECT_AXIS:
		if (bBind < CONTROLLER_AXES)
			return GetBindAxesStringArray()[bBind];
		break;
	}
	return 0;
}
// Starts the effect at its full magnitude. Also passes on rumbleScale, but nothing scales the motors by it.
void TRumble::Init() // FUNCTION: SHH 0x1010f6f0 // Verify the motor-scale setter expansion.
{
	m_rMag = m_rMagnitude;
	m_rForce = m_rMag;
	TEInterface* pInterface = IStandard->base.pIF;
	pInterface->Input()->SetMotorScale(IStandard->base.pIF->pDynamicParams->rumbleScale);
}
// Counts down the remaining duration, one step per tick. Returns false when the effect is over.
bool TRumble::Tick() // FUNCTION: SHH 0x1010f760 // Verify the duration decrement and return paths.
{
	if (!m_ulDuration)
		return false;

	--m_ulDuration;
	if (!m_ulDuration)
		return false;
	return true;
}
// Keeps a steady force: the magnitude after fading.
void TRumbleConstant::ComputeForce() // FUNCTION: SHH 0x1010f7a0 // Verify the force assignment.
{
	m_rForce = m_rMag;
}
// Blends the magnitude from the attack level at the start, and towards the fade level at the end.
void TRumble::ApplyEnvelope() // FUNCTION: SHH 0x1010f7c0 // Verify the attack and fade interpolation.
{


	m_rMag = m_rMagnitude;

	if (m_ulAttackStep < m_ulAttackTime)
	{
		m_rMag += (1.0 - static_cast<float>(m_ulAttackStep) / m_ulAttackTime) * (m_rAttackLevel - m_rMagnitude);
		++m_ulAttackStep;
	}
	else if (m_ulDuration <= m_ulFadeTime && m_ulFadeStep < m_ulFadeTime)
	{
		++m_ulFadeStep;

		m_rMag += (static_cast<float>(m_ulFadeStep) / m_ulFadeTime) * (m_rFadeLevel - m_rMagnitude);
	}
}
// Sends the force to both motors. A positive pan weakens the first motor, a negative one the second.
void TRumble::Play() // FUNCTION: SHH 0x1010f8b0
{
	float rMotor1 = m_rForce;
	float rMotor2 = m_rForce;





	if (m_rPan > 0.0)
		rMotor1 *= 1.0 - m_rPan;
	if (m_rPan < 0.0)
		rMotor2 *= 1.0 + m_rPan;

	IEngine()->Input()->SetMotorSpeed(m_device, m_bDevID, rMotor1, rMotor2);
}







































// Prepares a force that changes evenly from the start value to the end value over the whole duration.
void TRumbleRamp::Init() // FUNCTION: SHH 0x1010f990
{
	ASSERT(m_ulDuration);
	ASSERT(m_ulSamplePeriod);

	TRumble::Init();


	m_rForceStep = (m_rEnd - m_rStart) / (static_cast<float>(m_ulDuration) / m_ulSamplePeriod);
	m_rForce = m_rStart;
}














































































































































// Moves the force one step towards the end value each time a sample period has passed, and stops there.
void TRumbleRamp::ComputeForce() // FUNCTION: SHH 0x1010fa60 // Verify the clamp branches.
{
	++m_ulSampleTick;
	if (m_ulSampleTick >= m_ulSamplePeriod)
	{
		m_rForce += m_rForceStep;


		if (m_rForceStep > 0.0)
		{
			if (m_rForce > m_rEnd)
				m_rForce = m_rEnd;
		}
		else
		{
			if (m_rForce < m_rEnd)
				m_rForce = m_rEnd;
		}

		m_ulSampleTick = 0;
	}
}

TRumbleRecorded::TRumbleRecorded(const char* pName, int index, float time, float fadeUpTime,
	float fadeDownTime, bool bLoop, int rumbleSource, float range) // FUNCTION: SHH 0x1010fb10 // Verify base construction and cleanup.
{
	m_bLoop = bLoop;
	if (bLoop)
		m_timeToPlay = 1.0e38f;
	else
		m_timeToPlay = time;

	m_name = pName;
	m_range = range;
	m_rumbleSource = rumbleSource;
	m_index = index;
	m_readRight = 0.0f;
	m_readLeft = 0.0f;
	m_timeElapsed = 0.0f;
	m_fadeUpTime = fadeUpTime;
	m_fadeDownTime = fadeDownTime;
}
// Does nothing: Tick() already sets the force of a recorded rumble.
void TRumbleRecorded::ComputeForce() // FUNCTION: SHH 0x1010fc10 // Verify the recorded effect's no-op force callback.
{
}
// Sends the recorded left and right motor speeds to the device, and logs them if rumble logging is on.
void TRumbleRecorded::Play() // FUNCTION: SHH 0x1010fc20
{
	IEngine()->Input()->SetMotorSpeed(m_device, m_bDevID, m_readLeft, m_readRight);
	if (IStandard->base.pIF->pDynamicParams->logRumble)
	{
		Log(TString("Rumbling: %.2f, %.2f FadeUp: %.2f FadeDown %.2f TimeElapsed: %.2f TimeToPlay: %.2f",
			m_readLeft, m_readRight, m_fadeUpTime, m_fadeDownTime, m_timeElapsed, m_timeToPlay));
	}
}
// Reads the recorded speeds, scaled by distance and fades (the fade-out is reversed). Returns false at the end.
bool TRumbleRecorded::Tick() // FUNCTION: SHH 0x1010fd90
{
	m_timeElapsed += TTickTime::m_tickTime;
	bool bReturn = static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->Read(m_index, m_timeElapsed, m_timeToPlay, m_readLeft, m_readRight);

	float percent = 1.0f;
	if (m_timeElapsed < m_fadeUpTime)
		percent = m_timeElapsed / m_fadeUpTime;
	if (m_timeElapsed > m_timeToPlay - m_fadeDownTime)
		percent = 1.0f - (m_timeToPlay - m_timeElapsed) / m_fadeDownTime;
	percent = MClamp(percent, 0.0f, 1.0f);

	if (m_rumbleSource != 0 && m_range > 0.0f)
	{
		IObject* pRumbleSource = TGO::GetObject(m_rumbleSource, false);
		if (pRumbleSource && TGO::GetPlayer())
		{
			float playerRange = (TGO::GetPlayer()->Mtx_GetPosition() - pRumbleSource->Mtx_GetPosition()).Length();
			if (playerRange > m_range)
				percent = 0.0f;
			else if (playerRange > m_range * 0.5f)
			{
				float r = m_range - m_range * 0.5f;
				float d = playerRange - m_range * 0.5f;
				float factor = d / r;
				percent *= 1.0f - factor;
			}
			if (IStandard->base.pIF->pDynamicParams->logRumble)
			{
				Log(TString("Percent: %.2f Player Range: %.2f RumbleRange %.2f", percent, playerRange, m_range));
			}
		}
		else
		{
			m_rumbleSource = 0;
		}
	}

	m_readLeft *= percent;
	m_readRight *= percent;
	m_rForce = MathMax(m_readLeft, m_readRight);
	return bReturn;
}














































// Uses the whole duration as one period if no period was set.
void TRumblePeriodic::Init() // FUNCTION: SHH 0x10110350 // Verify the period fallback.
{

	TRumble::Init();
	if (!m_ulPeriod) m_ulPeriod = m_ulDuration;
}
// Counts down the duration and moves on in the wave. Returns false when the effect is over.
bool TRumblePeriodic::Tick() // FUNCTION: SHH 0x10110380 // Verify phase conversion and return paths.
{
	if (TRumble::Tick())
	{
		++m_ulPeriodStep;

		if (m_ulPeriodStep >= m_ulPeriod)
			m_ulPeriodStep = 0;

		m_rAngle = (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * 360.0;

		return true;
	}
	return false;
}
// Switches between full force in the first half of each period and none in the second half.
void TRumbleSquare::ComputeForce() // FUNCTION: SHH 0x10110400 // Verify the half-period comparison.
{
	m_rForce = m_rAngle < 180.0 ? m_rMag : 0.0f;
}
// Lets the force fall evenly from full to zero and rise back to full in each period.
void TRumbleTriangle::ComputeForce() // FUNCTION: SHH 0x10110450
{






	float rHalf = m_rMag / 2.0;
	float rFraction = m_rAngle / 90.0;
	unsigned int lSector = static_cast<unsigned int>(rFraction);
	rFraction -= lSector;

	switch (lSector)
	{
	case 0:
		m_rForce = m_rMag - rFraction * rHalf;
		break;
	case 1:
		m_rForce = rHalf - rFraction * rHalf;
		break;
	case 2:
		m_rForce = rFraction * rHalf;
		break;
	case 3:
		m_rForce = rHalf + rFraction * rHalf;
		break;
	}
}
// Lets the force rise evenly from zero to full in each period, then drop back to zero.
void TRumbleSawToothUp::ComputeForce() // FUNCTION: SHH 0x10110580 // Verify the rising phase expression.
{
	m_rForce = (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * m_rMag;
}
// Lets the force fall evenly from full to zero in each period, then jump back to full.
void TRumbleSawToothDown::ComputeForce() // FUNCTION: SHH 0x101105d0 // Verify the falling phase expression.
{

	m_rForce = m_rMag - (static_cast<float>(m_ulPeriodStep) / m_ulPeriod) * m_rMag;
}
// Swings the force around half its magnitude: up to full, down to zero and back, in straight lines.
void TRumbleSine::ComputeForce() // FUNCTION: SHH 0x10110620
{






	float rHalf = m_rMag / 2.0;
	float rFraction = m_rAngle / 90.0;
	unsigned int lSector = static_cast<unsigned int>(rFraction);
	rFraction -= lSector;

	// The original approximates the wave with four linear segments.
	switch (lSector)
	{
	case 0:
		m_rForce = rHalf + rFraction * rHalf;
		break;
	case 1:
		m_rForce = m_rMag - rFraction * rHalf;
		break;
	case 2:
		m_rForce = rHalf - rFraction * rHalf;
		break;
	case 3:
		m_rForce = rFraction * rHalf;
		break;
	}
}
void TCommandManager::SetSaturationZone(float SaturationZone) // FUNCTION: SHH 0x10110750 // Verify input accessor expansion and the guarded setter.
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_device < INPUT_DEVICE_COUNT && m_InputStream[i]->m_bDevID != 0xFF)
		{
			TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID);
			if (pDevice)
				pDevice->SetSaturationZone(SaturationZone);
		}
	}
}
// Sets the stick dead zone of the device on every input stream.
void TCommandManager::SetDeadZone(float DeadZone) // FUNCTION: SHH 0x10110830 // Verify input accessor expansion and the guarded setter.
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_device < INPUT_DEVICE_COUNT && m_InputStream[i]->m_bDevID != 0xFF)
		{
			TInputDevice* pDevice = IEngine()->Input()->GetDevice(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID);
			if (pDevice)
				pDevice->SetDeadZone(DeadZone);
		}
	}
}
void TCommandManager::SetSaturationZone(void* pFloat) // FUNCTION: SHH 0x10110910
{
	if (!pFloat)
	{
		return;
	}
	float SaturationZone = *static_cast<float*>(pFloat);
	static_cast<TCommandManager*>(GetSingleton())->SetSaturationZone(SaturationZone);
}

// Applies a new value of the console variable "InputDeadZone".
void TCommandManager::SetDeadZone(void* pFloat) // FUNCTION: SHH 0x10110940
{
	if (!pFloat)
	{
		return;
	}
	float DeadZone = *static_cast<float*>(pFloat);
	static_cast<TCommandManager*>(GetSingleton())->SetDeadZone(DeadZone);
}




INSTANCE_IMPLEMENT(IToggleCharacterInputDisable, IEntity) // FUNCTION: SHH 0x10110970 // FUNCTION: SHH 0x10110980 // FUNCTION: SHH 0x10110990 // FUNCTION: SHH 0x101109a0 // FUNCTION: SHH 0x101109b0


// IToggleCharacterInputDisable::IToggleCharacterInputDisable
IToggleCharacterInputDisable::IToggleCharacterInputDisable() // FUNCTION: SHH 0x101109f0
{
	m_bUsePlayerAsTarget = false;
	m_bLockInput = true;
}
bool IToggleCharacterInputDisable::Init() // FUNCTION: SHH 0x10110a40
{
	if (!Parent::Init())
		return false;

	if (m_bUsePlayerAsTarget)
		m_pTarget = TGO::GetPlayer();

	return true;
}
// Locks or unlocks the target character's input each time the entity is triggered.
void IToggleCharacterInputDisable::Trigger() // FUNCTION: SHH 0x10110ac0
{
	Parent::Trigger();
	ToggleCharacterInput();
}
// Locks or unlocks the target character's input, then flips the setting for the next call.
void IToggleCharacterInputDisable::ToggleCharacterInput() // FUNCTION: SHH 0x10110ae0
{
	if (m_pTarget.GetPtr() == 0)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to a valid target.", m_instanceName.ToCharPtr()));
		return;
	}

	ICharacter* pCharacter = static_cast<ICharacter*>(m_pTarget.GetPtr());

	if (!pCharacter)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to an ICharacter.", m_instanceName.ToCharPtr()));
		return;
	}


	unsigned char stream = pCharacter->inputId;
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(stream, m_bLockInput, true);

	if (m_bLockInput)
		m_bLockInput = false;
	else
		m_bLockInput = true;
}
// IToggleCharacterInputDisable::Prop_Serialize
void IToggleCharacterInputDisable::Prop_Serialize() // FUNCTION: SHH 0x10110ce0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddBool("Lock Input", m_bLockInput, 0);
	pProp->SetHelpText("Will the first trigger to this entity lock the character's input.  After the first trigger it will function like an on/off toggle.");

	pProp = GetScriptDef()->Prop_AddInstPtr("Target", m_pTarget, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("The target who's input we're going to toggle. If using the player, ignore this property and set 'Use Player' property to true.");

	pProp = GetScriptDef()->Prop_AddBool("Use Player as Target", m_bUsePlayerAsTarget, 0);
	pProp->SetHelpText("Should the player be the target of this toggle.");

}
// Draws a red link from the entity to its target in the editor.
void IToggleCharacterInputDisable::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10110dc0
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	dList.Add(new TInstRenderDataLink(this, m_pTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));

}
// IToggleCharacterInputDisable::SlayEd_QueryDrawSpriteID
const char* IToggleCharacterInputDisable::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10110f20
{
	return "toggleinput";
}


#include "StdDynArray.hpp"
#include "IInstance.h"
#include "IInstancePtr.hpp"
#include "ICharacter.h"
#include "StdRtti.h"

struct TInstRenderData;
struct TRumble;
struct TRTTI;
struct TTypeInfoPrim;
struct TInputDevice;

// FUNCTION: SHH 0x10114700 ?Add@?$TArray@PAUTInstRenderData@@@@QAEHABQAUTInstRenderData@@@Z
// FUNCTION: SHH 0x10114860 ??1?$IInstancePtr@UIInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10114c70 ??0?$TArray@PAUTRumble@@@@QAE@XZ
// FUNCTION: SHH 0x10114cf0 ??1?$TArray@PAUTRumble@@@@UAE@XZ
// FUNCTION: SHH 0x10114de0 ?OnHeapSwitch@?$TArray@PAUTRumble@@@@UAEXXZ
// FUNCTION: SHH 0x10114e20 ?OnHeapReset@?$TArray@PAUTRumble@@@@UAEXXZ
// FUNCTION: SHH 0x10114ee0 ?Add@?$TArray@PAUTRumble@@@@QAEHABQAUTRumble@@@Z
// FUNCTION: SHH 0x10115040 ?Remove@?$TArray@PAUTRumble@@@@QAE_NH@Z
// FUNCTION: SHH 0x101150b0 ?Sort@?$TArray@PAUTRumble@@@@QAEXP6AHPBQAUTRumble@@0@Z@Z
// FUNCTION: SHH 0x10115510 ??$rtti_cast@UICharacter@@@@YAPAUICharacter@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10115580 ??$ClearAndDelete@U?$TArray@PAUTRumble@@@@@@YAXAAU?$TArray@PAUTRumble@@@@@Z // Verify the nonvirtual TRumble destructor recovered from the retail loop.
// FUNCTION: SHH 0x10115720 ??1?$TArray@UTTypeInfoPrim@@@@UAE@XZ
// FUNCTION: SHH 0x10115830 ?OnHeapSwitch@?$TArray@UTTypeInfoPrim@@@@UAEXXZ
// FUNCTION: SHH 0x10115870 ?OnHeapReset@?$TArray@UTTypeInfoPrim@@@@UAEXXZ
// FUNCTION: SHH 0x10115950 ?Add@?$TArray@UTTypeInfoPrim@@@@QAEHABUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10115b00 ??_E?$TArray@UTTypeInfoPrim@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115b80 ??_G?$TArray@PAUTRumble@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115c00 ??0?$TArray@UTTypeInfoPrim@@@@QAE@XZ
// FUNCTION: SHH 0x10115c80 ?Expand@?$TArray@UTTypeInfoPrim@@@@AAEXH@Z
// FUNCTION: SHH 0x10115d20 ?MoveToNewBuffer@?$TArray@UTTypeInfoPrim@@@@AAEXXZ
// FUNCTION: SHH 0x10115da0 ?Expand@?$TArray@PAUTInstRenderData@@@@AAEXH@Z
// FUNCTION: SHH 0x10115e40 ?MoveToNewBuffer@?$TArray@PAUTInstRenderData@@@@AAEXXZ
// FUNCTION: SHH 0x10115fe0 ?At@?$TArray@PAUTInputDevice@@@@QAEAAPAUTInputDevice@@H@Z
// FUNCTION: SHH 0x10116340 ?Clear@?$TArray@PAUTRumble@@@@QAEXXZ
// FUNCTION: SHH 0x101163c0 ?At@?$TArray@PAUTRumble@@@@QAEAAPAUTRumble@@H@Z
// FUNCTION: SHH 0x101164b0 ?Erase@?$TArray@PAUTRumble@@@@QAEXPAPAUTRumble@@0@Z
// FUNCTION: SHH 0x10116590 ?Sort@?$TArray@PAUTRumble@@@@QAEXHHP6AHPBQAUTRumble@@0@Z@Z
// FUNCTION: SHH 0x101166a0 ?Expand@?$TArray@PAUTRumble@@@@AAEXH@Z
// FUNCTION: SHH 0x10116740 ?MoveToNewBuffer@?$TArray@PAUTRumble@@@@AAEXXZ
// FUNCTION: SHH 0x10116a70 ?SetAllocLength@?$TArray@UTTypeInfoPrim@@@@QAEXH@Z
// FUNCTION: SHH 0x10116bd0 ?Allocate@?$TArray@UTTypeInfoPrim@@@@CAPAUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x10116ce0 ?SetAllocLength@?$TArray@PAUTInstRenderData@@@@QAEXH@Z
// FUNCTION: SHH 0x10116e90 ?Allocate@?$TArray@PAUTInstRenderData@@@@CAPAPAUTInstRenderData@@H@Z
// FUNCTION: SHH 0x10117160 ?SetAllocLength@?$TArray@PAUTRumble@@@@QAEXH@Z
// FUNCTION: SHH 0x10117310 ?Allocate@?$TArray@PAUTRumble@@@@CAPAPAUTRumble@@H@Z
// FUNCTION: SHH 0x10117600 ?Erase@?$TArray@UTTypeInfoPrim@@@@QAEXPAUTTypeInfoPrim@@0@Z
// FUNCTION: SHH 0x101177d0 ?Erase@?$TArray@PAUTInstRenderData@@@@QAEXPAPAUTInstRenderData@@0@Z





































// FUNCTION: SHH 0x10114870 ??0?$TArray@UTCommandBinding@@@@QAE@XZ

// FUNCTION: SHH 0x101148f0 ??1?$TArray@UTCommandBinding@@@@UAE@XZ

// FUNCTION: SHH 0x10114a00 ?OnHeapSwitch@?$TArray@UTCommandBinding@@@@UAEXXZ

// FUNCTION: SHH 0x10114a40 ?OnHeapReset@?$TArray@UTCommandBinding@@@@UAEXXZ

// FUNCTION: SHH 0x10114b20 ?Add@?$TArray@UTCommandBinding@@@@QAEHABUTCommandBinding@@@Z

// FUNCTION: SHH 0x101150e0 ??0?$TArray@UTCommandConfigRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10115160 ??1?$TArray@UTCommandConfigRecord@@@@UAE@XZ

// FUNCTION: SHH 0x10115270 ?OnHeapSwitch@?$TArray@UTCommandConfigRecord@@@@UAEXXZ

// FUNCTION: SHH 0x101152b0 ?OnHeapReset@?$TArray@UTCommandConfigRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10115390 ?Add@?$TArray@UTCommandConfigRecord@@@@QAEHABUTCommandConfigRecord@@@Z

// FUNCTION: SHH 0x10115b40 ??_G?$TArray@UTCommandBinding@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115bc0 ??_G?$TArray@UTCommandConfigRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115ef0 ?At@?$TArray@UTInputData@@@@QAEAAUTInputData@@H@Z // Verify the PC input-record stride and assertion.

// FUNCTION: SHH 0x101160d0 ?At@?$TArray@UTCommandBinding@@@@QAEAAUTCommandBinding@@H@Z

// FUNCTION: SHH 0x101161c0 ?Expand@?$TArray@UTCommandBinding@@@@AAEXH@Z

// FUNCTION: SHH 0x10116260 ?MoveToNewBuffer@?$TArray@UTCommandBinding@@@@AAEXXZ

// FUNCTION: SHH 0x101167f0 ?At@?$TArray@UTCommandConfigRecord@@@@QBEABUTCommandConfigRecord@@H@Z

// FUNCTION: SHH 0x101168e0 ?Expand@?$TArray@UTCommandConfigRecord@@@@AAEXH@Z

// FUNCTION: SHH 0x10116980 ?MoveToNewBuffer@?$TArray@UTCommandConfigRecord@@@@AAEXXZ

// FUNCTION: SHH 0x10116ee0 ?SetAllocLength@?$TArray@UTCommandBinding@@@@QAEXH@Z

// FUNCTION: SHH 0x10117110 ?Allocate@?$TArray@UTCommandBinding@@@@CAPAUTCommandBinding@@H@Z

// FUNCTION: SHH 0x10117360 ?SetAllocLength@?$TArray@UTCommandConfigRecord@@@@QAEXH@Z

// FUNCTION: SHH 0x101175b0 ?Allocate@?$TArray@UTCommandConfigRecord@@@@CAPAUTCommandConfigRecord@@H@Z

// FUNCTION: SHH 0x101178b0 ?Erase@?$TArray@UTCommandBinding@@@@QAEXPAUTCommandBinding@@0@Z

// FUNCTION: SHH 0x101179c0 ?Erase@?$TArray@UTCommandConfigRecord@@@@QAEXPAUTCommandConfigRecord@@0@Z



// FUNCTION: SHH 0x10114130 ??1TRumble@@QAE@XZ // Verify the implicit rumble destructor emitted by the derived effects.

// FUNCTION: SHH 0x101141a0 ?GetTypeInfo@IToggleCharacterInputDisable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101141d0 ?IsTypeOf@IToggleCharacterInputDisable@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101142e0 ?GetParentTypeInfo@IToggleCharacterInputDisable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10114310 ?GetTypeName@IToggleCharacterInputDisable@@UAEPBDXZ
// FUNCTION: SHH 0x10114330 ?IsEditorType@IToggleCharacterInputDisable@@UBE_NXZ
// FUNCTION: SHH 0x10114340 ??_EIToggleCharacterInputDisable@@UAEPAXI@Z
// FUNCTION: SHH 0x10115660 ??$Prop_AddInstPtr@UIObject@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIObject@@@@G@Z
// FUNCTION: SHH 0x10117fe0 ?CreateInstance@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10118160 ?GetTypeInfo@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10118190 ?CreateDefaultInstance@?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10118330 ??_G?$TScriptDefTemplate@UIToggleCharacterInputDisable@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10113580 ?GetTypeInfo@TCommandManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101135b0 ?IsTypeOf@TCommandManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10113850 ?GetParentTypeInfo@TCommandManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10113880 ?GetTypeName@TCommandManager@@UAEPBDXZ
// FUNCTION: SHH 0x101138a0 ?IsEditorType@TCommandManager@@UBE_NXZ
// FUNCTION: SHH 0x101138b0 ??_ETCommandManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10117c40 ?CreateInstance@?$TScriptDefTemplate@UTCommandManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10117dc0 ?GetTypeInfo@?$TScriptDefTemplate@UTCommandManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10117df0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTCommandManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10117f90 ??_E?$TScriptDefTemplate@UTCommandManager@@@@UAEPAXI@Z

// Inherited inline virtuals and helpers owned by CommandManager.obj:


















































// FUNCTION: SHH 0x10113630 ?IsTypeOf@IObject@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101136b0 ?IsTypeOf@IInstance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10113730 ?IsTypeOf@TPropertyHandler@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101137b0 ?IsTypeOf@TDataInterface@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10113bf0 ??0TCommandFrame@@QAE@XZ




// FUNCTION: SHH 0x10114260 ?IsTypeOf@IEntity@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101145c0 ?IsTypeOf@TInstRenderData@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10116c20 ??$UninitializedCopy@PAUTTypeInfoPrim@@PAU1@@opt@@YAXPAUTTypeInfoPrim@@00@Z
// FUNCTION: SHH 0x10117710 ??$Move@PAUTTypeInfoPrim@@PAU1@@opt@@YAXPAUTTypeInfoPrim@@00@Z


// FUNCTION: SHH 0x101146b0 ??_GTInstRenderDataLink@@UAEPAXI@Z
