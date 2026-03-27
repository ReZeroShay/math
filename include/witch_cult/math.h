#pragma once
#include <numbers>
#include <cmath>
#include <algorithm>
namespace witch_cult {
    namespace math {
        inline constexpr float PI = std::numbers::pi_v<float>;
        inline constexpr float EPSILON = 1e-5f;
        inline constexpr float DEG2RAD = PI / 180.0f;
        inline constexpr float RAD2DEG = 180.0f / PI;

        struct Vector2 {
            constexpr Vector2() = default;
            constexpr Vector2(float x, float y) : x(x), y(y) {}
            static constexpr auto zero() noexcept { return Vector2{0.f, 0.f}; }
            static constexpr auto up() noexcept { return Vector2{0.f, 1.f}; }
            static constexpr auto down() noexcept { return Vector2{0.f, -1.f}; }
            static constexpr auto left() noexcept { return Vector2{-1.f, 0.f}; }
            static constexpr auto right() noexcept { return Vector2{1.f, 0.f}; }

            [[nodiscard]] constexpr float sqr_magnitude() const noexcept { return x * x + y * y; }
            [[nodiscard]] float magnitude() const noexcept { return std::sqrt(sqr_magnitude()); }
            [[nodiscard]] constexpr float dot(const Vector2 &v) const noexcept { return x * v.x + y * v.y; }

            [[nodiscard]] float distance_to(const Vector2 &v) const noexcept { return (v - *this).magnitude(); }
            [[nodiscard]] constexpr Vector2 direction_to(const Vector2 &v) const noexcept { return v - *this; }

            [[nodiscard]] float angle_deg_to(const Vector2 &other) const noexcept {
                float mag = std::sqrt(sqr_magnitude() * other.sqr_magnitude());
                if (mag < EPSILON)
                    return 0.0f;

                float cos_theta = dot(other) / mag;
                cos_theta = std::clamp(cos_theta, -1.0f, 1.0f);
                return std::acos(cos_theta) * RAD2DEG;
            }

            [[nodiscard]] Vector2 normalized() const noexcept {
                float mag = magnitude();
                if (mag < EPSILON)
                    return *this;
                return Vector2{x / mag, y / mag};
            }

            [[nodiscard]] constexpr Vector2 with_length(float desired_len) const noexcept {
                return normalized() * desired_len;
            }

            [[nodiscard]] Vector2 move_towards(const Vector2 &target, float max_distance) const noexcept {
                Vector2 delta = target - *this;
                float dist = delta.magnitude();
                if (dist <= max_distance || dist < EPSILON) {
                    return target;
                }
                return *this + delta * (max_distance / dist);
            }

            [[nodiscard]] Vector2 rotated_deg(float degrees) const noexcept {
                float rad = degrees * DEG2RAD;
                float c = std::cos(rad);
                float s = std::sin(rad);
                return Vector2{x * c - y * s, x * s + y * c};
            }

            [[nodiscard]] Vector2 &normalize() noexcept {
                float mag = magnitude();
                if (mag >= EPSILON) {
                    x /= mag;
                    y /= mag;
                }
                return *this;
            }

            [[nodiscard]] Vector2 &rotate_deg(float degrees) noexcept {
                float rad = degrees * DEG2RAD;
                float c = std::cos(rad);
                float s = std::sin(rad);
                float old_x = x;
                x = old_x * c - y * s;
                y = old_x * s + y * c;
                return *this;
            }

            constexpr Vector2 &operator+=(const Vector2 &v) noexcept {
                x += v.x;
                y += v.y;
                return *this;
            }
            constexpr Vector2 &operator-=(const Vector2 &v) noexcept {
                x -= v.x;
                y -= v.y;
                return *this;
            }
            constexpr Vector2 &operator*=(float s) noexcept {
                x *= s;
                y *= s;
                return *this;
            }
            Vector2 &operator/=(float s) noexcept {
                if (std::abs(s) >= EPSILON) {
                    x /= s;
                    y /= s;
                }
                return *this;
            }

