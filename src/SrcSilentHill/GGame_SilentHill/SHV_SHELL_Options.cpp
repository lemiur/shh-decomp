#include "SHV_SHELL_Options.h"
#include "SHV_SHELL_GameScript.h"

namespace _UI
{

// PC command values used by the options screen.
enum
{
	COMMAND_HeavyAttack = 4,
	COMMAND_LightAttack = 5,
	COMMAND_Defense = 6,
	COMMAND_Reload = 9,
	COMMAND_Invalid = 93
};













unsigned char ConvertOptionCommandToGameCommand(EOptionsScreenCommandType eType) // FUNCTION: SHH 0x10dab770
{
	switch (eType)
	{
	case OptionsCommand_HeavyAttack: return COMMAND_HeavyAttack;
	case OptionsCommand_Reload: return COMMAND_Reload;
	case OptionsCommand_LightAttack: return COMMAND_LightAttack;
	case OptionsCommand_Defense: return COMMAND_Defense;
	default:
		return COMMAND_Invalid;
	}
}

}
