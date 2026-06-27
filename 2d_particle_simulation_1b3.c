#include <stdio.h>
#include <stdlib.h>
#include <conio.h> // for _kbhit() and _getch()
#include <windows.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP(ms) Sleep(ms)
#else
#include <unistd.h> // for usleep ()
#define SLEEP(ms) usleep((ms) * 1000)
#endif

/*
Replace:
usleep(50000);

with:
Sleep (50); // milliseconds
*/

#define WIDTH 40
#define HEIGHT 20
#define NUM_PARTICLES 3

#define GRAVITY 0.1f
#define DT 1.0f
#define BOUNCE 0.7f

#define FRAME_TIME 20
// #define FRAME_TIME 16 // ~60 FPS
#define UI_LINES 2

typedef struct
{
  float x, y;
  float vx, vy;
} Particle;

void clear_screen()
{
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD cursorPosition = {0, 0};
  SetConsoleCursorPosition(hConsole, cursorPosition);

  /*
  // for Windows
  system("cls");
  // for Linux/macOs
  // printf("\033[2J\033[1;1H"); // ANSI escape code
  */
}

int main()
{
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_CURSOR_INFO cursorInfo;

  GetConsoleCursorInfo(hConsole, &cursorInfo);
  cursorInfo.bVisible = FALSE;
  SetConsoleCursorInfo(hConsole, &cursorInfo);

  Particle p[NUM_PARTICLES];

  // Init particles
  for (int i = 0; i < NUM_PARTICLES; i++)
  {
    p[i].x = rand() % WIDTH;
    p[i].y = rand() % HEIGHT;
    p[i].vx = 0.2f;
    // alternative p[i].vx = (rand() % 3 - 1);
    p[i].vy = 0;
  }

  DWORD lastTime = GetTickCount();
  float fps = 0.0f;

  while (1)
  {
    DWORD currentTime = GetTickCount();
    DWORD delta = currentTime - lastTime;

    if (delta > 0)
    {
      fps = 1000.0f / delta;
    }

    lastTime = currentTime;

    DWORD start = GetTickCount();

    if (_kbhit())
    {
      char c = _getch();
      if (c == 'q')
        break;
    }
    char grid[HEIGHT][WIDTH];

    // Fill grid with spaces
    for (int y = 0; y < HEIGHT; y++)
      for (int x = 0; x < WIDTH; x++)
        grid[y][x] = ' ';

    // Draw border
    for (int x = 0; x < WIDTH; x++)
    {
      grid[0][x] = '-';
      grid[HEIGHT - 1][x] = '-';
    }

    for (int y = 0; y < HEIGHT; y++)
    {
      grid[y][0] = '|';
      grid[y][WIDTH - 1] = '|';
    }

    // Update physics
    for (int i = 0; i < NUM_PARTICLES; i++)
    {
      p[i].vy += GRAVITY * DT;
      p[i].x += p[i].vx * DT;
      p[i].y += p[i].vy * DT;

      // Floor
      if (p[i].y > HEIGHT - 2)
      {
        p[i].y = HEIGHT - 2;
        p[i].vy = -p[i].vy * BOUNCE;
      }

      // Walls
      if (p[i].x < 0)
      {
        p[i].x = 0;
        p[i].vx = -p[i].vx;
      }
      if (p[i].x >= WIDTH)
      {
        p[i].x = WIDTH - 1;
        p[i].vx = -p[i].vx;
      }

      // Draw particle (inside border only)
      int px = (int)(p[i].x + 0.5f);
      int py = (int)(p[i].y + 0.5f);

      grid[py][px] = 'o';
    }

    clear_screen();

    // Draw grid
    for (int y = 0; y < HEIGHT; y++)
    {
      for (int x = 0; x < WIDTH; x++)
      {
        putchar(grid[y][x]);
      }
      putchar('\n');
    }

    // Info
    printf("Press 'q' to stop the simulation\n");
    printf("FPS: %.2f\n", fps);

    DWORD elapsed = GetTickCount() - start;

    if (elapsed < FRAME_TIME)
    {
      Sleep(FRAME_TIME - elapsed);
    }
  }

  cursorInfo.bVisible = TRUE;
  SetConsoleCursorInfo(hConsole, &cursorInfo);

  COORD pos;
  pos.X = 0;
  pos.Y = HEIGHT + UI_LINES; // go below the box

  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

  printf("Simultion ended. Final FPS: %2.f\n", fps);
  printf("Press any key to continue...\n");

  getch();

  return 0;
}
