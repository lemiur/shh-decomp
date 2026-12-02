#ifndef AITOOLS_H
#define AITOOLS_H

struct ICharacter;

struct TAITools
{
	static float GetLastDelta();
	static ICharacter* FastCharacterCast(unsigned int hObject);
};

#endif
