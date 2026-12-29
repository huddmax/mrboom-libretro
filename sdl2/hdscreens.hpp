#ifndef HDSCREENS_HPP__
#define HDSCREENS_HPP__

// High resolution version of the title, players, medals, draw and victory screens.
//
// The game still draws its own 320x200 picture. When this picture is one of
// the known screens, the new art is shown instead and everything the game
// drew on top of the original background (names, messages, scroller) is kept.
// Without Assets/hd/screens.zip, the original screens are used.

#include <SDL.h>
#include <minizip/unzip.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <string>
#include <vector>
#include "mrboom.h"
#include "common.hpp"
#include "MrboomHelper.hpp"
#include "characters.hpp"
#include "powers.hpp"
#include "xbrz.h"

struct HdScreen
{
   const char *file;
   unsigned int heapOffsets[4]; // original backgrounds, 320x200 (0: none)
   const db *palette;           // palette when fully visible, for the fades
   SDL_Surface *art;
   std::vector<uint32_t> scaled;
};

static HdScreen hdScreens[] = {
    {"title.bmp", {0x0ea600}, m.pal_pic2, NULL, std::vector<uint32_t>()},
    {"players.bmp", {0x03e800}, m.pal, NULL, std::vector<uint32_t>()},
    {"victory.bmp", {704000, 768000, 832000, 896000}, m.pal_vic, NULL, std::vector<uint32_t>()},
    {"medals.bmp", {64000 * 7, 1582080 + 64000, 1582080 + 64000 * 2}, m.pal_med, NULL, std::vector<uint32_t>()},
    {"medals.bmp", {64000 * 5, 64000 * 6}, m.pal_draw, NULL, std::vector<uint32_t>()}};
enum
{
   SCREEN_TITLE,
   SCREEN_PLAYERS,
   SCREEN_VICTORY,
   SCREEN_MEDALS,
   SCREEN_DRAW
};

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
    0x5a6078, 0xc81e8a, 0xc4101c, 0x1c1c26,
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

// The players, drawn over the picture in high resolution, by character.
// playerN.bmp: cells of 256x256. Rows: front, right, left, back (standing, step A
// and step B) and the 8 frames of the defeat.
// mountN.bmp: player and mount, cells of 384x384 at the same scale. Same rows.
// Columns: standing, step A, step B, crouching, jumping and the mount alone, defeated.
#define PLAYER_CELL 256
#define PLAYER_FEET 240 // bottom of the feet in the cell
#define PLAYER_SIZE 26  // size of a cell in the 320x200 picture
#define MOUNT_CELL 384
#define MOUNT_FEET 360
#define MOUNT_DEFEATED 5
#define PLAYER_SPRITES 0x8ca00 // original sprites of the white player
#define MAX_HD_PLAYERS 16 // with the defeated mounts

extern "C" int (*playerSpriteHook)(unsigned int source, unsigned int position, int flash);
extern "C" int (*mountShadowHook)(int player, unsigned int position, int step);

struct HdSheet
{
   SDL_Surface *surface; // released once scaled
   int cell, cellHeight, columns, rows;
   std::vector<uint32_t> scaled;
};

// Pictures for the menus, at the scale of the 1920x1200 art
static HdSheet hdNames, hdBanners, hdTags, hdCoins, hdWinners, hdItems, hdBadges, hdDigits, hdFont;
enum
{
   ITEM_SKULL, // hdItems: also the cracked skull and the sushi
   ITEM_CRACKED,
   ITEM_SUSHI
};
enum
{
   BADGE_SKULL, // hdBadges, above the players
   BADGE_SUSHI,
   BADGE_EGG
};
#define TAG_BOT 8        // after P1 to P8
#define BANNER_TEAM 8    // after "X WINS!"
#define BANNER_DRAW 9
#define WINNER_CELL 560
#define FONT_CELL 60 // Latin-1, from the space
#define FONT_COLUMNS 16
#define FONT_ROWS 14
#define WINNER_FEET (WINNER_CELL * PLAYER_FEET / PLAYER_CELL)

struct HdPlayer
{
   const HdSheet *sheet;
   int column, row;
   int centerX2, feet; // in the 320x200 picture, centerX2 in half pixels
   int opacity;        // up to 256
   bool flash, sick;
   int index; // position of the player, -1 for a defeated mount
   db behind[WIDTH * HEIGHT]; // the picture when the player was drawn
};

static HdSheet hdPlayerSheets[NB_CHARACTERS], hdMountSheets[NB_CHARACTERS];
static HdPlayer hdPlayers[MAX_HD_PLAYERS];
static int nbHdPlayers = 0;
static int hdPlayersFrame = -1;

