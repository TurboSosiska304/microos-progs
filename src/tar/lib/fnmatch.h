/* Micro OS: `configure` links lib/fnmatch.h to lib/fnmatch.hin when the
   release builds its own matcher; a source tree that is rebuilt without a
   configure run carries the include itself. */
#include "fnmatch.hin"
