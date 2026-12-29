// CUtlVector<panorama::CStyleSymbol>::InsertMultipleBefore.
// src: client.dll:0xb90ba0 (290 B, 6 chunks): called by CDebugPanelStyle::AppendInheritedStyles
//      (client.dll:0xb93693 -> 0xb93779) and ComputedPropertiesHeader builder (0xb8f0ea -> 0xb8f18b).
//      Element type panorama::CStyleSymbol is defined in panorama_style_border.h (default ctor sets m_nId = 0xff).
#include "source2/panorama_style_border.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<panorama::CStyleSymbol>::InsertMultipleBefore(int, int);
