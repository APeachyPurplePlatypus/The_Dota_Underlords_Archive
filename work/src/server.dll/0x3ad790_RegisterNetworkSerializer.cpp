// src: str (`"animTimeSerializer"` @ server.dll:0xe131c0, registration thunk server.dll @ 0x3ad790 [134 B])
// Reconstructed Source 2 network field serializer registration thunk calling
// `INetworkMessages::RegisterFieldSerializer` (vtable +0x48) with 8 serializer callback pointers.

#include <stddef.h>
#include <stdint.h>

typedef void (*FieldSerializerFn_t)();

struct NetworkFieldSerializerDesc_t {
    FieldSerializerFn_t m_pFn0;
    FieldSerializerFn_t m_pFn1;
    FieldSerializerFn_t m_pFn2;
    FieldSerializerFn_t m_pFn3;
    FieldSerializerFn_t m_pFn4;
    FieldSerializerFn_t m_pFn5;
    FieldSerializerFn_t m_pFn6;
    FieldSerializerFn_t m_pFn7;
};

class INetworkSerializerRegistry {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void RegisterFieldSerializer(
        const char* pszName,
        uint32_t nFlags,
        int nVersion,
        int nPriority,
        FieldSerializerFn_t pFn0,
        FieldSerializerFn_t pFn1,
        FieldSerializerFn_t pFn2,
        FieldSerializerFn_t pFn3,
        FieldSerializerFn_t pFn4,
        FieldSerializerFn_t pFn5,
        FieldSerializerFn_t pFn6,
        FieldSerializerFn_t pFn7) = 0; // +0x48
};

extern INetworkSerializerRegistry* g_pNetworkSerializerRegistry;

void SerializerCallback_0();
void SerializerCallback_1();
void SerializerCallback_2();
void SerializerCallback_3();
void SerializerCallback_4();
void SerializerCallback_5();
void SerializerCallback_6();

template <int VERSION, int PRIORITY>
void RegisterAnimTimeSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer(
        "animTimeSerializer",
        nFlags,
        VERSION,
        PRIORITY,
        &SerializerCallback_0,
        &SerializerCallback_1,
        &SerializerCallback_2,
        &SerializerCallback_3,
        &SerializerCallback_4,
        &SerializerCallback_5,
        &SerializerCallback_0,
        &SerializerCallback_6);
}

template void RegisterAnimTimeSerializer<0, 0>(uint32_t);
template void RegisterAnimTimeSerializer<0, 1>(uint32_t);
template void RegisterAnimTimeSerializer<0, 2>(uint32_t);
template void RegisterAnimTimeSerializer<0, 3>(uint32_t);
template void RegisterAnimTimeSerializer<1, 0>(uint32_t);
template void RegisterAnimTimeSerializer<1, 1>(uint32_t);
template void RegisterAnimTimeSerializer<1, 2>(uint32_t);
template void RegisterAnimTimeSerializer<1, 3>(uint32_t);
template void RegisterAnimTimeSerializer<2, 0>(uint32_t);
template void RegisterAnimTimeSerializer<2, 1>(uint32_t);
template void RegisterAnimTimeSerializer<2, 2>(uint32_t);
template void RegisterAnimTimeSerializer<2, 3>(uint32_t);
template void RegisterAnimTimeSerializer<3, 0>(uint32_t);
template void RegisterAnimTimeSerializer<3, 1>(uint32_t);
template void RegisterAnimTimeSerializer<3, 2>(uint32_t);
template void RegisterAnimTimeSerializer<3, 3>(uint32_t);
template void RegisterAnimTimeSerializer<4, 0>(uint32_t);
template void RegisterAnimTimeSerializer<4, 1>(uint32_t);
template void RegisterAnimTimeSerializer<4, 2>(uint32_t);
template void RegisterAnimTimeSerializer<4, 3>(uint32_t);
