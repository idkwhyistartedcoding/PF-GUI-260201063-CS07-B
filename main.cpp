#include "raylib.h"
#include <cstdio>
#include <string>

const int ROWS = 24;
const int COLS = 24;
const int PALETTE_SIZE = 9;

// 1D color names
const std::string COLOR_NAMES[PALETTE_SIZE] = {
    "Deep Space",
    "Hull White",
    "Solar Orange",
    "Laser Crimson",
    "Plasma Blue",
    "Engine Gold",
    "Cyber Purple",
    "Metallic Grey",
    "Shield Cyan"
};

// Switch-based color mapper
Color MapColor(int code) {
    switch (code) {
        case 0: return Color{15, 20, 28, 255};      // Dark Deep Space (Background)
        case 1: return RAYWHITE;                   // White
        case 2: return Color{240, 128, 48, 255};    // Orange
        case 3: return Color{210, 55, 65, 255};     // Crimson
        case 4: return Color{45, 165, 245, 255};    // Blue
        case 5: return Color{245, 195, 35, 255};    // Gold
        case 6: return Color{135, 80, 185, 255};    // Purple
        case 7: return Color{140, 155, 175, 255};   // Grey
        case 8: return Color{75, 205, 230, 255};    // Cyan
        default: return MAGENTA;
    }
}

// Dynamic pixel counter
void CountPixels(const int grid[ROWS][COLS], int counts[PALETTE_SIZE]) {
    for (int i = 0; i < PALETTE_SIZE; i++) {
        counts[i] = 0;
    }
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int code = grid[r][c];
            if (code >= 0 && code < PALETTE_SIZE) {
                counts[code]++;
            }
        }
    }
}

void DrawBox(int x, int y, int w, int h, Color fill, Color border) {
    DrawRectangle(x, y, w, h, fill);
    DrawRectangleLines(x, y, w, h, border);
}

