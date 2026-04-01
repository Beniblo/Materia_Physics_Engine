#pragma once
#include "Particle.hpp"

namespace materia
{

    class DistanceConstraint
    {
    public:
        Particle *a;
        Particle *b;
        float targetDistance;

        DistanceConstraint(Particle *p1, Particle *p2)
            : a(p1), b(p2)
        {
            // La distancia inicial será nuestra distancia objetivo
            targetDistance = (b->position - a->position).magnitude();
        }

        void solve()
        {
            materia::Vec3 delta = b->position - a->position;
            float currentDist = delta.magnitude();
            if (currentDist == 0)
                return;

            float diff = (currentDist - targetDistance) / currentDist;

            // Calculamos cuánto pesa cada una para saber cuánto moverlas
            // Si invMass es 0, la partícula no se mueve NADA.
            float totalInvMass = a->inverseMass + b->inverseMass;
            if (totalInvMass <= 0.0f)
                return;

            // La magia está aquí: distribuimos el error según la masa relativa
            materia::Vec3 correction = delta * diff;

            // Si 'a' es pesada (o está fija), 'b' absorbe todo el movimiento
            a->position += correction * (a->inverseMass / totalInvMass);
            b->position -= correction * (b->inverseMass / totalInvMass);
        }
    };

} // namespace materia