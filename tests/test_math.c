#include "test.h"

static void test_vec2(void) {
    Vec2f32 u = {{1.0f, 2.0f}};
    Vec2f32 v = {{3.0f, 4.0f}};

    bn_check(u.x == 1.0f && u.y == 2.0f);
    bn_check(u.elements[0] == 1.0f && u.elements[1] == 2.0f);

    Vec2f32 sum = vec2f32Add(u, v);
    bn_check(bn_nearf(sum.x, 4.0f) && bn_nearf(sum.y, 6.0f));

    Vec2f32 diff = vec2f32Sub(v, u);
    bn_check(bn_nearf(diff.x, 2.0f) && bn_nearf(diff.y, 2.0f));

    Vec2f32 prod = vec2f32Mult(u, v);
    bn_check(bn_nearf(prod.x, 3.0f) && bn_nearf(prod.y, 8.0f));

    Vec2f32 scaled = vec2f32MultScalar(u, 2.0f);
    bn_check(bn_nearf(scaled.x, 2.0f) && bn_nearf(scaled.y, 4.0f));

    Vec2f32 added = vec2f32AddScalar(u, 10.0f);
    bn_check(bn_nearf(added.x, 11.0f) && bn_nearf(added.y, 12.0f));

    Vec2f32 divided = vec2f32DivScalar(v, 2.0f);
    bn_check(bn_nearf(divided.x, 1.5f) && bn_nearf(divided.y, 2.0f));

    Vec2f32 m = {{3.0f, 4.0f}};
    bn_check(bn_nearf(vec2f32LengthSquared(m), 25.0f));
    bn_check(bn_nearf(vec2f32Length(m), 5.0f));

    Vec2f32 unit = vec2f32UnitVector(m);
    bn_check(bn_nearf(unit.x, 0.6f) && bn_nearf(unit.y, 0.8f));
    bn_check(bn_nearf(vec2f32Length(unit), 1.0f));

    bn_check(bn_nearf(vec2f32Dot(u, v), 11.0f));

    Vec2f32 neg = vec2f32Negative(u);
    bn_check(bn_nearf(neg.x, -1.0f) && bn_nearf(neg.y, -2.0f));

    Vec2f64 a = {{1.5, 2.5}};
    Vec2f64 b = {{0.5, 1.0}};
    Vec2f64 s = vec2f64Add(a, b);
    bn_check(bn_neard(s.x, 2.0) && bn_neard(s.y, 3.5));
    bn_check(bn_neard(vec2f64Dot(a, b), 3.25));
    bn_check(bn_neard(vec2f64Length(a), sqrt(1.5 * 1.5 + 2.5 * 2.5)));
}

static void test_vec3(void) {
    Vec3f32 x = {{1.0f, 0.0f, 0.0f}};
    Vec3f32 y = {{0.0f, 1.0f, 0.0f}};
    Vec3f32 z = {{0.0f, 0.0f, 1.0f}};

    x.g = 5.0f;
    bn_check(x.y == 5.0f);
    x.b = 7.0f;
    bn_check(x.elements[2] == 7.0f);
    x.elements[1] = 0.0f;
    x.elements[2] = 0.0f;

    Vec3f32 c = vec3f32Cross(x, y);
    bn_check(bn_nearf(c.x, 0.0f) && bn_nearf(c.y, 0.0f) && bn_nearf(c.z, 1.0f));

    Vec3f32 c2 = vec3f32Cross(z, x);
    bn_check(
        bn_nearf(c2.x, 0.0f) && bn_nearf(c2.y, 1.0f) && bn_nearf(c2.z, 0.0f)
    );

    Vec3f32 u = {{1.0f, 2.0f, 3.0f}};
    Vec3f32 v = {{4.0f, 5.0f, 6.0f}};

    Vec3f32 sum = vec3f32Add(u, v);
    bn_check(
        bn_nearf(sum.x, 5.0f) && bn_nearf(sum.y, 7.0f) && bn_nearf(sum.z, 9.0f)
    );

    Vec3f32 diff = vec3f32Sub(v, u);
    bn_check(
        bn_nearf(diff.x, 3.0f) && bn_nearf(diff.y, 3.0f) &&
        bn_nearf(diff.z, 3.0f)
    );

    Vec3f32 prod = vec3f32Mult(u, v);
    bn_check(
        bn_nearf(prod.x, 4.0f) && bn_nearf(prod.y, 10.0f) &&
        bn_nearf(prod.z, 18.0f)
    );

    Vec3f32 scaled = vec3f32MultScalar(u, 2.0f);
    bn_check(
        bn_nearf(scaled.x, 2.0f) && bn_nearf(scaled.y, 4.0f) &&
        bn_nearf(scaled.z, 6.0f)
    );

    Vec3f32 added = vec3f32AddScalar(u, 1.0f);
    bn_check(
        bn_nearf(added.x, 2.0f) && bn_nearf(added.y, 3.0f) &&
        bn_nearf(added.z, 4.0f)
    );

    Vec3f32 divided = vec3f32DivScalar(u, 2.0f);
    bn_check(
        bn_nearf(divided.x, 0.5f) && bn_nearf(divided.y, 1.0f) &&
        bn_nearf(divided.z, 1.5f)
    );

    Vec3f32 m = {{1.0f, 2.0f, 2.0f}};
    bn_check(bn_nearf(vec3f32LengthSquared(m), 9.0f));
    bn_check(bn_nearf(vec3f32Length(m), 3.0f));

    Vec3f32 unit = vec3f32UnitVector(m);
    bn_check(bn_nearf(vec3f32Length(unit), 1.0f));

    bn_check(bn_nearf(vec3f32Dot(u, v), 32.0f));

    Vec3f32 neg = vec3f32Negative(u);
    bn_check(
        bn_nearf(neg.x, -1.0f) && bn_nearf(neg.y, -2.0f) &&
        bn_nearf(neg.z, -3.0f)
    );

    Vec3f64 a = {{2.0, 0.0, 0.0}};
    Vec3f64 b = {{0.0, 3.0, 0.0}};
    Vec3f64 cross = vec3f64Cross(a, b);
    bn_check(bn_neard(cross.z, 6.0));
    bn_check(bn_neard(vec3f64Dot(a, b), 0.0));
    bn_check(bn_neard(vec3f64Length(a), 2.0));
}

