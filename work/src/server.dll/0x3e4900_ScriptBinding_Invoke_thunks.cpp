// FUN_3e4900 family: script-binding thunk: validates argument count and calls the bound function
#include <cstdint>
struct ScriptValue {
    union {
        uint8_t m_bValue;
        uint64_t m_qValue;
        void* m_pValue;
    };
    uint64_t m_nPad;
};
typedef void (*Fn1B)(void*, uint8_t);
typedef void (*Fn1Q)(void*, uint64_t);
typedef void (*Fn2QB)(void*, uint64_t, uint8_t);
typedef void (*Fn2QQ)(void*, uint64_t, uint64_t);
bool Invoke1B(Fn1B fn, void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_bValue); return true; }
    return false;
}
bool Invoke1Q(Fn1Q fn, void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 1 && pReturn == 0 && pThis) { fn(pThis, args[0].m_qValue); return true; }
    return false;
}
bool Invoke2QB(Fn2QB fn, void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_qValue, args[1].m_bValue); return true; }
    return false;
}
bool Invoke2QQ(Fn2QQ fn, void* pThis, const ScriptValue* args, int nArgs, void* pReturn)
{
    if (nArgs == 2 && pReturn == 0 && pThis) { fn(pThis, args[0].m_qValue, args[1].m_qValue); return true; }
    return false;
}
