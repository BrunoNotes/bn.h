#pragma once

#include "bn.h"
#include <math.h>

#if defined(__cplusplus)
extern "C" {
#endif

#define bn_vec2Prototype(T)                                                    \
    typedef union U_Vec2##T {                                                  \
        T e[2];                                                                \
        struct {                                                               \
            T x, y;                                                            \
        };                                                                     \
    } Vec2##T;

bn_vec2Prototype(f32);
bn_vec2Prototype(f64);
bn_vec2Prototype(i32);
bn_vec2Prototype(i64);

#define bn_vec3Prototype(T)                                                    \
    typedef union U_Vec3##T {                                                  \
        T e[3];                                                                \
        struct {                                                               \
            T x, y, z;                                                         \
        };                                                                     \
        struct {                                                               \
            T r, g, b;                                                         \
        };                                                                     \
    } Vec3##T;

bn_vec3Prototype(f32);
bn_vec3Prototype(f64);
bn_vec3Prototype(i32);
bn_vec3Prototype(i64);

#define bn_vec4Prototype(T)                                                    \
    typedef union U_Vec4##T {                                                  \
        T e[4];                                                                \
        struct {                                                               \
            T x, y, z, w;                                                      \
        };                                                                     \
        struct {                                                               \
            T r, g, b, a;                                                      \
        };                                                                     \
    } Vec4##T;

bn_vec4Prototype(f32);
bn_vec4Prototype(f64);
bn_vec4Prototype(i32);
bn_vec4Prototype(i64);

#define bn_mat2Prototype(T)                                                    \
    typedef union U_Mat2##T {                                                  \
        T e[4];                                                                \
        Vec2##T col[2];                                                        \
        struct {                                                               \
            Vec2##T x, y;                                                      \
        };                                                                     \
    } Mat2##T;

bn_mat2Prototype(f32);
bn_mat2Prototype(f64);

#define bn_mat3Prototype(T)                                                    \
    typedef union U_Mat3##T {                                                  \
        T e[9];                                                                \
        Vec3##T col[3];                                                        \
        struct {                                                               \
            Vec3##T x, y, z;                                                   \
        };                                                                     \
    } Mat3##T;

bn_mat3Prototype(f32);
bn_mat3Prototype(f64);

#define bn_mat4Prototype(T)                                                    \
    typedef union U_Mat4##T {                                                  \
        T e[16];                                                               \
        Vec4##T col[4];                                                        \
        struct {                                                               \
            Vec4##T x, y, z, w;                                                \
        };                                                                     \
    } Mat4##T;

bn_mat4Prototype(f32);
bn_mat4Prototype(f64);

#define bn_quatPrototype(T)                                                    \
    typedef union U_Quat##T {                                                  \
        T e[4];                                                                \
        struct {                                                               \
            T x, y, z, w;                                                      \
        };                                                                     \
    } Quat##T;

bn_quatPrototype(f32);
bn_quatPrototype(f64);

#define bn_vec2Math(T)                                                         \
    Vec2##T vec2##T##Add(Vec2##T u, Vec2##T v);                                \
    Vec2##T vec2##T##AddScalar(Vec2##T u, T s);                                \
    Vec2##T vec2##T##Sub(Vec2##T u, Vec2##T v);                                \
    Vec2##T vec2##T##Mult(Vec2##T u, Vec2##T v);                               \
    Vec2##T vec2##T##MultScalar(Vec2##T u, T s);                               \
    Vec2##T vec2##T##DivScalar(Vec2##T u, T s);                                \
    T vec2##T##LengthSquared(Vec2##T v);                                       \
    T vec2##T##Length(Vec2##T v);                                              \
    Vec2##T vec2##T##UnitVector(Vec2##T v);                                    \
    T vec2##T##Dot(Vec2##T u, Vec2##T v);                                      \
    Vec2##T vec2##T##Negative(Vec2##T v);

bn_vec2Math(f32);
bn_vec2Math(f64);

#define bn_vec3Math(T)                                                         \
    Vec3##T vec3##T##Add(Vec3##T u, Vec3##T v);                                \
    Vec3##T vec3##T##AddScalar(Vec3##T u, T s);                                \
    Vec3##T vec3##T##Sub(Vec3##T u, Vec3##T v);                                \
    Vec3##T vec3##T##Mult(Vec3##T u, Vec3##T v);                               \
    Vec3##T vec3##T##MultScalar(Vec3##T u, T s);                               \
    Vec3##T vec3##T##DivScalar(Vec3##T u, T s);                                \
    T vec3##T##LengthSquared(Vec3##T v);                                       \
    T vec3##T##Length(Vec3##T v);                                              \
    Vec3##T vec3##T##UnitVector(Vec3##T v);                                    \
    T vec3##T##Dot(Vec3##T u, Vec3##T v);                                      \
    Vec3##T vec3##T##Cross(Vec3##T u, Vec3##T v);                              \
    Vec3##T vec3##T##Negative(Vec3##T v);

