// src: RTTI CDACCombatUniformRandomStream (FUN_1bd420)
struct AssertInfo { const void* p; };
extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const AssertInfo*, const char*, const char*, const char*);
extern "C" __declspec(dllimport) bool ThreadInMainThread();
extern int g_anchor;
#define ASSERT_MSG(expr, fn) do { if (!(expr)) { static const AssertInfo s_info = { &g_anchor }; if (AssertMsg_ConditionFailed(&s_info, "Assertion Failed in function %s():\n%s", fn, #expr)) __debugbreak(); } } while (0)
struct IURS { virtual void SetSeed(int); virtual float RandomFloat(float, float); virtual int RandomInt(int, int); virtual float RandomFloatExp(float, float, float); };
extern "C" __declspec(dllimport) IURS* GetDefaultUniformRandomStream();
struct CDACCombatUniformRandomStream {
    virtual void vf(); int mode; bool seeded; unsigned char unk0d; unsigned char unk0e; unsigned char unk0f;
    IURS m_Stream;   // embedded stream object at +0x10
    IURS* Inner() { return &m_Stream; }
    void TrackCallStack() { ASSERT_MSG(ThreadInMainThread(), "CDACCombatUniformRandomStream::TrackCallStack"); }
    void SetSeed(int s); float RandomFloat(float, float); int RandomInt(int, int); float RandomFloatExp(float, float, float);
};
float CDACCombatUniformRandomStream::RandomFloatExp(float a, float b, float c) { if (ThreadInMainThread() && mode == 0) { TrackCallStack(); return Inner()->RandomFloatExp(a, b, c); } return GetDefaultUniformRandomStream()->RandomFloatExp(a, b, c); }
