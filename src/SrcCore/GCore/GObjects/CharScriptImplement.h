#ifndef CHARSCRIPTIMPLEMENT_H
#define CHARSCRIPTIMPLEMENT_H

struct ICharacter;
struct TIDString;
struct TRegisterCapsule;
struct TCapsuleRef {
	TCapsuleRef(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:47
	TCapsuleRef(ICharacter* pCharacter, const TCapsuleRef& copy); // charscriptimplement.cpp:54
	TCapsuleRef(TRegisterCapsule* pCapsule); // charscriptimplement.cpp:61
	TRegisterCapsule* GetCapsule(); // charscriptimplement.h:85
	int GetCapsuleIndex() const; // charscriptimplement.h:87
private:
	TRegisterCapsule* Find(ICharacter* pCharacter, const TIDString& name); // charscriptimplement.cpp:67
	int m_index; /* +0x000 */
	TRegisterCapsule* m_pCapsule; /* +0x004 */
}; // sizeof 0x8

#endif
