#ifndef GWATCHSTATE_H
#define GWATCHSTATE_H

#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdColor.h"




















// A debug watch mode that GetDebugWatchInfo answers; its name is not recorded.
#define WATCHMODE_UNK12 12
#define WATCHMODE_UNK0 0
#define WATCHMODE_UNK6 6
#define WATCHMODE_UNK7 7
#define WATCHMODE_UNK9 9
#define WATCHMODE_UNK13 13
struct TWatchText {
	TString string; /* +0x000 */
	TColor color; /* +0x004 */
	TWatchText() {} // gwatchstate.h:31
	TWatchText(const TString& source, const TColor& col) { string = source; color = col; } // gwatchstate.h:32
}; // sizeof 0x8

#endif
