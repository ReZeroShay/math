#include <catch2/catch_all.hpp>

#include <witch_cult/math.h>

using namespace witch_cult::math;
using Catch::Approx; // 方便写 Approx(值)

TEST_CASE("Vector2 - construction & constants", "[Vector2][ctor]") {
    SECTION("default constructor is zero") {
        Vector2 v{};
        REQUIRE(v.x == 0.0f);
        REQUIRE(v.y == 0.0f);
    }

    SECTION("explicit constructor") {
        Vector2 v(3.5f, -1.2f);
        REQUIRE(v.x == 3.5f);
        REQUIRE(v.y == -1.2f);
    }

    SECTION("factory functions") {
        REQUIRE(Vector2::zero() == Vector2(0, 0));
        REQUIRE(Vector2::right() == Vector2(1, 0));
        REQUIRE(Vector2::left() == Vector2(-1, 0));
        REQUIRE(Vector2::up() == Vector2(0, 1));
        REQUIRE(Vector2::down() == Vector2(0, -1));
    }
}

TEST_CASE("Vector2 - basic arithmetic", "[Vector2][ops]") {
    Vector2 a{2.0f, 3.0f};
    Vector2 b{4.0f, -1.0f};

    SECTION("addition") {
        Vector2 sum = a + b;
        REQUIRE(sum.x == 6.0f);
        REQUIRE(sum.y == 2.0f);

        a += b;
        REQUIRE(a.x == 6.0f);
        REQUIRE(a.y == 2.0f);
    }

    SECTION("subtraction") {
        Vector2 diff = a - b;
        REQUIRE(diff.x == Approx(-2.0f));
        REQUIRE(diff.y == Approx(4.0f));

        a -= b;
        REQUIRE(a.x == Approx(-2.0f));
        REQUIRE(a.y == Approx(4.0f));
    }

    SECTION("scalar multiply / divide") {
        Vector2 scaled = a * 2.5f;
        REQUIRE(scaled.x == Approx(5.0f));
        REQUIRE(scaled.y == Approx(7.5f));
    }

    SECTION("negation") {
        Vector2 neg = -a;
        REQUIRE(neg.x == -2.0f);
        REQUIRE(neg.y == -3.0f);
    }
}

TEST_CASE("Vector2 - length & normalization", "[Vector2][length][normalize]") {
    SECTION("zero vector") {
        Vector2 v = Vector2::zero();
        REQUIRE(v.sqr_magnitude() == 0.0f);
        REQUIRE(v.magnitude() == 0.0f);
        REQUIRE(v.normalized() == v); // zero 保持不变
    }

    SECTION("normal case") {
        Vector2 v{3.0f, 4.0f};
        REQUIRE(v.sqr_magnitude() == Approx(25.0f));
        REQUIRE(v.magnitude() == Approx(5.0f));

        Vector2 unit = v.normalized();
        REQUIRE(unit.magnitude() == Approx(1.0f).margin(0.00001f));
        REQUIRE(unit.x == Approx(0.6f));
        REQUIRE(unit.y == Approx(0.8f));
    }
}

TEST_CASE("Vector2 - dot & distance & angle", "[Vector2][dot][distance][angle]") {
    Vector2 a{1.0f, 0.0f};
    Vector2 b{0.0f, 1.0f};
    Vector2 c{-1.0f, 0.0f};

    SECTION("dot product") {
        REQUIRE(a.dot(b) == 0.0f); // 垂直
        REQUIRE(a.dot(a) == 1.0f);
        REQUIRE(a.dot(c) == -1.0f); // 反向
    }

    SECTION("distance") {
        REQUIRE(a.distance_to(b) == Approx(std::sqrt(2.0f)));
        REQUIRE(a.distance_to(Vector2::zero()) == 1.0f);
    }

    SECTION("angle_deg_to") {
        REQUIRE(a.angle_deg_to(b) == Approx(90.0f).margin(0.01f));
        REQUIRE(a.angle_deg_to(c) == Approx(180.0f).margin(0.01f));
        REQUIRE(a.angle_deg_to(a) == Approx(0.0f));

        // 接近反向但有浮点误差的情况
        Vector2 almost_c{-1.000001f, 0.00001f};
        REQUIRE(a.angle_deg_to(almost_c) == Approx(180.0f).margin(0.1f));
    }
}

