#ifndef GMANIMMESH_H
#define GMANIMMESH_H

struct TAnimFadeOutEntry {
	float m_fadeRate; /* +0x000 */
	float m_fadeWeight; /* +0x004 */
	float m_speedMod; /* +0x008 */
	bool m_looping; /* +0x00C */
	bool m_firstFrame; /* +0x00D */
	bool IsActive(); // gmanimmesh.h:104
	void SetFirstFrame(bool firstFrame); // gmanimmesh.h:106
	bool IsFirstFrame();
}; // sizeof 0x10

#endif
