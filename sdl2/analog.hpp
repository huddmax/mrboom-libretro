#ifndef KABOOM_ANALOG_HPP
#define KABOOM_ANALOG_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <sstream>
#include <string>

namespace analog
{
struct Options
{
   int percent; // 0 follows --deadzone exactly, including after a restart
   bool four;
};

inline int threshold(Options options, int fallback)
{
   return options.percent ? (32767 * options.percent + 50) / 100 : fallback;
}

inline int legacy(int value, int limit)
{
   return value < -limit ? -1 : value > limit ? 1 : 0;
}

// Signed axis: +/-1 horizontal, +/-2 vertical. Both sticks belong to the same pad.
inline int direction(const int raw[4], int limit, int previous)
{
   int v[2];
   for (int i = 0; i < 2; ++i)
      v[i] = std::abs(raw[i]) >= std::abs(raw[i+2]) ? raw[i] : raw[i+2];

   limit = std::max(0, std::min(limit, 32768));
   int winner = std::abs(v[1]) > std::abs(v[0]) ? 1 : 0;
   if (previous)
   {
      int old = std::abs(previous) - 1;
      int strength = std::abs(v[old]);
      // Release at 80% of entry. Require an 8% full-scale lead to turn.
      if ((previous * v[old] > 0) && strength > limit * 4 / 5 &&
          std::abs(v[1-old]) <= std::max(limit, strength + 2621))
         return previous;
   }
   if (std::abs(v[winner]) <= limit)
      return 0;
   return v[winner] > 0 ? winner + 1 : -winner - 1;
}

struct State
{
   int raw[4];
   int held;
   int move(int axis, int value, int limit)
   {
      raw[axis] = value;
      return held = direction(raw, limit, held);
   }
};

typedef std::map<std::string, Options> Profiles;

inline void read(Profiles &profiles, const char *line)
{
   std::istringstream in(line);
   std::string tag, key, extra;
   int percent, four;
   if (in >> tag >> key >> percent >> four && tag == "analog" && !(in >> extra) &&
       key.size() <= 255 && (percent == 0 || (percent >= 10 && percent <= 60)) &&
       (four == 0 || four == 1))
      profiles[key] = Options{percent, four != 0};
}

inline void write(FILE *file, const Profiles &profiles)
{
   for (const auto &entry : profiles)
      std::fprintf(file, "analog %s %d %d\n", entry.first.c_str(), entry.second.percent, int(entry.second.four));
}
}
#endif
