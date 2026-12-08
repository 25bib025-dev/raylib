#include "raylib.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_ORGANELLES 5

typedef struct {
    const char *id;
    const char *name;
    Color color;
    Vector2 dockPos;
    Vector2 currentPos;
    Vector2 targetPos;
    float radius;
    bool dragging;
    bool placed;
    const char *options[3];
    int correctOption;
} Organelle;

// Draw custom biological vector shapes for each organelle
void DrawOrganelleShape(int index, Vector2 pos, Color col) {
    int cx = (int)pos.x;
    int cy = (int)pos.y;

    switch (index) {
        case 0: // Nucleus (Envelope + Nucleolus)
            DrawCircle(cx, cy, 44, col);
            DrawCircleLines(cx, cy, 44, (Color){126, 34, 206, 255});
            DrawCircle(cx - 10, cy - 8, 15, (Color){233, 213, 255, 255});
            break;

        case 1: // Mitochondria (Bean shape + Cristae zig-zag)
            DrawEllipse(cx, cy, 42, 22, col);
            DrawEllipseLines(cx, cy, 42, 22, (Color){154, 52, 18, 255});
            DrawLineEx((Vector2){cx - 26, cy}, (Vector2){cx - 15, cy - 10}, 3, RAYWHITE);
            DrawLineEx((Vector2){cx - 15, cy - 10}, (Vector2){cx - 4, cy + 10}, 3, RAYWHITE);
            DrawLineEx((Vector2){cx - 4, cy + 10}, (Vector2){cx + 8, cy - 10}, 3, RAYWHITE);
            DrawLineEx((Vector2){cx + 8, cy - 10}, (Vector2){cx + 20, cy + 10}, 3, RAYWHITE);
            DrawLineEx((Vector2){cx + 20, cy + 10}, (Vector2){cx + 28, cy}, 3, RAYWHITE);
            break;

        case 2: // Golgi Apparatus (Stacked cisternae sacs)
            for (int i = -18; i <= 18; i += 12) {
                int w = 64 - abs(i);
                DrawRectangleRounded((Rectangle){cx - w / 2.0f, cy + i - 4, (float)w, 8}, 0.8f, 6, col);
            }
            break;

        case 3: // Ribosomes (Cluster of protein synthesis dots)
            DrawCircle(cx - 14, cy - 10, 8, col);
            DrawCircle(cx + 14, cy - 8, 8, col);
            DrawCircle(cx - 10, cy + 12, 8, col);
            DrawCircle(cx + 14, cy + 10, 8, col);
            DrawCircle(cx, cy, 8, col);
            break;

        case 4: // Vacuole (Storage sac with membrane highlight)
            DrawCircle(cx, cy, 36, col);
            DrawCircleLines(cx, cy, 36, (Color){3, 105, 161, 255});
            DrawCircleSectorLines((Vector2){cx, cy}, 24, 200, 310, 12, RAYWHITE);
            break;
    }
}

