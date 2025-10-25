#ifndef NDEBUG
#include <vld.h> 
#endif
#include "raylib.h"
#include <stdio.h>

int main(void)
{
    // Inicialización de ventana
    InitWindow(800, 450, "Sprites en accion - Visual Studio 2022 (x64 Debug)");
    SetTargetFPS(60);

    Color fondo = { 110, 100, 215, 255 };
    Color texto = DARKPURPLE;

    // Muestra la ruta de trabajo para debugging
    TraceLog(LOG_INFO, "Working Directory: %s", GetWorkingDirectory());

    // Cargar textura desde assets/
    Texture2D sprite = LoadTexture("assets/pngwing.com.png");
    if (sprite.id == 0)
    {
        TraceLog(LOG_ERROR, "No se pudo cargar 'assets/pngwing.com.png'. Verifica que exista en la carpeta de salida.");
        CloseWindow();
        return -1;
    }

    SetTextureFilter(sprite, TEXTURE_FILTER_BILINEAR);

    // Propiedades de los sprites
    Vector2 posicion1 = { 200, 225 };
    float escala1 = 0.2f;
    float rotacion1 = 0.0f;
    Color color1 = WHITE;

    Vector2 posicion2 = { 550, 225 };
    float escala2 = 0.2f;
    float rotacion2 = 0.0f;
    Color color2 = RED;

    float velocidad = 200.0f; // velocidad en px por segundo
    bool swapVisual = false;

    float delta = 0.0f;

    while (!WindowShouldClose())
    {
        delta = GetFrameTime();

        // Movimiento libre del sprite 1
        if (IsKeyDown(KEY_RIGHT)) posicion1.x += velocidad * delta;
        if (IsKeyDown(KEY_LEFT))  posicion1.x -= velocidad * delta;
        if (IsKeyDown(KEY_UP))    posicion1.y -= velocidad * delta;
        if (IsKeyDown(KEY_DOWN))  posicion1.y += velocidad * delta;

        // Mantener dentro de la pantalla
        if (posicion1.x < 0) posicion1.x = 0;
        if (posicion1.y < 0) posicion1.y = 0;
        if (posicion1.x > GetScreenWidth()) posicion1.x = GetScreenWidth();
        if (posicion1.y > GetScreenHeight()) posicion1.y = GetScreenHeight();


        // Rotación automática sprite2
        rotacion2 += 50.0f * delta;
        if (rotacion2 >= 360.0f) rotacion2 -= 360.0f;

        // Swap visual con Espacio
        if (IsKeyPressed(KEY_SPACE))
        {
            swapVisual = !swapVisual;
            if (swapVisual)
            {
                color1 = GREEN;
                escala1 = 3.0f;
                rotacion1 = 45.0f;
            }
            else
            {
                color1 = WHITE;
                escala1 = 2.0f;
                rotacion1 = 0.0f;
            }
        }

        BeginDrawing();
        ClearBackground(fondo);

        DrawTextureEx(sprite, posicion1, rotacion1, escala1, color1);
        DrawTextureEx(sprite, posicion2, rotacion2, escala2, color2);

        DrawText(TextFormat("Sprite 1 -> Pos(%.0f, %.0f) Escala: %.1f Rot: %.1f",
            posicion1.x, posicion1.y, escala1, rotacion1), 20, 20, 18, texto);

        DrawText(TextFormat("Sprite 2 -> Pos(%.0f, %.0f) Escala: %.1f Rot: %.1f",
            posicion2.x, posicion2.y, escala2, rotacion2), 20, 50, 18, texto);

        DrawText("Usa las FLECHAS para mover libremente | ESPACIO para cambiar propiedades",
            20, 410, 18, Fade(texto, 0.8f));

        EndDrawing();
    }

    UnloadTexture(sprite);
    CloseWindow();

    return 0;
}
