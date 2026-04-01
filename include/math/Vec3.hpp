#pragma once
#include <cmath>
#include <iostream>

namespace materia
{

    struct Vec3
    {
        float x, y, z;

        // Constructores
        Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

        // Sobrecarga de operadores básicos
        Vec3 operator+(const Vec3 &v) const { return Vec3(x + v.x, y + v.y, z + v.z); }
        Vec3 operator-(const Vec3 &v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
        Vec3 operator*(float scalar) const { return Vec3(x * scalar, y * scalar, z * scalar); }
        Vec3 operator/(float scalar) const { return Vec3(x / scalar, y / scalar, z / scalar); }

        Vec3 &operator+=(const Vec3 &v)
        {
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }

        // Operaciones matemáticas de vectores
        float magnitude() const
        {
            return std::sqrt(x * x + y * y + z * z);
        }

        Vec3 normalize() const
        {
            float mag = magnitude();
            if (mag > 0.0001f)
            {
                return *this / mag;
            }
            return Vec3();
        }

        // Producto Punto (Dot Product)
        float dot(const Vec3 &v) const
        {
            return x * v.x + y * v.y + z * v.z;
        }

        // Producto Cruz (Cross Product)
        Vec3 cross(const Vec3 &v) const
        {
            return Vec3(
                y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x);
        }

        // Añade esto en Vec3.hpp
        Vec3 &operator-=(const Vec3 &v)
        {
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;
        }

        // También es buena idea añadir el de multiplicación por escalar por si acaso
        Vec3 &operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }

        // Para imprimir el vector en consola fácilmente
        friend std::ostream &operator<<(std::ostream &os, const Vec3 &v)
        {
            os << "[" << v.x << ", " << v.y << ", " << v.z << "]";
            return os;
        }
    };

} // namespace materia