static HdPlayer *newHdPlayer(const HdSheet &sheet, int row, int column, int centerX2, int feet)
{
   if (hdPlayersFrame != frameNumber())
   {
      hdPlayersFrame = frameNumber();
      nbHdPlayers = 0;
   }
   if (nbHdPlayers == MAX_HD_PLAYERS)
   {
      return NULL;
   }
   HdPlayer &player = hdPlayers[nbHdPlayers++];
   player.sheet = &sheet;
   player.row = row;
   player.column = column;
   player.centerX2 = centerX2;
   player.feet = feet;
   player.opacity = 256;
   player.flash = player.sick = false;
   player.index = -1;
   memcpy(player.behind, m.buffer, sizeof(player.behind));
   return &player;
}

// The game describes the frames of a sprite in tables of offsets: 4 frames for each
// direction (front, right, left, back), then the 8 frames of the defeat.
static int findFrame(dd table, unsigned int offset, int nbFrames)
{
   const dw *frames = (const dw *)((const db *)&m + table);

   for (int i = 0; i < nbFrames; i++)
   {
      if (frames[i] == offset)
      {
         return i;
      }
   }
   return -1;
}

static bool isHdCharacter(int player)
{
   return (player >= 0) && (player < nb_dyna) && (player < (int)m.nombre_de_dyna) &&
          (hdPlayerSheets[characterOf(player)].cell != 0) && (hdMountSheets[characterOf(player)].cell != 0);
}

static const int walkColumns[4] = {0, 1, 0, 2};

static int hdPlayerHook(unsigned int source, unsigned int position, int flash)
{
   const int index = m.ebp.dd.val / 9; // 9 bytes for each sprite in donnee4
   const int x = position % WIDTH, y = position / WIDTH;
   HdPlayer *player = NULL;
   bool sick = false;

   if (!isHdCharacter(index))
   {
      return 0;
   }
   const int lines = m.donnee4[index * 9 + 6], columns = m.donnee4[index * 9 + 7];

   if (m.lapipipino[index] == 1)
   {
      // Near the top of the screen, the first lines are not drawn
      unsigned int offset = source - m.vise_de_ca_haut[index] - (&m.lapin_mania[0])[index];
      if (offset >= WIDTH * HEIGHT)
      {
         offset = source - m.vise_de_ca_haut[index] - (&m.lapin_mania_malade[0])[index];
         sick = true;
      }
      const dd tables[4] = {(&m.lapin_mania1[0])[index], (&m.lapin_mania2[0])[index],
                            (&m.lapin_mania3[0])[index], (&m.lapin_mania5[0])[index]};
      for (int t = 0; (t < 4) && (player == NULL); t++)
      {
         const int frame = findFrame(tables[t], offset, 16);
         if (frame == -1)
         {
            continue;
         }
         if (t == 3) // the mount is lost: the player falls on its feet
         {
            player = newHdPlayer(hdPlayerSheets[characterOf(index)], frame / 4, 0, x * 2 + columns, y + lines - 3);
         }
         else
         {
            const int column = (t == 0) ? walkColumns[frame % 4] : 2 + t;
            player = newHdPlayer(hdMountSheets[characterOf(index)], frame / 4, column, x * 2 + columns, y + lines - 1);
         }
         break;
      }
   }
   else
   {
      const unsigned int offset = source - *(const dd *)((const db *)m.donnee + 48 + index * 4);
      int frame = findFrame(m.liste_couleur[index], offset, 24);
      if (frame == -1)
      {
         frame = findFrame((&m.liste_couleur_malade[0])[index], offset, 16);
         sick = true;
      }
      if (frame != -1)
      {
         const bool defeat = frame >= 16;
         player = newHdPlayer(hdPlayerSheets[characterOf(index)], defeat ? 4 : frame / 4,
                              defeat ? frame - 16 : walkColumns[frame % 4], x * 2 + columns, y + lines - 3);
      }
   }
   if (player == NULL)
   {
      return 0;
   }
   player->index = index;
   player->flash = (flash != 0) && !isGhost(index) && !hasSushi(index); // they have their own effects
   if (isGhost(index))
   {
      player->opacity = 150;
   }
   player->sick = sick;
   return 1;
}

// The defeated mount stays on the ground, then disappears. step: 0 to 10
static int hdMountShadowHook(int index, unsigned int position, int step)
{
   if (!isHdCharacter(index))
   {
      return 0;
   }
   const int frame = findFrame((&m.lapin_mania5[0])[index], m.donnee[16 + index], 16);
   HdPlayer *player = newHdPlayer(hdMountSheets[characterOf(index)], (frame == -1) ? 0 : frame / 4, MOUNT_DEFEATED,
                                  (position % WIDTH) * 2 + 32, position / WIDTH + 26);
   if (player == NULL)
   {
      return 0;
   }
   player->opacity = (step <= 5) ? 256 : std::max(0, 256 * (11 - step) / 6);
   return 1;
}

