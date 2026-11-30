#ifndef WPNCOMSHOOT_H
#define WPNCOMSHOOT_H

struct TXMLPropertyFormatter;
struct TShootRangeInformation {
	float m_RangeLimit; /* +0x000 */
	float m_AccuracyInRange; /* +0x004 */
	float m_ToHitSpeed; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& f); // wpncomshoot.cpp:612
}; // sizeof 0xC

#endif
