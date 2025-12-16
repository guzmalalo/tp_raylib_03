#include "raylib.h"
#include <stdbool.h>

int main(void) {

    const int L = 400;
    const int H = 400;

    InitWindow(L, H, "ECE RAYLIB - Exercice 2103");
    SetTargetFPS(60);

    // -------------------------------------------
    // Rectangle initial placé au centre
    // -------------------------------------------
    Rectangle rect = {
        L/2 - 50,   // x
        H/2 - 30,   // y
        100,        // largeur
        60          // hauteur
    };

    // Variables pour le drag & drop
    bool dragging = false;
    Vector2 offset = {0, 0};

    while (!WindowShouldClose()) {

        // -------------------------------------------
        // Déplacement au clavier
        // -------------------------------------------
        if (IsKeyDown(KEY_RIGHT)) rect.x += 5;
        if (IsKeyDown(KEY_LEFT))  rect.x -= 5;
        if (IsKeyDown(KEY_UP))    rect.y -= 5;
        if (IsKeyDown(KEY_DOWN))  rect.y += 5;

        // -------------------------------------------
        // Déplacement à la souris (drag & drop)
        // -------------------------------------------
        Vector2 mouse = GetMousePosition();

        // Début du drag : clic dans le rectangle
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
            CheckCollisionPointRec(mouse, rect)) {
            dragging = true;
            offset.x = mouse.x - rect.x;
            offset.y = mouse.y - rect.y;
        }

        // Arrêter de drag quand on relâche
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            dragging = false;
        }

        // Si on est en train de dragger, on suit la souris
        if (dragging) {
            rect.x = mouse.x - offset.x;
            rect.y = mouse.y - offset.y;
        }

        // -------------------------------------------
        // Empêcher le rectangle de sortir de la fenêtre
        // -------------------------------------------
        if (rect.x < 0) rect.x = 0;
        if (rect.y < 0) rect.y = 0;
        if (rect.x + rect.width > L)  rect.x = L - rect.width;
        if (rect.y + rect.height > H) rect.y = H - rect.height;

        // -------------------------------------------
        // Dessin
        // -------------------------------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleRec(rect, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
