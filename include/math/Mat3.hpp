#pragma once
#include "Vec3.hpp"
#include <cmath>

namespace materia {

struct Mat3 {
    // Almacenamos los 9 números de la matriz en una cuadrícula 3x3
    float m[3][3];

    // Constructor por defecto: Crea una Matriz Identidad (el equivalente al '1' en matrices)
    Mat3() {
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                m[i][j] = (i == j) ? 1.0f : 0.0f;
            }
        }
    }

    // Multiplicación Matriz x Vector (¡Esto es lo que usamos para rotar un vector!)
    Vec3 operator*(const Vec3& v) const {
        return Vec3(
            m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
        );
    }

    // Multiplicación Matriz x Matriz (Para combinar múltiples rotaciones en una sola)
    Mat3 operator*(const Mat3& other) const {
        Mat3 result;
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                // Producto punto de la fila i por la columna j
                result.m[i][j] = m[i][0] * other.m[0][j] +
                                 m[i][1] * other.m[1][j] +
                                 m[i][2] * other.m[2][j];
            }
        }
        return result;
    }

    // Método estático de utilidad: Crea una matriz que rota en el eje Y
    static Mat3 RotationY(float angle_radians) {
        Mat3 result;
        float c = std::cos(angle_radians);
        float s = std::sin(angle_radians);
        
        result.m[0][0] = c;  result.m[0][2] = s;
        result.m[2][0] = -s; result.m[2][2] = c;
        
        return result;
    }

    // Para visualizar la matriz en consola
    friend std::ostream& operator<<(std::ostream& os, const Mat3& mat) {
        os << "\n[" << mat.m[0][0] << ", " << mat.m[0][1] << ", " << mat.m[0][2] << "]\n"
           << "[" << mat.m[1][0] << ", " << mat.m[1][1] << ", " << mat.m[1][2] << "]\n"
           << "[" << mat.m[2][0] << ", " << mat.m[2][1] << ", " << mat.m[2][2] << "]\n";
        return os;
    }
};

} // namespace materia