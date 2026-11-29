#ifndef GAMEEXEC_H
#define GAMEEXEC_H

// The shell uses the game's first-map entry point.
struct TGame
{
	bool LoadFirstMap();
};

extern TGame* gGame;

#endif