TEST_CASE("Vector2 - move_towards", "[Vector2][move]") {
    Vector2 start{0.0f, 0.0f};
    Vector2 target{10.0f, 0.0f};

    SECTION("small step") {
        auto moved = start.move_towards(target, 3.0f);
        REQUIRE(moved.x == Approx(3.0f));
        REQUIRE(moved.y == 0.0f);
    }

    SECTION("overshoot protection") {
        auto moved = start.move_towards(target, 20.0f);
        REQUIRE(moved == target); // 不应该超过
    }

    SECTION("already there") {
        auto moved = target.move_towards(target, 5.0f);
        REQUIRE(moved == target);
    }
}

TEST_CASE("Vector2 - rotation (degrees)", "[Vector2][rotate]") {
    Vector2 right{1.0f, 0.0f};

    SECTION("90 degrees counterclockwise") {
        Vector2 rotated = right.rotated_deg(90.0f);
        REQUIRE(rotated.x == Approx(0.0f).margin(1e-6f));
        REQUIRE(rotated.y == Approx(1.0f).margin(1e-6f));
    }

    SECTION("180 degrees") {
        Vector2 rotated = right.rotated_deg(180.0f);
        REQUIRE(rotated.x == Approx(-1.0f));
        REQUIRE(rotated.y == Approx(0.0f));
    }

    SECTION("in-place rotate") {
        Vector2 v = right;
        v.rotate_deg(90.0f);
        REQUIRE(v.y == Approx(1.0f));
    }
}

TEST_CASE("Matrix4 - construction & identity", "[Matrix4][ctor]") {
    SECTION("default constructor is identity") {
        Matrix4 m;
        REQUIRE(m.m[0][0] == 1.0f);
        REQUIRE(m.m[0][1] == 0.0f);
        REQUIRE(m.m[0][2] == 0.0f);
        REQUIRE(m.m[0][3] == 0.0f);
        REQUIRE(m.m[1][0] == 0.0f);
        REQUIRE(m.m[1][1] == 1.0f);
        REQUIRE(m.m[3][3] == 1.0f);
    }

    SECTION("explicit constructor") {
        Matrix4 m(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);

        REQUIRE(m.m[0][0] == 1);
        REQUIRE(m.m[1][2] == 7);
        REQUIRE(m.m[3][3] == 16);
    }

    SECTION("identity factory") {
        Matrix4 id = Matrix4::identity();
        REQUIRE(id.m[0][0] == 1);
        REQUIRE(id.m[3][3] == 1);
        REQUIRE(id.m[1][2] == 0);
    }
}

TEST_CASE("Matrix4 - translation", "[Matrix4][transform][translation]") {
    Vector3 pos(3.0f, -1.5f, 7.2f);
    Matrix4 t = Matrix4::translation(pos);

    SECTION("translation matrix structure") {
        REQUIRE(t.m[0][3] == Approx(3.0f));
        REQUIRE(t.m[1][3] == Approx(-1.5f));
        REQUIRE(t.m[2][3] == Approx(7.2f));
        REQUIRE(t.m[3][3] == 1.0f);
        REQUIRE(t.m[0][0] == 1.0f);
    }

    SECTION("apply translation to point") {
        Vector3 p(1, 2, 3);
        Vector3 result = t * p;
        REQUIRE(result.x == Approx(4.0f));
        REQUIRE(result.y == Approx(0.5f));
        REQUIRE(result.z == Approx(10.2f));
    }
}

TEST_CASE("Matrix4 - scale", "[Matrix4][transform][scale]") {
    SECTION("uniform scale") {
        Matrix4 s = Matrix4::scale(2.5f);
        Vector3 v(4, -1, 6);
        Vector3 result = s * v;
        REQUIRE(result.x == Approx(10.0f));
        REQUIRE(result.y == Approx(-2.5f));
        REQUIRE(result.z == Approx(15.0f));
    }

    SECTION("non-uniform scale") {
        Matrix4 s = Matrix4::scale(Vector3(2, 0.5f, 3));
        Vector3 v(1, 4, 2);
        Vector3 result = s * v;
        REQUIRE(result.x == Approx(2.0f));
        REQUIRE(result.y == Approx(2.0f));
        REQUIRE(result.z == Approx(6.0f));
    }
}

