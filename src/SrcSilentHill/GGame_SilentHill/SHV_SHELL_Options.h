#ifndef SHV_SHELL_OPTIONS_H
#define SHV_SHELL_OPTIONS_H

namespace _UI
{
enum EOptionsScreenCommandType
{
	OptionsCommand_CombatMode,
	OptionsCommand_FireGun,
	OptionsCommand_Flashlight,
	OptionsCommand_WeaponWheel,
	OptionsCommand_HeavyAttack,
	OptionsCommand_Reload,
	OptionsCommand_LightAttack,
	OptionsCommand_Defense,
	OptionsCommand_Count
};

unsigned char ConvertOptionCommandToGameCommand(EOptionsScreenCommandType eType);
}

#endif
