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

#include "../../frame.h"
#include "../../helpers.h"
#include <fcntl.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

int
get_input (void)
{
  char c;

  if (read (STDIN_FILENO, &c, 1) == 1)
    {
      return c;
    }
  return -1;
}

static struct termios old_termios;
static int old_flags;

void
input_init (void)
{
  struct termios new_termios;
  tcgetattr (STDIN_FILENO, &old_termios);
  new_termios = old_termios;
  new_termios.c_lflag &= ~(ICANON | ECHO);
  tcsetattr (STDIN_FILENO, TCSANOW, &new_termios);

  printf ("\033[?25l");

  old_flags = fcntl (STDIN_FILENO, F_GETFL, 0);
  fcntl (STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);
}

void
input_cleanup (void)
{
  tcsetattr (STDIN_FILENO, TCSANOW, &old_termios);
  fcntl (STDIN_FILENO, F_SETFL, old_flags);
  printf ("\033[?25h");
}

void
render_text (int for_seconds, const char *text)
{
  useconds_t for_microseconds = (useconds_t)(1000 * 1000) * for_seconds;
  printf ("%s", text);
  usleep (for_microseconds);
}

void
show_gameover (int score, char *c)
{
  char s[4096] = { 0 };
  snprintf (s, sizeof (s),
            GAM BCK
            "   ____                         ___                 _  \n"
            "  / ___| __ _ _ __ ___   ___   / _ \\__   _____ _ __| | \n"
            " | |  _ / _` | '_ ` _ \\ / _ \\ | | | \\ \\ / / _ \\ '__| | \n"
            " | |_| | (_| | | | | | |  __/ | |_| |\\ V /  __/ |  |_| \n"
            "  \\____|\\__,_|_| |_| |_|\\___|  \\___/  \\_/ \\___|_|  (_) \n"
            "                                                       \n"
            "\033[0m"
            "\n"
            "Score: %d, High Score: %s\n",
            score, c);

  render_text (3, s);
}

void
map_render (struct FrameBuffer *m, int score)
{
  clear ();
  printf ("Hi!\n");
}
