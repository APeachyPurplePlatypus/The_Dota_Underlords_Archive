#pragma once
// src: public Source 2 SDK tier1/utldelegateimpl.h, the static-function part of the closure (ClosurePtr::bindstaticfunc,
//      InvokeStaticFunction). A file of its own because entity_common.h includes utldelegate.h.
//      client.dll:0x280110 is the invoker for one argument (`mov rax,rcx; mov rcx,rdx; jmp rax`).
#include "utldelegate.h"

template <typename Signature>
class CUtlStaticDelegate; // guess: name. The SDK has this constructor in CUtlDelegate itself.

template <typename R, typename... Params>
class CUtlStaticDelegate<R(Params...)> {
    typedef R (utldelegate::GenericClass::*GenericMemFn)(Params...);
    typedef R (*StaticFuncPtr)(Params...);

    class CClosure : public utldelegate::ClosurePtr<GenericMemFn> {
    public:
        // The function pointer takes the place of the object, the invoker that of the member function.
        void bindstaticfunc(StaticFuncPtr function_to_bind) {
            this->bindmemfunc(this, &CClosure::InvokeStaticFunction);
            this->m_pthis = reinterpret_cast<utldelegate::GenericClass*>(function_to_bind);
        }

    private:
        R InvokeStaticFunction(Params... params) const { return (*reinterpret_cast<StaticFuncPtr>(const_cast<CClosure*>(this)))(params...); }
    };
    CClosure m_Closure;

public:
    CUtlStaticDelegate(StaticFuncPtr function_to_bind) { m_Closure.bindstaticfunc(function_to_bind); }
    const CUtlAbstractDelegate& GetAbstractDelegate() const { return m_Closure; }
};
