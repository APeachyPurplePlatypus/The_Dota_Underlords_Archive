#pragma once
// Free functions on the sequences of a model (SDK game/shared/animation.h) with the HSequence handles of Source 2.
// src: public Source SDK 2013 game/shared/animation.cpp for names and forms; RVAs at each line
#include "studio_hdr.h"
#include "tier1/utlsymbol.h"

#define STUDIO_ACTIVITY 0x1000 // SDK name

int LookupActivity(CStudioHdr* pstudiohdr, const char* label);                                  // server.dll:0xba1f10
HSequence LookupSequence(CStudioHdr* pstudiohdr, const char* label);                            // server.dll:0xba20a0
void SetActivityForSequence(CStudioHdr* pstudiohdr, HSequence i);                               // server.dll:0xba28c0
// Finds the next sequence on the way from one to the other through the transition graph.
bool GotoSequence(CStudioHdr* pstudiohdr, HSequence iCurrentSequence, float flCurrentCycle, float flCurrentRate, HSequence iGoalSequence,
                  HSequence& nNextSequence, float& flNextCycle, int& iNextDir);                 // server.dll:0xba13c0
int GetSequenceActivity(CStudioHdr* pstudiohdr, HSequence sequence, int* pweight = nullptr);    // server.dll:0xba11c0
HSequence SelectHeaviestSequence(CStudioHdr* pstudiohdr, int activity);                         // server.dll:0xba2210
HSequence SelectWeightedSequence(CStudioHdr* pstudiohdr, int activity, HSequence curSequence = HSequence(-1)); // server.dll:0xba2330

extern CUtlSymbolTable g_ActivityModifiersTable;                                                // SDK name. server.dll:0x1259d30
CUtlSymbol FindOrAddActivityModifier(const char* pszName);                                      // server.dll:0xba0c20 guess: name
HSequence SelectWeightedSequenceFromModifiers(CStudioHdr* pstudiohdr, int activity, CUtlSymbol* pActivityModifiers,
                                              int iModifierCount);                              // server.dll:0xba2610
