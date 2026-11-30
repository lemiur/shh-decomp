#include "IMapTrigger.h"
#include "../IInstancePtr.hpp"
#include "StdRTTI.h"

struct TRTTI;

// FUNCTION: SHH 0x107616b0 ??1?$IInstancePtr@UIMapTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x10761780 ??$rtti_cast@UIMapTrigger@@@@YAPAUIMapTrigger@@PAUTRTTI@@@Z

template IInstancePtr<IMapTrigger>::~IInstancePtr();
template IMapTrigger* rtti_cast<IMapTrigger>(TRTTI*);
