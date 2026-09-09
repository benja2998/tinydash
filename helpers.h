/*
  tinydash - a terminal-based game
  Copyright (C) 2026 benja2998

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef HELPERS_H_
#define HELPERS_H_

#ifndef GAM
#define GAM "\033[38;2;255;170;127m"
#endif

#ifndef PLR
#define PLR "\033[48;2;105;228;255m"
#endif

#ifndef ENM
#define ENM "\033[48;2;231;194;119m"
#endif

#ifndef STR
#define STR "\033[38;2;255;255;127m"
#endif

#define RST "\033[0m"

#ifndef GRD
#define GRD "\033[48;2;57;130;23m"
#endif

#ifndef BCK
#define BCK "\033[48;2;0;0;0m"
#endif

#include <stdio.h>
void clear (void);
#endif
