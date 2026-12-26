#pragma once
// src: str ("order_generic" @ 0xe38148, "url_execute" @ 0xd6de28 in client.dll)
//      concommand_base.h forward declarations: struct CCommandContext; struct CCommand;
//      disasm client.dll:0x6783e0..0x678be0, 0x67b7a0, 0x293c20
// Canonical Source 2 tier1 console command context & tokenized argument buffer.

#include <stddef.h>
#include <stdint.h>

struct CCommandContext {
    int32_t m_nPlayerSlot; // +0x00
};
static_assert(sizeof(CCommandContext) == 4, "CCommandContext size");

struct characterset_t;

struct CCommand {
    // src: public SDK tier1/convar.h
    enum {
        COMMAND_MAX_ARGC = 64,
        COMMAND_MAX_LENGTH = 512,
    };

    CCommand(); // src: public SDK tier1/convar.cpp, server.dll:0xbda630, client.dll:0xbf8c90 (61 B)

    // src: public SDK tier1/convar.cpp CCommand::Tokenize (server.dll 0xbdc430) / CCommand::Reset (inline there)
    bool Tokenize(const char* pCommand, characterset_t* pBreakSet = NULL);
    void Reset() {
        m_nArgc = 0;
        m_nArgv0Size = 0;
        m_pArgSBuffer[0] = 0;
    }

    int m_nArgc;               // +0x000
    int m_nArgv0Size;          // +0x004
    char m_pArgSBuffer[512];   // +0x008
    char m_pArgvBuffer[512];   // +0x208
    const char* m_ppArgv[64];  // +0x408

    int ArgC() const { return m_nArgc; }

    // src: public SDK tier1/convar.h CCommand::Arg (early return for an out-of-range index) and operator[]
    const char* Arg(int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nArgc) {
            return "";
        }
        return m_ppArgv[nIndex];
    }
    const char* operator[](int nIndex) const { return Arg(nIndex); }

    // src: public SDK tier1/convar.h CCommand::GetCommandString (inline; expanded in client.dll 0xbf9960)
    const char* GetCommandString() const { return m_nArgc ? m_pArgSBuffer : ""; }
    // src: client.dll 0xbf9960 (re-tokenizes the other command's string unless it is this object, returns *this)
    CCommand& operator=(const CCommand& src);

    const char* ArgS() const {
        return m_nArgv0Size ? &m_pArgSBuffer[m_nArgv0Size] : "";
    }
};
static_assert(offsetof(CCommand, m_nArgv0Size) == 0x004, "CCommand::m_nArgv0Size offset");
static_assert(offsetof(CCommand, m_pArgSBuffer) == 0x008, "CCommand::m_pArgSBuffer offset");
static_assert(offsetof(CCommand, m_pArgvBuffer) == 0x208, "CCommand::m_pArgvBuffer offset");
static_assert(offsetof(CCommand, m_ppArgv) == 0x408, "CCommand::m_ppArgv offset");
static_assert(sizeof(CCommand) == 0x608, "CCommand size");
