#ifndef DEATHSOUND_HPP__
#define DEATHSOUND_HPP__

// The Japanese checkout, when a player dies (human or bot, whatever the cause).
//
// It has a channel of its own: several deaths together are heard once, and a later death
// starts it again instead of adding a second voice. The recorded demos stay silent.

#include <SDL_mixer.h>
#include <string>
#include "mrboom.h"
#include "common.hpp"
#include "MrboomHelper.hpp"

#define DEATH_SOUND_CHANNEL 0
#define DEATH_SOUND_TOGETHER 30 // frames: these deaths count as one

extern bool audio;

static Mix_Chunk *deathSound = NULL;
static bool aliveBefore[nb_dyna];
static int sinceDeathSound = DEATH_SOUND_TOGETHER;

static void initDeathSound()
{
   if (!audio)
   {
      return;
   }
   char *base = SDL_GetBasePath();
   std::string path = std::string(base ? base : "") + "Assets/sfx/arigato-checkout.wav";
   SDL_free(base);
   deathSound = Mix_LoadWAV(path.c_str());
   if (deathSound == NULL)
   {
      log_info("%s not found, no sound when a player dies\n", path.c_str());
      return;
   }
   Mix_AllocateChannels(MIX_CHANNELS + 1); // the game keeps its 8
   Mix_ReserveChannels(DEATH_SOUND_CHANNEL + 1);
}

// Around each step of the game. Outside a match nobody dies: the next round resets the players
static void rememberAlive()
{
   for (int i = 0; i < nb_dyna; i++)
   {
      aliveBefore[i] = isGameActive() && !replay() && (i < (int)m.nombre_de_dyna) && isAlive(i);
   }
}

static void updateDeathSound()
{
   bool died = false;

   if (sinceDeathSound < DEATH_SOUND_TOGETHER)
   {
      sinceDeathSound++;
   }
   for (int i = 0; i < nb_dyna; i++)
   {
      died = died || (aliveBefore[i] && isGameActive() && !isAlive(i));
   }
   if (!died || (sinceDeathSound < DEATH_SOUND_TOGETHER))
   {
      return;
   }
   sinceDeathSound = 0;
   if (deathSound != NULL)
   {
      Mix_VolumeChunk(deathSound, MIX_MAX_VOLUME * sdl2_fx_volume / 10);
      Mix_PlayChannel(DEATH_SOUND_CHANNEL, deathSound, 0);
   }
}

#endif
