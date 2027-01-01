#ifndef MENU_HPP__
#define MENU_HPP__

// Settings of the matches and buttons of each controller, with their menu.
// In the players screen, holding a button for 5 seconds opens it. The game is stopped
// meanwhile. Everything is saved in the folder of preferences of the user.
//
// Included by sdl2.cpp, after the pads.

#include <stdio.h>
#include <string>
#include <map>
#include "analog.hpp"

extern int joystickDeadZone;
static analog::Profiles savedAnalog;
static analog::State sticks[nb_dyna] = {};
static analog::Options padAnalog[nb_dyna] = {};
// Keep navigation stable while editing a limit with the stick itself.
static analog::Options menuAnalog[nb_dyna] = {};

#define MENU_HOLD_MS 5000
#define MENU_HOLD_SHOWN_MS 1200
#define MENU_CAPTURE_MS 8000
#define NB_PAD_BUTTONS 34
#define PAD_LEFT_TRIGGER 32 // the triggers are axes for SDL
#define PAD_RIGHT_TRIGGER 33
#define TRIGGER_PRESSED 16000
#define DEVICE_KEYBOARD nb_dyna // then one for each side of the keyboard
#define NB_DEVICES (nb_dyna + 2)
#define NO_ACTION (-1)
#define NB_GAME_LEVELS 8

void updateInput(int keyid, int playerNumber, int state, bool isIA);

// ---- Settings of the matches

enum
{
   SETTING_LEVEL, // 0: in sequence, 1: random, then the levels
   SETTING_TIME,
   SETTING_TEAMS,
   SETTING_SKULLS,
   SETTING_SUSHI,
   SETTING_MUSIC,
   SETTING_VOLUME,
   NB_SETTINGS
};

