#pragma once
#include "Particle.hpp"
#include "SpatialGrid.hpp"
#include <vector>
#include <cmath>

// Usamos la constante PI de forma segura
constexpr float MATERIA_PI = 3.14159265358979323846f;

namespace materia {

class FluidSolver {
public:
    // Parámetros ajustados para mayor rigidez y realismo
    float smoothingRadius = 18.0f; // Radio de interacción
    float restDensity = 0.5f;      // Densidad base del agua
    float gasConstant = 12000.0f;  // Alta repulsión para evitar colapso
    float viscosity = 180.0f;      // Fricción interna (Espesor)
    float mass = 1.0f;             // Masa de cada partícula SPH

    SpatialGrid grid;

    FluidSolver(int screenW, int screenH) 
        : grid(screenW, screenH, smoothingRadius) {}

    void update(std::vector<Particle>& particles) {
        // 1. Llenar el Grid (Optimización Espacial)
        grid.clear();
        for (size_t i = 0; i < particles.size(); i++) {
            grid.insert(i, particles[i].position);
        }

        // 2. Calcular Densidad y Presión
        float h2 = smoothingRadius * smoothingRadius;
        float poly6 = 315.0f / (64.0f * MATERIA_PI * std::pow(smoothingRadius, 9));

        for (size_t i = 0; i < particles.size(); i++) {
            auto& p = particles[i];
            p.density = 0.0f;

            auto neighbors = grid.getNeighborCells(p.position.x, p.position.y);
            for (int cellIdx : neighbors) {
                for (int j : grid.cells[cellIdx]) {
                    Vec3 r = particles[j].position - p.position;
                    float r2 = r.x * r.x + r.y * r.y;

                    if (r2 < h2) {
                        p.density += mass * poly6 * std::pow(h2 - r2, 3);
                    }
                }
            }
            
            // Ecuación de estado (Presión ideal de Tait simplificada)
            if (p.density < restDensity) p.density = restDensity; 
            p.pressure = gasConstant * (p.density - restDensity);
        }

        // 3. Calcular Fuerzas (Presión y Viscosidad) + Resolución de Colisiones
        float spikyGrad = -45.0f / (MATERIA_PI * std::pow(smoothingRadius, 6));
        float viscLap = 45.0f / (MATERIA_PI * std::pow(smoothingRadius, 6));

        for (size_t i = 0; i < particles.size(); i++) {
            auto& p = particles[i];
            Vec3 fPress(0, 0, 0);
            Vec3 fVisc(0, 0, 0);

            auto neighbors = grid.getNeighborCells(p.position.x, p.position.y);
            for (int cellIdx : neighbors) {
                for (int j : grid.cells[cellIdx]) {
                    if (i == (size_t)j) continue;

                    auto& p_j = particles[j];
                    Vec3 r = p_j.position - p.position;
                    float r2 = r.x * r.x + r.y * r.y;
                    float dist = sqrt(r2);

                    // --- A. MATEMÁTICA SPH (Fluidos) ---
                    if (dist > 0.001f && dist < smoothingRadius) {
                        // Fuerza de Presión
                        Vec3 dir = r / dist;
                        float pressureTerm = (p.pressure + p_j.pressure) / (2.0f * p_j.density);
                        fPress += dir * (mass * pressureTerm * spikyGrad * std::pow(smoothingRadius - dist, 2));

                        // Fuerza de Viscosidad
                        Vec3 relVel = (p_j.position - p_j.oldPosition) - (p.position - p.oldPosition);
                        fVisc += relVel * (viscosity * mass / p_j.density * viscLap * (smoothingRadius - dist));
                    }

                    // --- B. COLISIÓN RÍGIDA (Evita que se encimen) ---
                    // Si las partículas están más cerca de lo que sus radios permiten
                    float minDist = p.radius + p_j.radius;
                    if (dist < minDist && dist > 0.001f) {
                        float overlap = (minDist - dist) * 0.5f;
                        Vec3 separation = (r / dist) * overlap;
                        
                        // Empuje inmediato de posición (PBD - Position Based Dynamics)
                        p.position -= separation;
                        p_j.position += separation;
                    }
                }
            }
            p.forcePhysics = fPress + fVisc;
        }
    }
};

} // namespace materia