#ifndef GWATCHSTATE_H
#define GWATCHSTATE_H

#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdColor.h"




















// A debug watch mode that GetDebugWatchInfo answers; its name is not recorded.
#define WATCHMODE_UNK12 12
struct TWatchText {
	TString string; /* +0x000 */
	TColor color; /* +0x004 */
	TWatchText() {} // gwatchstate.h:31
	TWatchText(const TString& source, const TColor& col) { string = source; color = col; } // gwatchstate.h:32
}; // sizeof 0x8

#endif