            [[nodiscard]] constexpr Vector2 operator+(const Vector2 &v) const noexcept {
                return Vector2{x + v.x, y + v.y};
            }
            [[nodiscard]] constexpr Vector2 operator-(const Vector2 &v) const noexcept {
                return Vector2{x - v.x, y - v.y};
            }
            [[nodiscard]] constexpr Vector2 operator-() const noexcept { return Vector2{-x, -y}; }
            [[nodiscard]] constexpr Vector2 operator*(float s) const noexcept { return Vector2{x * s, y * s}; }
            [[nodiscard]] Vector2 operator/(float s) const noexcept {
                if (std::abs(s) < EPSILON)
                    return *this;
                return Vector2{x / s, y / s};
            }

            [[nodiscard]] bool operator==(const Vector2 &v) const noexcept {
                return std::fabs(x - v.x) < EPSILON && std::fabs(y - v.y) < EPSILON;
            }

            [[nodiscard]] constexpr auto with_x(const float new_x) const noexcept -> Vector2 {
                return Vector2(new_x, y);
            }

            [[nodiscard]] constexpr auto with_y(const float new_y) const noexcept -> Vector2 {
                return Vector2(x, new_y);
            }

            //

            // inline constexpr auto &&rotate(this auto &&self, float angle_deg) noexcept {
            //     using Self = decltype(self);
            //     float rad = angle_deg * (PI / 180.0f);
            //     float c = std::cos(rad), s = std::sin(rad);
            //     float old_x = self.x;
            //     self.x = old_x * c - self.y * s;
            //     self.y = old_x * s + self.y * c;
            //     return std::forward<Self>(self);
            // }

            // // 4. 角度（度数，游戏中最常用）
            // [[nodiscard]] inline constexpr auto angle_deg(const Vector2 &other) const noexcept -> float {
            //     float mag = std::sqrt(squared_length() * other.squared_length());
            //     if (mag < Tolerance)
            //         return 0.0f;
            //     float d = dot(other) / mag;
            //     return std::acos(std::clamp(d, -1.0f, 1.0f)) * (180.0f / PI);
            // }

            // // 平滑朝目标移动指定距离（超实用！）
            // [[nodiscard]] inline constexpr auto move_towards(const Vector2 &target, const float max_dist) const
            // noexcept
            //     -> Vector2 {
            //     Vector2 delta = to(target);
            //     float len = delta.length();
            //     if (len <= max_dist || len < Tolerance)
            //         return target;

            //     return *this + delta.scale(max_dist / len);
            // }

            float x;
            float y;
        };

        struct Vector3 {
            constexpr Vector3() = default;
            constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

            static constexpr Vector3 zero() { return {0, 0, 0}; }
            static constexpr Vector3 one() { return {1, 1, 1}; }
            static constexpr Vector3 right() { return {1, 0, 0}; }
            static constexpr Vector3 left() { return {-1, 0, 0}; }
            static constexpr Vector3 up() { return {0, 1, 0}; }
            static constexpr Vector3 down() { return {0, -1, 0}; }
            static constexpr Vector3 forward() { return {0, 0, 1}; }
            static constexpr Vector3 back() { return {0, 0, -1}; }
            [[nodiscard]] constexpr float sqr_magnitude() const noexcept { return x * x + y * y + z * z; }

            [[nodiscard]] float magnitude() const noexcept { return std::sqrt(sqr_magnitude()); }

            [[nodiscard]] constexpr float dot(const Vector3 &v) const noexcept { return x * v.x + y * v.y + z * v.z; }

            [[nodiscard]] constexpr Vector3 cross(const Vector3 &v) const noexcept {
                return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
            }

            [[nodiscard]] float distance_to(const Vector3 &v) const noexcept { return (v - *this).magnitude(); }

            [[nodiscard]] Vector3 normalized() const noexcept {
                float mag = magnitude();
                if (mag < EPSILON)
                    return *this;

                return {x / mag, y / mag, z / mag};
            }

