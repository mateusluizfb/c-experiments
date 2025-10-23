#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>

int main() {
  int width = 500;
  int height = 500;
  int bytesPerPixel = 4; // RGBx - 32 bits per pixel, also called word, where x is unused/ignored for alignment

  SDL_Init(SDL_INIT_VIDEO);

  int winWidth = 500;
  int winHeight = 500;
  SDL_Window *win = SDL_CreateWindow("Bitmap Viewer", 100, 100, winWidth, winHeight, SDL_WINDOW_SHOWN);

  SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, width, height);

  uint8_t *bitmap = (uint8_t *) malloc(width * height * bytesPerPixel);
  int stride = width * bytesPerPixel;
  uint8_t *rowPtr = bitmap;

  int xOffset = 0;
  int yOffset = 0;
  int quit = 0;

  while (!quit) {
    for (int y = 0; y < height; y++)
    {
      for (int x = 0; x < width; x++)
      {
        int index = y * stride + x * bytesPerPixel;

        // printf("Pixel (%d, %d) - Index: %d - Address: %p (byte), %ld (bit)\n", x, y, index, &bitmap[index], (long)(&bitmap[index]) * 8);
        bitmap[index + 0] = 0x00; // X

        // printf("Pixel (%d, %d) - Index: %d - Address: %p (byte), %ld (bit)\n", x, y, index, &bitmap[index + 1], (long)(&bitmap[index + 1]) * 8);
        bitmap[index + 1] = (x + xOffset); // B

        // printf("Pixel (%d, %d) - Index: %d - Address: %p (byte), %ld (bit)\n", x, y, index, &bitmap[index + 2], (long)(&bitmap[index + 2]) * 8);
        bitmap[index + 2] = y; // G

        // printf("Pixel (%d, %d) - Index: %d - Address: %p (byte), %ld (bit)\n", x, y, index, &bitmap[index + 3], (long)(&bitmap[index + 3]) * 8);
        bitmap[index + 3] = 0x00; // R
      }
      rowPtr += stride;
    }
    
    SDL_UpdateTexture(tex, NULL, bitmap, stride);

    SDL_Event e;
    SDL_Rect destRect = {0, 0, winWidth, winHeight};

    while (SDL_PollEvent(&e))
    {
      if (e.type == SDL_QUIT)
        quit = 1;
    }
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, NULL, &destRect);
    SDL_RenderPresent(ren);

    xOffset++;
    yOffset++;
  }

  free(bitmap);

  SDL_DestroyTexture(tex);
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