bn_vec3Math(f32);
bn_vec3Math(f64);

#define bn_vec4Math(T)                                                         \
    Vec4##T vec4##T##Add(Vec4##T u, Vec4##T v);                                \
    Vec4##T vec4##T##AddScalar(Vec4##T u, T s);                                \
    Vec4##T vec4##T##Sub(Vec4##T u, Vec4##T v);                                \
    Vec4##T vec4##T##Mult(Vec4##T u, Vec4##T v);                               \
    Vec4##T vec4##T##MultScalar(Vec4##T u, T s);                               \
    Vec4##T vec4##T##DivScalar(Vec4##T u, T s);                                \
    T vec4##T##LengthSquared(Vec4##T v);                                       \
    T vec4##T##Length(Vec4##T v);                                              \
    Vec4##T vec4##T##UnitVector(Vec4##T v);                                    \
    T vec4##T##Dot(Vec4##T u, Vec4##T v);                                      \
    Vec4##T vec4##T##Negative(Vec4##T v);

bn_vec4Math(f32);
bn_vec4Math(f64);

// clang-format off
#define bn_math_nearEpsilonf 1e-4f
#define bn_math_nearEpsilond 1e-9
#define bn_math_TAU 6.28318530717958647692528676655900576f
#define bn_math_PI 3.14159265358979323846264338327950288f
// clang-format on

b8 bn_nearf(f32 a, f32 b);
b8 bn_neard(f64 a, f64 b);

#if defined(BN_IMPLEMENTATION)

#define bn_vec2MathImpl(T)                                                     \
    Vec2##T vec2##T##Add(Vec2##T u, Vec2##T v) {                               \
        return (Vec2##T){{u.x + v.x, u.y + v.y}};                              \
    }                                                                          \
    Vec2##T vec2##T##AddScalar(Vec2##T u, T s) {                               \
        return (Vec2##T){{u.x + s, u.y + s}};                                  \
    }                                                                          \
    Vec2##T vec2##T##Sub(Vec2##T u, Vec2##T v) {                               \
        return (Vec2##T){{u.x - v.x, u.y - v.y}};                              \
    }                                                                          \
    Vec2##T vec2##T##Mult(Vec2##T u, Vec2##T v) {                              \
        return (Vec2##T){{u.x * v.x, u.y * v.y}};                              \
    }                                                                          \
    Vec2##T vec2##T##MultScalar(Vec2##T u, T s) {                              \
        return (Vec2##T){{u.x * s, u.y * s}};                                  \
    }                                                                          \
    Vec2##T vec2##T##DivScalar(Vec2##T u, T s) {                               \
        return vec2##T##MultScalar(u, (1 / s));                                \
    }                                                                          \
    T vec2##T##LengthSquared(Vec2##T v) {                                      \
        return v.x * v.x + v.y * v.y;                                          \
    }                                                                          \
    T vec2##T##Length(Vec2##T v) {                                             \
        return sqrt(vec2##T##LengthSquared(v));                                \
    }                                                                          \
    Vec2##T vec2##T##UnitVector(Vec2##T v) {                                   \
        return vec2##T##DivScalar(v, vec2##T##Length(v));                      \
    }                                                                          \
    T vec2##T##Dot(Vec2##T u, Vec2##T v) {                                     \
        return u.x * v.x + u.y * v.y;                                          \
    }                                                                          \
    Vec2##T vec2##T##Negative(Vec2##T v) {                                     \
        return (Vec2##T){{-v.x, -v.y}};                                        \
    }

