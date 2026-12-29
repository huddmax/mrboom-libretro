#ifndef CHARACTERS_HPP__
#define CHARACTERS_HPP__

// The characters of the family, and who plays with which one.
//
// The game only knows the players by position (order of arrival). In the players
// screen, everybody moves a square between the cards to choose a character, and
// the result is kept here: characterOf(player). The game itself is not aware of it,
// so nothing changes in the rules or in the recorded demos.

#include <string.h>
#include "mrboom.h"
#include "common.hpp"
#include "MrboomHelper.hpp"

#define NB_CHARACTERS 8 // one for each card, 4 on each line
#define CARDS_BY_LINE 4

struct Character
{
   const char *nick;    // 4 letters in the game
   const char *card;    // name, 6 letters
   const char *message; // 3 lines of 6 characters, the font has no "&"
};
static const Character characters[NB_CHARACTERS] = {
    {"kaho", " kaho ", "oystern winelover "},
    {"zoey", " zoey ", "ocean  pearl  girl "},
    {"yuri", " yuri ", " goal  goal  goal "},
    {"kai ", " kai  ", "dragontamer  roar "},
    {"kair", "kairin", "ramen  and  bunny "},
    {"nene", " nene ", " wine  and   beer "},
    {"huds", "hudson", "hammer time   !!  "},
    {"ippe", "ippei ", " home  run  kampai"}};

#define BOTS_CONTROL 64       // the keys and names of the bots start here
#define KEYS_BY_CONTROL 7     // up, right, left, down, bomb, remote control, jump
#define KEY_START (8 * 7)
#define REPEAT_FRAMES 18      // when a direction is held

static bool characterChoice = false; // false: original players screen, by position
static int chosenCharacter[nb_dyna] = {-1, -1, -1, -1, -1, -1, -1, -1};
static bool stillChoosing[nb_dyna];

static int characterOf(int player)
{
   return (!characterChoice || replay() || (chosenCharacter[player] < 0)) ? player : chosenCharacter[player];
}

static bool isBot(int player)
{
   return (int)m.control_joueur[player] >= BOTS_CONTROL;
}

static bool isTaken(int character)
{
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (!isBot(i) && !stillChoosing[i] && (chosenCharacter[i] == character))
      {
         return true;
      }
   }
   return false;
}

static bool isUsedByOther(int character, int player)
{
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if ((i != player) && (chosenCharacter[i] == character))
      {
         return true;
      }
   }
   return false;
}

// First free card from this one, without anybody on it when possible
static int freeCharacter(int from, int player)
{
   for (int pass = 0; pass < 2; pass++)
   {
      for (int i = 0; i < NB_CHARACTERS; i++)
      {
         const int character = (from + i) % NB_CHARACTERS;
         if (!isTaken(character) && ((pass == 1) || !isUsedByOther(character, player)))
         {
            return character;
         }
      }
   }
   return from;
}

static int nextCharacter(int from, int key)
{
   if ((key == 1) || (key == 2)) // right, left: through all the cards
   {
      const int step = (key == 1) ? 1 : NB_CHARACTERS - 1;
      for (int i = 1; i < NB_CHARACTERS; i++)
      {
         const int character = (from + i * step) % NB_CHARACTERS;
         if (!isTaken(character))
         {
            return character;
         }
      }
      return from;
   }
   // up, down: closest free card of the other line
   const int line = 1 - from / CARDS_BY_LINE, column = from % CARDS_BY_LINE;
   for (int distance = 0; distance < CARDS_BY_LINE; distance++)
   {
      for (int side = -1; side <= 1; side += 2)
      {
         const int c = column + side * distance;
         if ((c >= 0) && (c < CARDS_BY_LINE) && !isTaken(line * CARDS_BY_LINE + c))
         {
            return line * CARDS_BY_LINE + c;
         }
      }
   }
   return from;
}

static void menuSound(int sample, int note)
{
   m.blow_what2[m.last_voice / 2] = (note << 8) | sample | 0x70;
   m.last_voice = (m.last_voice + 2) % (14 * 2);
}

static bool isSomebodyChoosing()
{
   for (int i = 0; i < (int)m.nombre_de_dyna; i++)
   {
      if (stillChoosing[i] && !isBot(i))
      {
         return true;
      }
   }
   return false;
}

// Before each step of the game: the match waits for everybody
static void holdStart()
{
   db *keys = m.total_t;

   if (characterChoice && inTheMenu() && !replay() && keys[KEY_START] && isSomebodyChoosing())
   {
      keys[KEY_START] = 0;
      menuSound(14, 40);
   }
}

