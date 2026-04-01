#include "raylib.h"
#include "physics/Particle.hpp"
#include "physics/Constraint.hpp"
#include "physics/FluidSolver.hpp"
#include <vector>
#include <algorithm> // Necesario para std::clamp
#include <cmath>

enum EngineMode { PENDULUM, FLUID };

int main()
{
    const int width = 800;
    const int height = 600;
    InitWindow(width, height, "Materia Engine - Full Dinamico");

    EngineMode currentMode = PENDULUM;

    // --- 1. SETUP PÉNDULO ---
    materia::Particle pFixed, p1, p2;
    pFixed.position = {400, 150, 0};
    pFixed.inverseMass = 0; 
    p1.position = {500, 150, 0};
    p2.position = {600, 150, 0};
    p1.damping = 0.999f; 
    p2.damping = 0.999f;

    materia::DistanceConstraint link1(&pFixed, &p1);
    materia::DistanceConstraint link2(&p1, &p2);

    // --- 2. SETUP FLUIDO ---
    materia::FluidSolver solver(width, height);
    std::vector<materia::Particle> water;
    const Rectangle box = { 250, 150, 300, 400 }; 

    // Función para emitir partículas (Manguera)
    auto emitParticle = [&](materia::Vec3 pos, materia::Vec3 vel) {
        if (water.size() < 1200) { 
            materia::Particle p(pos);
            p.oldPosition = pos - vel * 0.016f; 
            p.radius = 4.0f;
            p.setMass(1.0f);
            water.push_back(p);
        }
    };

    auto resetFluid = [&]() {
        water.clear();
        p1.position = {500, 150, 0};
        p1.oldPosition = {500, 150, 0};
        p2.position = {600, 150, 0};
        p2.oldPosition = {600, 150, 0};
    };

    materia::Vec3 gravedadBase(0, 5000, 0); 
    SetTargetFPS(60);
    materia::Particle* particleSelected = nullptr;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        if (dt > 0.02f) dt = 0.02f; 

        if (IsKeyPressed(KEY_ONE)) currentMode = PENDULUM;
        if (IsKeyPressed(KEY_TWO)) currentMode = FLUID;
        if (IsKeyPressed(KEY_R)) resetFluid();

        materia::Vec3 mousePos((float)GetMouseX(), (float)GetMouseY(), 0.0f);

        // LÓGICA DE MANGUERA (Tecla Espacio)
        if (IsKeyDown(KEY_SPACE) && currentMode == FLUID) {
            for(int i=0; i<2; i++) {
                materia::Vec3 v = {(float)GetRandomValue(-150, 150), (float)GetRandomValue(500, 800), 0};
                emitParticle(mousePos, v);
            }
        }

        const int subSteps = 8; 
        float subDt = dt / subSteps;

        for (int s = 0; s < subSteps; s++)
        {
            // --- FÍSICA DE CUERPOS RÍGIDOS (Péndulo) ---
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                if ((mousePos - p1.position).magnitude() < 40.0f) particleSelected = &p1;
                else if ((mousePos - p2.position).magnitude() < 40.0f) particleSelected = &p2;
            }
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) particleSelected = nullptr;

            p1.acceleration = gravedadBase;
            p2.acceleration = gravedadBase;
            
            // --- INTERACCIÓN AGUA <-> PÉNDULO ---
            if (currentMode == FLUID) {
                float radioP = 20.0f;
                for (auto& pW : water) {
                    // Colisión con Masa 1
                    materia::Vec3 d1 = pW.position - p1.position;
                    float d2_1 = d1.x*d1.x + d1.y*d1.y;
                    if (d2_1 < (radioP + pW.radius)*(radioP + pW.radius)) {
                        float dist = sqrt(d2_1);
                        materia::Vec3 norm = d1 / dist;
                        pW.position += norm * (radioP + pW.radius - dist);
                        p1.acceleration -= norm * 25000.0f; 
                    }
                    // Colisión con Masa 2
                    materia::Vec3 d2 = pW.position - p2.position;
                    float d2_2 = d2.x*d2.x + d2.y*d2.y;
                    if (d2_2 < (radioP + pW.radius)*(radioP + pW.radius)) {
                        float dist = sqrt(d2_2);
                        materia::Vec3 norm = d2 / dist;
                        pW.position += norm * (radioP + pW.radius - dist);
                        p2.acceleration -= norm * 25000.0f;
                    }
                }

                // Atracción de agua con Mouse (Solo si no arrastras el péndulo)
                if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && !particleSelected) {
                    for (auto& p : water) {
                        materia::Vec3 dir = mousePos - p.position;
                        float d2 = dir.x*dir.x + dir.y*dir.y;
                        if (d2 < 14400.0f) p.acceleration += dir.normalize() * 25000.0f;
                    }
                }
            }

            // Integración final del péndulo
            p1.integrate(subDt);
            p2.integrate(subDt);

            for (int i = 0; i < 15; i++) {
                if (particleSelected) {
                    materia::Vec3 dir = mousePos - particleSelected->position;
                    particleSelected->position += dir * 0.1f; 
                }
                link1.solve();
                link2.solve();
            }

            // --- FÍSICA DE FLUIDOS ---
            if (currentMode == FLUID) {
                solver.update(water);
                for (auto& p : water) {
                    p.acceleration += gravedadBase + p.forcePhysics;
                    p.integrate(subDt);
                    p.forcePhysics = {0, 0, 0};

                    // Colisiones con la caja
                    if (p.position.y > box.y + box.height) { p.position.y = box.y + box.height; p.oldPosition.y = p.position.y + (p.position.y - p.oldPosition.y) * 0.2f; }
                    if (p.position.y < box.y) { p.position.y = box.y; p.oldPosition.y = p.position.y + (p.position.y - p.oldPosition.y) * 0.2f; }
                    if (p.position.x < box.x) { p.position.x = box.x; p.oldPosition.x = p.position.x + (p.position.x - p.oldPosition.x) * 0.2f; }
                    if (p.position.x > box.x + box.width) { p.position.x = box.x + box.width; p.oldPosition.x = p.position.x + (p.position.x - p.oldPosition.x) * 0.2f; }
                }
            }
        }

        // --- RENDER ---
        BeginDrawing();
            ClearBackground({5, 5, 12, 255});
            
            if (currentMode == FLUID) {
                DrawRectangleLinesEx(box, 3, GRAY);
                for (const auto& p : water) {
                    // COLOR DINÁMICO (std::clamp corregido)
                    float speed = (p.position - p.oldPosition).magnitude() * 60.0f;
                    
                    unsigned char r = (unsigned char)std::clamp(40.0f + speed, 40.0f, 180.0f);
                    unsigned char g = (unsigned char)std::clamp(120.0f + speed, 120.0f, 255.0f);
                    Color waterColor = { r, g, 255, 255 };
                    
                    DrawCircleV({p.position.x, p.position.y}, p.radius, waterColor);
                    if (speed > 25.0f) DrawCircleV({p.position.x, p.position.y}, p.radius * 1.4f, Fade(waterColor, 0.3f));
                }
            }
            
            // Dibujar Péndulo siempre
            DrawLineEx({pFixed.position.x, pFixed.position.y}, {p1.position.x, p1.position.y}, 4, DARKGRAY);
            DrawLineEx({p1.position.x, p1.position.y}, {p2.position.x, p2.position.y}, 4, DARKGRAY);
            DrawCircleV({pFixed.position.x, pFixed.position.y}, 12, RED);
            DrawCircleV({p1.position.x, p1.position.y}, 22, (particleSelected == &p1) ? GOLD : BLUE);
            DrawCircleV({p2.position.x, p2.position.y}, 22, (particleSelected == &p2) ? GOLD : LIME);

            // Interfaz
            DrawRectangle(0, 0, width, 45, Fade(BLACK, 0.8f));
            DrawText("ESPACIO: Manguera | R: Reset | 1-2: Modos", 15, 12, 18, RAYWHITE);
            DrawFPS(width - 80, 12);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}