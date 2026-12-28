#ifndef HDSCREENS_HPP__
#define HDSCREENS_HPP__

// High resolution version of the title and players screens.
//
// The game still draws its own 320x200 picture. When this picture is one of
// the known screens, the new art is shown instead and everything the game
// drew on top of the original background (names, messages, scroller) is kept.
// Without Assets/hd/screens.zip, the original screens are used.

#include <SDL.h>
#include <minizip/unzip.h>
#include <string.h>
#include <string>
#include <vector>
#include "mrboom.h"
#include "common.hpp"
#include "xbrz.h"

struct HdScreen
{
   const char *file;
   unsigned int heapOffset; // original background, 320x200
   int paletteSum;          // sum of the palette when fully visible, for the fades
   SDL_Surface *art;
   std::vector<uint32_t> scaled;
};

static HdScreen hdScreens[] = {
    {"title.bmp", 0x0ea600, 21242, NULL, std::vector<uint32_t>()},
    {"players.bmp", 0x03e800, 23002, NULL, std::vector<uint32_t>()}};

// Players screen: the game writes in 8 areas of its own picture, which are moved
// to the middle of the cards of the new art.
#define CARDS_BOTTOM 186 // below: scroller, not moved
#define CARD_TEXT_WIDTH 50
#define CARD_TEXT_HEIGHT 30
#define CARD_TEXT_ZOOM 5 // in the 1920x1200 art; 6 would be the size of the rest
static const int cardCenters[8][2] = { // in the 1920x1200 art
    {272, 567}, {728, 568}, {1187, 568}, {1645, 568},
    {270, 962}, {728, 962}, {1188, 962}, {1650, 962}};
// Text of each card, in a dark version of the colour of its frame
static const uint32_t cardColors[8] = {
    0x5a6078, 0x1c1c26, 0xc4101c, 0xc81e8a,
    0x0a3fc4, 0x0072b0, 0x0a7a22, 0x966400};

#define NB_HD_SCREENS (sizeof(hdScreens) / sizeof(hdScreens[0]))

static SDL_Surface *loadHdScreen(unzFile zip, const char *file)
{
   unz_file_info info;
   SDL_Surface *result = NULL;

   if ((unzLocateFile(zip, file, 0) != UNZ_OK) ||
       (unzGetCurrentFileInfo(zip, &info, NULL, 0, NULL, 0, NULL, 0) != UNZ_OK) ||
       (info.uncompressed_size == 0) || (info.uncompressed_size > 32 * 1024 * 1024) ||
       (unzOpenCurrentFile(zip) != UNZ_OK))
   {
      return NULL;
   }
   std::vector<char> data(info.uncompressed_size);
   if (unzReadCurrentFile(zip, &data[0], data.size()) == (int)data.size())
   {
      SDL_Surface *bmp = SDL_LoadBMP_RW(SDL_RWFromConstMem(&data[0], data.size()), 1);
      if (bmp != NULL)
      {
         result = SDL_ConvertSurfaceFormat(bmp, SDL_PIXELFORMAT_ARGB8888, 0);
         SDL_FreeSurface(bmp);
      }
   }
   unzCloseCurrentFile(zip);
   return result;
}

static void loadHdScreens()
{
   char *base = SDL_GetBasePath();
   std::string path = std::string(base ? base : "") + "Assets/hd/screens.zip";
   SDL_free(base);
   unzFile zip = unzOpen(path.c_str());

   if (zip == NULL)
   {
      log_info("%s not found, using the original screens\n", path.c_str());
      return;
   }
   for (unsigned int i = 0; i < NB_HD_SCREENS; i++)
   {
      hdScreens[i].art = loadHdScreen(zip, hdScreens[i].file);
   }
   unzClose(zip);
}

static HdScreen *findHdScreen()
{
   for (unsigned int i = 0; i < NB_HD_SCREENS; i++)
   {
      int same = 0;

      if (hdScreens[i].art == NULL)
      {
         continue;
      }
      for (int p = 0; p < WIDTH * HEIGHT; p += 7)
      {
         same += (m.vgaRam[p] == m.heap[hdScreens[i].heapOffset + p]);
      }
      if (same > (WIDTH * HEIGHT / 7) * 6 / 10)
      {
         return &hdScreens[i];
      }
   }
   return NULL;
}

static inline uint32_t fadeColor(uint32_t color, int fade)
{
   return ((((color & 0xff00ff) * fade) >> 8) & 0xff00ff) | ((((color & 0x00ff00) * fade) >> 8) & 0x00ff00);
}

static inline void blendPixel(uint32_t *trg, uint32_t color, uint32_t a)
{
   uint32_t out = 0;
   for (int shift = 0; shift <= 16; shift += 8)
   {
      out |= ((((*trg >> shift) & 255) * (255 - a) + ((color >> shift) & 255) * a) / 255) << shift;
   }
   *trg = out;
}