static void test_vec4(void) {
    Vec4f32 u = {{1.0f, 2.0f, 3.0f, 4.0f}};
    Vec4f32 v = {{5.0f, 6.0f, 7.0f, 8.0f}};

    u.r = 0.5f;
    bn_check(u.x == 0.5f);
    u.a = 9.0f;
    bn_check(u.w == 9.0f);
    u.r = 1.0f;
    u.a = 4.0f;

    Vec4f32 sum = vec4f32Add(u, v);
    bn_check(
        bn_nearf(sum.x, 6.0f) && bn_nearf(sum.y, 8.0f) &&
        bn_nearf(sum.z, 10.0f) && bn_nearf(sum.w, 12.0f)
    );

    Vec4f32 diff = vec4f32Sub(v, u);
    bn_check(
        bn_nearf(diff.x, 4.0f) && bn_nearf(diff.y, 4.0f) &&
        bn_nearf(diff.z, 4.0f) && bn_nearf(diff.w, 4.0f)
    );

    Vec4f32 prod = vec4f32Mult(u, v);
    bn_check(bn_nearf(prod.x, 5.0f) && bn_nearf(prod.w, 32.0f));

    Vec4f32 scaled = vec4f32MultScalar(u, 2.0f);
    bn_check(bn_nearf(scaled.z, 6.0f));

    Vec4f32 added = vec4f32AddScalar(u, 1.0f);
    bn_check(bn_nearf(added.x, 2.0f) && bn_nearf(added.w, 5.0f));

    Vec4f32 divided = vec4f32DivScalar(u, 2.0f);
    bn_check(bn_nearf(divided.x, 0.5f) && bn_nearf(divided.y, 1.0f));

    Vec4f32 m = {{2.0f, 0.0f, 0.0f, 0.0f}};
    bn_check(bn_nearf(vec4f32LengthSquared(m), 4.0f));
    bn_check(bn_nearf(vec4f32Length(m), 2.0f));
    Vec4f32 unit = vec4f32UnitVector(m);
    bn_check(bn_nearf(unit.x, 1.0f));

    bn_check(bn_nearf(vec4f32Dot(u, v), 70.0f));

    Vec4f32 neg = vec4f32Negative(u);
    bn_check(bn_nearf(neg.elements[3], -4.0f));

    Vec4f64 a = {{1.0, 1.0, 1.0, 1.0}};
    Vec4f64 b = {{2.0, 3.0, 4.0, 5.0}};
    Vec4f64 s = vec4f64Add(a, b);
    bn_check(bn_neard(s.elements[2], 5.0));
    bn_check(bn_neard(vec4f64Dot(a, b), 14.0));
    bn_check(bn_neard(vec4f64Length(a), 2.0));
}

void test_math(void) {
    test_vec2();
    test_vec3();
    test_vec4();
}
