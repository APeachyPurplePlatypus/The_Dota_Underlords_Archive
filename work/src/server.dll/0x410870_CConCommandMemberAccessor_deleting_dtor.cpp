// src: RTTI ?$CConCommandMemberAccessor@VCSoundOpGameSystem@@ (scalar deleting dtor)
// Compiler: MSVC 14.16 (--toolset 14.16)
#include <stddef.h>
struct ConCommandBase { virtual ~ConCommandBase(); unsigned long long unk8[0x58 / 8]; };
struct ConCommand : ConCommandBase { ~ConCommand(); const void* m_pA; const void* m_pB; unsigned long long unk70[0x28 / 8]; };
template<class T> struct CConCommandMemberAccessor : ConCommand {
    ~CConCommandMemberAccessor();
    void Detach();
    static const char s_a[16]; static const char s_b[16];
};
template<class T> CConCommandMemberAccessor<T>::~CConCommandMemberAccessor() { m_pA = s_a; m_pB = s_b; Detach(); }
class CSoundOpGameSystem;
template struct CConCommandMemberAccessor<CSoundOpGameSystem>;