            [[nodiscard]] constexpr Vector3 with_length(float desired_len) const noexcept {
                return normalized() * desired_len;
            }

            [[nodiscard]] Vector3 move_towards(const Vector3 &target, float max_distance) const noexcept {
                Vector3 delta = target - *this;
                float dist = delta.magnitude();
                if (dist <= max_distance || dist < EPSILON) {
                    return target;
                }
                return *this + delta * (max_distance / dist);
            }

            // ────────────────────────────────────────────────
            // 旋转（围绕轴，角度单位：度）
            // ────────────────────────────────────────────────
            [[nodiscard]] Vector3 rotated_deg_around(const Vector3 &axis, float degrees) const noexcept {
                // 先归一化轴（如果还没归一化）
                Vector3 u = axis.normalized();

                float rad = degrees * DEG2RAD;
                float c = std::cos(rad);
                float s = std::sin(rad);
                float t = 1.0f - c;

                // Rodrigues' rotation formula
                float ux = u.x, uy = u.y, uz = u.z;
                float vx = x, vy = y, vz = z;

                float nx = (c + ux * ux * t) * vx + (ux * uy * t - uz * s) * vy + (ux * uz * t + uy * s) * vz;
                float ny = (uy * ux * t + uz * s) * vx + (c + uy * uy * t) * vy + (uy * uz * t - ux * s) * vz;
                float nz = (uz * ux * t - uy * s) * vx + (uz * uy * t + ux * s) * vy + (c + uz * uz * t) * vz;

                Vector3 result{nx, ny, nz};
                return result;
            }
            // 透视投影
            [[nodiscard]] Vector2 to_vec2_perspective(float focal_length) const noexcept {
                if (std::abs(z) < EPSILON)
                    return {x, y};

                float inv = focal_length / z;
                return {x * inv, y * inv};
            }

            Vector3 &normalize() noexcept {
                float mag = magnitude();
                if (mag >= EPSILON) {
                    x /= mag;
                    y /= mag;
                    z /= mag;
                }
                return *this;
            }

            constexpr Vector3 &operator+=(const Vector3 &v) noexcept {
                x += v.x;
                y += v.y;
                z += v.z;
                return *this;
            }
            constexpr Vector3 &operator-=(const Vector3 &v) noexcept {
                x -= v.x;
                y -= v.y;
                z -= v.z;
                return *this;
            }
            constexpr Vector3 &operator*=(float s) noexcept {
                x *= s;
                y *= s;
                z *= s;
                return *this;
            }
            Vector3 &operator/=(float s) noexcept {
                if (std::abs(s) >= EPSILON) {
                    x /= s;
                    y /= s;
                    z /= s;
                }
                return *this;
            }
            [[nodiscard]] constexpr Vector3 operator+(const Vector3 &v) const noexcept {
                return {x + v.x, y + v.y, z + v.z};
            }
            [[nodiscard]] constexpr Vector3 operator-(const Vector3 &v) const noexcept {
                return {x - v.x, y - v.y, z - v.z};
            }
            [[nodiscard]] constexpr Vector3 operator-() const noexcept { return {-x, -y, -z}; }
            [[nodiscard]] constexpr Vector3 operator*(float s) const noexcept { return {x * s, y * s, z * s}; }
            [[nodiscard]] Vector3 operator/(float s) const noexcept {
                if (std::abs(s) < EPSILON)
                    return *this;
                return {x / s, y / s, z / s};
            }

            [[nodiscard]] constexpr auto with_x(const float new_x) const noexcept -> Vector3 {
                return Vector3(new_x, y, z);
            }

            [[nodiscard]] constexpr auto with_y(const float new_y) const noexcept -> Vector3 {
                return Vector3(x, new_y, z);
            }
            [[nodiscard]] constexpr auto with_z(const float new_z) const noexcept -> Vector3 {
                return Vector3(x, y, new_z);
            }
            [[nodiscard]] constexpr Vector2 to_vec2() const noexcept { return {x, y}; }

