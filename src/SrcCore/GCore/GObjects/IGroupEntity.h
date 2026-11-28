#ifndef IGROUPENTITY_H
#define IGROUPENTITY_H

#include "IEntity.h"

struct IGroupEntity : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IGroupEntity, IEntity, false) // FUNCTION: SHH 0x107b9fb0 // FUNCTION: SHH 0x107b9fe0 // FUNCTION: SHH 0x107ba010 // FUNCTION: SHH 0x107ba030
	IGroupEntity(); // igroupentity.cpp:6
	virtual ~IGroupEntity(); // override, igroupentity.cpp:10
	virtual void Tick_PreProcess(); // vtbl slot 130, igroupentity.cpp:20
	virtual void Tick_PostProcess(); // vtbl slot 131, igroupentity.cpp:35
	virtual void UpdateLastPosition(); // vtbl slot 132, igroupentity.cpp:14
protected:
	TMatrix4 m_tmLastPosition; /* +0x220 */
	TVector m_vMovement; /* +0x260 */
	TVector m_vMovementNorm; /* +0x270 */
	bool m_bPositionDirty; /* +0x280 */
public:
	TMatrix4& Mtx_GetLastWorld() { return m_tmLastPosition; } // igroupentity.h:25
	TVector& GetMovement() { return m_vMovement; }
	TVector& GetMovementNorm() { return m_vMovementNorm; } // igroupentity.h:27
	bool IsPositionDirty() { return m_bPositionDirty; } // igroupentity.h:28
}; // sizeof 0x290 (X360: 0x280)

#endif
