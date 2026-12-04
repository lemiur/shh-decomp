#ifndef DIALOGUEINPUT_H
#define DIALOGUEINPUT_H

#include "StdMathVector.h"

struct ICharacter;

struct TTalker
{
	TTalker();
	TTalker(ICharacter* p, ICharacter* player); // dialogueinput.cpp:75
	static bool Valid(ICharacter* p, ICharacter* player); // dialogueinput.cpp:98
	ICharacter* m_pCharacter; /* +0x000 */
	float m_distance; /* +0x004 */
	TVector m_offset; /* +0x010 */ // check alignment
	TVector m_offsetNormal; /* +0x020 */ // check alignment
	float m_facingAngle; /* +0x030 */
	float m_playerFacingAngle; /* +0x034 */
	float m_score; /* +0x038 */
}; // sizeof 0x40

extern float gOldVelLen;
extern float gNewVelLen;
extern ICharacter* gPlayer;
#endif
