#pragma once
// tier0/basetypes.h: the value helpers of the public header that game code uses.
// src: public Source SDK 2013 tier0/basetypes.h (Min / Max templates, const-reference parameters, value result).
//      Shape evidence: CRecruiterTalent::Init server.dll:0x34d8f2..0x34d92d keeps the constant 0 in a register and
//      selects with `cmovns` (Max(0, cost - 1)).

template <class T>
inline T Min(T const& val1, T const& val2)
{
    return val1 < val2 ? val1 : val2;
}

template <class T>
inline T Max(T const& val1, T const& val2)
{
    return val1 > val2 ? val1 : val2;
}
