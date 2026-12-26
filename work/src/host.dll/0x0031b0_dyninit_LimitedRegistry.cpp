// src: FUN_0031b0 (host.dll), server.dll 0x094ef0, client.dll 0x073750;
//      RTTI .?AVCSchemaInstallCallback@@ : .?AVCPostConnectCallback@@ (server.dll vtable 0xc7cf28, one slot 0xbfef80).
// file-scope dynamic initializer: a static CSchemaInstallCallback; its polymorphic base is constructed with INT_MAX
// (host.dll 0x27bdf0 / server.dll 0xb5a120 / client.dll 0xaa6b40) at the object's own address, then the derived
// vtable is stored at the same address (rf1 2026-11-29: the base was a non-polymorphic stand-in, which put the base
// subobject at +8; ra1 reference-target audit).
// guess: the constructor parameter name, the slot name Run and the variable name.
class CPostConnectCallback {
public:
    CPostConnectCallback(int nPriority);
    virtual void Run() = 0;
};
class CSchemaInstallCallback : public CPostConnectCallback {
public:
    CSchemaInstallCallback() : CPostConnectCallback(0x7fffffff) {}
    void Run() override;
};
CSchemaInstallCallback g_LimitedRegistry;
