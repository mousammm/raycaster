#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>
#include <stdbool.h>

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <style_candy.h>

#define SCREEN_WIDTH    640
#define SCREEN_HEIGHT   480 
#define MAP_WIDTH       8
#define MAP_HEIGHT      8

int worldMap[MAP_HEIGHT][MAP_WIDTH] = {
  {1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,1},
  {1,0,1,1,0,1,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,1,0,1},
  {1,0,1,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1}
};

float posX   = 3.5f,  posY   = 3.5f;
float dirX   = -1.0f, dirY   = 0.0f;
float planeX = 0.0f,  planeY = 0.66f;

void _clear_background(Color *pixels, Color color)
{
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; ++i) pixels[i] = BLACK;
}

void _draw_pixel(Color *pixels, int x, int y, Color color)
{
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        pixels[y * SCREEN_WIDTH + x] = color;
    }
}

void _draw_line(Color *pixels, int startX, int startY, int endX, int endY, Color color)
{
    int dx = abs(endX - startX);
    int sx = (startX < endX) ? 1 : -1;
    int dy = -abs(endY - startY);
    int sy = (startY < endY) ? 1 : -1;
    int err = dx + dy;

    while (1) {
        _draw_pixel(pixels, startX, startY, color);

        if (startX == endX && startY == endY) {
            break;
        }

        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            startX += sx;
        }
        if (e2 <= dx) {
            err += dx;
            startY += sy;
        }
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, NULL);
    GuiLoadStyleDefault();
    GuiLoadStyleCandy();
    SetTargetFPS(100);

    Color *pixels = calloc((size_t)SCREEN_WIDTH * SCREEN_HEIGHT, sizeof(Color));
    Image img = { pixels, SCREEN_WIDTH, SCREEN_HEIGHT, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    Texture2D tex = LoadTextureFromImage(img);

    bool more_opt_toggle = false;
    bool toggle_map_edit = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        float moveSpeed = dt * 4.0f;
        float rotSpeed  = dt * 3.0f;

        #include "./controls.c"
        #include "./dda.c"

        UpdateTexture(tex, pixels); // send the updated pixels to gpu
        BeginDrawing();
            _clear_background(pixels, BLACK);
            DrawTexture(tex, 0, 0, WHITE);

            /* UI Overlay */
            char fps_buff[16];
            char pos_buff[100];
            char dir_buff[100];
            char plane_buff[100];

            snprintf(fps_buff, sizeof(fps_buff), "FPS: %d", GetFPS());
            snprintf(pos_buff, sizeof(pos_buff), "posX: %f, posY: %f", posX, posY);
            snprintf(dir_buff, sizeof(dir_buff), "dirX: %f, dirY: %f", dirX, dirY);
            snprintf(plane_buff, sizeof(plane_buff), "planeX: %f, planeY: %f", planeX, planeY);

            GuiLabel((Rectangle){ 0,  0, 120, 10 }, fps_buff);
            GuiLabel((Rectangle){ 0, 10, 300, 10 }, pos_buff);
            GuiLabel((Rectangle){ 0, 20, 300, 10 }, dir_buff);
            GuiLabel((Rectangle){ 0, 30, 300, 10 }, plane_buff);

            GuiToggle((Rectangle){SCREEN_WIDTH-50, 0, 50, 15}, "MAP", &toggle_map_edit);
            if (toggle_map_edit) {
                Rectangle panel = { SCREEN_WIDTH/2 - 300/2, SCREEN_HEIGHT/2 -300/2, 300, 300 };
                GuiGroupBox(panel, NULL);
            
                int padding = 20;
                int tileSize = (panel.width - padding * 2) / MAP_WIDTH;
            
                for (int y = 0; y < MAP_HEIGHT; y++) {
                    for (int x = 0; x < MAP_WIDTH; x++) {
                        Rectangle cell = {
                            panel.x + padding + (x * tileSize),
                            panel.y + padding + (y * tileSize),
                            tileSize - 1,
                            tileSize - 1
                        };
            
                        if (GuiButton(cell, worldMap[y][x] ? "1" : "0")) {
                            worldMap[y][x] = !worldMap[y][x];
                        }
                    }
                }
            }

        EndDrawing();
    }

    UnloadTexture(tex);
    free(pixels);
    CloseWindow();
    return 0;
}
