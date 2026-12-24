// include: c:\slayer\pc\slayer\stdos
#include "RenderAPI.h"
#include "SHV_SHELL_CostumeScript.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_IAlex.h"

























// Nothing to set up beyond the base script.
_UI::TUICostumeScript::TUICostumeScript(TUISilentHillScriptInterface* pMasterScript) : TUISilentHillScript(pMasterScript) // FUNCTION: SHH 0x10ee2850
{

}
// Nothing to release beyond the members.
_UI::TUICostumeScript::~TUICostumeScript() // FUNCTION: SHH 0x10ee2880
{

}
// Does nothing: the costume script has no data to load.
void _UI::TUICostumeScript::Init() // FUNCTION: SHH 0x10ee28b0
{

}
// Tells the costume screen which costumes are unlocked, or picks Alex's costume. False if it is locked.
bool _UI::TUICostumeScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10ee28c0
{
	if (scriptMessage == TIDStringLiteral("AreCostumesAvailable"))
	{



		for (int i = 0; i < 6; ++i)
		{

			if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData() &&
				Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(i))
				return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("IsYoungUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(0);
	}
	else if (scriptMessage == TIDStringLiteral("IsSheriffUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(1);
	}
	else if (scriptMessage == TIDStringLiteral("IsTruckerUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(2);
	}
	else if (scriptMessage == TIDStringLiteral("IsOrderlyUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(3);
	}
	else if (scriptMessage == TIDStringLiteral("IsOrderUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(4);
	}
	else if (scriptMessage == TIDStringLiteral("IsPyramidUnlocked"))
	{
		return Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(5);
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsClassic"))
	{
		IAlex::m_sCostumeIndex = 0;
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsYoung"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(0))
		{
			IAlex::m_sCostumeIndex = 1;
			return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsSheriff"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(1))
		{
			IAlex::m_sCostumeIndex = 2;
			return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsTrucker"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(2))
		{
			IAlex::m_sCostumeIndex = 3;
			return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsOrderly"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(3))
		{
			IAlex::m_sCostumeIndex = 4;
			return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsOrder"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(4))
		{
			IAlex::m_sCostumeIndex = 5;
			return true;
		}
	}
	else if (scriptMessage == TIDStringLiteral("BeginAsPyramid"))
	{
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsCostumeUnlocked(5))
		{
			IAlex::m_sCostumeIndex = 6;
			return true;
		}
	}


	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee3de0 ??_ETUICostumeScript@_UI@@UAEPAXI@Z
