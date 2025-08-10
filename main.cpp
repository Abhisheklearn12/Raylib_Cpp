
#include <raylib.h>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <algorithm>

struct Particle {
    Vector2 pos, vel;
    float life;
    Color col;
};

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Complex Raylib Animation");
    SetTargetFPS(60);

    // Starfield
    struct Star { float x, y, z; };
    std::vector<Star> stars(500);
    for (auto &s : stars) {
        s.x = (float)(rand() % screenWidth - screenWidth / 2);
        s.y = (float)(rand() % screenHeight - screenHeight / 2);
        s.z = (float)(rand() % screenWidth);
    }

    // Particle system
    std::vector<Particle> particles;
    float time = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        time += dt;

        // Spawn particles
        for (int i = 0; i < 5; i++) {
            Particle p;
            p.pos = {(float)screenWidth/2, (float)screenHeight/2};
            float ang = ((float)rand() / RAND_MAX) * 2 * PI;
            float spd = ((float)rand() / RAND_MAX) * 200 + 50;
            p.vel = {cosf(ang) * spd, sinf(ang) * spd};
            p.life = 2.0f;
            p.col = ColorFromHSV(fmodf(time * 50 + (rand() % 360), 360), 0.8f, 1.0f);
            particles.push_back(p);
        }

        // Update particles
        for (auto &p : particles) {
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.vel.x *= 0.98f;
            p.vel.y *= 0.98f;
            p.life -= dt;
        }
        particles.erase(std::remove_if(particles.begin(), particles.end(),
            [](Particle &p){ return p.life <= 0; }), particles.end());

        // Update stars
        for (auto &s : stars) {
            s.z -= 100 * dt;
            if (s.z <= 0) {
                s.x = (float)(rand() % screenWidth - screenWidth / 2);
                s.y = (float)(rand() % screenHeight - screenHeight / 2);
                s.z = (float)screenWidth;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // Starfield draw
        for (auto &s : stars) {
            float k = 128.0f / s.z;
            float sx = s.x * k + screenWidth / 2;
            float sy = s.y * k + screenHeight / 2;
            if (sx >= 0 && sx < screenWidth && sy >= 0 && sy < screenHeight) {
                float shade = (1 - s.z / screenWidth) * 255;
                DrawPixel(sx, sy, (Color){(unsigned char)shade, (unsigned char)shade, (unsigned char)shade, 255});
            }
        }

        // Moving sine waves
        for (int i = 0; i < 20; i++) {
            float y = screenHeight/2 + sinf(time*2 + i*0.5f) * (50 + i*2);
            Color c = ColorFromHSV(fmodf(time * 60 + i*15, 360), 0.9f, 1.0f);
            DrawCircleGradient((screenWidth/2) + cosf(time + i) * 200, y, 20, c, BLACK);
        }

        // Particles draw
        for (auto &p : particles) {
            float alpha = p.life / 2.0f;
            Color fade = p.col;
            fade.a = (unsigned char)(alpha * 255);
            DrawCircleV(p.pos, 4, fade);
        }

        // Rotating center shape
        DrawPoly({(float)screenWidth/2, (float)screenHeight/2}, 6, 80, time * 50, ColorFromHSV(fmodf(time * 40, 360), 0.7f, 1.0f));

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