int main() {
    const int screenWidth = 1120;
    const int screenHeight = 760;

    InitWindow(screenWidth, screenHeight, "Pixel Art Gallery Card [Raylib]");
    SetTargetFPS(60);

    const std::string title = "CRYSTAL HOURGLASS";
    const std::string theme = "Theme: Temporal Relic Gallery (24x24 Color-by-Number)";
    const std::string studentName = "Muhammad Noor ul Hassan";
    const std::string rollNo = "260201063";
    const std::string section = "CS07-B";
    const std::string cardLabel = "Card #02";

    int grid[ROWS][COLS] = {
        {0,0,0,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,0,0,0},
        {0,0,0,0,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,0,0,0},
        {0,0,0,0,0,8,1,8,8,8,8,8,8,8,8,8,8,1,8,0,0,0,0,0},
        {0,0,0,0,0,0,8,2,2,2,2,2,2,2,2,2,2,8,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,8,2,2,2,2,2,2,2,2,8,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,8,2,2,5,5,2,2,8,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,8,2,5,5,2,8,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,8,5,5,8,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,5,5,5,5,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,5,1,1,5,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,8,5,5,8,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,8,6,5,5,6,8,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,8,6,6,5,5,6,6,8,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,8,6,6,6,6,6,6,6,6,8,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,8,6,6,4,4,4,4,4,4,6,6,8,0,0,0,0,0,0},
        {0,0,0,0,0,8,6,6,4,4,4,4,4,4,4,4,6,6,8,0,0,0,0,0},
        {0,0,0,0,0,8,1,6,4,4,3,3,3,3,4,4,6,1,8,0,0,0,0,0},
        {0,0,0,0,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,0,0,0},
        {0,0,0,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    };

    int counts[PALETTE_SIZE];
    CountPixels(grid, counts);

    int totalCells = ROWS * COLS;
    int artworkPixels = totalCells - counts[0];
    int colorsUsed = 0;
    for (int i = 0; i < PALETTE_SIZE; i++) {
        if (counts[i] > 0) colorsUsed++;
    }

    Color bgWindow = Color{11, 18, 28, 255};
    Color boxFill = Color{18, 29, 44, 255};
    Color borderCol = Color{72, 102, 138, 255};
    Color gridLine = Color{36, 52, 74, 255};
    Color accentCol = Color{92, 198, 232, 255};

    int margin = 16;
    int pad = 14;

    int outerX = margin;
    int outerY = margin;
    int outerW = screenWidth - 2 * margin;
    int outerH = screenHeight - 2 * margin;

    int headerX = outerX + pad;
    int headerY = outerY + pad;
    int headerW = outerW - 2 * pad;
    int headerH = 104;

    int footerH = 58;
    int footerX = outerX + pad;
    int footerW = outerW - 2 * pad;
    int footerY = outerY + outerH - pad - footerH;

    int midY = headerY + headerH + pad;
    int midH = footerY - midY - pad;
    int gap = 18;

    int canvasBoxX = outerX + pad;
    int canvasBoxW = 568;
    int canvasBoxY = midY;
    int canvasBoxH = midH;

    int legendBoxX = canvasBoxX + canvasBoxW + gap;
    int legendBoxW = (outerX + outerW - pad) - legendBoxX;
    int legendBoxY = midY;
    int legendBoxH = midH;

    int cellSize = 20;
    int gridPixelW = COLS * cellSize;
    int gridPixelH = ROWS * cellSize;
    int gridOriginX = canvasBoxX + (canvasBoxW - gridPixelW) / 2;
    int gridOriginY = canvasBoxY + 52;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(bgWindow);

        // 1. Outer Frame
        DrawRectangleLines(outerX, outerY, outerW, outerH, borderCol);

        // 2. Header Box
        DrawBox(headerX, headerY, headerW, headerH, boxFill, borderCol);
        DrawText(title.c_str(), headerX + 20, headerY + 18, 30, RAYWHITE);
        DrawText(theme.c_str(), headerX + 20, headerY + 60, 20, accentCol);

        // 3. Pixel Art Canvas Box
        DrawBox(canvasBoxX, canvasBoxY, canvasBoxW, canvasBoxH, boxFill, borderCol);
        const char* canvasLabel = "24x24 PIXEL ART CANVAS";
        int labelW = MeasureText(canvasLabel, 20);
        DrawText(canvasLabel, canvasBoxX + (canvasBoxW - labelW) / 2, canvasBoxY + 18, 20, RAYWHITE);

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                int x = gridOriginX + c * cellSize;
                int y = gridOriginY + r * cellSize;
                DrawRectangle(x, y, cellSize, cellSize, MapColor(grid[r][c]));
                DrawRectangleLines(x, y, cellSize, cellSize, gridLine);
            }
        }

        // 4. Color Legend & Stats Box
        DrawBox(legendBoxX, legendBoxY, legendBoxW, legendBoxH, boxFill, borderCol);
        DrawText("COLOR LEGEND", legendBoxX + 22, legendBoxY + 18, 22, RAYWHITE);

        int rowStartY = legendBoxY + 60;
        int rowStep = 34;
        for (int i = 0; i < PALETTE_SIZE; i++) {
            int ry = rowStartY + i * rowStep;
            Color swatch = MapColor(i);

            DrawRectangle(legendBoxX + 24, ry, 24, 24, swatch);
            DrawRectangleLines(legendBoxX + 24, ry, 24, 24, RAYWHITE);

            char labelBuf[128];
            std::snprintf(labelBuf, sizeof(labelBuf), "%d - %s", i, COLOR_NAMES[i].c_str());
            DrawText(labelBuf, legendBoxX + 62, ry + 3, 20, RAYWHITE);

            char countBuf[32];
            std::snprintf(countBuf, sizeof(countBuf), "%d px", counts[i]);
            int cw = MeasureText(countBuf, 20);
            DrawText(countBuf, legendBoxX + legendBoxW - 24 - cw, ry + 3, 20, accentCol);
        }

        int divY = rowStartY + PALETTE_SIZE * rowStep + 14;
        DrawLine(legendBoxX + 22, divY, legendBoxX + legendBoxW - 22, divY, borderCol);

        char stat1[64], stat2[64], stat3[64];
        std::snprintf(stat1, sizeof(stat1), "Total Grid Cells: %d", totalCells);
        std::snprintf(stat2, sizeof(stat2), "Artwork Pixels (1-8): %d px", artworkPixels);
        std::snprintf(stat3, sizeof(stat3), "Colors Used: %d (Codes 0-%d)", colorsUsed, PALETTE_SIZE - 1);

        DrawText(stat1, legendBoxX + 22, divY + 16, 19, LIGHTGRAY);
        DrawText(stat2, legendBoxX + 22, divY + 44, 19, LIGHTGRAY);
        DrawText(stat3, legendBoxX + 22, divY + 72, 19, LIGHTGRAY);

        // 5. Footer Box
        DrawBox(footerX, footerY, footerW, footerH, boxFill, borderCol);
        char footerLeft[256];
        std::snprintf(
            footerLeft,
            sizeof(footerLeft),
            "Student: %s  |  Roll No: %s  |  Section: %s",
            studentName.c_str(),
            rollNo.c_str(),
            section.c_str()
        );
        DrawText(footerLeft, footerX + 20, footerY + 18, 20, LIGHTGRAY);

        int cardW = MeasureText(cardLabel.c_str(), 20);
        DrawText(cardLabel.c_str(), footerX + footerW - 20 - cardW, footerY + 18, 20, accentCol);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
