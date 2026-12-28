#pragma once
// The comparison operators of the small float vectors: Vector, QAngle, Vector2D and Quaternion.
// src: public Source SDK mathlib/vector.h, vector2d.h (operator==, operator!=); the operand order is read from the shipped bodies.
//
// Precise float mode around these operators is inferred, not proven (approved exception in AGENTS.md, owner, 2026-12-27). Evidence:
//   - The shipped bodies test the parity flag after each comparison (`ucomiss; jp; jne`). /fp:fast, the mode of the game code, never
//     gives that test. In server.dll only five functions of the game have it, and all five are these operators: 0xa3960, 0xb4970,
//     0x44b920, 0xa557e0 and 0xa55800.
//   - Their callers are /fp:fast code and call them although the bodies are small, and they keep values in registers that a call may
//     change: the compiler knew the body and did not expand it. That is what it does with a callee of another float mode.
// The mode ends with the pop below: an invented example gives the same code for a function before and a function after this block
// with and without it.
//
// A source that calls one of these operators includes this header instead of declaring the operator.
#include "../mathlib_types.h"

#pragma float_control(precise, on, push)

// server.dll:0xb4970, client.dll:0x090880
inline bool Vector::operator!=(const Vector& src) const
{
    return (src.x != x) || (src.y != y) || (src.z != z);
}

// server.dll:0xa3960, client.dll:0x08f040. Free, because tier1/kv3.h declares this operator for its own Vector.
inline bool operator==(const Vector& a, const Vector& b)
{
    return (b.x == a.x) && (b.y == a.y) && (b.z == a.z);
}

// The linker folded these two with the operators of Vector.
inline bool operator!=(const QAngle& a, const QAngle& b)
{
    return (b.x != a.x) || (b.y != a.y) || (b.z != a.z);
}

inline bool operator==(const QAngle& a, const QAngle& b)
{
    return (b.x == a.x) && (b.y == a.y) && (b.z == a.z);
}

// server.dll:0xa557e0
inline bool operator!=(const Vector2D& a, const Vector2D& b)
{
    return (b.x != a.x) || (b.y != a.y);
}

// server.dll:0xa55800
inline bool operator==(const Vector2D& a, const Vector2D& b)
{
    return (b.x == a.x) && (b.y == a.y);
}

// server.dll:0x44b920; the SDK writes it as `!operator==(src)`, with the own value on the left
inline bool operator!=(const Quaternion& a, const Quaternion& b)
{
    return (a.x != b.x) || (a.y != b.y) || (a.z != b.z) || (a.w != b.w);
}

#pragma float_control(pop)