static void renderCardTexts(const uint32_t *alpha, uint32_t *trg, int factor, int fade)
{
   const int w = WIDTH * factor, h = HEIGHT * factor;
   const int tw = CARD_TEXT_WIDTH * CARD_TEXT_ZOOM * factor / 6;
   const int th = CARD_TEXT_HEIGHT * CARD_TEXT_ZOOM * factor / 6;

   for (int card = 0; card < 8; card++)
   {
      const uint32_t color = fadeColor(cardColors[card], fade);
      const int sx = (11 + 80 * (card % 4)) * factor, sy = (75 + 71 * (card / 4)) * factor;
      const int dx = cardCenters[card][0] * factor / 6 - tw / 2;
      const int dy = cardCenters[card][1] * factor / 6 - th / 2;

      for (int y = 0; y < th; y++)
      {
         for (int x = 0; x < tw; x++)
         {
            // Bilinear, in 1/256 of a pixel
            const int fx = x * 256 * 6 / CARD_TEXT_ZOOM, fy = y * 256 * 6 / CARD_TEXT_ZOOM;
            const int px = sx + (fx >> 8), py = sy + (fy >> 8);
            if ((px + 1 >= w) || (py + 1 >= h) || (dx + x < 0) || (dx + x >= w) || (dy + y < 0) || (dy + y >= h))
            {
               continue;
            }
            const uint32_t *p = alpha + py * w + px;
            const int rx = fx & 255, ry = fy & 255;
            const uint32_t a = (((p[0] & 255) * (256 - rx) + (p[1] & 255) * rx) * (256 - ry) +
                                ((p[w] & 255) * (256 - rx) + (p[w + 1] & 255) * rx) * ry) >> 16;
            if (a != 0)
            {
               blendPixel(trg + (dy + y) * w + dx + x, color, a);
            }
         }
      }
   }
}

// src: what the game shows, 320x200. trg: factor times bigger.
// Returns false when the current picture has no high resolution version.
static bool renderHdScreen(const uint32_t *src, uint32_t *trg, int factor)
{
   static uint32_t mask[WIDTH * HEIGHT];
   static uint32_t ink[WIDTH * HEIGHT];
   static std::vector<uint32_t> alpha;
   HdScreen *screen = findHdScreen();

   if (screen == NULL)
   {
      return false;
   }
   const db *background = m.heap + screen->heapOffset;
   int sum = 0;

   for (int i = 0; i < NB_COLORS_PALETTE * 3; i++)
   {
      sum += m.vgaPalette[i];
   }
   int fade = sum >= screen->paletteSum ? 256 : sum * 256 / screen->paletteSum;

   for (int i = 0; i < WIDTH * HEIGHT; i++)
   {
      mask[i] = (m.vgaRam[i] != background[i]) ? 0xffffff : 0;
   }
   // Smooth edges: a pixel next to the text gets the colour of the text
   for (int y = 0; y < HEIGHT; y++)
   {
      for (int x = 0; x < WIDTH; x++)
      {
         int i = y * WIDTH + x;
         ink[i] = src[i];
         for (int dy = -1; (dy <= 1) && !mask[i]; dy++)
         {
            for (int dx = -1; dx <= 1; dx++)
            {
               int nx = x + dx, ny = y + dy;
               if ((nx >= 0) && (nx < WIDTH) && (ny >= 0) && (ny < HEIGHT) && mask[ny * WIDTH + nx])
               {
                  ink[i] = src[ny * WIDTH + nx];
               }
            }
         }
      }
   }
   int w = WIDTH * factor, h = HEIGHT * factor;
   alpha.resize(w * h);
   xbrz::scale(factor, mask, &alpha[0], WIDTH, HEIGHT, xbrz::ColorFormat::RGB);

   // Art at the size of the texture, computed once
   if ((int)screen->scaled.size() != w * h)
   {
      screen->scaled.resize(w * h);
      for (int y = 0; y < h; y++)
      {
         const uint32_t *art = (const uint32_t *)((const Uint8 *)screen->art->pixels + (y * screen->art->h / h) * screen->art->pitch);
         for (int x = 0; x < w; x++)
         {
            screen->scaled[y * w + x] = art[x * screen->art->w / w];
         }
      }
   }
   const uint32_t *art = &screen->scaled[0];

   if (fade == 256)
   {
      memcpy(trg, art, w * h * sizeof(uint32_t));
   }
   else
   {
      for (int i = 0; i < w * h; i++)
      {
         trg[i] = fadeColor(art[i], fade);
      }
   }
   // Then only what the game drew on top of the background
   int start = 0;
   if (screen == &hdScreens[1])
   {
      renderCardTexts(&alpha[0], trg, factor, fade);
      start = CARDS_BOTTOM * factor * w;
   }
   for (int i = start; i < w * h; i++)
   {
      uint32_t a = alpha[i] & 255;
      if (a != 0)
      {
         blendPixel(trg + i, ink[(i / w / factor) * WIDTH + (i % w) / factor], a);
      }
   }
   return true;
}

#endif
