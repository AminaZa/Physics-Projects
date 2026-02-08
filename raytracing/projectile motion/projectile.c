#include <stdio.h>
#include <SDL2\SDL.h>
#include <math.h>
#define WIDTH 900
#define HEIGHT 600
#define ALPHA M_PI/3
#define V0 400
#define G 9.8
#define WHITE 0xffffff
int main(int argc, char* argv[])
{
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window =SDL_CreateWindow("projectile motion",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);
  SDL_Surface *surface = SDL_GetWindowSurface(window);

  double t=0;
  double dt=0.01;
  double total_time = V0*sin(ALPHA)*2/G;

  double x_max = V0*cos(ALPHA)*total_time;

  double x_scale = WIDTH/x_max;
  double y_scale = x_scale;
while (t<=total_time) {
     double x = V0*cos(ALPHA)*t;
     double y = V0*sin(ALPHA)*t - 0.5*G*t*t;

    int x_screen = (int)(x*x_scale);
    int y_screen = HEIGHT - (int)(y*y_scale);
      SDL_Rect pixel = {x_screen,y_screen,2,2};
      SDL_FillRect(surface,&pixel,WHITE);
    t +=dt;

  SDL_UpdateWindowSurface(window);
  }
  int running=1;
  while(running)
  {
    SDL_Event event;
    while(SDL_PollEvent(&event))
      if (event.type == SDL_QUIT)
      {
        running =0;
        break;
      }
    
    }
  }
