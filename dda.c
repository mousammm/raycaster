/*
frame 0
  for x in 0..639:
      x = 0:
          rayDir = dir + plane * cameraX(-1)   // leftmost ray
          DDA march until hit → perpWallDist
          lineHeight = SCREEN_HEIGHT / perpWallDist
          drawStart = -lineHeight/2 + SCREEN_HEIGHT/2   // top y
          drawEnd   =  lineHeight/2 + SCREEN_HEIGHT/2   // bottom y
          DrawLine(0, drawStart, 0, drawEnd, color)
      x = 1:
          ... same with cameraX slightly larger ...
      ...
      x = 639:
          cameraX = +1                          // rightmost ray
          DrawLine(639, drawStart, 639, drawEnd, color)
 */
        for (int x = 0; x < SCREEN_WIDTH; ++x) {
            float cameraX = 2.0f * (float)x / (float)SCREEN_WIDTH - 1.0f;
            // x / SCREEN_WIDTH -> 0.0  ... 1.0 (normalize to unit range)
            // * 2.0            -> 0.0  ... 2.0 (stretch)
            // - 1.0            -> -1.0 ... +1.0 (shift to center)
            // cameraX is the screen-space X position, rescaled so the 
            // cameraX = -1; dir + plane * (-1)  dir - plane -> ray aimed at left edge of frustum
            // cameraX =  0; dir + plane * (0)   dir         -> ray aimed straight ahead
            // cameraX = +1; dir + plane * (+1)  dir + plane -> ray aimed at right edge

            // WHY do this so 
            // center   = dir,
            // edge ray = dir ± plane
            float rayDirX = dirX + planeX * cameraX;
            float rayDirY = dirY + planeY * cameraX;
            // rayDir is the dir of the ray at x from the player pos

            int mapX = (int)posX;
            int mapY = (int)posY;

            float deltaDistX = (rayDirX == 0) ? 1e30f : fabsf(1.0f / rayDirX);
            float deltaDistY = (rayDirY == 0) ? 1e30f : fabsf(1.0f / rayDirY);

            float sideDistX, sideDistY;
            int stepX, stepY;
            int hit = 0;
            int side;

            if (rayDirX < 0) { stepX = -1; sideDistX = (posX - mapX) * deltaDistX; }
            else             { stepX = 1; sideDistX = (mapX + 1.0f - posX) * deltaDistX; }
            if (rayDirY < 0) { stepY = -1; sideDistY = (posY - mapY) * deltaDistY; }
            else             { stepY = 1; sideDistY = (mapY + 1.0f - posY) * deltaDistY; }

            while (hit == 0) {
                if (sideDistX < sideDistY) { sideDistX += deltaDistX; mapX += stepX; side = 0; }
                else                       { sideDistY += deltaDistY; mapY += stepY; side = 1; }
                if (worldMap[mapY][mapX] > 0) hit = 1;
            }

            float perpWallDist;
            if (side == 0) perpWallDist = (sideDistX - deltaDistX);
            else           perpWallDist = (sideDistY - deltaDistY);

            int lineHeight = (int)(SCREEN_HEIGHT / perpWallDist);

            int drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2;
            if (drawEnd >= SCREEN_HEIGHT) drawEnd = SCREEN_HEIGHT - 1;

            Color wallColor = (side == 1) ? (Color){100, 0, 0, 255} : (Color){255, 0, 0, 255};
            _draw_line(pixels, x, drawStart, x, drawEnd, wallColor);
        }
