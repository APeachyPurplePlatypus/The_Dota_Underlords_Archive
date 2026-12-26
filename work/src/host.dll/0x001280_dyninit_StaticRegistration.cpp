// src: FUN_001280
// file-scope dynamic initializer: constructs one static object (constructor FUN_0318a0 with a .rdata
// descriptor and a zero flag word), then registers its destructor with atexit.
class CStaticRegistration {
public:
    CStaticRegistration(const void *pDescriptor, int nFlags);
    ~CStaticRegistration();
};
extern const char g_RegistrationDescriptor[];
CStaticRegistration g_StaticRegistration(g_RegistrationDescriptor, 0);
