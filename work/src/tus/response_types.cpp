// Destructors of the parsed criteria and rules: the index lists in them.
// src: public Source SDK 2013 responserules/runtime/response_types.cpp
//      server.dll:0xbd98d0, client.dll:0xbf55f0 ~Criteria (80 B; called for each node of the criteria dictionary, 0xbd79f9);
//      server.dll:0xbd9920, client.dll:0xbf5640 ~Rule (130 B; called before a rule of 0x2e bytes is freed, 0xbd96c0).
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include
#include "source2/tier0_memalloc.h"
#include "source2/response_types_internal.h"

Criteria::~Criteria() {}

Rule::~Rule() {}
