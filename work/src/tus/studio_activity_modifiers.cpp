// src: public Source SDK 2013 (CUtlSymbolTable g_ActivityModifiersTable, one table for the modifiers of all activities)
#include "source2/studio_animation.h"

// server.dll:0xba0c20, client.dll:0xaefd30
CUtlSymbol FindOrAddActivityModifier(const char* pszName) { return g_ActivityModifiersTable.AddString(pszName); }
