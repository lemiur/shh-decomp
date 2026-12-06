#ifndef SHV_SCRIPTMESSAGE_H
#define SHV_SCRIPTMESSAGE_H
#include "StdMathVector.h"
#include "StdIDString.hpp"
struct TScriptMessage
{
	int m_MessageId;
	int m_Size;
	TScriptMessage(int MessageId, int Size) : m_MessageId(MessageId), m_Size(Size) {}
	TScriptMessage() : m_MessageId(0), m_Size(0) {}
};

struct TFloatMessage : public TScriptMessage
{
	float m_Value;
	TFloatMessage(int MessageId, float Value) : TScriptMessage(MessageId, sizeof(TFloatMessage)), m_Value(Value) {}
};

struct TDualUlongMessage : public TScriptMessage
{
	unsigned int m_Value1;
	unsigned int m_Value2;
	TDualUlongMessage(int MessageId, unsigned int Value1, unsigned int Value2) : TScriptMessage(MessageId, sizeof(TDualUlongMessage)), m_Value1(Value1), m_Value2(Value2) {}
};

struct TSlongMessage : public TScriptMessage
{
	int m_Value;
	TSlongMessage(int MessageId, int Value) : TScriptMessage(MessageId, sizeof(TSlongMessage)), m_Value(Value) {}
};

enum SCRIPT_MESSAGES
{
	SCRIPT_MESSAGES_LAST = 2,
	SCRIPT_MESSAGE_CHANGE_NAV_CAM_SETTING = 3,
	SCRIPT_MESSAGE_CHANGE_NAV_CAM_RESET_PITCH = 4,
	SCRIPT_MESSAGE_CHANGE_NAV_CAM_CHANGE_POSITION_SMOOTHING = 5,
	SCRIPT_MESSAGE_NAV_CAM_LOCK_TO_ANIM_CAM_POSITION = 6,
	SCRIPT_MESSAGE_SET_COM_CAM_CALCULATE_PLAYER_Z = 7,
	SCRIPT_MESSAGE_CHANGE_PRECISION_CAM_SETTING = 8,
	SCRIPT_MESSAGE_PRECISION_CAM_LOCK_POSITION_AND_ANGLE = 9,
	SCRIPT_MESSAGE_UPDATE_PRECISION_CAM_LOCATION = 10,
	SCRIPT_MESSAGE_SET_PRECISION_CAM_LOCATION = 11,
	SCRIPT_MESSAGE_SET_PERCESION_CAM_ROTATE_PLAYER_TO_FACE_CAMERA = 12,
	SCRIPT_MESSAGE_INVESTIGATION_EVENT_INPUT = 13,
	SCRIPT_MESSAGE_INVESTIGATION_CAMERA_START = 14,
	SCRIPT_MESSAGE_INVESTIGATION_CAMERA_EXIT = 15,
	SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_GRID = 16,
	SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_DIR = 17,
	SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_RT_STICK = 18,
	SCRIPT_MESSAGE_SEPULCHER_CAM_SET_CENTER = 19,
	SCRIPT_MESSAGE_SEPULCHER_CAM_SET_NEAR_OFFSET = 20,
	SCRIPT_MESSAGE_SEPULCHER_CAM_SET_NEAR_DISTANCE = 21,
	SCRIPT_MESSAGE_SEPULCHER_CAM_SET_FAR_DISTANCE = 22,
	SCRIPT_MESSAGE_SEPULCHER_CAM_SET_FAR_OFFSET = 23,
}; // sizeof 0x4

struct TBoolMessage : public TScriptMessage
{
	bool m_Value;
	TBoolMessage(int MessageId, bool Value) : TScriptMessage(MessageId, sizeof(TBoolMessage)), m_Value(Value) {}
};

struct TVectorMessage : public TScriptMessage
{
	TVector m_value;

	TVectorMessage(int messageID, const TVector& value)
		: TScriptMessage(messageID, sizeof(TVectorMessage)), m_value(value)
	{
	}
};

struct TUsePickupMessage : public TScriptMessage
{
	bool m_bSuccessful;
	TUsePickupMessage() : m_bSuccessful(false) {} // shv_scriptmessage.h:290
};

struct TGrabPickupMessage : public TScriptMessage
{
	bool m_bSuccessful;
	bool m_bDelete;
	bool m_bTestOnly;
	TGrabPickupMessage() : m_bSuccessful(false), m_bDelete(false), m_bTestOnly(false) {} // shv_scriptmessage.h:308
};

struct TWallRecoilMessage : public TScriptMessage
{
	TVector m_ContactPoint;
	TVector m_Normal;
	bool m_bReact;
	TWallRecoilMessage(const TVector& contactPoint, const TVector& normal)
	{
		m_ContactPoint = contactPoint;
		m_Normal = normal;
		m_bReact = false;
	}
};

struct TNavCamMessage : public TScriptMessage
{
	TIDString m_SettingsName;
	TNavCamMessage(const TIDString& SettingsName) : TScriptMessage(SCRIPT_MESSAGE_CHANGE_NAV_CAM_SETTING, sizeof(TNavCamMessage)), m_SettingsName(SettingsName) {}
	TNavCamMessage() : TScriptMessage(SCRIPT_MESSAGE_CHANGE_NAV_CAM_SETTING, sizeof(TNavCamMessage)) {}
};

#endif
