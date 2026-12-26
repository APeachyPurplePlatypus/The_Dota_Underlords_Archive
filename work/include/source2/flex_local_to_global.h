#pragma once
// src: str server.dll:0xe15410 names CUtlMap<const flexsettinghdr_t*, FS_LocalToGlobal_t, unsigned short, CDefLess<...>>
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

struct flexsettinghdr_t;

struct FS_LocalToGlobal_t {
    CUtlVector<int> m_Mapping;

    FS_LocalToGlobal_t() = default;
    // src: guess - snapshot the source array before resizing the local-to-global index map.
    FS_LocalToGlobal_t(const FS_LocalToGlobal_t& other) {
        const int count = other.m_Mapping.Count();
        const int* source = other.m_Mapping.Base();
        m_Mapping.SetCountNonDestructively(count);
        if (source)
            for (int i = 0; i < count; ++i)
                m_Mapping[i] = source[i];
    }
};

using FlexMap = CUtlMap<const flexsettinghdr_t*, FS_LocalToGlobal_t, unsigned short, CDefLess<const flexsettinghdr_t*>>;
