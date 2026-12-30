#pragma once
// src: RTTI (.?AV?$CGameSystemStaticFactory@VCDefaultResponseSystem@@VIResponseSystem@@@@);
//      server.dll:0x6eb1fe, 0x6eb9dc, 0x71c400; client.dll:0x5deb75, 0x60bd80.
// Canonical Source 2 IResponseSystem and IResponseSystemHost interfaces.

class CDefaultResponseSystem;
class CResponseSystem;

class IResponseSystem {
public:
    virtual void Destroy() = 0; // slot 0 (+0x00)
};

class IResponseSystemHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual CResponseSystem* LoadResponseSystem(const char* pszScriptFile, void* pUnk = nullptr); // slot 11 (+0x58) src: server.dll:0x6eb1fe, 0x6eb9dc
    virtual void v12();
    virtual IResponseSystem* GetDefaultResponseSystem() = 0; // slot 13 (+0x68)
};

extern IResponseSystemHost* g_pResponseSystemHost;
extern IResponseSystem* g_pResponseSystem;
