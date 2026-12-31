#ifndef POWERS_HPP__
#define POWERS_HPP__

// Our own powers, added on top of the original rules:
//  - a hit does not take away the push and the remote control any more;
//  - an egg taken while riding is a spare mount;
//  - the cursed broccoli ("skull" in the code), a hot potato: who has it is a ghost, and dies
//    when the time is over;
//  - the sushi: invincible for a while, and the only thing which saves from the broccoli.
//
// They live here, next to the memory of the game: the recorded demos of the menu never
// see them. Everything counts in frames, only while a match is played and not paused.

#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include "mrboom.h"
#include "common.hpp"
#include "MrboomHelper.hpp"
#include "characters.hpp"

#define GAME_FPS 60
#define MAX_SKULLS 7
#define SKULL_TIME (13 * GAME_FPS)      // the countdown never goes above
#define SKULL_PASS_BONUS (1 * GAME_FPS) // each time it is passed
#define SKULL_TOTAL (30 * GAME_FPS)     // whatever happens
#define SKULL_PROTECTION (7 * GAME_FPS) // before it can be given back
#define SKULL_SPEED (1 / 3.0f)          // pixels, a player walks 1
#define SKULL_SIGHT 3                   // cells
#define SKULL_EXPLOSIONS 2
#define ITEM_GRACE 30                   // frames before a new item can be taken
#define SUSHI_TIME (15 * GAME_FPS)
#define SUSHI_WARNING (3 * GAME_FPS)
#define TOUCH_DISTANCE 10               // pixels

#define MAP_WIDTH grid_size_x_with_padding
#define MAP_CELLS (MAP_WIDTH * grid_size_y)
#define BLOCK 2       // in m.truc. 3 to 10: being destroyed
#define BLOCK_LAST 10
#define FLAMES 5      // in m.truc2: 1 to 4 are bombs, then flames, then bonuses
#define BONUSES 54
#define EGG 193

extern "C" int (*walkThroughHook)(int player, int block);
extern "C" int (*keepRemoteHook)(unsigned int info);

enum ItemState
{
   ITEM_HIDDEN,  // in a block
   ITEM_VISIBLE,
   ITEM_WAITING, // somebody has a skull: hidden again when it is over
   ITEM_LATER,   // level without blocks: appears on the ground after a while
   ITEM_GONE
};

struct Item
{
   ItemState state;
   int cell, next; // moves from one to the other
   float progress; // pixels
   int explosions, age;
   int delay; // ITEM_LATER, in frames
   bool inFlames;
};

static bool powersEnabled = false; // needs the high resolution pictures
static Item skulls[MAX_SKULLS], sushi;
static int nbSkulls = 5; // on each map
static bool sushiEnabled = true;
static int ghost = -1; // player who has the skull
static int ghostTime, ghostTotal;
static int protection[nb_dyna]; // frames before the skull can be given back to this player
static int sushiTime[nb_dyna];
static dd skatesBefore[nb_dyna];
static bool spareMount[nb_dyna];
static bool matchWithPowers = false;
static bool levelWithoutBlocks = false;

static int randomNumber(int below)
{
   return (below > 0) ? (int)(((unsigned int)rand() >> 4) % below) : 0;
}

static int playerX(int player) { return m.donnee[player] + 12; } // center, in the 320x200 picture
static int playerY(int player) { return m.donnee[nb_dyna + player] + 15; }
static int playerCell(int player) { return xPlayer(player) + yPlayer(player) * MAP_WIDTH; }
static int cellX(int cell) { return (cell % MAP_WIDTH) * CELLPIXELSSIZE + 16; }
static int cellY(int cell) { return (cell / MAP_WIDTH) * CELLPIXELSSIZE + 8; }
static db blockAt(int cell) { return ((const db *)m.truc)[cell]; }
static db groundAt(int cell) { return ((const db *)m.truc2)[cell]; }
static bool isBombAt(int cell) { return (groundAt(cell) >= 1) && (groundAt(cell) < FLAMES); }
static bool isFlameAt(int cell) { return (groundAt(cell) >= FLAMES) && (groundAt(cell) < BONUSES); }
static bool isFreeAt(int cell) { return (blockAt(cell) == 0) && !isBombAt(cell); }
static bool isBreakable(int block) { return (block >= BLOCK) && (block <= BLOCK_LAST); }
static bool isJumping(int player) { return (m.lapipipino[player] == 1) && (m.lapipipino5[player] != 0); }
static bool isGhost(int player) { return matchWithPowers && (ghost == player); }
static bool hasSushi(int player) { return matchWithPowers && (sushiTime[player] > 0); }
static dd *playerInfo(int player) { return (dd *)((db *)&m + m.infojoueur[player]); } // bombs, flame, fuse, speed, remote control

