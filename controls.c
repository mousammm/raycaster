        if (IsKeyDown(KEY_W)) {
            if (worldMap[(int)posY][(int)(posX + dirX * moveSpeed)] == 0) posX += dirX * moveSpeed;
            if (worldMap[(int)(posY + dirY * moveSpeed)][(int)posX] == 0) posY += dirY * moveSpeed;
        }
        if (IsKeyDown(KEY_S)) {
            if (worldMap[(int)posY][(int)(posX - dirX * moveSpeed)] == 0) posX -= dirX * moveSpeed;
            if (worldMap[(int)(posY - dirY * moveSpeed)][(int)posX] == 0) posY -= dirY * moveSpeed;
        }
        if (IsKeyDown(KEY_A)) {
            float oldDirX = dirX;
            dirX = dirX * cosf(rotSpeed) - dirY * sinf(rotSpeed);
            dirY = oldDirX * sinf(rotSpeed) + dirY * cosf(rotSpeed);
            float oldPlaneX = planeX;
            planeX = planeX * cosf(rotSpeed) - planeY * sinf(rotSpeed);
            planeY = oldPlaneX * sinf(rotSpeed) + planeY * cosf(rotSpeed);
        }
        if (IsKeyDown(KEY_D)) {
            float oldDirX = dirX;
            dirX = dirX * cosf(-rotSpeed) - dirY * sinf(-rotSpeed);
            dirY = oldDirX * sinf(-rotSpeed) + dirY * cosf(-rotSpeed);
            float oldPlaneX = planeX;
            planeX = planeX * cosf(-rotSpeed) - planeY * sinf(-rotSpeed);
            planeY = oldPlaneX * sinf(-rotSpeed) + planeY * cosf(-rotSpeed);
        }
