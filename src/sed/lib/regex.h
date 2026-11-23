/* Micro OS: `configure` links lib/regex.h to lib/regex_.h when the release
   builds its own matcher; a source tree that is rebuilt without a configure
   run carries the include itself. */
#include "regex_.h"