static float itemX(const Item &item)
{
   return cellX(item.cell) + (cellX(item.next) - cellX(item.cell)) * item.progress / CELLPIXELSSIZE;
}

static float itemY(const Item &item)
{
   return cellY(item.cell) + (cellY(item.next) - cellY(item.cell)) * item.progress / CELLPIXELSSIZE;
}

static bool touches(int player, float x, float y)
{
   return isAlive(player) && !isJumping(player) && (abs(playerX(player) - (int)x) < TOUCH_DISTANCE) &&
          (abs(playerY(player) - (int)y) < TOUCH_DISTANCE);
}

// In a random block which is still closed and has nothing of ours
static void hideItem(Item &item)
{
   std::vector<int> cells;

   for (int c = 0; c < MAP_CELLS; c++)
   {
      bool used = (sushi.state == ITEM_HIDDEN) && (sushi.cell == c);
      for (int i = 0; i < MAX_SKULLS; i++)
      {
         used = used || ((skulls[i].state == ITEM_HIDDEN) && (skulls[i].cell == c));
      }
      if ((blockAt(c) == BLOCK) && !used)
      {
         cells.push_back(c);
      }
   }
   if (levelWithoutBlocks)
   {
      item.state = ITEM_LATER;
      item.delay = (5 + randomNumber(15)) * GAME_FPS;
      return;
   }
   if (cells.empty())
   {
      item.state = ITEM_GONE;
      return;
   }
   item.cell = item.next = cells[randomNumber(cells.size())];
   item.progress = 0;
   item.age = 0;
   item.inFlames = false;
   item.state = ITEM_HIDDEN;
}

static void startPowers()
{
   srand((unsigned int)SDL_GetPerformanceCounter());
   sushi.state = ITEM_GONE;
   for (int i = 0; i < MAX_SKULLS; i++)
   {
      skulls[i].state = ITEM_GONE;
   }
   levelWithoutBlocks = std::count((db *)m.truc, (db *)m.truc + MAP_CELLS, BLOCK) == 0;
   for (int i = 0; i < nbSkulls; i++)
   {
      skulls[i].explosions = 0;
      hideItem(skulls[i]);
      skulls[i].delay = (10 + 15 * i) * GAME_FPS; // one after the other
   }
   sushi.explosions = 0;
   if (sushiEnabled)
   {
      hideItem(sushi);
   }
   sushi.delay = (20 + randomNumber(40)) * GAME_FPS;
   ghost = -1;
   memset(protection, 0, sizeof(protection));
   memset(sushiTime, 0, sizeof(sushiTime));
   memset(spareMount, 0, sizeof(spareMount));
}

static void breakBlockUnder(int player)
{
   db *block = (db *)m.truc + playerCell(player);
   if (*block == BLOCK)
   {
      *block = BLOCK + 1;
   }
}

static void endOfGhost()
{
   ghost = -1;
   for (int i = 0; i < MAX_SKULLS; i++)
   {
      if (skulls[i].state == ITEM_WAITING)
      {
         hideItem(skulls[i]);
      }
   }
}

