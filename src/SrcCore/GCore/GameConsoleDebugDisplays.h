#ifndef GAMECONSOLEDEBUGDISPLAYS_H
#define GAMECONSOLEDEBUGDISPLAYS_H

struct TCharacterProfile;
struct TProfRecord {
	TCharacterProfile* prof; /* +0x000 */
	float totalTime; /* +0x004 */
	static int Sort(const TProfRecord* p1, const TProfRecord* p2); // gameconsoledebugdisplays.cpp:738
}; // sizeof 0x8

struct TFXHandleRecord {
	TFXHandleRecord(); // gameconsoledebugdisplays.cpp:847
	const char* fxName; /* +0x000 */
	const char* ownerName; /* +0x004 */
	int active; /* +0x008 */
	int inactive; /* +0x00C */
	static int SortTotal(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:854
	static int SortInactive(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:864
	static int SortActive(const TFXHandleRecord* p1, const TFXHandleRecord* p2); // gameconsoledebugdisplays.cpp:872
}; // sizeof 0x10

#endif