struct Setting
{
   const char *key; // in the file
   const char *label;
   int nbValues, byDefault;
   const char *values[NB_GAME_LEVELS + 3];
};
static const Setting settingsTable[NB_SETTINGS] = {
    {"level", "Fase", NB_GAME_LEVELS + 2, 0, {"Em sequência", "Sorteada", "Doces", "Pinguins", "Lápis", "Selva", "Máquinas", "Futebol", "Céu", "Alienígenas"}},
    {"time", "Duração da partida", 3, 1, {"Curta", "Normal", "Longa"}},
    {"teams", "Times", 4, 0, {"Cada um por si", "Duplas", "Dois times", "Humanos x bots"}},
    {"skulls", "Brócolis por mapa", 4, 2, {"Nenhum", "3", "5", "7"}},
    {"sushi", "Sushi", 2, 1, {"Desligado", "Ligado"}},
    {"music", "Música", 2, 1, {"Desligada", "Ligada"}},
    {"volume", "Volume dos efeitos", 11, DEFAULT_SDL2_FX_VOLUME, {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10"}}};
static int settings[NB_SETTINGS];

static const db levelOrder[NB_GAME_LEVELS] = {1, 2, 6, 4, 3, 8, 5, 7}; // as the original

static void chooseNextLevels()
{
   db next = 0;

   if (settings[SETTING_LEVEL] == 0)
   {
      memcpy(m.liste_terrain, levelOrder, NB_GAME_LEVELS);
      return;
   }
   if (settings[SETTING_LEVEL] == 1)
   {
      do
      {
         next = levelOrder[randomNumber(NB_GAME_LEVELS)];
      } while (next == m.terrain);
   }
   else
   {
      next = levelOrder[settings[SETTING_LEVEL] - 2];
   }
   memset(m.liste_terrain, next, NB_GAME_LEVELS);
}

static void applySettings()
{
   static const int skullsByMap[] = {0, 3, 5, 7}, teamModes[] = {0, 1, 2, 4};

   timeFactor = settings[SETTING_TIME] + 1;
   setTeamMode(teamModes[settings[SETTING_TEAMS]]);
   nbSkulls = skullsByMap[settings[SETTING_SKULLS]];
   sushiEnabled = settings[SETTING_SUSHI] != 0;
   mrboom_set_volumes(settings[SETTING_VOLUME], settings[SETTING_MUSIC] != 0);
   chooseNextLevels();
}

static void defaultSettings()
{
   for (int i = 0; i < NB_SETTINGS; i++)
   {
      settings[i] = settingsTable[i].byDefault;
   }
}

// ---- Buttons

typedef std::vector<int> Buttons; // action of each button
static Buttons padButtons[nb_dyna];
static std::string padKeys[nb_dyna];             // identifies the controller in the file
static std::map<std::string, Buttons> savedPads; // only the changed ones
static Buttons keyboardButtons;                  // by scancode: side * 16 + action
static bool keyboardChanged = false;

static int sameAction(int action) // the shoulders do the same as two other buttons
{
   return (action == button_l) ? button_x : (action == button_r) ? button_a : action;
}

static Buttons defaultPadButtons(PadType type)
{
   Buttons b(NB_PAD_BUTTONS, NO_ACTION);

   b[SDL_CONTROLLER_BUTTON_A] = padProfiles[type].south;
   b[SDL_CONTROLLER_BUTTON_B] = padProfiles[type].east;
   b[SDL_CONTROLLER_BUTTON_X] = padProfiles[type].west;
   b[SDL_CONTROLLER_BUTTON_Y] = padProfiles[type].north;
   b[SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = button_l;
   b[SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = button_r;
   b[SDL_CONTROLLER_BUTTON_BACK] = b[SDL_CONTROLLER_BUTTON_GUIDE] = button_select;
   b[SDL_CONTROLLER_BUTTON_START] = button_start;
   return b;
}

static Buttons defaultKeyboardButtons()
{
   static const int keys[][3] = {
       {SDL_SCANCODE_W, 0, button_up}, {SDL_SCANCODE_S, 0, button_down}, {SDL_SCANCODE_A, 0, button_left},
       {SDL_SCANCODE_D, 0, button_right}, {SDL_SCANCODE_LALT, 0, button_a}, {SDL_SCANCODE_LCTRL, 0, button_b},
       {SDL_SCANCODE_LGUI, 0, button_b}, {SDL_SCANCODE_LSHIFT, 0, button_x},
       {SDL_SCANCODE_UP, 1, button_up}, {SDL_SCANCODE_DOWN, 1, button_down}, {SDL_SCANCODE_LEFT, 1, button_left},
       {SDL_SCANCODE_RIGHT, 1, button_right}, {SDL_SCANCODE_RETURN, 1, button_a}, {SDL_SCANCODE_PAGEDOWN, 1, button_a},
       {SDL_SCANCODE_KP_PERIOD, 1, button_a}, {SDL_SCANCODE_END, 1, button_b}, {SDL_SCANCODE_RCTRL, 1, button_b},
       {SDL_SCANCODE_RGUI, 1, button_b}, {SDL_SCANCODE_KP_0, 1, button_b}, {SDL_SCANCODE_HOME, 1, button_x},
       {SDL_SCANCODE_RSHIFT, 1, button_x}, {SDL_SCANCODE_KP_ENTER, 1, button_x}, {SDL_SCANCODE_F1, 1, button_l},
       {SDL_SCANCODE_F2, 1, button_r}};
   Buttons b(256, NO_ACTION);

   for (unsigned int i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
   {
      b[keys[i][0]] = keys[i][1] * 16 + keys[i][2];
   }
   return b;
}

// These keys always do the same thing
static bool isReservedKey(int scancode)
{
   return (scancode == SDL_SCANCODE_ESCAPE) || (scancode == SDL_SCANCODE_RETURN) || (scancode == SDL_SCANCODE_KP_ENTER) ||
          (scancode == SDL_SCANCODE_SPACE) || (scancode == SDL_SCANCODE_P) || (scancode == SDL_SCANCODE_PAUSE) ||
          (scancode == SDL_SCANCODE_F1) || (scancode == SDL_SCANCODE_F2);
}

static int sideAction(int value) // for the keyboard, keeps the side
{
   return (value < 0) ? value : (value & ~15) | sameAction(value & 15);
}

// The button gets the action, and its old action goes to the buttons which had this one:
// no action is lost
static void assignButton(Buttons &buttons, int button, int action)
{
   const int old = sideAction(buttons[button]);

   if (old == action)
   {
      return;
   }
   for (int i = 0; i < (int)buttons.size(); i++)
   {
      if (sideAction(buttons[i]) == action)
      {
         buttons[i] = ((old >= 0) && ((old & 15) == button_y)) ? NO_ACTION : old;
      }
   }
   buttons[button] = action;
}

static void connectPadButtons(int player, SDL_Joystick *joystick)
{
   char guid[64];

   SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(joystick), guid, sizeof(guid));
   const char *serial = SDL_JoystickGetSerial(joystick); // two equal controllers may differ
   padKeys[player] = std::string(guid) + "/" + (serial ? serial : "");
   std::replace(padKeys[player].begin(), padKeys[player].end(), ' ', '_');
   const std::string key = padKeys[player];
   for (int number = 2, i = 0; i < nb_dyna; i++) // the same model without a serial number
   {
      if ((i != player) && (padKeys[i] == padKeys[player]))
      {
         padKeys[player] = key + "#" + std::to_string(number++);
         i = -1;
      }
   }
   std::map<std::string, Buttons>::const_iterator saved = savedPads.find(padKeys[player]);
   const auto profile = savedAnalog.find(padKeys[player]);
   padAnalog[player] = profile == savedAnalog.end() ? analog::Options{} : profile->second;
   menuAnalog[player] = padAnalog[player];
   sticks[player] = analog::State{};
   padButtons[player] = (saved != savedPads.end()) ? saved->second : defaultPadButtons(padTypes[player]);
}

// ---- File

static std::string settingsPath()
{
   char *folder = SDL_GetPrefPath("", "Kaboom Family");
   const std::string path = folder ? std::string(folder) + "settings.txt" : "";
   SDL_free(folder);
   return path;
}

static bool isAction(int action)
{
   return (action >= NO_ACTION) && (action < button_error);
}

static void loadSettings()
{
   char line[512], key[256];
   int position = 0;

   srand((unsigned int)SDL_GetPerformanceCounter()); // random levels
   savedAnalog.clear();
   defaultSettings();
   keyboardButtons = defaultKeyboardButtons();
   FILE *file = fopen(settingsPath().c_str(), "r");
   if (file == NULL)
   {
      return;
   }
   while (fgets(line, sizeof(line), file))
   {
      int value = 0, next = 0;
      if (sscanf(line, "%255s%n", key, &position) != 1)
      {
         continue;
      }
      if (!strcmp(key, "analog"))
      {
         analog::read(savedAnalog, line);
      }
      else if (!strcmp(key, "pad"))
      {
         Buttons b;
         if (sscanf(line + position, "%255s%n", key, &next) != 1)
         {
            continue;
         }
         position += next;
         while ((sscanf(line + position, "%d%n", &value, &next) == 1) && isAction(value))
         {
            b.push_back(value);
            position += next;
         }
         if (b.size() == NB_PAD_BUTTONS)
         {
            savedPads[key] = b;
         }
      }
      else if (!strcmp(key, "keyboard"))
      {
         Buttons b(256, NO_ACTION);
         int scancode = 0, count = 0;
         while ((sscanf(line + position, "%d:%d%n", &scancode, &value, &next) == 2) && (scancode >= 0) && (scancode < 256) &&
                (value >= 0) && (value < 32) && isAction(value & 15))
         {
            b[scancode] = value;
            count++;
            position += next;
         }
         if (count > 0)
         {
            keyboardButtons = b;
            keyboardChanged = true;
         }
      }
      else if (sscanf(line + position, "%d", &value) == 1)
      {
         for (int i = 0; i < NB_SETTINGS; i++)
         {
            if (!strcmp(key, settingsTable[i].key) && (value >= 0) && (value < settingsTable[i].nbValues))
            {
               settings[i] = value;
            }
         }
      }
   }
   fclose(file);
}

static void saveSettings()
{
   const std::string path = settingsPath(), temporary = path + ".new";
   FILE *file = fopen(temporary.c_str(), "w");

   if (file == NULL)
   {
      log_error("Cannot save the settings in %s\n", path.c_str());
      return;
   }
   for (int i = 0; i < NB_SETTINGS; i++)
   {
      fprintf(file, "%s %d\n", settingsTable[i].key, settings[i]);
   }
   for (std::map<std::string, Buttons>::const_iterator pad = savedPads.begin(); pad != savedPads.end(); ++pad)
   {
      fprintf(file, "pad %s", pad->first.c_str());
      for (unsigned int i = 0; i < pad->second.size(); i++)
      {
         fprintf(file, " %d", pad->second[i]);
      }
      fprintf(file, "\n");
   }
   analog::write(file, savedAnalog);
   if (keyboardChanged)
   {
      fprintf(file, "keyboard");
      for (unsigned int i = 0; i < keyboardButtons.size(); i++)
      {
         if (keyboardButtons[i] >= 0)
         {
            fprintf(file, " %d:%d", i, keyboardButtons[i]);
         }
      }
      fprintf(file, "\n");
   }
   if ((fclose(file) != 0) || (rename(temporary.c_str(), path.c_str()) != 0))
   {
      log_error("Cannot save the settings in %s\n", path.c_str());
   }
}

// ---- Menu

enum MenuPage
{
   MENU_CLOSED,
   MENU_MAIN,
   MENU_BUTTONS,
   MENU_ANALOG
};
enum // after the settings, in the main page
{
   ROW_BUTTONS = NB_SETTINGS,
   ROW_ANALOG,
   ROW_DEFAULTS,
   ROW_CLOSE,
   NB_MAIN_ROWS
};
struct ButtonRow
{
   int action;
   const char *label;
};
static const ButtonRow buttonRows[] = { // the first 4: only for the keyboard, the last 2: only for the pads
    {button_up, "Cima"}, {button_down, "Baixo"}, {button_left, "Esquerda"}, {button_right, "Direita"},
    {button_b, "Soltar bomba"}, {button_a, "Detonador"}, {button_x, "Pular"},
    {button_start, "Começar / pausar"}, {button_select, "Adicionar bot"}};

static bool menuAvailable = false; // needs the high resolution pictures
static MenuPage menuPage = MENU_CLOSED;
static int menuRow = 0, menuDevice = 0; // menuDevice: whose buttons are changed
static int captureAction = NO_ACTION;
static uint32_t captureStart = 0;
static int heldButton[NB_DEVICES];
static uint32_t heldSince[NB_DEVICES];
static int menuDirection[NB_DEVICES] = {0}; // button_up... or 0
static uint32_t menuNextRepeat[NB_DEVICES];
static int keyboardSide = 1;

static bool isMenuOpen()
{
   return menuPage != MENU_CLOSED;
}

static Buttons &menuButtons()
{
   return (menuDevice >= DEVICE_KEYBOARD) ? keyboardButtons : padButtons[menuDevice];
}

static int firstButtonRow()
{
   return (menuDevice >= DEVICE_KEYBOARD) ? 0 : 4;
}

static int nbButtonRows()
{
   return (menuDevice >= DEVICE_KEYBOARD) ? 7 : 5;
}

static int nbMenuRows()
{
   if (menuPage == MENU_ANALOG) return 5;
   return (menuPage == MENU_MAIN) ? (int)NB_MAIN_ROWS : nbButtonRows() + 2;
}

static void releaseEverything()
{
   memset(m.total_t, 0, KEY_START + 3);
   memset(menuDirection, 0, sizeof(menuDirection));
   for (int pad = 0; pad < nb_dyna; ++pad)
   {
      if (padAnalog[pad].four || menuAnalog[pad].four || padAnalog[pad].percent != menuAnalog[pad].percent)
         memset(axis[pad], 0, sizeof(axis[pad]));
      sticks[pad] = analog::State{};
      menuAnalog[pad] = padAnalog[pad];
   }
   for (int i = 0; i < NB_DEVICES; i++)
   {
      heldButton[i] = -1;
   }
   anyStartButtonPushedMask = anySelectButtonPushedMask = 0;
}

static void openMenu()
{
   releaseEverything();
   menuPage = MENU_MAIN;
   menuRow = 0;
   captureAction = NO_ACTION;
   menuSound(10, 30);
}

static void closeMenu()
{
   releaseEverything();
   menuPage = MENU_CLOSED;
   applySettings();
   saveSettings();
   menuSound(3, 40);
}

// Switch only between occupied slots. Keyboard users start on the first one.
static bool selectAnalogPad(int step)
{
   for (int i = 1; i <= nb_dyna; ++i)
   {
      int pad = (menuDevice + i * step + nb_dyna) % nb_dyna;
      if (joysticks[pad])
      {
         menuDevice = pad;
         return true;
      }
   }
   return false;
}

static int analogPercent(int pad)
{
   int limit = analog::threshold(padAnalog[pad], joystickDeadZone);
   return (std::max(0, std::min(32767, limit)) * 100 + 16383) / 32767;
}

static void changeAnalog(int step)
{
   analog::Options &options = padAnalog[menuDevice];
   if (menuRow == 0)
      selectAnalogPad(step);
   else if (menuRow == 1)
      options.percent = std::max(10, std::min(60, analogPercent(menuDevice) + step));
   else if (menuRow == 2)
      options.four = step > 0;
   else
      return;

   if (menuRow != 0)
   {
      savedAnalog[padKeys[menuDevice]] = options;
      saveSettings();
   }
   menuSound(3, 40);
}

static void menuChange(int step)
{
   if (menuPage == MENU_ANALOG)
   {
      changeAnalog(step);
      return;
   }
   if ((menuPage != MENU_MAIN) || (menuRow >= NB_SETTINGS))
   {
      return;
   }
   const int count = settingsTable[menuRow].nbValues;
   if (menuRow == SETTING_VOLUME) // does not turn around
   {
      settings[menuRow] = std::max(0, std::min(count - 1, settings[menuRow] + step));
   }
   else
   {
      settings[menuRow] = (settings[menuRow] + step + count) % count;
   }
   applySettings();
   menuSound(3, 40);
}

static void menuMove(int direction)
{
   if (captureAction != NO_ACTION)
   {
      return;
   }
   if ((direction == button_left) || (direction == button_right))
   {
      menuChange((direction == button_right) ? 1 : -1);
      return;
   }
   menuRow = (menuRow + ((direction == button_down) ? 1 : nbMenuRows() - 1)) % nbMenuRows();
   menuSound(5, 40);
}

static void menuBack()
{
   if (menuPage == MENU_BUTTONS || menuPage == MENU_ANALOG)
   {
      menuRow = menuPage == MENU_ANALOG ? ROW_ANALOG : ROW_BUTTONS;
      menuPage = MENU_MAIN;
      saveSettings();
      menuSound(5, 40);
   }
   else
   {
      closeMenu();
   }
}

static void menuConfirm(int device)
{
   if (menuPage == MENU_MAIN)
   {
      if (menuRow == ROW_CLOSE)
      {
         closeMenu();
      }
      else if (menuRow == ROW_DEFAULTS)
      {
         defaultSettings();
         applySettings();
         menuSound(3, 40);
      }
      else if (menuRow == ROW_ANALOG)
      {
         menuDevice = device < nb_dyna ? device : nb_dyna - 1;
         if (device >= nb_dyna && !selectAnalogPad(1))
         {
            menuSound(14, 40);
            return;
         }
         menuPage = MENU_ANALOG;
         menuRow = 0;
         menuSound(3, 40);
      }
      else if (menuRow == ROW_BUTTONS)
      {
         menuDevice = device;
         menuPage = MENU_BUTTONS;
         menuRow = 0;
         menuSound(3, 40);
      }
      else
      {
         menuChange(1);
      }
      return;
   }
   if (menuPage == MENU_ANALOG)
   {
      if (menuRow == 4)
         menuBack();
      else if (menuRow == 3)
      {
         padAnalog[menuDevice] = analog::Options{};
         savedAnalog.erase(padKeys[menuDevice]);
         saveSettings();
         menuSound(3, 40);
      }
      else
         changeAnalog(menuRow == 2 && padAnalog[menuDevice].four ? -1 : 1);
      return;
   }
   if (menuRow == nbButtonRows() + 1)
   {
      menuBack();
   }
   else if (menuRow == nbButtonRows())
   {
      if (menuDevice >= DEVICE_KEYBOARD)
      {
         keyboardButtons = defaultKeyboardButtons();
         keyboardChanged = false;
      }
      else
      {
         padButtons[menuDevice] = defaultPadButtons(padTypes[menuDevice]);
         savedPads.erase(padKeys[menuDevice]);
      }
      menuSound(3, 40);
   }
   else
   {
      captureAction = buttonRows[firstButtonRow() + menuRow].action;
      captureStart = SDL_GetTicks();
      menuSound(10, 40);
   }
}

static void menuCapture(int button)
{
   if (menuDevice >= DEVICE_KEYBOARD)
   {
      if (isReservedKey(button))
      {
         if (button == SDL_SCANCODE_ESCAPE)
         {
            captureAction = NO_ACTION;
         }
         menuSound(14, 40);
         return;
      }
      assignButton(keyboardButtons, button, (menuDevice - DEVICE_KEYBOARD) * 16 + captureAction);
      keyboardChanged = true;
   }
   else
   {
      assignButton(padButtons[menuDevice], button, captureAction);
      savedPads[padKeys[menuDevice]] = padButtons[menuDevice];
   }
   captureAction = NO_ACTION;
   menuSound(3, 40);
}

// The others cannot change the buttons of somebody
static bool isMenuFor(int device)
{
   return (menuPage != MENU_BUTTONS) || (device == menuDevice);
}

static void menuPressDirection(int device, int direction, int state)
{
   if (!state)
   {
      if (menuDirection[device] == direction)
      {
         menuDirection[device] = 0;
      }
   }
   else if ((menuDirection[device] != direction) && isMenuFor(device))
   {
      menuDirection[device] = direction;
      menuNextRepeat[device] = SDL_GetTicks() + 400;
      menuMove(direction);
   }
}

// The menu always uses the same buttons, whatever was configured
static void menuPadButton(int player, int button)
{
   if (!isMenuFor(player))
   {
      return;
   }
   if (captureAction != NO_ACTION)
   {
      menuCapture(button);
   }
   else if ((button == SDL_CONTROLLER_BUTTON_B) || (button == SDL_CONTROLLER_BUTTON_BACK))
   {
      menuBack();
   }
   else if (button <= SDL_CONTROLLER_BUTTON_START)
   {
      menuConfirm(player);
   }
}

static void menuKey(int scancode, int state)
{
   static const int arrows[][3] = {
       {SDL_SCANCODE_UP, 1, button_up}, {SDL_SCANCODE_DOWN, 1, button_down}, {SDL_SCANCODE_LEFT, 1, button_left},
       {SDL_SCANCODE_RIGHT, 1, button_right}, {SDL_SCANCODE_W, 0, button_up}, {SDL_SCANCODE_S, 0, button_down},
       {SDL_SCANCODE_A, 0, button_left}, {SDL_SCANCODE_D, 0, button_right}};

   if (captureAction != NO_ACTION)
   {
      if (state && (menuDevice >= DEVICE_KEYBOARD))
      {
         menuCapture(scancode);
      }
      return;
   }
   for (unsigned int i = 0; i < sizeof(arrows) / sizeof(arrows[0]); i++)
   {
      if (arrows[i][0] == scancode)
      {
         keyboardSide = arrows[i][1];
         // In the page of the buttons, both sides can move
         const int device = (menuPage == MENU_BUTTONS) && (menuDevice >= DEVICE_KEYBOARD) ? menuDevice : DEVICE_KEYBOARD + keyboardSide;
         menuPressDirection(device, arrows[i][2], state);
         return;
      }
   }
   if (!state || ((menuPage == MENU_BUTTONS) && (menuDevice < DEVICE_KEYBOARD)))
   {
      return;
   }
   if ((scancode == SDL_SCANCODE_ESCAPE) || (scancode == SDL_SCANCODE_BACKSPACE))
   {
      menuBack();
   }
   else if ((scancode == SDL_SCANCODE_RETURN) || (scancode == SDL_SCANCODE_KP_ENTER) || (scancode == SDL_SCANCODE_SPACE))
   {
      menuConfirm(DEVICE_KEYBOARD + keyboardSide);
   }
   else if ((keyboardButtons[scancode] >= 0) && ((keyboardButtons[scancode] & 15) == button_b))
   {
      menuConfirm(DEVICE_KEYBOARD + keyboardButtons[scancode] / 16);
   }
}

// To open the menu: the same button for 5 seconds
static void holdForMenu(int device, int button, int state)
{
   if (state)
   {
      heldButton[device] = button;
      heldSince[device] = SDL_GetTicks();
   }
   else if (heldButton[device] == button)
   {
      heldButton[device] = -1;
   }
}

static bool isLobby()
{
   return menuAvailable && inTheMenu() && !replay() && !m.pic_time;
}

static uint32_t menuHoldTime()
{
   uint32_t longest = 0;

   for (int i = 0; i < NB_DEVICES; i++)
   {
      if (heldButton[i] >= 0)
      {
         longest = std::max(longest, SDL_GetTicks() - heldSince[i]);
      }
   }
   return longest;
}

// A button of a controller, mapped or not
static void padButton(int player, int which, int button, int state)
{
   if ((button < 0) || (button >= NB_PAD_BUTTONS) || (padButtons[player].size() != NB_PAD_BUTTONS))
   {
      return;
   }
   if (isMenuOpen())
   {
      if (state)
      {
         menuPadButton(player, button);
      }
      return;
   }
   const int action = padButtons[player][button];
   const int bit = 1 << (which & 31);

   if ((button <= SDL_CONTROLLER_BUTTON_Y) || (sameAction(action) == button_b) || (sameAction(action) == button_a) ||
       (sameAction(action) == button_x))
   {
      holdForMenu(player, button, state);
   }
   if (action == button_select)
   {
      anySelectButtonPushedMask = state ? (anySelectButtonPushedMask | bit) : (anySelectButtonPushedMask & ~bit);
   }
   if (action == button_start)
   {
      anyStartButtonPushedMask = state ? (anyStartButtonPushedMask | bit) : (anyStartButtonPushedMask & ~bit);
   }
   if (action != NO_ACTION)
   {
      updateInput(action, player, state, false);
   }
}

static void padTrigger(int player, int which, int button, int value)
{
   static bool pressed[nb_dyna][2];
   bool &before = pressed[player][button - PAD_LEFT_TRIGGER];
   const bool now = value > TRIGGER_PRESSED;

   if (now != before)
   {
      before = now;
      padButton(player, which, button, now);
   }
}

static void disconnectPadButtons(int player)
{
   heldButton[player] = -1;
   menuDirection[player] = 0;
   padButtons[player].clear();
   padKeys[player].clear();
   sticks[player] = analog::State{};
   if (menuPage == MENU_ANALOG && menuDevice == player) menuBack();
   if ((menuPage == MENU_BUTTONS) && (menuDevice == player))
   {
      captureAction = NO_ACTION;
      menuBack();
   }
}

// Once for each picture. Returns true when the game must wait
static bool updateMenu()
{
   if (!isMenuOpen())
   {
      if (!isLobby())
      {
         for (int i = 0; i < NB_DEVICES; i++)
         {
            heldSince[i] = SDL_GetTicks();
         }
      }
      else if (menuHoldTime() >= MENU_HOLD_MS)
      {
         openMenu();
      }
      return isMenuOpen();
   }
   if ((captureAction != NO_ACTION) && (SDL_GetTicks() - captureStart >= MENU_CAPTURE_MS))
   {
      captureAction = NO_ACTION;
      menuSound(14, 40);
   }
   for (int i = 0; i < NB_DEVICES; i++)
   {
      if (menuDirection[i] && isMenuFor(i) && ((int)(SDL_GetTicks() - menuNextRepeat[i]) >= 0))
      {
         menuNextRepeat[i] = SDL_GetTicks() + 130;
         menuMove(menuDirection[i]);
      }
   }
   return true;
}

// ---- Drawing

static std::string buttonName(int button)
{
   char name[64];

   if (menuDevice >= DEVICE_KEYBOARD)
   {
      static const struct
      {
         int scancode;
         const char *name;
      } keys[] = {{SDL_SCANCODE_UP, "Seta para cima"}, {SDL_SCANCODE_DOWN, "Seta para baixo"}, {SDL_SCANCODE_LEFT, "Seta esquerda"},
                  {SDL_SCANCODE_RIGHT, "Seta direita"}, {SDL_SCANCODE_RETURN, "Enter"},
#ifdef __APPLE__
                  {SDL_SCANCODE_LGUI, "Command esquerdo"}, {SDL_SCANCODE_RGUI, "Command direito"},
                  {SDL_SCANCODE_LALT, "Option esquerdo"}, {SDL_SCANCODE_RALT, "Option direito"},
#else
                  {SDL_SCANCODE_LALT, "Alt esquerdo"}, {SDL_SCANCODE_RALT, "Alt direito"},
#endif
                  {SDL_SCANCODE_LCTRL, "Ctrl esquerdo"}, {SDL_SCANCODE_RCTRL, "Ctrl direito"},
                  {SDL_SCANCODE_LSHIFT, "Shift esquerdo"}, {SDL_SCANCODE_RSHIFT, "Shift direito"}};
      for (unsigned int i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
      {
         if (keys[i].scancode == button)
         {
            return keys[i].name;
         }
      }
      const char *key = SDL_GetKeyName(SDL_GetKeyFromScancode((SDL_Scancode)button));
      return ((key != NULL) && key[0]) ? key : SDL_GetScancodeName((SDL_Scancode)button);
   }
   if (padTypes[menuDevice] == PAD_UNMAPPED)
   {
      snprintf(name, sizeof(name), "Botão %d", button + 1);
      return name;
   }
   static const char *names[] = {"Botão de baixo", "Botão da direita", "Botão da esquerda", "Botão de cima", "Menos / Select",
                                 "Home", "Mais / Start", "Apertar alavanca L", "Apertar alavanca R", "L (ombro)", "R (ombro)",
                                 "Seta para cima", "Seta para baixo", "Seta esquerda", "Seta direita"};
   if (button < (int)(sizeof(names) / sizeof(names[0])))
   {
      return names[button];
   }
   if (button >= PAD_LEFT_TRIGGER)
   {
      return (button == PAD_LEFT_TRIGGER) ? "Gatilho L" : "Gatilho R";
   }
   snprintf(name, sizeof(name), "Botão extra %d", button - 14);
   return name;
}

static std::string buttonOf(int action)
{
   const Buttons &buttons = menuButtons();
   const bool keyboard = menuDevice >= DEVICE_KEYBOARD;
   const int wanted = keyboard ? (menuDevice - DEVICE_KEYBOARD) * 16 + action : action;

   if (!keyboard)
   {
      for (int i = 0; i < (int)buttons.size(); i++)
      {
         if (sideAction(buttons[i]) == wanted)
         {
            return buttonName(i);
         }
      }
      return "nenhum";
   }
   for (int pass = 0; pass < 2; pass++) // the keypad last, many keyboards do not have it
   {
      for (int i = (int)buttons.size() - 1; i >= 0; i--)
      {
         const bool rare = (i == SDL_SCANCODE_F1) || (i == SDL_SCANCODE_F2) ||
                           ((i >= SDL_SCANCODE_INSERT) && (i <= SDL_SCANCODE_KP_PERIOD) && ((i < SDL_SCANCODE_RIGHT) || (i > SDL_SCANCODE_UP)));
         if ((sideAction(buttons[i]) == wanted) && (rare == (pass == 1)))
         {
            return buttonName(i);
         }
      }
   }
   return "nenhum";
}

#define MENU_CENTER 960
#define MENU_LEFT 400
#define MENU_VALUE 1230 // center of the values
#define MENU_TOP 232
#define MENU_ROW 84

static void renderMenuRow(const HdCanvas &canvas, int row, const char *label, const std::string &value, bool change)
{
   const int y = MENU_TOP + row * (menuPage == MENU_MAIN ? 76 : MENU_ROW);

   if (row == menuRow)
   {
      drawBox(canvas, MENU_CENTER, y, 600, 38, 24, 0, 0xff8a00, 255);
   }
   if (value.empty())
   {
      drawText(canvas, label, MENU_CENTER, y, 0);
      return;
   }
   drawText(canvas, label, MENU_LEFT, y, -1);
   drawText(canvas, (change && (row == menuRow)) ? "<  " + value + "  >" : value, MENU_VALUE, y, 0);
}

static void renderMenu(const HdCanvas &canvas)
{
   const int size = WIDTH * canvas.factor * HEIGHT * canvas.factor;

   if (!isMenuOpen())
   {
      const uint32_t held = isLobby() ? menuHoldTime() : 0;
      if (held > MENU_HOLD_SHOWN_MS)
      {
         const int width = 400 * std::min(held, (uint32_t)MENU_HOLD_MS) / MENU_HOLD_MS;
         drawBox(canvas, MENU_CENTER, 600, 460, 90, 40, 0, 0x1a1440, 240);
         drawText(canvas, "Continue segurando: menu", MENU_CENTER, 572, 0);
         drawBox(canvas, MENU_CENTER, 640, 404, 18, 16, 0, 0x4a4080, 255);
         drawBox(canvas, MENU_CENTER - 400 + width, 640, width, 14, 12, 0, 0xff8a00, 255);
      }
      return;
   }
   for (int i = 0; i < size; i++)
   {
      canvas.trg[i] = (canvas.trg[i] >> 2) & 0x3f3f3f;
   }
   drawBox(canvas, MENU_CENTER, 600, 660, 560, 50, 0, 0x2a2060, 255);
   drawBox(canvas, MENU_CENTER, 600, 660, 560, 50, 10, 0xffd23c, 255);
   if (menuPage == MENU_MAIN)
   {
      drawText(canvas, "MENU", MENU_CENTER, 120, 0);
      for (int i = 0; i < NB_SETTINGS; i++)
      {
         renderMenuRow(canvas, i, settingsTable[i].label, settingsTable[i].values[settings[i]], true);
      }
      renderMenuRow(canvas, ROW_BUTTONS, "Configurar meus controles", "", false);
      renderMenuRow(canvas, ROW_ANALOG, "Analógico por controle", SDL_NumJoysticks() ? "" : "Sem controle", false);
      renderMenuRow(canvas, ROW_DEFAULTS, "Voltar ao padrão", "", false);
      renderMenuRow(canvas, ROW_CLOSE, "Salvar e fechar", "", false);
   }
   else if (menuPage == MENU_ANALOG)
   {
      const analog::Options &options = padAnalog[menuDevice];
      drawText(canvas, "ANALÓGICO", MENU_CENTER, 120, 0);
      renderMenuRow(canvas, 0, "Controle", std::to_string(menuDevice + 1), true);
      renderMenuRow(canvas, 1, "Zona morta", std::to_string(analogPercent(menuDevice)) + (options.percent ? "%" : "% padrão"), true);
      renderMenuRow(canvas, 2, "Quatro direções", options.four ? "Ligado" : "Desligado", true);
      renderMenuRow(canvas, 3, "Restaurar o padrão", "", false);
      renderMenuRow(canvas, 4, "Voltar", "", false);
      drawText(canvas, "Maior zona morta reduz a sensibilidade", MENU_CENTER, 820, 0);
      drawText(canvas, "Esquerda e direita para ajustar", MENU_CENTER, 900, 0);
   }
   else
   {
      char title[80];
      if (menuDevice >= DEVICE_KEYBOARD)
      {
         snprintf(title, sizeof(title), "TECLADO: JOGADOR %s", (menuDevice == DEVICE_KEYBOARD) ? "DA ESQUERDA" : "DA DIREITA");
      }
      else
      {
         snprintf(title, sizeof(title), "CONTROLE %d", menuDevice + 1);
      }
      drawText(canvas, title, MENU_CENTER, 120, 0);
      for (int i = 0; i < nbButtonRows(); i++)
      {
         const ButtonRow &row = buttonRows[firstButtonRow() + i];
         renderMenuRow(canvas, i, row.label, (captureAction == row.action) ? "..." : buttonOf(row.action), false);
      }
      renderMenuRow(canvas, nbButtonRows(), "Voltar ao padrão", "", false);
      renderMenuRow(canvas, nbButtonRows() + 1, "Voltar", "", false);
   }
   if (captureAction != NO_ACTION)
   {
      char text[80];
      const int left = (MENU_CAPTURE_MS - std::min((uint32_t)MENU_CAPTURE_MS, SDL_GetTicks() - captureStart) + 999) / 1000;
      snprintf(text, sizeof(text), "Aperte o botão novo... %d", left);
      drawBox(canvas, MENU_CENTER, 1088, 420, 40, 24, 0, 0xc02060, 255);
      drawText(canvas, text, MENU_CENTER, 1088, 0);
   }
   else
   {
      drawText(canvas, "Bomba: escolher     Botão da direita ou Esc: voltar", MENU_CENTER, 1088, 0);
   }
}

static void initMenu()
{
   for (int i = 0; i < NB_DEVICES; i++)
   {
      heldButton[i] = -1;
   }
   menuAvailable = (hdFont.cell != 0) && (hdScreens[SCREEN_PLAYERS].art != NULL) && characterChoice;
   menuRenderer = renderMenu;
}

#endif
