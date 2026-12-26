// FUN_3e4900 family: script-binding thunks, validate argument count and forward to the bound function
#include <cstdint>
struct ScriptValue {
    union {
        uint8_t m_u8; uint16_t m_u16; uint32_t m_u32; int32_t m_i32;
        uint64_t m_u64; float m_f32; double m_f64; void* m_ptr;
    };
    uint64_t m_nPad;
};
bool Invoke_none(void (*fn)(void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 0 && pReturn == 0 && pThis) { fn(pThis); return true; }
    return false;
}
bool Invoke_uint8_t(void (*fn)(void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t(void (*fn)(void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t(void (*fn)(void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32); return true; }
    return false;
}
bool Invoke_int32_t(void (*fn)(void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t(void (*fn)(void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64); return true; }
    return false;
}
bool Invoke_float(void (*fn)(void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32); return true; }
    return false;
}
bool Invoke_double(void (*fn)(void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64); return true; }
    return false;
}
bool Invoke_p(void (*fn)(void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t(void (*fn)(void*, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t(void (*fn)(void*, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t(void (*fn)(void*, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t(void (*fn)(void*, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t(void (*fn)(void*, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_float(void (*fn)(void*, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_double(void (*fn)(void*, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_p(void (*fn)(void*, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t(void (*fn)(void*, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t(void (*fn)(void*, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t(void (*fn)(void*, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t(void (*fn)(void*, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t(void (*fn)(void*, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_float(void (*fn)(void*, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_double(void (*fn)(void*, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_p(void (*fn)(void*, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t(void (*fn)(void*, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t(void (*fn)(void*, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t(void (*fn)(void*, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t(void (*fn)(void*, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t(void (*fn)(void*, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_float(void (*fn)(void*, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_double(void (*fn)(void*, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_p(void (*fn)(void*, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t(void (*fn)(void*, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t(void (*fn)(void*, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t(void (*fn)(void*, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_int32_t(void (*fn)(void*, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t(void (*fn)(void*, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_float(void (*fn)(void*, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_double(void (*fn)(void*, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_p(void (*fn)(void*, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t(void (*fn)(void*, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t(void (*fn)(void*, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t(void (*fn)(void*, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t(void (*fn)(void*, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t(void (*fn)(void*, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_float(void (*fn)(void*, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_double(void (*fn)(void*, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_p(void (*fn)(void*, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_float_uint8_t(void (*fn)(void*, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8); return true; }
    return false;
}
bool Invoke_float_uint16_t(void (*fn)(void*, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16); return true; }
    return false;
}
bool Invoke_float_uint32_t(void (*fn)(void*, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32); return true; }
    return false;
}
bool Invoke_float_int32_t(void (*fn)(void*, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32); return true; }
    return false;
}
bool Invoke_float_uint64_t(void (*fn)(void*, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64); return true; }
    return false;
}
bool Invoke_float_float(void (*fn)(void*, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32); return true; }
    return false;
}
bool Invoke_float_double(void (*fn)(void*, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64); return true; }
    return false;
}
bool Invoke_float_p(void (*fn)(void*, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_double_uint8_t(void (*fn)(void*, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8); return true; }
    return false;
}
bool Invoke_double_uint16_t(void (*fn)(void*, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16); return true; }
    return false;
}
bool Invoke_double_uint32_t(void (*fn)(void*, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32); return true; }
    return false;
}
bool Invoke_double_int32_t(void (*fn)(void*, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32); return true; }
    return false;
}
bool Invoke_double_uint64_t(void (*fn)(void*, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64); return true; }
    return false;
}
bool Invoke_double_float(void (*fn)(void*, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32); return true; }
    return false;
}
bool Invoke_double_double(void (*fn)(void*, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64); return true; }
    return false;
}
bool Invoke_double_p(void (*fn)(void*, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_p_uint8_t(void (*fn)(void*, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8); return true; }
    return false;
}
bool Invoke_p_uint16_t(void (*fn)(void*, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16); return true; }
    return false;
}
bool Invoke_p_uint32_t(void (*fn)(void*, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32); return true; }
    return false;
}
bool Invoke_p_int32_t(void (*fn)(void*, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32); return true; }
    return false;
}
bool Invoke_p_uint64_t(void (*fn)(void*, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64); return true; }
    return false;
}
bool Invoke_p_float(void (*fn)(void*, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32); return true; }
    return false;
}
bool Invoke_p_double(void (*fn)(void*, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64); return true; }
    return false;
}
bool Invoke_p_p(void (*fn)(void*, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_uint8_t(void (*fn)(void*, uint8_t, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_uint16_t(void (*fn)(void*, uint8_t, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_uint32_t(void (*fn)(void*, uint8_t, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_int32_t(void (*fn)(void*, uint8_t, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_uint64_t(void (*fn)(void*, uint8_t, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_float(void (*fn)(void*, uint8_t, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_double(void (*fn)(void*, uint8_t, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_uint8_t_p(void (*fn)(void*, uint8_t, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_uint8_t(void (*fn)(void*, uint8_t, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_uint16_t(void (*fn)(void*, uint8_t, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_uint32_t(void (*fn)(void*, uint8_t, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_int32_t(void (*fn)(void*, uint8_t, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_uint64_t(void (*fn)(void*, uint8_t, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_float(void (*fn)(void*, uint8_t, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_double(void (*fn)(void*, uint8_t, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_uint16_t_p(void (*fn)(void*, uint8_t, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_uint8_t(void (*fn)(void*, uint8_t, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_uint16_t(void (*fn)(void*, uint8_t, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_uint32_t(void (*fn)(void*, uint8_t, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_int32_t(void (*fn)(void*, uint8_t, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_uint64_t(void (*fn)(void*, uint8_t, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_float(void (*fn)(void*, uint8_t, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_double(void (*fn)(void*, uint8_t, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_uint32_t_p(void (*fn)(void*, uint8_t, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_uint8_t(void (*fn)(void*, uint8_t, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_uint16_t(void (*fn)(void*, uint8_t, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_uint32_t(void (*fn)(void*, uint8_t, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_int32_t(void (*fn)(void*, uint8_t, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_uint64_t(void (*fn)(void*, uint8_t, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_float(void (*fn)(void*, uint8_t, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_double(void (*fn)(void*, uint8_t, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_int32_t_p(void (*fn)(void*, uint8_t, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_uint8_t(void (*fn)(void*, uint8_t, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_uint16_t(void (*fn)(void*, uint8_t, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_uint32_t(void (*fn)(void*, uint8_t, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_int32_t(void (*fn)(void*, uint8_t, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_uint64_t(void (*fn)(void*, uint8_t, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_float(void (*fn)(void*, uint8_t, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_double(void (*fn)(void*, uint8_t, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_uint64_t_p(void (*fn)(void*, uint8_t, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_float_uint8_t(void (*fn)(void*, uint8_t, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_float_uint16_t(void (*fn)(void*, uint8_t, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_float_uint32_t(void (*fn)(void*, uint8_t, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_float_int32_t(void (*fn)(void*, uint8_t, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_float_uint64_t(void (*fn)(void*, uint8_t, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_float_float(void (*fn)(void*, uint8_t, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_float_double(void (*fn)(void*, uint8_t, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_float_p(void (*fn)(void*, uint8_t, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_double_uint8_t(void (*fn)(void*, uint8_t, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_double_uint16_t(void (*fn)(void*, uint8_t, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_double_uint32_t(void (*fn)(void*, uint8_t, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_double_int32_t(void (*fn)(void*, uint8_t, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_double_uint64_t(void (*fn)(void*, uint8_t, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_double_float(void (*fn)(void*, uint8_t, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_double_double(void (*fn)(void*, uint8_t, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_double_p(void (*fn)(void*, uint8_t, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint8_t_p_uint8_t(void (*fn)(void*, uint8_t, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint8_t_p_uint16_t(void (*fn)(void*, uint8_t, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint8_t_p_uint32_t(void (*fn)(void*, uint8_t, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint8_t_p_int32_t(void (*fn)(void*, uint8_t, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint8_t_p_uint64_t(void (*fn)(void*, uint8_t, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint8_t_p_float(void (*fn)(void*, uint8_t, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint8_t_p_double(void (*fn)(void*, uint8_t, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint8_t_p_p(void (*fn)(void*, uint8_t, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u8, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_uint8_t(void (*fn)(void*, uint16_t, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_uint16_t(void (*fn)(void*, uint16_t, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_uint32_t(void (*fn)(void*, uint16_t, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_int32_t(void (*fn)(void*, uint16_t, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_uint64_t(void (*fn)(void*, uint16_t, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_float(void (*fn)(void*, uint16_t, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_double(void (*fn)(void*, uint16_t, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_uint8_t_p(void (*fn)(void*, uint16_t, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_uint8_t(void (*fn)(void*, uint16_t, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_uint16_t(void (*fn)(void*, uint16_t, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_uint32_t(void (*fn)(void*, uint16_t, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_int32_t(void (*fn)(void*, uint16_t, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_uint64_t(void (*fn)(void*, uint16_t, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_float(void (*fn)(void*, uint16_t, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_double(void (*fn)(void*, uint16_t, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_uint16_t_p(void (*fn)(void*, uint16_t, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_uint8_t(void (*fn)(void*, uint16_t, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_uint16_t(void (*fn)(void*, uint16_t, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_uint32_t(void (*fn)(void*, uint16_t, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_int32_t(void (*fn)(void*, uint16_t, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_uint64_t(void (*fn)(void*, uint16_t, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_float(void (*fn)(void*, uint16_t, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_double(void (*fn)(void*, uint16_t, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_uint32_t_p(void (*fn)(void*, uint16_t, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_uint8_t(void (*fn)(void*, uint16_t, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_uint16_t(void (*fn)(void*, uint16_t, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_uint32_t(void (*fn)(void*, uint16_t, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_int32_t(void (*fn)(void*, uint16_t, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_uint64_t(void (*fn)(void*, uint16_t, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_float(void (*fn)(void*, uint16_t, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_double(void (*fn)(void*, uint16_t, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_int32_t_p(void (*fn)(void*, uint16_t, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_uint8_t(void (*fn)(void*, uint16_t, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_uint16_t(void (*fn)(void*, uint16_t, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_uint32_t(void (*fn)(void*, uint16_t, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_int32_t(void (*fn)(void*, uint16_t, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_uint64_t(void (*fn)(void*, uint16_t, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_float(void (*fn)(void*, uint16_t, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_double(void (*fn)(void*, uint16_t, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_uint64_t_p(void (*fn)(void*, uint16_t, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_float_uint8_t(void (*fn)(void*, uint16_t, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_float_uint16_t(void (*fn)(void*, uint16_t, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_float_uint32_t(void (*fn)(void*, uint16_t, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_float_int32_t(void (*fn)(void*, uint16_t, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_float_uint64_t(void (*fn)(void*, uint16_t, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_float_float(void (*fn)(void*, uint16_t, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_float_double(void (*fn)(void*, uint16_t, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_float_p(void (*fn)(void*, uint16_t, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_double_uint8_t(void (*fn)(void*, uint16_t, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_double_uint16_t(void (*fn)(void*, uint16_t, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_double_uint32_t(void (*fn)(void*, uint16_t, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_double_int32_t(void (*fn)(void*, uint16_t, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_double_uint64_t(void (*fn)(void*, uint16_t, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_double_float(void (*fn)(void*, uint16_t, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_double_double(void (*fn)(void*, uint16_t, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_double_p(void (*fn)(void*, uint16_t, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint16_t_p_uint8_t(void (*fn)(void*, uint16_t, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint16_t_p_uint16_t(void (*fn)(void*, uint16_t, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint16_t_p_uint32_t(void (*fn)(void*, uint16_t, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint16_t_p_int32_t(void (*fn)(void*, uint16_t, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint16_t_p_uint64_t(void (*fn)(void*, uint16_t, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint16_t_p_float(void (*fn)(void*, uint16_t, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint16_t_p_double(void (*fn)(void*, uint16_t, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint16_t_p_p(void (*fn)(void*, uint16_t, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u16, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_uint8_t(void (*fn)(void*, uint32_t, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_uint16_t(void (*fn)(void*, uint32_t, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_uint32_t(void (*fn)(void*, uint32_t, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_int32_t(void (*fn)(void*, uint32_t, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_uint64_t(void (*fn)(void*, uint32_t, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_float(void (*fn)(void*, uint32_t, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_double(void (*fn)(void*, uint32_t, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_uint8_t_p(void (*fn)(void*, uint32_t, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_uint8_t(void (*fn)(void*, uint32_t, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_uint16_t(void (*fn)(void*, uint32_t, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_uint32_t(void (*fn)(void*, uint32_t, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_int32_t(void (*fn)(void*, uint32_t, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_uint64_t(void (*fn)(void*, uint32_t, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_float(void (*fn)(void*, uint32_t, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_double(void (*fn)(void*, uint32_t, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_uint16_t_p(void (*fn)(void*, uint32_t, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_uint8_t(void (*fn)(void*, uint32_t, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_uint16_t(void (*fn)(void*, uint32_t, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_uint32_t(void (*fn)(void*, uint32_t, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_int32_t(void (*fn)(void*, uint32_t, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_uint64_t(void (*fn)(void*, uint32_t, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_float(void (*fn)(void*, uint32_t, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_double(void (*fn)(void*, uint32_t, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_uint32_t_p(void (*fn)(void*, uint32_t, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_uint8_t(void (*fn)(void*, uint32_t, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_uint16_t(void (*fn)(void*, uint32_t, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_uint32_t(void (*fn)(void*, uint32_t, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_int32_t(void (*fn)(void*, uint32_t, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_uint64_t(void (*fn)(void*, uint32_t, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_float(void (*fn)(void*, uint32_t, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_double(void (*fn)(void*, uint32_t, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_int32_t_p(void (*fn)(void*, uint32_t, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_uint8_t(void (*fn)(void*, uint32_t, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_uint16_t(void (*fn)(void*, uint32_t, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_uint32_t(void (*fn)(void*, uint32_t, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_int32_t(void (*fn)(void*, uint32_t, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_uint64_t(void (*fn)(void*, uint32_t, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_float(void (*fn)(void*, uint32_t, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_double(void (*fn)(void*, uint32_t, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_uint64_t_p(void (*fn)(void*, uint32_t, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_float_uint8_t(void (*fn)(void*, uint32_t, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_float_uint16_t(void (*fn)(void*, uint32_t, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_float_uint32_t(void (*fn)(void*, uint32_t, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_float_int32_t(void (*fn)(void*, uint32_t, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_float_uint64_t(void (*fn)(void*, uint32_t, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_float_float(void (*fn)(void*, uint32_t, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_float_double(void (*fn)(void*, uint32_t, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_float_p(void (*fn)(void*, uint32_t, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_double_uint8_t(void (*fn)(void*, uint32_t, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_double_uint16_t(void (*fn)(void*, uint32_t, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_double_uint32_t(void (*fn)(void*, uint32_t, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_double_int32_t(void (*fn)(void*, uint32_t, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_double_uint64_t(void (*fn)(void*, uint32_t, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_double_float(void (*fn)(void*, uint32_t, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_double_double(void (*fn)(void*, uint32_t, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_double_p(void (*fn)(void*, uint32_t, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint32_t_p_uint8_t(void (*fn)(void*, uint32_t, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint32_t_p_uint16_t(void (*fn)(void*, uint32_t, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint32_t_p_uint32_t(void (*fn)(void*, uint32_t, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint32_t_p_int32_t(void (*fn)(void*, uint32_t, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint32_t_p_uint64_t(void (*fn)(void*, uint32_t, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint32_t_p_float(void (*fn)(void*, uint32_t, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint32_t_p_double(void (*fn)(void*, uint32_t, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint32_t_p_p(void (*fn)(void*, uint32_t, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u32, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_uint8_t(void (*fn)(void*, int32_t, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_uint16_t(void (*fn)(void*, int32_t, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_uint32_t(void (*fn)(void*, int32_t, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_int32_t(void (*fn)(void*, int32_t, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_uint64_t(void (*fn)(void*, int32_t, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_float(void (*fn)(void*, int32_t, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_double(void (*fn)(void*, int32_t, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_uint8_t_p(void (*fn)(void*, int32_t, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_uint8_t(void (*fn)(void*, int32_t, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_uint16_t(void (*fn)(void*, int32_t, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_uint32_t(void (*fn)(void*, int32_t, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_int32_t(void (*fn)(void*, int32_t, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_uint64_t(void (*fn)(void*, int32_t, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_float(void (*fn)(void*, int32_t, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_double(void (*fn)(void*, int32_t, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_uint16_t_p(void (*fn)(void*, int32_t, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_uint8_t(void (*fn)(void*, int32_t, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_uint16_t(void (*fn)(void*, int32_t, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_uint32_t(void (*fn)(void*, int32_t, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_int32_t(void (*fn)(void*, int32_t, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_uint64_t(void (*fn)(void*, int32_t, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_float(void (*fn)(void*, int32_t, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_double(void (*fn)(void*, int32_t, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_uint32_t_p(void (*fn)(void*, int32_t, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_uint8_t(void (*fn)(void*, int32_t, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_uint16_t(void (*fn)(void*, int32_t, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_uint32_t(void (*fn)(void*, int32_t, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_int32_t(void (*fn)(void*, int32_t, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_uint64_t(void (*fn)(void*, int32_t, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_float(void (*fn)(void*, int32_t, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_double(void (*fn)(void*, int32_t, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_int32_t_p(void (*fn)(void*, int32_t, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_uint8_t(void (*fn)(void*, int32_t, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_uint16_t(void (*fn)(void*, int32_t, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_uint32_t(void (*fn)(void*, int32_t, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_int32_t(void (*fn)(void*, int32_t, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_uint64_t(void (*fn)(void*, int32_t, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_float(void (*fn)(void*, int32_t, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_double(void (*fn)(void*, int32_t, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_uint64_t_p(void (*fn)(void*, int32_t, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_float_uint8_t(void (*fn)(void*, int32_t, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_float_uint16_t(void (*fn)(void*, int32_t, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_float_uint32_t(void (*fn)(void*, int32_t, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_float_int32_t(void (*fn)(void*, int32_t, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_float_uint64_t(void (*fn)(void*, int32_t, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_float_float(void (*fn)(void*, int32_t, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_float_double(void (*fn)(void*, int32_t, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_float_p(void (*fn)(void*, int32_t, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_double_uint8_t(void (*fn)(void*, int32_t, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_double_uint16_t(void (*fn)(void*, int32_t, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_double_uint32_t(void (*fn)(void*, int32_t, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_double_int32_t(void (*fn)(void*, int32_t, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_double_uint64_t(void (*fn)(void*, int32_t, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_double_float(void (*fn)(void*, int32_t, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_double_double(void (*fn)(void*, int32_t, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_double_p(void (*fn)(void*, int32_t, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_int32_t_p_uint8_t(void (*fn)(void*, int32_t, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_int32_t_p_uint16_t(void (*fn)(void*, int32_t, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_int32_t_p_uint32_t(void (*fn)(void*, int32_t, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_int32_t_p_int32_t(void (*fn)(void*, int32_t, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_int32_t_p_uint64_t(void (*fn)(void*, int32_t, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_int32_t_p_float(void (*fn)(void*, int32_t, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_int32_t_p_double(void (*fn)(void*, int32_t, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_int32_t_p_p(void (*fn)(void*, int32_t, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_i32, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_uint8_t(void (*fn)(void*, uint64_t, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_uint16_t(void (*fn)(void*, uint64_t, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_uint32_t(void (*fn)(void*, uint64_t, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_int32_t(void (*fn)(void*, uint64_t, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_uint64_t(void (*fn)(void*, uint64_t, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_float(void (*fn)(void*, uint64_t, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_double(void (*fn)(void*, uint64_t, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_uint8_t_p(void (*fn)(void*, uint64_t, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_uint8_t(void (*fn)(void*, uint64_t, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_uint16_t(void (*fn)(void*, uint64_t, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_uint32_t(void (*fn)(void*, uint64_t, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_int32_t(void (*fn)(void*, uint64_t, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_uint64_t(void (*fn)(void*, uint64_t, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_float(void (*fn)(void*, uint64_t, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_double(void (*fn)(void*, uint64_t, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_uint16_t_p(void (*fn)(void*, uint64_t, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_uint8_t(void (*fn)(void*, uint64_t, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_uint16_t(void (*fn)(void*, uint64_t, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_uint32_t(void (*fn)(void*, uint64_t, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_int32_t(void (*fn)(void*, uint64_t, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_uint64_t(void (*fn)(void*, uint64_t, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_float(void (*fn)(void*, uint64_t, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_double(void (*fn)(void*, uint64_t, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_uint32_t_p(void (*fn)(void*, uint64_t, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_uint8_t(void (*fn)(void*, uint64_t, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_uint16_t(void (*fn)(void*, uint64_t, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_uint32_t(void (*fn)(void*, uint64_t, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_int32_t(void (*fn)(void*, uint64_t, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_uint64_t(void (*fn)(void*, uint64_t, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_float(void (*fn)(void*, uint64_t, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_double(void (*fn)(void*, uint64_t, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_int32_t_p(void (*fn)(void*, uint64_t, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_uint8_t(void (*fn)(void*, uint64_t, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_uint16_t(void (*fn)(void*, uint64_t, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_uint32_t(void (*fn)(void*, uint64_t, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_int32_t(void (*fn)(void*, uint64_t, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_uint64_t(void (*fn)(void*, uint64_t, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_float(void (*fn)(void*, uint64_t, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_double(void (*fn)(void*, uint64_t, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_uint64_t_p(void (*fn)(void*, uint64_t, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_float_uint8_t(void (*fn)(void*, uint64_t, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_float_uint16_t(void (*fn)(void*, uint64_t, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_float_uint32_t(void (*fn)(void*, uint64_t, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_float_int32_t(void (*fn)(void*, uint64_t, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_float_uint64_t(void (*fn)(void*, uint64_t, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_float_float(void (*fn)(void*, uint64_t, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_float_double(void (*fn)(void*, uint64_t, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_float_p(void (*fn)(void*, uint64_t, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_double_uint8_t(void (*fn)(void*, uint64_t, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_double_uint16_t(void (*fn)(void*, uint64_t, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_double_uint32_t(void (*fn)(void*, uint64_t, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_double_int32_t(void (*fn)(void*, uint64_t, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_double_uint64_t(void (*fn)(void*, uint64_t, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_double_float(void (*fn)(void*, uint64_t, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_double_double(void (*fn)(void*, uint64_t, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_double_p(void (*fn)(void*, uint64_t, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_uint64_t_p_uint8_t(void (*fn)(void*, uint64_t, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_uint64_t_p_uint16_t(void (*fn)(void*, uint64_t, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_uint64_t_p_uint32_t(void (*fn)(void*, uint64_t, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_uint64_t_p_int32_t(void (*fn)(void*, uint64_t, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_uint64_t_p_uint64_t(void (*fn)(void*, uint64_t, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_uint64_t_p_float(void (*fn)(void*, uint64_t, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_uint64_t_p_double(void (*fn)(void*, uint64_t, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_uint64_t_p_p(void (*fn)(void*, uint64_t, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_u64, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_uint8_t_uint8_t(void (*fn)(void*, float, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_uint8_t_uint16_t(void (*fn)(void*, float, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_uint8_t_uint32_t(void (*fn)(void*, float, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_uint8_t_int32_t(void (*fn)(void*, float, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_uint8_t_uint64_t(void (*fn)(void*, float, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_uint8_t_float(void (*fn)(void*, float, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_uint8_t_double(void (*fn)(void*, float, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_uint8_t_p(void (*fn)(void*, float, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_uint16_t_uint8_t(void (*fn)(void*, float, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_uint16_t_uint16_t(void (*fn)(void*, float, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_uint16_t_uint32_t(void (*fn)(void*, float, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_uint16_t_int32_t(void (*fn)(void*, float, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_uint16_t_uint64_t(void (*fn)(void*, float, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_uint16_t_float(void (*fn)(void*, float, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_uint16_t_double(void (*fn)(void*, float, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_uint16_t_p(void (*fn)(void*, float, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_uint32_t_uint8_t(void (*fn)(void*, float, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_uint32_t_uint16_t(void (*fn)(void*, float, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_uint32_t_uint32_t(void (*fn)(void*, float, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_uint32_t_int32_t(void (*fn)(void*, float, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_uint32_t_uint64_t(void (*fn)(void*, float, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_uint32_t_float(void (*fn)(void*, float, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_uint32_t_double(void (*fn)(void*, float, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_uint32_t_p(void (*fn)(void*, float, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_int32_t_uint8_t(void (*fn)(void*, float, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_int32_t_uint16_t(void (*fn)(void*, float, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_int32_t_uint32_t(void (*fn)(void*, float, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_int32_t_int32_t(void (*fn)(void*, float, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_int32_t_uint64_t(void (*fn)(void*, float, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_int32_t_float(void (*fn)(void*, float, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_int32_t_double(void (*fn)(void*, float, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_int32_t_p(void (*fn)(void*, float, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_uint64_t_uint8_t(void (*fn)(void*, float, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_uint64_t_uint16_t(void (*fn)(void*, float, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_uint64_t_uint32_t(void (*fn)(void*, float, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_uint64_t_int32_t(void (*fn)(void*, float, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_uint64_t_uint64_t(void (*fn)(void*, float, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_uint64_t_float(void (*fn)(void*, float, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_uint64_t_double(void (*fn)(void*, float, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_uint64_t_p(void (*fn)(void*, float, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_float_uint8_t(void (*fn)(void*, float, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_float_uint16_t(void (*fn)(void*, float, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_float_uint32_t(void (*fn)(void*, float, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_float_int32_t(void (*fn)(void*, float, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_float_uint64_t(void (*fn)(void*, float, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_float_float(void (*fn)(void*, float, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_float_double(void (*fn)(void*, float, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_float_p(void (*fn)(void*, float, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_double_uint8_t(void (*fn)(void*, float, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_double_uint16_t(void (*fn)(void*, float, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_double_uint32_t(void (*fn)(void*, float, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_double_int32_t(void (*fn)(void*, float, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_double_uint64_t(void (*fn)(void*, float, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_double_float(void (*fn)(void*, float, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_double_double(void (*fn)(void*, float, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_double_p(void (*fn)(void*, float, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_float_p_uint8_t(void (*fn)(void*, float, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_float_p_uint16_t(void (*fn)(void*, float, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_float_p_uint32_t(void (*fn)(void*, float, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_float_p_int32_t(void (*fn)(void*, float, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_float_p_uint64_t(void (*fn)(void*, float, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_float_p_float(void (*fn)(void*, float, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_float_p_double(void (*fn)(void*, float, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_float_p_p(void (*fn)(void*, float, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f32, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_uint8_t_uint8_t(void (*fn)(void*, double, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_uint8_t_uint16_t(void (*fn)(void*, double, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_uint8_t_uint32_t(void (*fn)(void*, double, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_uint8_t_int32_t(void (*fn)(void*, double, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_uint8_t_uint64_t(void (*fn)(void*, double, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_uint8_t_float(void (*fn)(void*, double, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_uint8_t_double(void (*fn)(void*, double, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_uint8_t_p(void (*fn)(void*, double, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_uint16_t_uint8_t(void (*fn)(void*, double, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_uint16_t_uint16_t(void (*fn)(void*, double, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_uint16_t_uint32_t(void (*fn)(void*, double, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_uint16_t_int32_t(void (*fn)(void*, double, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_uint16_t_uint64_t(void (*fn)(void*, double, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_uint16_t_float(void (*fn)(void*, double, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_uint16_t_double(void (*fn)(void*, double, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_uint16_t_p(void (*fn)(void*, double, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_uint32_t_uint8_t(void (*fn)(void*, double, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_uint32_t_uint16_t(void (*fn)(void*, double, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_uint32_t_uint32_t(void (*fn)(void*, double, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_uint32_t_int32_t(void (*fn)(void*, double, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_uint32_t_uint64_t(void (*fn)(void*, double, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_uint32_t_float(void (*fn)(void*, double, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_uint32_t_double(void (*fn)(void*, double, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_uint32_t_p(void (*fn)(void*, double, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_int32_t_uint8_t(void (*fn)(void*, double, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_int32_t_uint16_t(void (*fn)(void*, double, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_int32_t_uint32_t(void (*fn)(void*, double, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_int32_t_int32_t(void (*fn)(void*, double, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_int32_t_uint64_t(void (*fn)(void*, double, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_int32_t_float(void (*fn)(void*, double, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_int32_t_double(void (*fn)(void*, double, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_int32_t_p(void (*fn)(void*, double, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_uint64_t_uint8_t(void (*fn)(void*, double, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_uint64_t_uint16_t(void (*fn)(void*, double, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_uint64_t_uint32_t(void (*fn)(void*, double, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_uint64_t_int32_t(void (*fn)(void*, double, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_uint64_t_uint64_t(void (*fn)(void*, double, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_uint64_t_float(void (*fn)(void*, double, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_uint64_t_double(void (*fn)(void*, double, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_uint64_t_p(void (*fn)(void*, double, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_float_uint8_t(void (*fn)(void*, double, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_float_uint16_t(void (*fn)(void*, double, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_float_uint32_t(void (*fn)(void*, double, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_float_int32_t(void (*fn)(void*, double, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_float_uint64_t(void (*fn)(void*, double, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_float_float(void (*fn)(void*, double, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_float_double(void (*fn)(void*, double, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_float_p(void (*fn)(void*, double, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_double_uint8_t(void (*fn)(void*, double, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_double_uint16_t(void (*fn)(void*, double, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_double_uint32_t(void (*fn)(void*, double, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_double_int32_t(void (*fn)(void*, double, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_double_uint64_t(void (*fn)(void*, double, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_double_float(void (*fn)(void*, double, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_double_double(void (*fn)(void*, double, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_double_p(void (*fn)(void*, double, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_double_p_uint8_t(void (*fn)(void*, double, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_double_p_uint16_t(void (*fn)(void*, double, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_double_p_uint32_t(void (*fn)(void*, double, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_double_p_int32_t(void (*fn)(void*, double, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_double_p_uint64_t(void (*fn)(void*, double, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_double_p_float(void (*fn)(void*, double, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_double_p_double(void (*fn)(void*, double, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_double_p_p(void (*fn)(void*, double, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_f64, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_uint8_t_uint8_t(void (*fn)(void*, void*, uint8_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_uint8_t_uint16_t(void (*fn)(void*, void*, uint8_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_uint8_t_uint32_t(void (*fn)(void*, void*, uint8_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_uint8_t_int32_t(void (*fn)(void*, void*, uint8_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_uint8_t_uint64_t(void (*fn)(void*, void*, uint8_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_uint8_t_float(void (*fn)(void*, void*, uint8_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_uint8_t_double(void (*fn)(void*, void*, uint8_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_uint8_t_p(void (*fn)(void*, void*, uint8_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u8, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_uint16_t_uint8_t(void (*fn)(void*, void*, uint16_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_uint16_t_uint16_t(void (*fn)(void*, void*, uint16_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_uint16_t_uint32_t(void (*fn)(void*, void*, uint16_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_uint16_t_int32_t(void (*fn)(void*, void*, uint16_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_uint16_t_uint64_t(void (*fn)(void*, void*, uint16_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_uint16_t_float(void (*fn)(void*, void*, uint16_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_uint16_t_double(void (*fn)(void*, void*, uint16_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_uint16_t_p(void (*fn)(void*, void*, uint16_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u16, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_uint32_t_uint8_t(void (*fn)(void*, void*, uint32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_uint32_t_uint16_t(void (*fn)(void*, void*, uint32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_uint32_t_uint32_t(void (*fn)(void*, void*, uint32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_uint32_t_int32_t(void (*fn)(void*, void*, uint32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_uint32_t_uint64_t(void (*fn)(void*, void*, uint32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_uint32_t_float(void (*fn)(void*, void*, uint32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_uint32_t_double(void (*fn)(void*, void*, uint32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_uint32_t_p(void (*fn)(void*, void*, uint32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_int32_t_uint8_t(void (*fn)(void*, void*, int32_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_int32_t_uint16_t(void (*fn)(void*, void*, int32_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_int32_t_uint32_t(void (*fn)(void*, void*, int32_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_int32_t_int32_t(void (*fn)(void*, void*, int32_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_int32_t_uint64_t(void (*fn)(void*, void*, int32_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_int32_t_float(void (*fn)(void*, void*, int32_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_int32_t_double(void (*fn)(void*, void*, int32_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_int32_t_p(void (*fn)(void*, void*, int32_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_i32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_uint64_t_uint8_t(void (*fn)(void*, void*, uint64_t, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_uint64_t_uint16_t(void (*fn)(void*, void*, uint64_t, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_uint64_t_uint32_t(void (*fn)(void*, void*, uint64_t, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_uint64_t_int32_t(void (*fn)(void*, void*, uint64_t, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_uint64_t_uint64_t(void (*fn)(void*, void*, uint64_t, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_uint64_t_float(void (*fn)(void*, void*, uint64_t, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_uint64_t_double(void (*fn)(void*, void*, uint64_t, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_uint64_t_p(void (*fn)(void*, void*, uint64_t, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_u64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_float_uint8_t(void (*fn)(void*, void*, float, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_float_uint16_t(void (*fn)(void*, void*, float, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_float_uint32_t(void (*fn)(void*, void*, float, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_float_int32_t(void (*fn)(void*, void*, float, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_float_uint64_t(void (*fn)(void*, void*, float, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_float_float(void (*fn)(void*, void*, float, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_float_double(void (*fn)(void*, void*, float, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_float_p(void (*fn)(void*, void*, float, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f32, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_double_uint8_t(void (*fn)(void*, void*, double, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_double_uint16_t(void (*fn)(void*, void*, double, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_double_uint32_t(void (*fn)(void*, void*, double, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_double_int32_t(void (*fn)(void*, void*, double, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_double_uint64_t(void (*fn)(void*, void*, double, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_double_float(void (*fn)(void*, void*, double, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_double_double(void (*fn)(void*, void*, double, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_double_p(void (*fn)(void*, void*, double, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_f64, args[2].m_ptr); return true; }
    return false;
}
bool Invoke_p_p_uint8_t(void (*fn)(void*, void*, void*, uint8_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_u8); return true; }
    return false;
}
bool Invoke_p_p_uint16_t(void (*fn)(void*, void*, void*, uint16_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_u16); return true; }
    return false;
}
bool Invoke_p_p_uint32_t(void (*fn)(void*, void*, void*, uint32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_u32); return true; }
    return false;
}
bool Invoke_p_p_int32_t(void (*fn)(void*, void*, void*, int32_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_i32); return true; }
    return false;
}
bool Invoke_p_p_uint64_t(void (*fn)(void*, void*, void*, uint64_t), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_u64); return true; }
    return false;
}
bool Invoke_p_p_float(void (*fn)(void*, void*, void*, float), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_f32); return true; }
    return false;
}
bool Invoke_p_p_double(void (*fn)(void*, void*, void*, double), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_f64); return true; }
    return false;
}
bool Invoke_p_p_p(void (*fn)(void*, void*, void*, void*), void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 3 && pReturn == 0 && pThis) { fn(pThis, args[0].m_ptr, args[1].m_ptr, args[2].m_ptr); return true; }
    return false;
}
