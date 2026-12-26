// src: schema CNetworkOriginQuantizedVector, CNetworkVelocityVector (sizeof 0x60) in work/schemas/client.dll.json;
//      str "m_vecX", "m_vecY", "m_vecZ"; imp:vstdlib.dll!FindOrCreateQuantizedFloatEncoder,
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex.
// The two quantized vector classes of the entity headers: their constructors and their schema class ops.
//   client.dll:0x313f10 CNetworkOriginQuantizedVector::CNetworkOriginQuantizedVector, 0x314270 CNetworkVelocityVector::CNetworkVelocityVector (381 B each): the plain vector starts at
//   vec3_origin, the change listener is null, and each component registers its encoder ("m_vecX" / "m_vecY" / "m_vecZ",
//   flags 4; origin: 19 bits over -16384..16384, velocity: 18 bits over -4096..4096) and clamps its initial value.
//   client.dll:0x313da0 CNetworkOriginQuantizedVector, 0x314100 CNetworkVelocityVector (356 B each): schema class ops (ops 1..6, static binding,
//   trivial destructor); op 1 is the implicit copy assignment: the vector component by component, the pointer, and the
//   three quantized components clamped to the destination's encoder range.
#include "source2/networked_quantized_vectors.h"
#include "source2/schemasystem/schema_class_binding.h"

CNetworkOriginQuantizedVector::CNetworkOriginQuantizedVector()
    : m_vecValue(vec3_origin), m_pChangeListener(nullptr), m_vecX("m_vecX", 19, 4, -16384.0f, 16384.0f),
      m_vecY("m_vecY", 19, 4, -16384.0f, 16384.0f), m_vecZ("m_vecZ", 19, 4, -16384.0f, 16384.0f) {}

CNetworkVelocityVector::CNetworkVelocityVector()
    : m_vecValue(vec3_origin), m_pChangeListener(nullptr), m_vecX("m_vecX", 18, 4, -4096.0f, 4096.0f),
      m_vecY("m_vecY", 18, 4, -4096.0f, 4096.0f), m_vecZ("m_vecZ", 18, 4, -4096.0f, 4096.0f) {}

template void* SchemaClassBindingOps<CNetworkOriginQuantizedVector>(int, void*, const void*);
template void* SchemaClassBindingOps<CNetworkVelocityVector>(int, void*, const void*);
