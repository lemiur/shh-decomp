#include "TInstRenderDataPrim.h"








TInstRenderData::TInstRenderData(ERenderFilter nFilter) // FUNCTION: SHH 0x10328710
	: m_nFilter(nFilter), m_bUseOverrideColor(false), m_alwaysDraw(false), m_offset(0.0f, 0.0f, 0.0f), m_allowNonVertical(false), m_pToolData(0)
{}

TInstRenderData::~TInstRenderData() // FUNCTION: SHH 0x103287d0
{
}


// FUNCTION: SHH 0x10328830 ?GetTypeInfo@TInstRenderData@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10328860 ?GetParentTypeInfo@TInstRenderData@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10328890 ?GetTypeName@TInstRenderData@@UAEPBDXZ
// FUNCTION: SHH 0x103288b0 ??_ETInstRenderData@@UAEPAXI@Z
