#ifndef DEATHSOUND_HPP__
#define DEATHSOUND_HPP__

// The Japanese checkout, when a player dies (human or bot, whatever the cause), and in the
// victory screen instead of the original sound.
//
// It has a channel of its own: several deaths together are heard once, and a later death
// starts it again instead of adding a second voice. The recorded demos stay silent.

#include <SDL_mixer.h>
#include <math.h>
#include <algorithm>
#include <string>
#include "mrboom.h"
#include "common.hpp"
#include "MrboomHelper.hpp"

#define DEATH_SOUND_CHANNEL 0
#define DEATH_SOUND_TOGETHER 30 // frames: these deaths count as one
#define DEATH_SOUND_GAIN 3.0f   // the recording is quiet: it must be heard above the explosions

extern bool audio;
extern bool (*victorySoundHook)();

static Mix_Chunk *deathSound = NULL;
static bool aliveBefore[nb_dyna];
static int sinceDeathSound = DEATH_SOUND_TOGETHER;
static bool victoryWaiting = false;

// Louder without clipping: the peaks are rounded
static void amplify(Mix_Chunk *chunk)
{
   Uint16 format = 0;

   Mix_QuerySpec(NULL, &format, NULL);
   if (format != AUDIO_S16SYS)
   {
      return;
   }
   Sint16 *samples = (Sint16 *)chunk->abuf;
   for (Uint32 i = 0; i < chunk->alen / sizeof(Sint16); i++)
   {
      samples[i] = (Sint16)(32000 * tanhf(samples[i] * DEATH_SOUND_GAIN / 32000));
   }
}

// At the usual volume of the effects it is already at the maximum. 0 is silence
static void playCheckout()
{
   if (deathSound != NULL)
   {
      Mix_VolumeChunk(deathSound, std::min(MIX_MAX_VOLUME, MIX_MAX_VOLUME * sdl2_fx_volume / DEFAULT_SDL2_FX_VOLUME));
      Mix_PlayChannel(DEATH_SOUND_CHANNEL, deathSound, 0);
   }
}

static bool playVictorySound()
{
   if ((deathSound == NULL) || replay())
   {
      return false;
   }
   victoryWaiting = true; // after the end of the one of the last death
   return true;
}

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
   amplify(deathSound);
   victorySoundHook = playVictorySound;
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

   if (victoryWaiting && (!won() || !Mix_Playing(DEATH_SOUND_CHANNEL)))
   {
      if (won())
      {
         playCheckout();
      }
      victoryWaiting = false;
   }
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
   playCheckout();
}

#endif