static void movePlayerChoice(int player, bool justJoined)
{
   static int lastChoice[nb_dyna] = {-1, -1, -1, -1, -1, -1, -1, -1}; // by controller
   static db held[nb_dyna][KEYS_BY_CONTROL];
   static int heldFrames[nb_dyna];
   const int control = m.control_joueur[player], controller = control / KEYS_BY_CONTROL;
   const db *keys = m.total_t + control;
   bool pressed[KEYS_BY_CONTROL];
   int &choice = chosenCharacter[player];

   if (controller >= nb_dyna)
   {
      return;
   }
   if (justJoined)
   {
      // The last choice is proposed again
      stillChoosing[player] = true;
      choice = freeCharacter(lastChoice[controller] < 0 ? 0 : lastChoice[controller], player);
      memset(held[player], 1, KEYS_BY_CONTROL); // the button which was used to join
   }
   heldFrames[player]++;
   for (int k = 0; k < KEYS_BY_CONTROL; k++)
   {
      pressed[k] = keys[k] && (!held[player][k] || ((k < 4) && (heldFrames[player] >= REPEAT_FRAMES)));
      held[player][k] = keys[k];
   }
   if (m.pic_time) // the title still hides the cards
   {
      return;
   }
   if (!stillChoosing[player])
   {
      if (pressed[6]) // jump: choose again
      {
         stillChoosing[player] = true;
         menuSound(5, 40);
      }
      return;
   }
   for (int k = 0; k < 4; k++)
   {
      if (pressed[k])
      {
         const int next = nextCharacter(choice, k);
         if (next != choice)
         {
            choice = next;
            menuSound(5, 40);
         }
         heldFrames[player] = 0;
         break;
      }
   }
   if ((pressed[4] || pressed[5]) && !isTaken(choice))
   {
      stillChoosing[player] = false;
      lastChoice[controller] = choice;
      menuSound(3, 40);
      // Somebody else was on the same card
      for (int i = 0; i < (int)m.nombre_de_dyna; i++)
      {
         if ((i != player) && !isBot(i) && stillChoosing[i] && (chosenCharacter[i] == choice))
         {
            chosenCharacter[i] = freeCharacter(choice, i);
         }
      }
   }
}

// A card shows 4 messages in turn, of 3 lines of 6 characters
static void writeCardMessages()
{
   for (int c = 0; c < NB_CHARACTERS; c++)
   {
      char lines[4][19];
      const char *name = characters[c].card;
      bool bot = false, choosing = false;

      for (int i = 0; i < (int)m.nombre_de_dyna; i++)
      {
         if (chosenCharacter[i] == c)
         {
            bot = bot || isBot(i);
            choosing = choosing || (!isBot(i) && stillChoosing[i]);
         }
      }
      for (int i = 0; i < 4; i++)
      {
         const bool odd = i % 2 != 0;
         const char *text = odd ? ((i == 1) ? " join   us    !!  " : " push  fire   !!  ") : NULL;

         if (isTaken(c))
         {
            text = (i < 2) ? NULL : characters[c].message;
            snprintf(lines[i], sizeof(lines[i]), "%s  is  ready ", name);
         }
         else if (choosing)
         {
            text = NULL;
            snprintf(lines[i], sizeof(lines[i]), "%s      %s", name, odd ? "      " : "  ??  ");
         }
         else if (bot)
         {
            text = NULL;
            snprintf(lines[i], sizeof(lines[i]), "%s  is  a bot ", name);
         }
         else
         {
            snprintf(lines[i], sizeof(lines[i]), "      %s      ", name);
         }
         memcpy(m.texte1 + (c * 4 + i) * 32, text ? text : lines[i], 18);
      }
   }
}

// After each step of the game
static void updateCharacterChoice()
{
   static int nbPlayers = 0;

   if (!characterChoice || replay())
   {
      nbPlayers = 0;
      return;
   }
   const int count = m.nombre_de_dyna;

   for (int i = 0; i < nb_dyna; i++)
   {
      if (i >= count)
      {
         chosenCharacter[i] = -1;
         stillChoosing[i] = false;
      }
   }
   if (inTheMenu())
   {
      for (int i = 0; i < count; i++)
      {
         m.name_joueur[i] = 4; // the game does not ask for the letters of the name
         if (!isBot(i))
         {
            movePlayerChoice(i, i >= nbPlayers);
            memcpy(m.nick_t + m.control_joueur[i], characters[chosenCharacter[i]].nick, 4);
         }
      }
   }
   nbPlayers = count;
   // The bots take what is left
   for (int i = 0; i < count; i++)
   {
      if (isBot(i) && ((chosenCharacter[i] < 0) || isUsedByOther(chosenCharacter[i], i)))
      {
         chosenCharacter[i] = -1;
         chosenCharacter[i] = freeCharacter(0, i);
      }
   }
   if (inTheMenu())
   {
      writeCardMessages();
   }
}

// Texts of the menu. Called once, after the initialization of the game
static void initCharacterChoice()
{
   static const char text[] =
       "welcome to kaboom family    players can join the game using their action keys...   move the square to choose"
       " your character   press the bomb button to confirm or jump to change   start to start!    use the b button to"
       " drop a bomb   a to trigger the bomb remote control   x to jump (if you are riding)   select to add a bot  "
       "  kaboom family is based on mr.boom   graphics by zaac exocet easy and marblemad   musics by 4-mat carter"
       " estrayk heatbeat jester kenet maf parsec quazar rez and ultrasyd   (c) 1997-2024 remdy software.     (wrap time)  \xdb";

   characterChoice = true;
   memset(m.message3, ' ', 128);
   if (sizeof(text) <= sizeof(m.tected) + sizeof(m.tecte) + sizeof(m.dummy299) + sizeof(m.dummy300))
   {
      memcpy(m.tected, text, sizeof(text));
   }
}

#endif
