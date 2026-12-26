#pragma once
// src: public/mathlib/vector.h (public Source SDK; hl2sdk-dota copy in work/cal/g2/ext): class Vector and class QAngle.
// THE single definition of the two value classes for every translation unit: mathlib_types.h and the entity headers
// (client_entities.h, reached by server_entities.h) include this file instead of defining the classes themselves.
// Layout from the binary (12 bytes each; RTTI .?AVVector@@ / .?AVQAngle@@). Member functions are the SDK's, with the
// SDK text for the bodies; the debug-only CHECK_VALID / Assert lines compile to nothing in the shipped build and are
// not repeated. Members whose SDK body needs a mathlib helper or sqrt (operator+, operator-, operator*, operator/,
// Cross, Dot, Length, Length2D, DistTo, NormalizeInPlace) are DECLARED here and defined, with the helpers
// (VectorAdd, VectorMA, DotProduct, CrossProduct ...), in mathlib_vector_inlines.h: a unit that uses them includes
// that header (many older sources define the same helpers privately and would collide with definitions here).
// Not taken over from the SDK: operator== (kv3.h declares a free `bool operator==(const Vector&, const Vector&)` at
// host.dll:0x297970 that a member would make ambiguous) and unary operator- (not needed yet).
//
// Two SDK members are compiled in only when a macro is defined before the FIRST inclusion of this file:
//   SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN  operator= (SDK: user-provided, member-wise), Vector and QAngle;
//   SOURCE2_MATHLIB_SDK_VECTOR_CTORS   the constructors `Vector(void)` / `QAngle(void)` (empty body) and `(X, Y, Z)`.
// The entity headers (client_entities.h, reached by server_entities.h) define both: game code is built with the
// real class. Evidence: value structs holding a Vector are copied float by float (schema class ops
// server.dll:0x315450); CGameMovement::GetPlayerViewOffset (client.dll:0x857990 / server.dll:0x851a80) has two
// function-local static Vectors whose thread-safe guards have NO initialiser body, which is what a user-provided
// empty default constructor gives. Library units that include only mathlib_types.h leave both off, see the note
// there (3 library rows written against the plain struct stop matching with them on).

typedef float vec_t;

class Vector {
public:
    // Members
    vec_t x, y, z;

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_VECTOR_HAS_SDK_CTORS
    // Construction/destruction:
    Vector(void);
    Vector(vec_t X, vec_t Y, vec_t Z);
#endif

    // Initialization
    void Init(vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f);

    // array access...
    vec_t operator[](int i) const;
    vec_t& operator[](int i);

    // Base address...
    vec_t* Base();
    vec_t const* Base() const;

    inline void Zero(); ///< zero out a vector

    // equality
    bool operator!=(const Vector& other) const; // src: client.dll:0x090880 (out of line in this build)

    // arithmetic operations
    Vector& operator+=(const Vector& v);
    Vector& operator-=(const Vector& v);
    Vector& operator*=(const Vector& v);
    Vector& operator*=(float s);
    Vector& operator/=(const Vector& v);
    Vector& operator/=(float s);
    Vector& operator+=(float fl); ///< broadcast add
    Vector& operator-=(float fl); ///< broadcast sub

    // negate the vector components
    void Negate();

    // Get the vector's magnitude.
    inline vec_t Length() const;

    // Get the vector's magnitude squared.
    vec_t LengthSqr(void) const { return (x * x + y * y + z * z); }

    // return true if this vector is (0,0,0) within tolerance
    bool IsZero(float tolerance = 0.01f) const
    {
        return (x > -tolerance && x < tolerance && y > -tolerance && y < tolerance && z > -tolerance && z < tolerance);
    }

    vec_t NormalizeInPlace();

    // Get the distance from this vector to the other one.
    vec_t DistTo(const Vector& vOther) const;

    // Get the distance from this vector to the other one squared.
    vec_t DistToSqr(const Vector& vOther) const
    {
        Vector delta;

        delta.x = x - vOther.x;
        delta.y = y - vOther.y;
        delta.z = z - vOther.z;

        return delta.LengthSqr();
    }

    // Copy
    void CopyToArray(float* rgfl) const;

    // Multiply, add, and assign to this (ie: *this = a + b * scalar).
    void MulAdd(const Vector& a, const Vector& b, float scalar);

    // Dot product.
    vec_t Dot(const Vector& vOther) const;

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_VECTOR_HAS_SDK_ASSIGN
    // assignment
    Vector& operator=(const Vector& vOther);
#endif

    // 2d
    vec_t Length2D(void) const;
    vec_t Length2DSqr(void) const;

    // arithmetic operations
    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;
    Vector operator*(const Vector& v) const;
    Vector operator/(const Vector& v) const;
    Vector operator*(float fl) const;
    Vector operator/(float fl) const;

    // Cross product between two vectors.
    Vector Cross(const Vector& vOther) const;
};
static_assert(sizeof(Vector) == 12, "Vector size");

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_CTORS
inline Vector::Vector(void)
{
}

