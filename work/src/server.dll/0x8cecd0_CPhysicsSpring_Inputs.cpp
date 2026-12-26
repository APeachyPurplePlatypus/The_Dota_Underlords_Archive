// src: data description of CPhysicsSpring (server.dll:0x8ce610) binds these three input handlers:
//      "SetFrequency" 0x8cecd0, "SetDampingRatio" 0x8ced30, "SetRestLength" 0x8ced90.
#include "../../include/source2/server_physics_spring.h"
#include "../../include/source2/entity_io.h"

#include <xmmintrin.h>

// src: public/mathlib/vector.h (Source SDK 2013) inline helpers; the shared Vector declares no arithmetic yet
inline void VectorSubtract(const Vector& a, const Vector& b, Vector& c)
{
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
}

// src: public/mathlib/mathlib.h FastSqrt (SSE form)
inline float FastSqrt(float x)
{
    __m128 root = _mm_sqrt_ss(_mm_load_ss(&x));
    return *(reinterpret_cast<float*>(&root));
}

inline float VectorLength(const Vector& v)
{
    return FastSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// src: Source SDK public/mathlib/mathlib.h
inline float fpmax(float a, float b)
{
    return (a > b) ? a : b;
}

// server.dll:0x8cecd0 (91 B)
void CPhysicsSpring::InputSetFrequency(inputdata_t& inputdata)
{
    m_flFrequency = fpmax(InputValueFloat(inputdata.value), 0.0f);
    CPhysicsSpringJointRef spring;
    Call_Virtual_Then_Virtual(&spring, m_pSpring);
    spring->SetFrequency(m_flFrequency);
}

// server.dll:0x8ced30 (91 B)
void CPhysicsSpring::InputSetDampingRatio(inputdata_t& inputdata)
{
    m_flDampingRatio = fpmax(InputValueFloat(inputdata.value), 0.0f);
    CPhysicsSpringJointRef spring;
    Call_Virtual_Then_Virtual(&spring, m_pSpring);
    spring->SetDampingRatio(m_flDampingRatio);
}

// server.dll:0x8ced90 (175 B)
void CPhysicsSpring::InputSetRestLength(inputdata_t& inputdata)
{
    m_flRestLength = InputValueFloat(inputdata.value);
    if (m_flRestLength <= 0.0f)
    {
        Vector delta;
        VectorSubtract(m_end, m_start, delta);
        m_flRestLength = VectorLength(delta);
    }
    CPhysicsSpringJointRef spring;
    Call_Virtual_Then_Virtual(&spring, m_pSpring);
    spring->SetLengthRange(m_flRestLength, m_flRestLength);
}
