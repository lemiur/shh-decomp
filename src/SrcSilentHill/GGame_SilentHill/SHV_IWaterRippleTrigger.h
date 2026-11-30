#ifndef SHV_IWATERRIPPLETRIGGER_H
#define SHV_IWATERRIPPLETRIGGER_H

#include "StdIDString.hpp"
#include "StdString.h"

struct TScriptDef;
struct TFXHandle;
struct TWaterRippleParticleData {
	TWaterRippleParticleData(); // shv_iwaterrippletrigger.cpp:128
	~TWaterRippleParticleData(); // shv_iwaterrippletrigger.cpp:133
	void PreCache(); // shv_iwaterrippletrigger.cpp:151
	void Init(); // shv_iwaterrippletrigger.cpp:159
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_iwaterrippletrigger.cpp:142
	TFXHandle* m_pFXEvent; /* +0x000 */
	TIDString m_particleEffectName; /* +0x004 */
	TString m_characterName; /* +0x010 */
}; // sizeof 0x14

#endif