// Whatever the player has: vest, mount or lives
static void killPlayer(int player)
{
   dd *bombs = (dd *)&m.liste_bombe;
   dd *bomb = bombs + 1;

   // As the game does: the bombs with a remote control become normal
   playerInfo(player)[4] = 0;
   for (dd left = bombs[0]; left > 0; bomb += 6)
   {
      if (bomb[1] != 0)
      {
         dw *remote = (dw *)(bomb + 3) + 1;
         left--;
         if ((bomb[0] == m.infojoueur[player]) && (*remote == 1))
         {
            *remote = 2;
         }
      }
   }
   m.lapipipino[player] = m.lapipipino2[player] = m.lapipipino3[player] = 0;
   m.lapipipino4[player] = m.lapipipino5[player] = m.lapipipino6[player] = 0;
   m.vie[player] = 0;
   menuSound(7, 35);
}

static int walkThrough(int player, int block)
{
   return matchWithPowers && (player < nb_dyna) && (player < (int)m.nombre_de_dyna) && isBreakable(block) &&
          (isGhost(player) || hasSushi(player));
}

// The remote controlled bombs stay so when their owner survives a hit
static int keepRemote(unsigned int info)
{
   for (int i = 0; matchWithPowers && (i < (int)m.nombre_de_dyna); i++)
   {
      if (m.infojoueur[i] == info)
      {
         return isAlive(i) && (m.nombre_de_coups[i] > 0) && (blockAt(playerCell(i)) != 11);
      }
   }
   return 0;
}

// Called when a player is on a bonus. An egg while riding: a spare mount
static void takeEggWhileRiding(int player, unsigned char *bonus)
{
   if (matchWithPowers && (*bonus == EGG) && (m.lapipipino[player] == 1) && !spareMount[player])
   {
      spareMount[player] = true;
      *bonus = 0;
      menuSound(1, 40);
   }
}

// Distances from a cell. through: also in the blocks
static void walkingDistances(int from, bool through, int limit, int *distance)
{
   std::vector<int> queue(1, from);
   static const int steps[4] = {-MAP_WIDTH, 1, -1, MAP_WIDTH};

   std::fill(distance, distance + MAP_CELLS, -1);
   distance[from] = 0;
   for (size_t i = 0; i < queue.size(); i++)
   {
      const int cell = queue[i];
      for (int s = 0; (s < 4) && (distance[cell] < limit); s++)
      {
         const int next = cell + steps[s];
         if ((next >= 0) && (next < MAP_CELLS) && (next % MAP_WIDTH < grid_size_x) && (distance[next] == -1) &&
             !isBombAt(next) && ((blockAt(next) == 0) || (through && isBreakable(blockAt(next)))))
         {
            distance[next] = distance[cell] + 1;
            queue.push_back(next);
         }
      }
   }
}

// On a free cell, not close to a player
static void dropItem(Item &item)
{
   std::vector<int> cells;

   for (int c = 0; c < MAP_CELLS; c++)
   {
      bool good = (c % MAP_WIDTH < grid_size_x) && (blockAt(c) == 0) && (groundAt(c) == 0);
      for (int i = 0; good && (i < (int)m.nombre_de_dyna); i++)
      {
         good = !isAlive(i) || (abs(c % MAP_WIDTH - xPlayer(i)) + abs(c / MAP_WIDTH - yPlayer(i)) > SKULL_SIGHT);
      }
      if (good)
      {
         cells.push_back(c);
      }
   }
   if (cells.empty())
   {
      return; // tries again at the next frame
   }
   item.cell = item.next = cells[randomNumber(cells.size())];
   item.progress = 0;
   item.age = 0;
   item.inFlames = false;
   item.state = ITEM_VISIBLE;
}

// Common to the skulls and the sushi. Returns true when it can be touched
static bool updateItem(Item &item, int explosions)
{
   if ((item.state == ITEM_LATER) && (item.delay > 0))
   {
      item.delay--;
   }
   else if ((item.state == ITEM_LATER) && (ghost == -1))
   {
      dropItem(item);
   }
   if (item.state == ITEM_HIDDEN)
   {
      if ((blockAt(item.cell) != 0) || isFlameAt(item.cell))
      {
         return false;
      }
      if (groundAt(item.cell) >= BONUSES)
      {
         ((db *)m.truc2)[item.cell] = 0; // instead of the bonus of the game
      }
      item.state = ITEM_VISIBLE;
      item.age = 0;
   }
   if (item.state != ITEM_VISIBLE)
   {
      return false;
   }
   item.age++;
   const int cell = (item.progress < CELLPIXELSSIZE / 2) ? item.cell : item.next;
   if (blockAt(cell) != 0) // end of the match: a block fell on it
   {
      item.state = ITEM_GONE;
      return false;
   }
   if (isFlameAt(cell) && !item.inFlames && (++item.explosions >= explosions))
   {
      item.state = ITEM_GONE;
      menuSound(4, 40);
      return false;
   }
   item.inFlames = isFlameAt(cell);
   return item.age > ITEM_GRACE;
}

