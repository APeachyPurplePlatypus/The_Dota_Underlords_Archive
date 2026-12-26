// src: client.dll, RTTI .?AVCSource2ClientMiniDumpCommentBuilder@@ (vtable 0xe82a20, 3 slots; the base class is imported from
//      tier0.dll). Its slot 2 collects the state of the client for a crash report. Area game.

class __declspec(dllimport) CMiniDumpCommentBuilderBase {
public:
    CMiniDumpCommentBuilderBase();                // src: imp:tier0.dll
    virtual ~CMiniDumpCommentBuilderBase();       // src: imp:tier0.dll
    virtual CMiniDumpCommentBuilderBase* GetNextCommentBuilder(); // slot 1, src: imp:tier0.dll
    virtual void Unk_02();                        // slot 2; name unknown

    CMiniDumpCommentBuilderBase* m_pNext; // +0x08 guess: name and use (the destructor client.dll:0x81aed0 frees 0x10 bytes)
};

class CSource2ClientMiniDumpCommentBuilder : public CMiniDumpCommentBuilderBase {
public:
    void Unk_02() override; // client.dll:0x81ad10
};

CSource2ClientMiniDumpCommentBuilder g_Source2ClientMiniDumpCommentBuilder; // client.dll:0x46ee0; guess: name
