#pragma once
#include "Particle.hpp"
#include <vector>

namespace materia {

class CollisionSolver {
public:
    static void resolveCollision(Particle& a, Particle& b) {
        // 1. Vector entre centros
        Vec3 relativePos = b.position - a.position;
        float distance = relativePos.magnitude();
        float minDistance = 30.0f; // Radio A (15) + Radio B (15)

        // 2. ¿Hay colisión?
        if (distance < minDistance && distance > 0) {
            // --- RESOLUCIÓN ESTÁTICA (Separar los cuerpos para que no se traslapen) ---
            Vec3 normal = relativePos / distance;
            float overlap = minDistance - distance;
            
            // Movemos cada una la mitad del solapamiento
            a.position -= normal * (overlap * 0.5f);
            b.position += normal * (overlap * 0.5f);

            // --- RESOLUCIÓN DINÁMICA (Cambio de velocidades - Rebote) ---
            // Velocidad relativa
            Vec3 relativeVelocity = b.velocity - a.velocity;
            
            // Velocidad a lo largo de la normal (producto punto)
            float velAlongNormal = relativeVelocity.dot(normal);

            // Si se están alejando, no hacemos nada
            if (velAlongNormal > 0) return;

            // Coeficiente de restitución (rebote): 1.0 es elástico perfecto
            float e = 0.8f;

            // Impulso escalar
            float j = -(1.0f + e) * velAlongNormal;
            j /= (a.inverseMass + b.inverseMass);

            // Aplicar impulso
            Vec3 impulse = normal * j;
            a.velocity -= impulse * a.inverseMass;
            b.velocity += impulse * b.inverseMass;
        }
    }
};

} // namespace materia