            float x{0.0f};
            float y{0.0f};
            float z{0.0f};
        };
        struct Vector4 {
            float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f; // 默认齐次坐标 w=1
            constexpr Vector4() = default;
            constexpr Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
            constexpr Vector4(const Vector3 &v, float w = 1.0f) : x(v.x), y(v.y), z(v.z), w(w) {}
        };

        struct Matrix2 {
            constexpr Matrix2() = default;
            constexpr Matrix2(float m00, float m01, float m10, float m11) {
                m[0][0] = m00;
                m[0][1] = m01;
                m[1][0] = m10;
                m[1][1] = m11;
            }
            // ────────────────────────────────────────────────
            [[nodiscard]] constexpr float determinant() const noexcept { return m[0][0] * m[1][1] - m[0][1] * m[1][0]; }

            [[nodiscard]] bool is_invertible() const noexcept {
                float det = determinant();
                return std::abs(det) > EPSILON;
            }

            [[nodiscard]] constexpr Matrix2 transposed() const noexcept { return {m[0][0], m[1][0], m[0][1], m[1][1]}; }

            [[nodiscard]] Matrix2 inverted() const noexcept {
                float det = determinant();
                if (std::abs(det) < EPSILON) {
                    return zero(); // 不可逆时返回零矩阵（或可抛异常，视需求）
                }

                float inv_det = 1.0f / det;

                return {m[1][1] * inv_det, -m[0][1] * inv_det, -m[1][0] * inv_det, m[0][0] * inv_det};
            }
            auto invert() noexcept -> Matrix2 & {
                *this = inverted();
                return *this;
            }

            static constexpr auto identity() -> Matrix2 { return {1, 0, 0, 1}; }

            static constexpr auto zero() -> Matrix2 { return {0, 0, 0, 0}; }

