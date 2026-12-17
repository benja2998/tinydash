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

#include "../frame.h"
#include "../helpers.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

void
map_render (struct FrameBuffer *m, int score)
{
  clear ();
  fflush (stdout);
  for (int row = 0; row < ROWS; row++)
    {
      for (int col = 0; col < COLS; col++)
        {
          switch (m->pixels[row][col])
            {
            case '@':
              write (STDOUT_FILENO, PLR, strlen (PLR));
              break;
            case '$':
              write (STDOUT_FILENO, ENM, strlen (ENM));
              break;
            case '*':
              write (STDOUT_FILENO, STR, strlen (STR));
              write (STDOUT_FILENO, BCK, strlen (BCK));
              break;
            case '%':
              write (STDOUT_FILENO, GRD, strlen (GRD));
              break;
            case '.':
              write (STDOUT_FILENO, BCK, strlen (BCK));
              break;
            default:
              break;
            }

          switch (m->pixels[row][col])
            {
            case '*':
              write (STDOUT_FILENO, "*", 1);
              break;
            default:
              write (STDOUT_FILENO, " ", 1);
              break;
            }

          fflush (stdout);
          write (STDOUT_FILENO, RST, 4);
        }
      write (STDOUT_FILENO, "\n", 1);
    }

  fflush (stdout);
  printf ("space to jump - q to quit\n"
          "\n"
          "space while in air will\n"
          "go down instantly\n"
          "\n"
          "space while one row above\n"
          "the ground will double jump\n"
          "\n" ENM " " RST " - enemy, " PLR " " RST " - player\n"
          "\n");
  printf ("score: %d\n", score);
}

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