// Slowly towards the closest player, through the free cells
static void attractSkull(Item &skull)
{
   int distance[MAP_CELLS];

   if (skull.next == skull.cell)
   {
      int target = -1, best = SKULL_SIGHT + 1;
      if (skull.age < GAME_FPS)
      {
         return;
      }
      walkingDistances(skull.cell, false, SKULL_SIGHT, distance);
      for (int i = 0; i < (int)m.nombre_de_dyna; i++)
      {
         const int d = distance[playerCell(i)];
         if (isAlive(i) && (d >= 0) && (d < best))
         {
            best = d;
            target = playerCell(i);
         }
      }
      if ((target == -1) || (best == 0))
      {
         return;
      }
      walkingDistances(target, false, SKULL_SIGHT, distance);
      static const int steps[4] = {-MAP_WIDTH, 1, -1, MAP_WIDTH};
      for (int s = 0; s < 4; s++)
      {
         const int next = skull.cell + steps[s];
         if ((next >= 0) && (next < MAP_CELLS) && isFreeAt(next) && (distance[next] == best - 1))
         {
            skull.next = next;
            break;
         }
      }
   }
   if (skull.next == skull.cell)
   {
      return;
   }
   if (!isFreeAt(skull.next)) // stopped by a bomb: goes back
   {
      if (!isFreeAt(skull.cell))
      {
         return;
      }
      std::swap(skull.cell, skull.next);
      skull.progress = CELLPIXELSSIZE - skull.progress;
   }
   skull.progress += SKULL_SPEED;
   if (skull.progress >= CELLPIXELSSIZE)
   {
      skull.cell = skull.next;
      skull.progress = 0;
   }
}

static void updateSkulls()
{
   for (int s = 0; s < MAX_SKULLS; s++)
   {
      Item &skull = skulls[s];
      const bool ready = updateItem(skull, SKULL_EXPLOSIONS);

      if (skull.state != ITEM_VISIBLE)
      {
         continue;
      }
      if (ghost != -1)
      {
         skull.state = ITEM_WAITING;
         continue;
      }
      attractSkull(skull);
      for (int i = 0; ready && (i < (int)m.nombre_de_dyna) && (skull.state == ITEM_VISIBLE); i++)
      {
         if (!touches(i, itemX(skull), itemY(skull)))
         {
            continue;
         }
         skull.state = ITEM_GONE;
         if (hasSushi(i))
         {
            menuSound(4, 40);
            continue;
         }
         ghost = i;
         memset(protection, 0, sizeof(protection));
         ghostTime = SKULL_TIME;
         ghostTotal = SKULL_TOTAL;
         menuSound(14, 30);
      }
   }
}

static void updateGhost()
{
   if (ghost == -1)
   {
      return;
   }
   if (!isAlive(ghost) || isAboutToWin())
   {
      if (isAlive(ghost))
      {
         breakBlockUnder(ghost);
      }
      endOfGhost();
      return;
   }
   for (int i = 0; i < nb_dyna; i++)
   {
      protection[i] = std::max(0, protection[i] - 1);
   }
   ghostTime--;
   ghostTotal--;
   const int left = std::min(ghostTime, ghostTotal);
   if (left <= 0)
   {
      breakBlockUnder(ghost);
      killPlayer(ghost);
      endOfGhost();
      return;
   }
   if ((left <= 5 * GAME_FPS) && (left % GAME_FPS == 0))
   {
      menuSound(5, 45);
   }
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if ((i != ghost) && !hasSushi(i) && !isJumping(ghost) && (protection[i] == 0) &&
          touches(i, playerX(ghost), playerY(ghost)))
      {
         breakBlockUnder(ghost);
         m.invinsible[ghost] = std::max((dd)GAME_FPS / 2, (dd)m.invinsible[ghost]);
         protection[ghost] = SKULL_PROTECTION;
         ghost = i;
         ghostTime = std::min(SKULL_TIME, ghostTime + SKULL_PASS_BONUS);
         menuSound(14, 40);
         break;
      }
   }
}