            float m[2][2] = {{1, 0}, {0, 1}};
        };
        struct Matrix3 {
            // 行优先存储（row-major）
            float m[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
            constexpr Matrix3() = default;

            constexpr Matrix3(float m00, float m01, float m02, float m10, float m11, float m12, float m20, float m21,
                              float m22) {
                m[0][0] = m00;
                m[0][1] = m01;
                m[0][2] = m02;
                m[1][0] = m10;
                m[1][1] = m11;
                m[1][2] = m12;
                m[2][0] = m20;
                m[2][1] = m21;
                m[2][2] = m22;
            }

            static constexpr Matrix3 identity() noexcept { return Matrix3(); }

            static constexpr Matrix3 zero() noexcept { return {0, 0, 0, 0, 0, 0, 0, 0, 0}; }

            // 从角度（度）创建 2D 旋转矩阵（逆时针）
            static Matrix3 rotation_deg(float degrees) noexcept {
                float rad = degrees * DEG2RAD;
                float c = std::cos(rad);
                float s = std::sin(rad);

                // 特殊角度清理浮点误差
                if (std::abs(c) < EPSILON)
                    c = 0.0f;
                if (std::abs(s) < EPSILON)
                    s = 0.0f;

                return {c, -s, 0, s, c, 0, 0, 0, 1};
            }

            // 2D 均匀缩放
            static constexpr Matrix3 scale(float uniform) noexcept { return {uniform, 0, 0, 0, uniform, 0, 0, 0, 1}; }

            // 2D 非均匀缩放
            static constexpr Matrix3 scale(float sx, float sy) noexcept { return {sx, 0, 0, 0, sy, 0, 0, 0, 1}; }

            // 2D 平移（只影响前两列的第三行）
            static constexpr Matrix3 translation(float tx, float ty) noexcept { return {1, 0, tx, 0, 1, ty, 0, 0, 1}; }

            static constexpr Matrix3 translation(const Vector2 &t) noexcept { return translation(t.x, t.y); }

            // ────────────────────────────────────────────────
            // 查询 / 计算（const）
            // ────────────────────────────────────────────────
            [[nodiscard]] constexpr float determinant() const noexcept {
                return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
                       m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                       m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
            }

            [[nodiscard]] bool is_invertible() const noexcept { return std::abs(determinant()) > EPSILON; }

            [[nodiscard]] constexpr Matrix3 transposed() const noexcept {
                Matrix3 t;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        t.m[i][j] = m[j][i];
                return t;
            }

            // 2×2 子矩阵的逆（用于快速求逆）
            [[nodiscard]] Matrix3 inverted() const noexcept {
                float det = determinant();
                if (std::abs(det) < EPSILON) {
                    return zero(); // 不可逆返回零矩阵
                }

                float inv_det = 1.0f / det;

                Matrix3 inv;
                inv.m[0][0] = inv_det * (m[1][1] * m[2][2] - m[1][2] * m[2][1]);
                inv.m[0][1] = -inv_det * (m[0][1] * m[2][2] - m[0][2] * m[2][1]);
                inv.m[0][2] = inv_det * (m[0][1] * m[1][2] - m[0][2] * m[1][1]);

                inv.m[1][0] = -inv_det * (m[1][0] * m[2][2] - m[1][2] * m[2][0]);
                inv.m[1][1] = inv_det * (m[0][0] * m[2][2] - m[0][2] * m[2][0]);
                inv.m[1][2] = -inv_det * (m[0][0] * m[1][2] - m[0][2] * m[1][0]);

                inv.m[2][0] = inv_det * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
                inv.m[2][1] = -inv_det * (m[0][0] * m[2][1] - m[0][1] * m[2][0]);
                inv.m[2][2] = inv_det * (m[0][0] * m[1][1] - m[0][1] * m[1][0]);

                // 清理小误差
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        if (std::abs(inv.m[i][j]) < EPSILON)
                            inv.m[i][j] = 0.0f;

                return inv;
            }

            // 获取 2D 旋转角度（度）——假设矩阵是旋转+缩放
            [[nodiscard]] float get_rotation_deg() const noexcept {
                float angle_rad = std::atan2(m[1][0], m[0][0]);
                float deg = angle_rad * RAD2DEG;
                while (deg > 180.0f)
                    deg -= 360.0f;
                while (deg < -180.0f)
                    deg += 360.0f;
                return deg;
            }

            constexpr Matrix3 &set_identity() noexcept {
                m[0][0] = 1;
                m[0][1] = 0;
                m[0][2] = 0;
                m[1][0] = 0;
                m[1][1] = 1;
                m[1][2] = 0;
                m[2][0] = 0;
                m[2][1] = 0;
                m[2][2] = 1;
                return *this;
            }

            constexpr Matrix3 &transpose() noexcept {
                std::swap(m[0][1], m[1][0]);
                std::swap(m[0][2], m[2][0]);
                std::swap(m[1][2], m[2][1]);
                return *this;
            }

            Matrix3 &invert() noexcept {
                *this = inverted();
                return *this;
            }

            constexpr Matrix3 &operator*=(const Matrix3 &other) noexcept {
                *this = *this * other;
                return *this;
            }

            constexpr Matrix3 &operator*=(float s) noexcept {
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        m[i][j] *= s;
                return *this;
            }

            // ────────────────────────────────────────────────
            // 运算符
            // ────────────────────────────────────────────────
            [[nodiscard]] constexpr Matrix3 operator*(const Matrix3 &b) const noexcept {
                Matrix3 result = zero();
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        for (int k = 0; k < 3; ++k)
                            result.m[i][j] += m[i][k] * b.m[k][j];
                return result;
            }

            [[nodiscard]] constexpr Matrix3 operator*(float s) const noexcept {
                Matrix3 r = *this;
                r *= s;
                return r;
            }

            friend constexpr Matrix3 operator*(float s, const Matrix3 &mat) noexcept { return mat * s; }

            // 变换 Vector2（最常见用法）
            [[nodiscard]] constexpr Vector2 operator*(const Vector2 &v) const noexcept {
                return {m[0][0] * v.x + m[0][1] * v.y + m[0][2], m[1][0] * v.x + m[1][1] * v.y + m[1][2]};
            }

            // 变换 Vector3（常用于法线/方向，忽略平移）
            [[nodiscard]] constexpr Vector3 operator*(const Vector3 &v) const noexcept {
                return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z, m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
                        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
            }
        };
        struct Matrix4 {
            // （row-major）
            float m[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};

