#include "plank/math/Vector3.hpp"

#include <gtest/gtest.h>

using plank::math::Vector3;

static void expectVecEq(const Vector3& got, const Vector3& want) {
    EXPECT_DOUBLE_EQ(got.x(), want.x());
    EXPECT_DOUBLE_EQ(got.y(), want.y());
    EXPECT_DOUBLE_EQ(got.z(), want.z());
}

TEST(Vector3Test, Length) {
    struct Case {
        const char* name;
        Vector3 v;
        double want;
    };
    const Case cases[] = {
        {"zero", {0, 0, 0}, 0},
        {"unit x", {1, 0, 0}, 1},
        {"3-4-0", {3, 4, 0}, 5},
        {"negative", {-2, -3, -6}, 7},
    };
    for (const auto& c : cases) {
        SCOPED_TRACE(c.name);
        EXPECT_DOUBLE_EQ(c.v.length(), c.want);
        EXPECT_DOUBLE_EQ(c.v.length_squared(), c.want * c.want);
    }
}

TEST(Vector3Test, Negate) {
    struct Case {
        const char* name;
        Vector3 v, want;
    };
    const Case cases[] = {
        {"zero", {0, 0, 0}, {0, 0, 0}},
        {"mixed", {1, -2, 3}, {-1, 2, -3}},
    };
    for (const auto& c : cases) {
        SCOPED_TRACE(c.name);
        expectVecEq(-c.v, c.want);
    }
}

TEST(Vector3Test, AddAssign) {
    struct Case {
        const char* name;
        Vector3 a, b, want;
    };
    const Case cases[] = {
        {"identity", {1, 2, 3}, {0, 0, 0}, {1, 2, 3}},
        {"simple", {1, 2, 3}, {4, 5, 6}, {5, 7, 9}},
        {"cancel", {1, 2, 3}, {-1, -2, -3}, {0, 0, 0}},
    };
    for (const auto& c : cases) {
        SCOPED_TRACE(c.name);
        Vector3 v = c.a;
        v += c.b;
        expectVecEq(v, c.want);
    }
}

TEST(Vector3Test, ScaleAssign) {
    struct Case {
        const char* name;
        Vector3 v;
        double t;
        Vector3 mul, div;
    };
    const Case cases[] = {
        {"by one", {1, 2, 3}, 1, {1, 2, 3}, {1, 2, 3}},
        {"by two", {1, 2, 3}, 2, {2, 4, 6}, {0.5, 1, 1.5}},
        {"by negative", {2, -4, 8}, -2, {-4, 8, -16}, {-1, 2, -4}},
    };
    for (const auto& c : cases) {
        SCOPED_TRACE(c.name);
        Vector3 m = c.v;
        m *= c.t;
        expectVecEq(m, c.mul);
        Vector3 d = c.v;
        d /= c.t;
        expectVecEq(d, c.div);
    }
}

TEST(Vector3Test, Index) {
    Vector3 v{1, 2, 3};
    v[1] = 9;
    expectVecEq(v, {1, 9, 3});
    EXPECT_DOUBLE_EQ(v[2], 3);
}
