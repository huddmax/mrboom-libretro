// c++ -std=c++11 tools/tests/analog.cpp -o /tmp/test-analog && /tmp/test-analog
#include "../../sdl2/analog.hpp"
#include <cassert>

int main()
{
   using namespace analog;
   assert(threshold({}, 8000) == 8000);
   assert(threshold({0, true}, 12345) == 12345);
   assert(threshold({10, false}, 8000) == 3277);
   assert(threshold({60, false}, 8000) == 19660);
   for (int limit : {3277, 8000, 19660})
   {
      for (int value = -32768; value <= 32767; ++value)
         assert(legacy(value, limit) == (value < -limit ? -1 : value > limit ? 1 : 0));
      State pad = {};
      assert(pad.move(0, limit, limit) == 0);
      assert(pad.move(0, limit+1, limit) == 1);
      assert(pad.move(0, limit-1, limit) == 1);
      assert(pad.move(0, limit*4/5, limit) == 0);
      assert(pad.move(1, -limit-1, limit) == -2);
      assert(pad.move(1, limit+1, limit) == 2);
      assert(pad.move(1, 0, limit) == 0);
   }
   State pad = {};
   assert(pad.move(0, 16000, 8000) == 1);
   assert(pad.move(1, -17000, 8000) == 1);
   assert(pad.move(1, -20000, 8000) == -2);
   assert(pad.move(0, -21000, 8000) == -2);
   assert(pad.move(1, 0, 8000) == -1);
   assert(pad.move(3, -32768, 8000) == -2);
   assert(pad.move(0, 0, 8000) == -2);
   assert(pad.move(3, 0, 8000) == 0);

   Profiles profiles, loaded;
   profiles["guid/serial"] = {35, true};
   profiles["guid/serial#2"] = {60, false};
   FILE *file = tmpfile();
   assert(file);
   write(file, profiles);
   rewind(file);
   char line[512];
   while (fgets(line, sizeof(line), file)) read(loaded, line);
   fclose(file);
   assert(loaded.size() == 2);
   assert(loaded.at("guid/serial").percent == 35 && loaded.at("guid/serial").four);
   assert(loaded.at("guid/serial#2").percent == 60 && !loaded.at("guid/serial#2").four);
   for (const char *bad : {"", "analog x", "analog x 9 1", "analog x 61 0", "analog x 35 5",
                           "analog x 15 0 junk", "analog x 999999999999 0", "analog x invalid"})
      read(loaded, bad);
   assert(!loaded.count("x"));
   puts("Analog tests OK");
}