static void loadHdSheet(unzFile zip, const char *file, int cell, int cellHeight, int columns, int rows, HdSheet &sheet)
{
   sheet.surface = loadHdScreen(zip, file);
   if (sheet.surface == NULL)
   {
      return;
   }
   if ((sheet.surface->w != cell * columns) || (sheet.surface->h != cellHeight * rows))
   {
      log_error("%s: wrong size\n", file);
      SDL_FreeSurface(sheet.surface);
      sheet.surface = NULL;
      return;
   }
   sheet.cell = cell;
   sheet.cellHeight = cellHeight;
   sheet.columns = columns;
   sheet.rows = rows;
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
   for (int i = 0; i < NB_CHARACTERS; i++)
   {
      char file[32];
      snprintf(file, sizeof(file), "player%d.bmp", i + 1);
      loadHdSheet(zip, file, PLAYER_CELL, PLAYER_CELL, 8, 5, hdPlayerSheets[i]);
      snprintf(file, sizeof(file), "mount%d.bmp", i + 1);
      loadHdSheet(zip, file, MOUNT_CELL, MOUNT_CELL, 6, 4, hdMountSheets[i]);
   }
   loadHdSheet(zip, "names.bmp", 360, 76, 1, NB_CHARACTERS, hdNames);
   loadHdSheet(zip, "banners.bmp", 1200, 170, 1, NB_CHARACTERS + 2, hdBanners);
   loadHdSheet(zip, "tags.bmp", 96, 60, 1, nb_dyna + 1, hdTags);
   loadHdSheet(zip, "coins.bmp", 84, 84, 1, 2, hdCoins);
   loadHdSheet(zip, "winners.bmp", WINNER_CELL, WINNER_CELL, NB_CHARACTERS, 2, hdWinners);
   loadHdSheet(zip, "items.bmp", 108, 108, 3, 1, hdItems);
   loadHdSheet(zip, "badges.bmp", 64, 64, 3, 1, hdBadges);
   loadHdSheet(zip, "digits.bmp", 48, 64, 10, 1, hdDigits);
   loadHdSheet(zip, "font.bmp", FONT_CELL, FONT_CELL, FONT_COLUMNS, FONT_ROWS, hdFont);
   playerSpriteHook = hdPlayerHook;
   mountShadowHook = hdMountShadowHook;
   if ((hdScreens[SCREEN_PLAYERS].art != NULL) && (hdTags.cell != 0))
   {
      initCharacterChoice();
      if ((hdItems.cell != 0) && (hdBadges.cell != 0) && (hdDigits.cell != 0))
      {
         initPowers();
      }
   }
   unzClose(zip);
}