TEST_CASE("Matrix4 - rotation around axis", "[Matrix4][transform][rotation]") {
    SECTION("90 degrees around Z axis") {
        Vector3 axis = Vector3::forward(); // (0,0,1)
        Matrix4 rot = Matrix4::rotation_deg_around(axis, 90.0f);

        Vector3 v(1, 0, 0);
        Vector3 result = rot * v;

        REQUIRE(result.x == Approx(0.0f).margin(1e-6f));
        REQUIRE(result.y == Approx(1.0f).margin(1e-6f));
        REQUIRE(result.z == Approx(0.0f).margin(1e-6f));
    }

    SECTION("180 degrees around Y axis") {
        Vector3 axis = Vector3::up(); // (0,1,0)
        Matrix4 rot = Matrix4::rotation_deg_around(axis, 180.0f);

        Vector3 v(5, 0, -3);
        Vector3 result = rot * v;

        REQUIRE(result.x == Approx(-5.0f).margin(1e-6f));
        REQUIRE(result.y == Approx(0.0f));
        REQUIRE(result.z == Approx(3.0f).margin(1e-6f));
    }
}

TEST_CASE("Matrix4 - perspective projection", "[Matrix4][projection]") {
    SECTION("basic perspective properties") {
        Matrix4 proj = Matrix4::perspective(60.0f, 16.0f / 9.0f, 0.1f, 1000.0f);

        // 检查典型元素
        REQUIRE(proj.m[0][0] > 1.0f);         // cot(fov/2) / aspect
        REQUIRE(proj.m[1][1] > proj.m[0][0]); // cot(fov/2)
        REQUIRE(proj.m[2][2] > 0.0f);
        REQUIRE(proj.m[2][3] < 0.0f);
        REQUIRE(proj.m[3][2] == 1.0f); // DirectX 风格 w = z
        REQUIRE(proj.m[3][3] == 0.0f);
    }
}

TEST_CASE("Matrix4 - look at view matrix", "[Matrix4][view]") {
    SECTION("look at origin from positive Z") {
        Vector3 eye(0, 0, 10);
        Vector3 target(0, 0, 0);
        Vector3 up(0, 1, 0);

        Matrix4 view = Matrix4::look_at(eye, target, up);

        // forward should be (0,0,-1)
        REQUIRE(view.m[2][0] == Approx(0.0f));
        REQUIRE(view.m[2][1] == Approx(0.0f));
        REQUIRE(view.m[2][2] == Approx(-1.0f));

        // translation part should move eye to origin
        REQUIRE(view.m[0][3] == Approx(0.0f));
        REQUIRE(view.m[1][3] == Approx(0.0f));
        REQUIRE(view.m[2][3] == Approx(-10.0f));
    }
}

TEST_CASE("Matrix4 - matrix multiplication", "[Matrix4][ops]") {
    Matrix4 a = Matrix4::translation(Vector3(2, 3, 4));
    Matrix4 b = Matrix4::scale(2.0f);

    SECTION("scale then translate") {
        Matrix4 combined = a * b;
        Vector3 v(1, 1, 1);
        Vector3 result = combined * v;

        // 先缩放2倍 → (2,2,2)，再平移(2,3,4) → (4,5,6)
        REQUIRE(result.x == Approx(4.0f));
        REQUIRE(result.y == Approx(5.0f));
        REQUIRE(result.z == Approx(6.0f));
    }
}

TEST_CASE("Matrix4 - vector4 multiplication", "[Matrix4][transform][vector4]") {
    Matrix4 trans = Matrix4::translation(Vector3(5, -2, 8));
    Vector4 p(1, 2, 3, 1.0f);

    Vector4 result = trans * p;
    REQUIRE(result.x == Approx(6.0f));
    REQUIRE(result.y == Approx(0.0f));
    REQUIRE(result.z == Approx(11.0f));
    REQUIRE(result.w == Approx(1.0f));
}

TEST_CASE("Matrix4 - transpose", "[Matrix4][ops]") {
    Matrix4 m(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);

    Matrix4 t = m.transposed();

    REQUIRE(t.m[0][1] == 5);
    REQUIRE(t.m[2][3] == 15);
    REQUIRE(t.m[3][0] == 4);
}