static void updateSushi()
{
   const bool ready = updateItem(sushi, 1);

   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (ready && (sushi.state == ITEM_VISIBLE) && touches(i, itemX(sushi), itemY(sushi)))
      {
         sushi.state = ITEM_GONE;
         sushiTime[i] = SUSHI_TIME;
         skatesBefore[i] = m.patineur[i];
         menuSound(10, 30);
         if (ghost == i) // the only escape
         {
            endOfGhost();
         }
      }
      if (sushiTime[i] == 0)
      {
         continue;
      }
      if (!isAlive(i))
      {
         sushiTime[i] = 0;
         continue;
      }
      for (int monster = m.nombre_de_dyna; monster < nb_dyna; monster++)
      {
         if ((monster < (int)(m.nombre_de_dyna + m.nombre_de_monstres)) && touches(monster, playerX(i), playerY(i)))
         {
            m.vie[monster] = 0;
            menuSound(8, 35);
         }
      }
      if (--sushiTime[i] == 0)
      {
         m.patineur[i] = skatesBefore[i];
         m.invinsible[i] = std::max((dd)GAME_FPS / 2, (dd)m.invinsible[i]);
         breakBlockUnder(i);
      }
   }
}

// A bomb in line with this cell
static bool isInLineWithABomb(int cell)
{
   static const int steps[4] = {-MAP_WIDTH, 1, -1, MAP_WIDTH};

   if (groundAt(cell) >= 1 && groundAt(cell) < BONUSES)
   {
      return true;
   }
   for (int s = 0; s < 4; s++)
   {
      for (int c = cell + steps[s]; (c >= 0) && (c < MAP_CELLS) && (blockAt(c) == 0); c += steps[s])
      {
         if (groundAt(c) >= 1 && groundAt(c) < BONUSES)
         {
            return true;
         }
      }
   }
   return false;
}

// The bots do not know our powers. The ghost hunts, the others go away from the skulls
// when no bomb threatens them; otherwise they decide as usual.
static void guideBot(int player, db *keys)
{
   static const int steps[4] = {-MAP_WIDTH, 1, -1, MAP_WIDTH}; // same order as the keys
   int distance[MAP_CELLS];
   const int cell = playerCell(player);
   int choice = -1;

   if (isGhost(player))
   {
      int best = MAP_CELLS, target = -1;
      walkingDistances(cell, true, MAP_CELLS, distance);
      for (int i = 0; i < (int)m.nombre_de_dyna; i++)
      {
         const int d = distance[playerCell(i)];
         if ((i != player) && isAlive(i) && !hasSushi(i) && (protection[i] == 0) &&
             (d >= 0) && (d < best))
         {
            best = d;
            target = playerCell(i);
         }
      }
      if ((target == -1) || (best == 0))
      {
         return;
      }
      walkingDistances(target, true, MAP_CELLS, distance);
      for (int s = 0; (s < 4) && (choice == -1); s++)
      {
         const int next = cell + steps[s];
         if ((next >= 0) && (next < MAP_CELLS) && (distance[next] == best - 1))
         {
            choice = s;
         }
      }
   }
   else
   {
      int threat = -1, closest = 5;
      if (ghost != -1)
      {
         threat = playerCell(ghost);
      }
      for (int i = 0; (ghost == -1) && (i < MAX_SKULLS); i++)
      {
         const int d = abs(skulls[i].cell % MAP_WIDTH - xPlayer(player)) + abs(skulls[i].cell / MAP_WIDTH - yPlayer(player));
         if ((skulls[i].state == ITEM_VISIBLE) && (d < 3) && (d < closest))
         {
            closest = d;
            threat = skulls[i].cell;
         }
      }
      if ((threat == -1) || isInTheApocalypse() || hasSushi(player) || isInLineWithABomb(cell))
      {
         return;
      }
      const int tx = threat % MAP_WIDTH, ty = threat / MAP_WIDTH;
      int best = abs(tx - xPlayer(player)) + abs(ty - yPlayer(player));
      if (best > 4)
      {
         return;
      }
      for (int s = 0; s < 4; s++)
      {
         const int next = cell + steps[s];
         if ((next < 0) || (next >= MAP_CELLS) || !isFreeAt(next) || isInLineWithABomb(next))
         {
            continue;
         }
         const int d = abs(tx - next % MAP_WIDTH) + abs(ty - next / MAP_WIDTH);
         if (d > best)
         {
            best = d;
            choice = s;
         }
      }
      if (choice == -1)
      {
         return;
      }
   }
   memset(keys, 0, 5);
   if (choice != -1)
   {
      keys[choice] = 1;
   }
}