int main(void) {
    const int screenWidth = 1000;
    const int screenHeight = 640;

    InitWindow(screenWidth, screenHeight, "Cell Explorer: C Visual Drag & Function Match");
    SetTargetFPS(60);

    Organelle organelles[NUM_ORGANELLES] = {
        {
            "nucleus", "Nucleus", (Color){192, 132, 252, 255},
            {125, 130}, {125, 130}, {590, 320}, 48.0f, false, false,
            {
                "1. Stores DNA and regulates gene expression & cell division.",
                "2. Generates ATP energy via cellular respiration.",
                "3. Digests cellular waste and foreign bacteria."
            }, 0
        },
        {
            "mito", "Mitochondria", (Color){251, 146, 60, 255},
            {125, 235}, {125, 235}, {440, 210}, 44.0f, false, false,
            {
                "1. Synthesizes lipids and detoxifies chemicals.",
                "2. Produces ATP energy through cellular respiration.",
                "3. Controls movement of substances across the membrane."
            }, 1
        },
        {
            "golgi", "Golgi Apparatus", (Color){74, 222, 128, 255},
            {125, 340}, {125, 340}, {740, 410}, 44.0f, false, false,
            {
                "1. Converts sunlight into chemical glucose.",
                "2. Provides rigid support outside the cell membrane.",
                "3. Modifies, sorts, and packages proteins for secretion."
            }, 2
        },
        {
            "ribo", "Ribosomes", (Color){244, 114, 182, 255},
            {125, 445}, {125, 445}, {730, 200}, 38.0f, false, false,
            {
                "1. Translates mRNA into polypeptide protein chains.",
                "2. Maintains water balance and turgor pressure.",
                "3. Organizes microtubules during mitosis."
            }, 0
        },
        {
            "vacuole", "Vacuole", (Color){56, 189, 248, 255},
            {125, 550}, {125, 550}, {450, 440}, 42.0f, false, false,
            {
                "1. Replicates DNA prior to cell division.",
                "2. Stores water, nutrients, ions, and isolates waste.",
                "3. Synthesizes ATP directly from sunlight."
            }, 1
        }
    };

    int score = 0;
    int completed = 0;
    int activeDragIdx = -1;
    int quizIdx = -1;
    const char *feedbackMsg = "";
    Color feedbackColor = WHITE;
    int feedbackFrames = 0;

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

        // Update feedback timer
        if (feedbackFrames > 0) {
            feedbackFrames--;
            if (feedbackFrames == 0) {
                quizIdx = -1;
                feedbackMsg = "";
            }
        }

        // Mouse Input Handling
        if (quizIdx == -1) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                // Check Restart Button if complete
                if (completed == NUM_ORGANELLES) {
                    Rectangle restartBtn = {510, 565, 160, 40};
                    if (CheckCollisionPointRec(mouse, restartBtn)) {
                        score = 0;
                        completed = 0;
                        for (int i = 0; i < NUM_ORGANELLES; i++) {
                            organelles[i].currentPos = organelles[i].dockPos;
                            organelles[i].placed = false;
                        }
                    }
                }

                // Pick up organelle
                for (int i = NUM_ORGANELLES - 1; i >= 0; i--) {
                    if (!organelles[i].placed && CheckCollisionPointCircle(mouse, organelles[i].currentPos, organelles[i].radius)) {
                        organelles[i].dragging = true;
                        activeDragIdx = i;
                        break;
                    }
                }
            }

            if (activeDragIdx != -1) {
                organelles[activeDragIdx].currentPos = mouse;

                if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                    float dist = hypotf(mouse.x - organelles[activeDragIdx].targetPos.x,
                                        mouse.y - organelles[activeDragIdx].targetPos.y);
                    if (dist <= organelles[activeDragIdx].radius + 15.0f) {
                        // Snap into target slot and open quiz
                        organelles[activeDragIdx].currentPos = organelles[activeDragIdx].targetPos;
                        organelles[activeDragIdx].placed = true;
                        score += 50;
                        quizIdx = activeDragIdx;
                    } else {
                        // Return to dock
                        organelles[activeDragIdx].currentPos = organelles[activeDragIdx].dockPos;
                        score = (score >= 10) ? (score - 10) : 0;
                    }
                    organelles[activeDragIdx].dragging = false;
                    activeDragIdx = -1;
                }
            }
        } else if (feedbackFrames == 0 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            // Handle Quiz Selection
            for (int opt = 0; opt < 3; opt++) {
                Rectangle optRect = {230, 250 + opt * 70, 540, 52};
                if (CheckCollisionPointRec(mouse, optRect)) {
                    if (opt == organelles[quizIdx].correctOption) {
                        score += 50;
                        completed++;
                        feedbackMsg = "Correct! +50 Points";
                        feedbackColor = (Color){34, 197, 94, 255};
                        feedbackFrames = 45;
                    } else {
                        score = (score >= 15) ? (score - 15) : 0;
                        feedbackMsg = "Incorrect function (-15 pts). Try again!";
                        feedbackColor = (Color){239, 68, 68, 255};
                    }
                }
            }
        }

        // --- RENDER ---
        BeginDrawing();
        ClearBackground((Color){12, 20, 38, 255});

        // Top Bar
        DrawText("Cell Explorer: C Visual Drag & Function Match", 25, 18, 24, (Color){56, 189, 248, 255});
        DrawText(TextFormat("Score: %d / 500  |  Completed: %d / 5", score, completed), 650, 22, 18, RAYWHITE);

        // Left Organelle Dock
        DrawRectangleRounded((Rectangle){25, 65, 200, 550}, 0.08f, 10, (Color){22, 34, 58, 255});
        DrawText("Organelle Bank", 62, 78, 17, (Color){148, 163, 184, 255});

        // Eukaryotic Cell Membrane & Cytoplasm
        DrawEllipse(600, 335, 355, 265, (Color){56, 189, 248, 255});
        DrawEllipse(600, 335, 342, 252, (Color){20, 42, 82, 255});

        // Draw Drop Target Zones
        for (int i = 0; i < NUM_ORGANELLES; i++) {
            if (!organelles[i].placed) {
                bool hover = (activeDragIdx == i) &&
                             (hypotf(organelles[i].currentPos.x - organelles[i].targetPos.x,
                                     organelles[i].currentPos.y - organelles[i].targetPos.y) <= organelles[i].radius + 15.0f);
                DrawCircleV(organelles[i].targetPos, organelles[i].radius, hover ? (Color){30, 64, 125, 255} : (Color){16, 33, 66, 255});
                DrawCircleLines