            constexpr Matrix4() = default;

            constexpr Matrix4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
                              float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33) {
                m[0][0] = m00;
                m[0][1] = m01;
                m[0][2] = m02;
                m[0][3] = m03;
                m[1][0] = m10;
                m[1][1] = m11;
                m[1][2] = m12;
                m[1][3] = m13;
                m[2][0] = m20;
                m[2][1] = m21;
                m[2][2] = m22;
                m[2][3] = m23;
                m[3][0] = m30;
                m[3][1] = m31;
                m[3][2] = m32;
                m[3][3] = m33;
            }

            static constexpr Matrix4 identity() noexcept { return Matrix4(); }

            static constexpr Matrix4 zero() noexcept { return {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; }

            // 平移矩阵
            static constexpr Matrix4 translation(const Vector3 &pos) noexcept {
                return {1, 0, 0, pos.x, 0, 1, 0, pos.y, 0, 0, 1, pos.z, 0, 0, 0, 1};
            }

            // 均匀缩放
            static constexpr Matrix4 scale(float uniform_scale) noexcept {
                return {uniform_scale, 0, 0, 0, 0, uniform_scale, 0, 0, 0, 0, uniform_scale, 0, 0, 0, 0, 1};
            }

            // 非均匀缩放
            static constexpr Matrix4 scale(const Vector3 &s) noexcept {
                return {s.x, 0, 0, 0, 0, s.y, 0, 0, 0, 0, s.z, 0, 0, 0, 0, 1};
            }

            static auto pitch_deg(float degrees) noexcept -> Matrix4 {
                const float rad = degrees * DEG2RAD;
                const float c = std::cos(rad);
                const float s = std::sin(rad);

                Matrix4 rot = identity();

                rot.m[1][1] = c;
                rot.m[1][2] = s;
                rot.m[2][1] = -s;
                rot.m[2][2] = c;

                // 清理浮点误差 (可选，保持和你之前的代码风格一致)
                for (int i = 1; i <= 2; ++i) {
                    for (int j = 1; j <= 2; ++j) {
                        if (std::abs(rot.m[i][j]) < EPSILON)
                            rot.m[i][j] = 0.0f;
                    }
                }

                return rot;
            }
            static auto yaw_deg(float degrees) noexcept -> Matrix4 {
                const float rad = degrees * DEG2RAD;
                const float c = std::cos(rad);
                const float s = std::sin(rad);

                Matrix4 rot = identity();

                rot.m[0][0] = c;
                rot.m[0][2] = -s;
                rot.m[2][0] = s;
                rot.m[2][2] = c;

                // 清理浮点误差 (可选，保持和你之前的代码风格一致)
                for (int i = 1; i <= 2; ++i) {
                    for (int j = 1; j <= 2; ++j) {
                        if (std::abs(rot.m[i][j]) < EPSILON)
                            rot.m[i][j] = 0.0f;
                    }
                }

                return rot;
            }
            static auto roll_deg(float degrees) noexcept -> Matrix4 {
                const float rad = degrees * DEG2RAD;
                const float c = std::cos(rad);
                const float s = std::sin(rad);

                Matrix4 rot = identity();

                rot.m[0][0] = c;
                rot.m[0][1] = s;
                rot.m[1][0] = -s;
                rot.m[1][1] = c;

                // 清理浮点误差 (可选，保持和你之前的代码风格一致)
                for (int i = 1; i <= 2; ++i) {
                    for (int j = 1; j <= 2; ++j) {
                        if (std::abs(rot.m[i][j]) < EPSILON)
                            rot.m[i][j] = 0.0f;
                    }
                }

                return rot;
            }
            // 围绕任意轴旋转（Rodrigues 公式，角度单位：度）
            static Matrix4 rotation_deg_around(const Vector3 &axis, float degrees) noexcept {
                Vector3 u = axis.normalized();
                float rad = degrees * DEG2RAD;
                float c = std::cos(rad);
                float s = std::sin(rad);
                float t = 1.0f - c;

                float ux = u.x, uy = u.y, uz = u.z;

                Matrix4 rot;
                rot.m[0][0] = c + ux * ux * t;
                rot.m[0][1] = ux * uy * t - uz * s;
                rot.m[0][2] = ux * uz * t + uy * s;
                rot.m[0][3] = 0;
                rot.m[1][0] = uy * ux * t + uz * s;
                rot.m[1][1] = c + uy * uy * t;
                rot.m[1][2] = uy * uz * t - ux * s;
                rot.m[1][3] = 0;
                rot.m[2][0] = uz * ux * t - uy * s;
                rot.m[2][1] = uz * uy * t + ux * s;
                rot.m[2][2] = c + uz * uz * t;
                rot.m[2][3] = 0;
                rot.m[3][0] = 0;
                rot.m[3][1] = 0;
                rot.m[3][2] = 0;
                rot.m[3][3] = 1;

                // 清理浮点误差
                for (int i = 0; i < 4; ++i) {
                    for (int j = 0; j < 4; ++j) {
                        if (std::abs(rot.m[i][j]) < EPSILON)
                            rot.m[i][j] = 0.0f;
                    }
                }

                return rot;
            }

            // 透视投影矩阵（right-handed, z [near, far] → [0,1]，DirectX 风格）
            static Matrix4 perspective(float fov_y_deg, float aspect, float near_z, float far_z) noexcept {
                float f = 1.0f / std::tan(fov_y_deg * 0.5f * DEG2RAD);
                float range_inv = 1.0f / (far_z - near_z);

                return {f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, far_z * range_inv, -near_z * far_z * range_inv,
                        0,          0, 1, 0}; // 注意 w = z
            }

            // 视图矩阵（look at，right-handed）
            static Matrix4 look_at(const Vector3 &eye, const Vector3 &target, const Vector3 &up) noexcept {
                Vector3 forward = (target - eye).normalized();
                Vector3 right = forward.cross(up).normalized();
                Vector3 new_up = right.cross(forward);

                Matrix4 view;
                view.m[0][0] = right.x;
                view.m[0][1] = right.y;
                view.m[0][2] = right.z;
                view.m[0][3] = -right.dot(eye);
                view.m[1][0] = new_up.x;
                view.m[1][1] = new_up.y;
                view.m[1][2] = new_up.z;
                view.m[1][3] = -new_up.dot(eye);
                view.m[2][0] = -forward.x;
                view.m[2][1] = -forward.y;
                view.m[2][2] = -forward.z;
                view.m[2][3] = forward.dot(eye);
                view.m[3][0] = 0;
                view.m[3][1] = 0;
                view.m[3][2] = 0;
                view.m[3][3] = 1;

                return view;
            }

            // ────────────────────────────────────────────────
            // 查询 / 计算（const）
            // ────────────────────────────────────────────────
            [[nodiscard]] constexpr float determinant() const noexcept {
                // 4x4 行列式计算（展开法，较简单但非最优）
                float a = m[0][0] * (m[1][1] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                                     m[1][2] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) +
                                     m[1][3] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]));
                float b = m[0][1] * (m[1][0] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                                     m[1][2] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                                     m[1][3] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]));
                float c = m[0][2] * (m[1][0] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) -
                                     m[1][1] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                                     m[1][3] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]));
                float d = m[0][3] * (m[1][0] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]) -
                                     m[1][1] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]) +
                                     m[1][2] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]));
                return a - b + c - d;
            }

            [[nodiscard]] bool is_invertible() const noexcept { return std::abs(determinant()) > EPSILON; }

            [[nodiscard]] constexpr Matrix4 transposed() const noexcept {
                Matrix4 t;
                for (int i = 0; i < 4; ++i)
                    for (int j = 0; j < 4; ++j)
                        t.m[i][j] = m[j][i];
                return t;
            }

            // 逆矩阵（高斯消元法，简单实现，非最优）
            [[nodiscard]] Matrix4 inverted() const noexcept {
                if (!is_invertible())
                    return zero();

                Matrix4 inv = identity();
                Matrix4 copy = *this;

                // 高斯-乔丹消元
                for (int i = 0; i < 4; ++i) {
                    // 找主元
                    float pivot = copy.m[i][i];
                    if (std::abs(pivot) < EPSILON)
                        return zero(); // 不可逆

                    // 归一化行
                    for (int j = 0; j < 4; ++j) {
                        copy.m[i][j] /= pivot;
                        inv.m[i][j] /= pivot;
                    }

                    // 消元其他行
                    for (int k = 0; k < 4; ++k) {
                        if (k == i)
                            continue;
                        float factor = copy.m[k][i];
                        for (int j = 0; j < 4; ++j) {
                            copy.m[k][j] -= factor * copy.m[i][j];
                            inv.m[k][j] -= factor * inv.m[i][j];
                        }
                    }
                }

                // 清理小误差
                for (int i = 0; i < 4; ++i)
                    for (int j = 0; j < 4; ++j)
                        if (std::abs(inv.m[i][j]) < EPSILON)
                            inv.m[i][j] = 0.0f;

                return inv;
            }

            // ────────────────────────────────────────────────
            // 修改自身（支持链式）
            // ────────────────────────────────────────────────
            constexpr Matrix4 &transpose() noexcept {
                std::swap(m[0][1], m[1][0]);
                std::swap(m[0][2], m[2][0]);
                std::swap(m[0][3], m[3][0]);
                std::swap(m[1][2], m[2][1]);
                std::swap(m[1][3], m[3][1]);
                std::swap(m[2][3], m[3][2]);
                return *this;
            }

            Matrix4 &invert() noexcept {
                *this = inverted();
                return *this;
            }

            constexpr Matrix4 &operator*=(const Matrix4 &other) noexcept {
                *this = *this * other;
                return *this;
            }

            constexpr Matrix4 &operator*=(float s) noexcept {
                for (int i = 0; i < 4; ++i)
                    for (int j = 0; j < 4; ++j)
                        m[i][j] *= s;
                return *this;
            }

            // ────────────────────────────────────────────────
            // 运算符
            // ────────────────────────────────────────────────
            [[nodiscard]] constexpr Matrix4 operator*(const Matrix4 &b) const noexcept {
                Matrix4 result = zero();
                for (int i = 0; i < 4; ++i) {
                    for (int j = 0; j < 4; ++j) {
                        for (int k = 0; k < 4; ++k) {
                            result.m[i][j] += m[i][k] * b.m[k][j];
                        }
                    }
                }
                return result;
            }

            [[nodiscard]] constexpr Matrix4 operator*(float s) const noexcept {
                Matrix4 result = *this;
                result *= s;
                return result;
            }

            friend constexpr Matrix4 operator*(float s, const Matrix4 &mat) noexcept { return mat * s; }

            // 与 Vector4 相乘（变换齐次坐标）
            [[nodiscard]] constexpr Vector4 operator*(const Vector4 &v) const noexcept {
                return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w,
                        m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w,
                        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w,
                        m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w};
            }

            // 与 Vector3 相乘（假设 w=1，点变换）
            [[nodiscard]] Vector3 operator*(const Vector3 &v) const noexcept {
                Vector4 result = *this * Vector4(v, 1.0f);
                if (std::abs(result.w) > EPSILON) {
                    return {result.x / result.w, result.y / result.w, result.z / result.w};
                }
                return {result.x, result.y, result.z}; // 如果 w=0，当作方向向量
            }
        };
    } // namespace math
} // namespace witch_cult