// Which background is shown: also set when it was found
static HdScreen *findHdScreen(const db **background)
{
   for (unsigned int i = 0; i < NB_HD_SCREENS; i++)
   {
      for (int b = 0; (b < 4) && (hdScreens[i].art != NULL) && (hdScreens[i].heapOffsets[b] != 0); b++)
      {
         const db *picture = m.heap + hdScreens[i].heapOffsets[b];
         int same = 0;

         for (int p = 0; p < WIDTH * HEIGHT; p += 7)
         {
            same += (m.vgaRam[p] == picture[p]);
         }
         if (same > (WIDTH * HEIGHT / 7) * 6 / 10)
         {
            *background = picture;
            return &hdScreens[i];
         }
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

// The text of a player who is ready goes smoothly through the colors of the cards
#define READY_COLOR_MS 400

static uint32_t readyColor(int card, uint32_t ms)
{
   const int step = ms / READY_COLOR_MS;
   const int t = (ms % READY_COLOR_MS) * 256 / READY_COLOR_MS;
   const uint32_t from = cardColors[(card + step) % 8], to = cardColors[(card + step + 1) % 8];
   uint32_t color = 0;

   for (int shift = 0; shift < 24; shift += 8)
   {
      color |= ((((from >> shift) & 255) * (256 - t) + ((to >> shift) & 255) * t) >> 8) << shift;
   }
   return color | (from & 0xff000000);
}

static void renderCardTexts(const uint32_t *alpha, uint32_t *trg, int factor, int fade)
{
   const int w = WIDTH * factor, h = HEIGHT * factor;
   const int tw = CARD_TEXT_WIDTH * CARD_TEXT_ZOOM * factor / 6;
   const int th = CARD_TEXT_HEIGHT * CARD_TEXT_ZOOM * factor / 6;

   for (int card = 0; card < 8; card++)
   {
      const bool ready = characterChoice ? isTaken(card) : ((card < (int)m.nombre_de_dyna) && (m.name_joueur[card] == 4));
      const uint32_t color = fadeColor(ready ? readyColor(card, SDL_GetTicks()) : cardColors[card], fade);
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

// The sheet at the size of the texture, averaged, premultiplied by alpha
static const std::vector<uint32_t> &scaledSheet(HdSheet &sheet, int size, int height)
{
   const int w = sheet.columns * size, h = sheet.rows * height;

   if (sheet.surface == NULL)
   {
      return sheet.scaled;
   }
   sheet.scaled.assign(w * h, 0);
   for (int y = 0; y < h; y++)
   {
      const int y0 = y * sheet.cellHeight / height, y1 = std::max(y0 + 1, (y + 1) * sheet.cellHeight / height);
      for (int x = 0; x < w; x++)
      {
         const int x0 = x * sheet.cell / size, x1 = std::max(x0 + 1, (x + 1) * sheet.cell / size);
         uint32_t a = 0, r = 0, g = 0, b = 0, n = (x1 - x0) * (y1 - y0);
         for (int sy = y0; sy < y1; sy++)
         {
            const uint32_t *line = (const uint32_t *)((const Uint8 *)sheet.surface->pixels + sy * sheet.surface->pitch);
            for (int sx = x0; sx < x1; sx++)
            {
               const uint32_t c = line[sx], ca = c >> 24;
               a += ca;
               r += ((c >> 16) & 255) * ca / 255;
               g += ((c >> 8) & 255) * ca / 255;
               b += (c & 255) * ca / 255;
            }
         }
         sheet.scaled[y * w + x] = ((a / n) << 24) | ((r / n) << 16) | ((g / n) << 8) | (b / n);
      }
   }
   SDL_FreeSurface(sheet.surface); // the size of the texture never changes
   sheet.surface = NULL;
   return sheet.scaled;
}

// One cell of a sheet, premultiplied. Everything below is in the 1920x1200 art,
// except for the players in their sheets, which have their size on the texture.
struct HdCanvas
{
   uint32_t *trg;
   int factor, fade;
};

static void drawCell(const HdCanvas &canvas, HdSheet &sheet, int column, int row, int left, int top, int opacity = 256)
{
   const bool player = (&sheet >= hdPlayerSheets) && (&sheet < hdPlayerSheets + NB_CHARACTERS);
   const int w = WIDTH * canvas.factor, h = HEIGHT * canvas.factor;
   const int cw = player ? PLAYER_SIZE * canvas.factor : sheet.cell * canvas.factor / 6;
   const int ch = player ? cw : sheet.cellHeight * canvas.factor / 6;

   if (sheet.cell == 0)
   {
      return;
   }
   const std::vector<uint32_t> &scaled = scaledSheet(sheet, cw, ch);
   left = left * canvas.factor / 6;
   top = top * canvas.factor / 6;
   for (int y = std::max(0, -top); (y < ch) && (top + y < h); y++)
   {
      const uint32_t *src = &scaled[(row * ch + y) * sheet.columns * cw + column * cw];
      uint32_t *t = canvas.trg + (top + y) * w + left;
      for (int x = std::max(0, -left); (x < cw) && (left + x < w); x++)
      {
         const uint32_t a = (src[x] >> 24) * opacity >> 8;
         if (a != 0)
         {
            uint32_t out = 0;
            for (int shift = 0; shift <= 16; shift += 8)
            {
               const uint32_t color = (((src[x] >> shift) & 255) * opacity >> 8) * canvas.fade >> 8;
               out |= std::min((uint32_t)255, color + ((t[x] >> shift) & 255) * (255 - a) / 255) << shift;
            }
            t[x] = out;
         }
      }
   }
}

// Rounded rectangle, filled or only its border (thickness > 0)
static void drawBox(const HdCanvas &canvas, int cx, int cy, int halfWidth, int halfHeight, int radius,
                    int thickness, uint32_t color, int opacity)
{
   const int w = WIDTH * canvas.factor, h = HEIGHT * canvas.factor;
   const float scale = canvas.factor / 6.0f;
   const uint32_t faded = fadeColor(color, canvas.fade);

   for (int y = std::max(0, (int)((cy - halfHeight) * scale) - 1); y < std::min(h, (int)((cy + halfHeight) * scale) + 2); y++)
   {
      for (int x = std::max(0, (int)((cx - halfWidth) * scale) - 1); x < std::min(w, (int)((cx + halfWidth) * scale) + 2); x++)
      {
         const float px = fabsf(x / scale - cx) - (halfWidth - radius), py = fabsf(y / scale - cy) - (halfHeight - radius);
         const float ox = std::max(px, 0.0f), oy = std::max(py, 0.0f);
         float distance = sqrtf(ox * ox + oy * oy) + std::min(std::max(px, py), 0.0f) - radius; // < 0: inside
         if (thickness > 0)
         {
            distance = fabsf(distance + thickness / 2.0f) - thickness / 2.0f;
         }
         const float cover = std::min(1.0f, std::max(0.0f, 0.5f - distance * scale));
         if (cover > 0)
         {
            blendPixel(canvas.trg + y * w + x, faded, (uint32_t)(cover * opacity));
         }
      }
   }
}

// Text in UTF-8, only the Latin-1 characters. align: -1 from x, 0 centered. y: middle
static void drawText(const HdCanvas &canvas, const std::string &text, int x, int y, int align)
{
   static int widths[FONT_COLUMNS * FONT_ROWS]; // in the texture
   static bool measured = false;
   const int cell = FONT_CELL * canvas.factor / 6;
   std::vector<int> glyphs;
   int total = 0;

   if (hdFont.cell == 0)
   {
      return;
   }
   if (!measured)
   {
      const std::vector<uint32_t> &sheet = scaledSheet(hdFont, cell, cell);
      for (int g = 0; g < FONT_COLUMNS * FONT_ROWS; g++)
      {
         for (int i = 0; i < cell * cell; i++)
         {
            const int column = i % cell;
            if ((sheet[(g / FONT_COLUMNS * cell + i / cell) * FONT_COLUMNS * cell + g % FONT_COLUMNS * cell + column] >> 24) > 100)
            {
               widths[g] = std::max(widths[g], column + 1);
            }
         }
      }
      widths[0] = cell / 3; // space
      measured = true;
   }
   for (size_t i = 0; i < text.size(); i++)
   {
      unsigned int c = (unsigned char)text[i];
      if (((c & 0xe0) == 0xc0) && (i + 1 < text.size()))
      {
         c = ((c & 31) << 6) | (text[++i] & 63);
      }
      else if (c >= 0x80) // longer sequences
      {
         while ((i + 1 < text.size()) && ((text[i + 1] & 0xc0) == 0x80))
         {
            i++;
         }
         c = '?';
      }
      glyphs.push_back(((c >= 32) && (c < 256)) ? c - 32 : '?' - 32);
      total += widths[glyphs.back()] * 6 / canvas.factor - 3;
   }
   if (align == 0)
   {
      x -= total / 2;
   }
   for (size_t i = 0; i < glyphs.size(); i++)
   {
      drawCell(canvas, hdFont, glyphs[i] % FONT_COLUMNS, glyphs[i] / FONT_COLUMNS, x, y - FONT_CELL / 2);
      x += widths[glyphs[i]] * 6 / canvas.factor - 3; // the outlines overlap
   }
}

static void (*menuRenderer)(const HdCanvas &canvas) = NULL; // menu.hpp

// By position: P1 to P8. Same colours as tags.bmp
static const uint32_t playerColors[nb_dyna] = {
    0xe53935, 0x1e6bff, 0x18963a, 0xe2a000, 0x8e3df0, 0xf06e00, 0x0096be, 0xf03296};

// The squares which are used to choose a character
static void renderChoices(const HdCanvas &canvas)
{
   if (!characterChoice)
   {
      return;
   }
   for (int card = 0; card < NB_CHARACTERS; card++)
   {
      const int cx = cardCenters[card][0], cy = cardCenters[card][1];
      int tags[nb_dyna], count = 0, frames = 0;

      for (int i = 0; i < std::min((int)m.nombre_de_dyna, (int)nb_dyna); i++)
      {
         if (chosenCharacter[i] != card)
         {
            continue;
         }
         tags[count++] = isBot(i) ? TAG_BOT : i;
         if (!isBot(i))
         {
            // Several people on a card: one square inside the other
            const int inside = 15 * frames++;
            const float wave = sinf(SDL_GetTicks() / 130.0f);
            const int grow = stillChoosing[i] ? (int)(8 + 4 * wave) : 6;
            drawBox(canvas, cx, cy, 199 + grow - inside, 97 + grow - inside, std::max(10, 44 - inside), 18, 0xffffff, 255);
            drawBox(canvas, cx, cy, 196 + grow - inside, 94 + grow - inside, std::max(8, 41 - inside), 12, playerColors[i], 255);
         }
      }
      const int step = (count > 1) ? std::min(100, 300 / (count - 1)) : 0;
      for (int t = 0; t < count; t++)
      {
         drawCell(canvas, hdTags, 0, tags[t], cx - 48 + t * step - (count - 1) * step / 2, cy + 68);
      }
   }
}

// End of a round. The game forgets the players while its last screen is still
// fading, so what is shown is kept here.
struct HdResults
{
   int count;
   int characters[nb_dyna], medals[nb_dyna];
   bool winner[nb_dyna];
   int nbWinners;
   uint32_t start; // for the animations
};
static HdResults hdResults;

static void keepResults()
{
   static db previous = 0;

   if (!won() && !isDrawGame() && (m.ordre2 != 'V'))
   {
      previous = 0;
      return;
   }
   if (previous != m.ordre2)
   {
      previous = m.ordre2;
      hdResults.start = SDL_GetTicks();
   }
   if (m.nombre_de_dyna == 0)
   {
      return;
   }
   hdResults.count = std::min((int)m.nombre_de_dyna, (int)nb_dyna);
   hdResults.nbWinners = 0;
   for (int i = 0; i < hdResults.count; i++)
   {
      hdResults.characters[i] = characterOf(i);
      hdResults.medals[i] = std::min(5, victories(i));
      hdResults.winner[i] = !isDrawGame() && (m.team[i] == m.team[(m.latest_victory / 4) % nb_dyna]);
      hdResults.nbWinners += hdResults.winner[i];
   }
}

// Children press all the time: the title and the victory stay for a while. What is
// pressed meanwhile is lost.
#define TITLE_MIN_FRAMES (2 * 60)
#define TITLE_LAST_FRAME (420 - 34 - TITLE_MIN_FRAMES) // m.pic_time goes down from 420, visible from 386
#define VICTORY_MIN_MS 7000

static void holdScreens()
{
   db *keys = m.total_t;
   const bool title = inTheMenu() && !replay() && (m.pic_time > 0) && (hdScreens[SCREEN_TITLE].art != NULL);

   if (title)
   {
      memset(keys, 0, KEY_START); // nobody joins behind the title
      keys[KEY_START] = 0;
      if (m.pic_time > TITLE_LAST_FRAME)
      {
         keys[KEY_START + 2] = 0;
      }
   }
   if ((m.ordre2 == 'V') && (hdScreens[SCREEN_VICTORY].art != NULL) &&
       (SDL_GetTicks() - hdResults.start < VICTORY_MIN_MS))
   {
      memset(keys, 0, KEY_START + 3);
   }
}

static void renderConfetti(const HdCanvas &canvas, uint32_t ms)
{
   for (int i = 0; i < 90; i++)
   {
      const int speed = 150 + i * 37 % 160;
      const int y = (int)((i * 397 + (uint64_t)ms * speed / 1000) % 1300) - 50;
      const int x = (i * 733) % 1920 + (int)(30 * sinf(ms / 500.0f + i));
      const int height = 3 + (int)(8 * fabsf(sinf(ms / 240.0f + i * 2))); // turning
      drawBox(canvas, x, y, 9, height, 2, 0, playerColors[i % nb_dyna], 235);
   }
}

static void renderVictory(const HdCanvas &canvas)
{
   const uint32_t ms = SDL_GetTicks() - hdResults.start;
   const int step = std::min(420, 1300 / std::max(1, hdResults.nbWinners));
   int place = 0, winner = 0;

   renderConfetti(canvas, ms);
   for (int i = 0; i < hdResults.count; i++)
   {
      if (hdResults.winner[i])
      {
         const float jump = fabsf(sinf(ms / 330.0f + place * 0.8f));
         const int cx = 960 + place * step - (hdResults.nbWinners - 1) * step / 2;
         const int shadow = 130 - (int)(40 * jump);
         drawBox(canvas, cx, 906, shadow, 16, 16, 0, 0x301808, 90);
         drawCell(canvas, hdWinners, hdResults.characters[i], jump > 0.35f, cx - WINNER_CELL / 2,
                  906 - WINNER_FEET - (int)(80 * jump));
         winner = hdResults.characters[i];
         place++;
      }
   }
   drawCell(canvas, hdBanners, 0, (hdResults.nbWinners > 1) ? BANNER_TEAM : winner, 360, 70 + (int)(8 * sinf(ms / 300.0f)));
}

// Medals of everybody, or the result of a draw
static void renderMedals(const HdCanvas &canvas, bool draw)
{
   const uint32_t ms = SDL_GetTicks() - hdResults.start;
   const int columns = (hdResults.count > 4) ? 2 : 1;
   const int lines = (hdResults.count + columns - 1) / columns;
   const int top = 610 - (lines - 1) * 215 / 2 + (draw ? 85 : 0) * (lines < 4) + (draw ? 60 : 0) * (lines == 4);

   if (draw)
   {
      drawCell(canvas, hdBanners, 0, BANNER_DRAW, 360, 20);
   }
   for (int i = 0; i < hdResults.count; i++)
   {
      const int cx = (columns == 1) ? 960 : 505 + 910 * (i % 2), cy = top + (i / columns) * 215;
      const int character = hdResults.characters[i];
      const bool winner = hdResults.winner[i];

      drawBox(canvas, cx, cy, 435, 98, 40, 0, 0xfff0cc, 245);
      drawBox(canvas, cx, cy, 435, 98, 40, 12, winner ? 0xffc414 : cardColors[character], 255);
      drawCell(canvas, hdPlayerSheets[character], draw ? 1 : 0, draw ? 4 : 0, cx - 420,
               cy - 75 - (winner ? (int)(14 * fabsf(sinf(ms / 250.0f))) : 0));
      drawCell(canvas, hdNames, 0, character, cx - 120, cy - 82);
      for (int c = 0; c < 5; c++)
      {
         const bool last = winner && (c == hdResults.medals[i] - 1);
         drawCell(canvas, hdCoins, 0, 1, cx - 200 + c * 104, cy);
         if ((c < hdResults.medals[i]) && (!last || (ms / 300 % 2 == 0) || (ms > 3000)))
         {
            drawCell(canvas, hdCoins, 0, 0, cx - 200 + c * 104, cy);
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
   const db *background = NULL;
   HdScreen *screen = findHdScreen(&background);

   if (screen == NULL)
   {
      return false;
   }
   const int kind = screen - hdScreens;
   int sum = 0, paletteSum = 0;

   for (int i = 0; i < NB_COLORS_PALETTE * 3; i++)
   {
      sum += m.vgaPalette[i];
      paletteSum += screen->palette[i];
   }
   const int fade = sum >= paletteSum ? 256 : sum * 256 / paletteSum;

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
   const HdCanvas canvas = {trg, factor, fade};
   if (kind == SCREEN_VICTORY)
   {
      renderVictory(canvas);
      return true;
   }
   if ((kind == SCREEN_MEDALS) || (kind == SCREEN_DRAW))
   {
      renderMedals(canvas, kind == SCREEN_DRAW);
      return true;
   }
   // Then only what the game drew on top of the background
   int start = 0;
   if (kind == SCREEN_PLAYERS)
   {
      renderChoices(canvas);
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
   if ((kind == SCREEN_PLAYERS) && (menuRenderer != NULL))
   {
      menuRenderer(canvas);
   }
   return true;
}

// Soft light around a player, in the 1920x1200 art
static void drawGlow(const HdCanvas &canvas, int cx, int cy, int radius, uint32_t color, int opacity)
{
   const int w = WIDTH * canvas.factor, h = HEIGHT * canvas.factor;
   const float scale = canvas.factor / 6.0f, r = radius * scale;
   const uint32_t faded = fadeColor(color, canvas.fade);

   for (int y = std::max(0, (int)(cy * scale - r)); y < std::min(h, (int)(cy * scale + r) + 1); y++)
   {
      for (int x = std::max(0, (int)(cx * scale - r)); x < std::min(w, (int)(cx * scale + r) + 1); x++)
      {
         const float dx = x - cx * scale, dy = y - cy * scale, d = 1 - (dx * dx + dy * dy) / (r * r);
         if (d > 0)
         {
            blendPixel(canvas.trg + y * w + x, faded, (uint32_t)(d * opacity));
         }
      }
   }
}

static uint32_t rainbow(uint32_t ms)
{
   uint32_t color = 0;
   for (int i = 0; i < 3; i++)
   {
      color = (color << 8) | (uint32_t)(155 + 100 * sinf(ms / 110.0f + i * 2.094f));
   }
   return color;
}

// Skulls and sushi on the ground, and the light of the players: behind them
static void renderPowersBehind(const HdCanvas &canvas)
{
   const uint32_t ms = SDL_GetTicks();

   if (!matchWithPowers)
   {
      return;
   }
   for (int s = 0; s < MAX_SKULLS; s++)
   {
      const Item &skull = skulls[s];
      if (skull.state == ITEM_VISIBLE)
      {
         const int cx = (int)(itemX(skull) * 6), cy = (int)(itemY(skull) * 6);
         drawGlow(canvas, cx, cy, 80, 0x9030e0, 110 + (int)(50 * sinf(ms / 200.0f + s)));
         drawCell(canvas, hdItems, (skull.explosions > 0) ? ITEM_CRACKED : ITEM_SKULL, 0, cx - 54,
                  cy - 60 + (int)(5 * sinf(ms / 180.0f + s)));
      }
   }
   if (sushi.state == ITEM_VISIBLE)
   {
      const int cx = (int)(itemX(sushi) * 6), cy = (int)(itemY(sushi) * 6);
      drawGlow(canvas, cx, cy, 90, rainbow(ms), 190);
      drawCell(canvas, hdItems, ITEM_SUSHI, 0, cx - 54, cy - 58 + (int)(6 * sinf(ms / 150.0f)));
   }
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (!isAlive(i))
      {
         continue;
      }
      if (hasSushi(i) && ((sushiTime[i] > SUSHI_WARNING) || (sushiTime[i] / 8 % 2 == 0)))
      {
         drawGlow(canvas, playerX(i) * 6, playerY(i) * 6 - 30, 130 + (int)(12 * sinf(ms / 90.0f)), rainbow(ms), 230);
      }
      if (isGhost(i))
      {
         drawGlow(canvas, playerX(i) * 6, playerY(i) * 6 - 30, 110, 0x7a20d0, 150);
      }
   }
}

// Above the heads: the countdown of the skull, the spare mount
static void renderPowersInFront(const HdCanvas &canvas)
{
   if (!matchWithPowers)
   {
      return;
   }
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (!isAlive(i))
      {
         continue;
      }
      const bool riding = m.lapipipino[i] == 1;
      const int cx = playerX(i) * 6;
      const int top = std::max(0, (playerY(i) - (int)m.lapipipino5[i]) * 6 - (riding ? 240 : 190));

      if (isGhost(i))
      {
         const int left = (std::min(ghostTime, ghostTotal) + GAME_FPS - 1) / GAME_FPS;
         const int width = 60 + ((left >= 10) ? 72 : 40);
         drawCell(canvas, hdBadges, BADGE_SKULL, 0, cx - width / 2, top);
         if (left >= 10)
         {
            drawCell(canvas, hdDigits, left / 10, 0, cx - width / 2 + 58, top);
         }
         drawCell(canvas, hdDigits, left % 10, 0, cx - width / 2 + ((left >= 10) ? 90 : 58), top);
      }
      else if (hasSushi(i))
      {
         if ((sushiTime[i] > SUSHI_WARNING) || (sushiTime[i] / 8 % 2 == 0))
         {
            drawCell(canvas, hdBadges, BADGE_SUSHI, 0, cx - 32, top);
         }
      }
      if (spareMount[i] && riding)
      {
         drawCell(canvas, hdBadges, BADGE_EGG, 0, cx + 34, playerY(i) * 6 - 20);
      }
   }
}

static void renderHdPlayers(uint32_t *trg, int factor)
{
   // The frame number has already moved on when the picture is shown
   if ((nbHdPlayers == 0) || ((hdPlayersFrame + 1 != frameNumber()) && !isGamePaused()))
   {
      return;
   }
   const int w = WIDTH * factor;

   // Fades: brightness of the lightest colour of the original sprite
   int light = 0;
   for (int i = 0; i < 23 * WIDTH; i++)
   {
      const db color = m.heap[PLAYER_SPRITES + i];
      if ((i % WIDTH < 23) && (color != 0))
      {
         light = std::max(light, (int)m.vgaPalette[color * 3 + 1]);
      }
   }
   const uint32_t fade = std::min(256, light * 256 / 63);
   const HdCanvas canvas = {trg, factor, (int)fade};
   const uint32_t shine = rainbow(SDL_GetTicks());

   renderPowersBehind(canvas);

   for (int p = 0; p < nbHdPlayers; p++)
   {
      const HdPlayer &player = hdPlayers[p];
      const bool mount = player.sheet->cell == MOUNT_CELL;
      const bool sushiShine = (player.index >= 0) && hasSushi(player.index);
      const int size = PLAYER_SIZE * factor * player.sheet->cell / PLAYER_CELL;
      const std::vector<uint32_t> &sheet = scaledSheet(*(HdSheet *)player.sheet, size, size);
      const int sheetWidth = player.sheet->columns * size;
      const int left = player.centerX2 * factor / 2 - size / 2;
      const int top = player.feet * factor - (mount ? size * MOUNT_FEET / MOUNT_CELL : size * PLAYER_FEET / PLAYER_CELL);

      for (int y = std::max(0, -top); (y < size) && (top + y < HEIGHT * factor); y++)
      {
         for (int x = std::max(0, -left); (x < size) && (left + x < w); x++)
         {
            const uint32_t c = sheet[(player.row * size + y) * sheetWidth + player.column * size + x];
            const uint32_t a = (c >> 24) * player.opacity >> 8;
            const int i = (top + y) / factor * WIDTH + (left + x) / factor;

            // Something was drawn in front of the player
            if ((a == 0) || (m.vgaRam[i] != player.behind[i]))
            {
               continue;
            }
            uint32_t *t = &trg[(top + y) * w + left + x];
            uint32_t out = 0;
            for (int shift = 0; shift <= 16; shift += 8)
            {
               uint32_t color = player.flash ? a : ((c >> shift) & 255) * player.opacity >> 8;
               if (sushiShine)
               {
                  color = (color * 3 + ((shine >> shift) & 255) * a / 255) / 4;
               }
               if (player.sick && !player.flash)
               {
                  color = color * ((shift == 8) ? 230 : 130) >> 8; // greenish
               }
               out |= std::min((uint32_t)255, (color * fade >> 8) + ((*t >> shift) & 255) * (255 - a) / 255) << shift;
            }
            *t = out;
         }
      }
   }
   renderPowersInFront(canvas);
}

#endif