#define bn_vec3MathImpl(T)                                                     \
    Vec3##T vec3##T##Add(Vec3##T u, Vec3##T v) {                               \
        return (Vec3##T){{u.x + v.x, u.y + v.y, u.z + v.z}};                   \
    }                                                                          \
    Vec3##T vec3##T##AddScalar(Vec3##T u, T s) {                               \
        return (Vec3##T){{u.x + s, u.y + s, u.z + s}};                         \
    }                                                                          \
    Vec3##T vec3##T##Sub(Vec3##T u, Vec3##T v) {                               \
        return (Vec3##T){{u.x - v.x, u.y - v.y, u.z - v.z}};                   \
    }                                                                          \
    Vec3##T vec3##T##Mult(Vec3##T u, Vec3##T v) {                              \
        return (Vec3##T){{u.x * v.x, u.y * v.y, u.z * v.z}};                   \
    }                                                                          \
    Vec3##T vec3##T##MultScalar(Vec3##T u, T s) {                              \
        return (Vec3##T){{u.x * s, u.y * s, u.z * s}};                         \
    }                                                                          \
    Vec3##T vec3##T##DivScalar(Vec3##T u, T s) {                               \
        return vec3##T##MultScalar(u, (1 / s));                                \
    }                                                                          \
    T vec3##T##LengthSquared(Vec3##T v) {                                      \
        return v.x * v.x + v.y * v.y + v.z * v.z;                              \
    }                                                                          \
    T vec3##T##Length(Vec3##T v) {                                             \
        return sqrt(vec3##T##LengthSquared(v));                                \
    }                                                                          \
    Vec3##T vec3##T##UnitVector(Vec3##T v) {                                   \
        return vec3##T##DivScalar(v, vec3##T##Length(v));                      \
    }                                                                          \
    T vec3##T##Dot(Vec3##T u, Vec3##T v) {                                     \
        return u.x * v.x + u.y * v.y + u.z * v.z;                              \
    }                                                                          \
    Vec3##T vec3##T##Cross(Vec3##T u, Vec3##T v) {                             \
        return (Vec3##T){                                                      \
            {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z,                     \
             u.x * v.y - u.y * v.x}                                            \
        };                                                                     \
    }                                                                          \
    Vec3##T vec3##T##Negative(Vec3##T v) {                                     \
        return (Vec3##T){{-v.x, -v.y, -v.z}};                                  \
    }

#define bn_vec4MathImpl(T)                                                     \
    Vec4##T vec4##T##Add(Vec4##T u, Vec4##T v) {                               \
        return (Vec4##T){{u.x + v.x, u.y + v.y, u.z + v.z, u.w + v.w}};        \
    }                                                                          \
    Vec4##T vec4##T##AddScalar(Vec4##T u, T s) {                               \
        return (Vec4##T){{u.x + s, u.y + s, u.z + s, u.w + s}};                \
    }                                                                          \
    Vec4##T vec4##T##Sub(Vec4##T u, Vec4##T v) {                               \
        return (Vec4##T){{u.x - v.x, u.y - v.y, u.z - v.z, u.w - v.w}};        \
    }                                                                          \
    Vec4##T vec4##T##Mult(Vec4##T u, Vec4##T v) {                              \
        return (Vec4##T){{u.x * v.x, u.y * v.y, u.z * v.z, u.w * v.w}};        \
    }                                                                          \
    Vec4##T vec4##T##MultScalar(Vec4##T u, T s) {                              \
        return (Vec4##T){{u.x * s, u.y * s, u.z * s, u.w * s}};                \
    }                                                                          \
    Vec4##T vec4##T##DivScalar(Vec4##T u, T s) {                               \
        return vec4##T##MultScalar(u, (1 / s));                                \
    }                                                                          \
    T vec4##T##LengthSquared(Vec4##T v) {                                      \
        return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;                  \
    }                                                                          \
    T vec4##T##Length(Vec4##T v) {                                             \
        return sqrt(vec4##T##LengthSquared(v));                                \
    }                                                                          \
    Vec4##T vec4##T##UnitVector(Vec4##T v) {                                   \
        return vec4##T##DivScalar(v, vec4##T##Length(v));                      \
    }                                                                          \
    T vec4##T##Dot(Vec4##T u, Vec4##T v) {                                     \
        return u.x * v.x + u.y * v.y + u.z * v.z + u.w * v.w;                  \
    }                                                                          \
    Vec4##T vec4##T##Negative(Vec4##T v) {                                     \
        return (Vec4##T){{-v.x, -v.y, -v.z, -v.w}};                            \
    }

bn_vec2MathImpl(f32);
bn_vec2MathImpl(f64);
bn_vec3MathImpl(f32);
bn_vec3MathImpl(f64);
bn_vec4MathImpl(f32);
bn_vec4MathImpl(f64);

bn_vec2MathImpl(i32);
bn_vec2MathImpl(i64);
bn_vec3MathImpl(i32);
bn_vec3MathImpl(i64);
bn_vec4MathImpl(i32);
bn_vec4MathImpl(i64);

b8 bn_nearf(f32 a, f32 b) {
    f32 d = a - b;
    return d > -bn_math_nearEpsilonf && d < bn_math_nearEpsilonf;
}

b8 bn_neard(f64 a, f64 b) {
    f64 d = a - b;
    return d > -bn_math_nearEpsilond && d < bn_math_nearEpsilond;
}

#endif

#if defined(__cplusplus)
}
#endif