static db savedKeys[nb_dyna][KEYS_BY_CONTROL];
static bool keysChanged[nb_dyna];
static bool hadPush[nb_dyna], hadRemote[nb_dyna];

// Before each step of the game
static void preparePowers()
{
   const bool playing = powersEnabled && isGameActive() && !replay();

   memset(keysChanged, 0, sizeof(keysChanged));
   if (!playing || !matchWithPowers || isGamePaused())
   {
      return;
   }
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      db *keys = (db *)m.total_t + m.control_joueur[i];

      hadPush[i] = m.pousseur[i] == 1;
      hadRemote[i] = playerInfo(i)[4] == 1;
      if (!isAlive(i))
      {
         continue;
      }
      if (isBot(i))
      {
         guideBot(i, keys);
      }
      if (isGhost(i) || hasSushi(i))
      {
         m.invinsible[i] = std::max((dd)3, (dd)m.invinsible[i]);
      }
      if (hasSushi(i))
      {
         m.patineur[i] = 1;
      }
      if (isBot(i))
      {
         if (isGhost(i) || (hasSushi(i) && (blockAt(playerCell(i)) != 0)))
         {
            keys[4] = 0;
         }
         continue;
      }
      if (isGhost(i) || hasSushi(i))
      {
         memcpy(savedKeys[i], keys, KEYS_BY_CONTROL);
         keysChanged[i] = true;
         if (isGhost(i)) // reversed, and no bomb
         {
            std::swap(keys[0], keys[3]);
            std::swap(keys[1], keys[2]);
            keys[4] = 0;
         }
         else if (blockAt(playerCell(i)) != 0) // no bomb inside a block
         {
            keys[4] = 0;
         }
      }
   }
}

// After each step of the game
static void updatePowers()
{
   for (int i = 0; i < nb_dyna; i++)
   {
      if (keysChanged[i])
      {
         memcpy((db *)m.total_t + m.control_joueur[i], savedKeys[i], KEYS_BY_CONTROL);
      }
   }
   if (!powersEnabled || !isGameActive() || replay())
   {
      matchWithPowers = false;
      return;
   }
   if (!matchWithPowers)
   {
      matchWithPowers = true;
      startPowers();
      return;
   }
   if (isGamePaused())
   {
      return;
   }
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (!isAlive(i))
      {
         continue;
      }
      if (hadPush[i])
      {
         m.pousseur[i] = 1;
      }
      if (hadRemote[i])
      {
         playerInfo(i)[4] = 1;
      }
      // The mount is lost: at once on the spare one
      if (spareMount[i] && (m.lapipipino[i] == 1) && (m.lapipipino2[i] == 3))
      {
         spareMount[i] = false;
         m.lapipipino2[i] = m.lapipipino3[i] = m.lapipipino4[i] = m.lapipipino5[i] = 0;
         m.nombre_de_coups[i]++;
         m.invinsible[i] = std::max((dd)100, (dd)m.invinsible[i]);
         menuSound(10, 30);
      }
   }
   updateSushi();
   updateSkulls();
   updateGhost();
}

static void initPowers()
{
   powersEnabled = true;
   walkThroughHook = walkThrough;
   keepRemoteHook = keepRemote;
}

#endif