inline Vector::Vector(vec_t X, vec_t Y, vec_t Z)
{
    x = X; y = Y; z = Z;
}
#endif

inline void Vector::Init(vec_t ix, vec_t iy, vec_t iz)
{
    x = ix; y = iy; z = iz;
}

inline void Vector::Zero()
{
    x = y = z = 0.0f;
}

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
inline Vector& Vector::operator=(const Vector& vOther)
{
    x = vOther.x; y = vOther.y; z = vOther.z;
    return *this;
}
#endif

inline vec_t& Vector::operator[](int i)
{
    return ((vec_t*)this)[i];
}

inline vec_t Vector::operator[](int i) const
{
    return ((vec_t*)this)[i];
}

inline vec_t* Vector::Base()
{
    return (vec_t*)this;
}

inline vec_t const* Vector::Base() const
{
    return (vec_t const*)this;
}

inline void Vector::CopyToArray(float* rgfl) const
{
    rgfl[0] = x, rgfl[1] = y, rgfl[2] = z;
}

inline void Vector::Negate()
{
    x = -x; y = -y; z = -z;
}

inline Vector& Vector::operator+=(const Vector& v)
{
    x += v.x; y += v.y; z += v.z;
    return *this;
}

inline Vector& Vector::operator-=(const Vector& v)
{
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
}

inline Vector& Vector::operator*=(float fl)
{
    x *= fl;
    y *= fl;
    z *= fl;
    return *this;
}

inline Vector& Vector::operator*=(const Vector& v)
{
    x *= v.x;
    y *= v.y;
    z *= v.z;
    return *this;
}

inline Vector& Vector::operator+=(float fl)
{
    x += fl;
    y += fl;
    z += fl;
    return *this;
}

inline Vector& Vector::operator-=(float fl)
{
    x -= fl;
    y -= fl;
    z -= fl;
    return *this;
}

inline Vector& Vector::operator/=(float fl)
{
    float oofl = 1.0f / fl;
    x *= oofl;
    y *= oofl;
    z *= oofl;
    return *this;
}

inline Vector& Vector::operator/=(const Vector& v)
{
    x /= v.x;
    y /= v.y;
    z /= v.z;
    return *this;
}

inline void Vector::MulAdd(const Vector& a, const Vector& b, float scalar)
{
    x = a.x + b.x * scalar;
    y = a.y + b.y * scalar;
    z = a.z + b.z * scalar;
}

inline vec_t Vector::Length2DSqr(void) const
{
    return (x * x + y * y);
}

// src: public/mathlib/vector.h class QAngle (pitch / yaw / roll in degrees)
class QAngle {
public:
    // Members
    vec_t x, y, z;

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_CTORS
    // Construction
    QAngle(void) {}
    QAngle(vec_t X, vec_t Y, vec_t Z) { x = X; y = Y; z = Z; }
#endif

    // Initialization
    void Init(vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f);

    // array access...
    vec_t operator[](int i) const;
    vec_t& operator[](int i);

    // Base address...
    vec_t* Base();
    vec_t const* Base() const;

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
    // assignment
    QAngle& operator=(const QAngle& vOther);
#endif

    // arithmetic operations
    QAngle& operator+=(const QAngle& v);
    QAngle& operator-=(const QAngle& v);
    QAngle& operator*=(float s);
    QAngle& operator/=(float s);

    // Get the vector's magnitude squared.
    vec_t LengthSqr() const;
};
static_assert(sizeof(QAngle) == 12, "QAngle size");

inline void QAngle::Init(vec_t ix, vec_t iy, vec_t iz)
{
    x = ix; y = iy; z = iz;
}

#ifdef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
inline QAngle& QAngle::operator=(const QAngle& vOther)
{
    x = vOther.x; y = vOther.y; z = vOther.z;
    return *this;
}
#endif

inline vec_t& QAngle::operator[](int i)
{
    return ((vec_t*)this)[i];
}

inline vec_t QAngle::operator[](int i) const
{
    return ((vec_t*)this)[i];
}

inline vec_t* QAngle::Base()
{
    return (vec_t*)this;
}

inline vec_t const* QAngle::Base() const
{
    return (vec_t const*)this;
}

inline QAngle& QAngle::operator+=(const QAngle& v)
{
    x += v.x; y += v.y; z += v.z;
    return *this;
}

inline QAngle& QAngle::operator-=(const QAngle& v)
{
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
}

inline QAngle& QAngle::operator*=(float fl)
{
    x *= fl;
    y *= fl;
    z *= fl;
    return *this;
}

inline QAngle& QAngle::operator/=(float fl)
{
    float oofl = 1.0f / fl;
    x *= oofl;
    y *= oofl;
    z *= oofl;
    return *this;
}

inline vec_t QAngle::LengthSqr() const
{
    return x * x + y * y + z * z;
}
