#pragma once
// src: RTTI CUtlPair<EDACLobbyTeam, EDACLobbyTeam> in server.dll; the member names are those of the public SDK, tier1/utlpair.h

template <class T1, class T2>
class CUtlPair {
public:
    CUtlPair() = default;
    CUtlPair(const T1& a, const T2& b) : first(a), second(b) {}

    bool operator==(const CUtlPair<T1, T2>& rhs) const { return first == rhs.first && second == rhs.second; }

    T1 first;
    T2 second;
};
