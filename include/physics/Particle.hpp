#pragma once
#include "math/Vec3.hpp"

namespace materia
{
    class Particle
    {
    public:
        // --- Propiedades Cinemáticas ---
        Vec3 position;      // Posición actual
        Vec3 oldPosition;   // Posición en el frame anterior (para velocidad Verlet)
        Vec3 acceleration;  // Acumulador de fuerzas

        // --- Propiedades Físicas ---
        float radius;       
        float inverseMass;  // 1/masa
        float damping;      // Fricción del aire / Resistencia

        // --- Propiedades de Fluido (NUEVO) ---
        float density;      // Qué tan comprimida está la partícula
        float pressure;     // Fuerza de repulsión basada en la densidad
        Vec3 forcePhysics;  // Acumulador específico para fuerzas SPH (Presión + Viscosidad)

        // Constructor por defecto
        Particle()
            : position(0, 0, 0), oldPosition(0, 0, 0), acceleration(0, 0, 0),
              radius(15.0f), inverseMass(1.0f), damping(0.999f),
              density(0.0f), pressure(0.0f), forcePhysics(0, 0, 0) {}

        // Constructor con parámetros
        Particle(Vec3 pos, float m = 1.0f, float r = 15.0f)
            : position(pos), oldPosition(pos), acceleration(0, 0, 0),
              radius(r), damping(0.999f),
              density(0.0f), pressure(0.0f), forcePhysics(0, 0, 0)
        {
            setMass(m);
        }

        // Integración de Verlet
        void integrate(float dt)
        {
            if (inverseMass <= 0.0f)
                return;

            Vec3 temp = position;
            Vec3 velocity = position - oldPosition;

            velocity = velocity * damping;

            // p_new = p + vel + a * dt^2
            position = position + velocity + (acceleration * dt * dt);

            oldPosition = temp;

            // Limpiamos aceleración para el siguiente frame
            acceleration = Vec3(0, 0, 0);
        }

        void addForce(Vec3 force)
        {
            acceleration += force * inverseMass;
        }

        void setMass(float mass)
        {
            if (mass > 0)
                inverseMass = 1.0f / mass;
            else
                inverseMass = 0.0f; 
        }

        void teleport(Vec3 newPos)
        {
            position = newPos;
            oldPosition = newPos; 
        }
    };

} // namespace materias