#include <iostream>
#include "physics.h"
#include "render.h"
#include <SDL2/SDL.h>

const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 720;

using namespace std; 
  
int main(int argc, char* argv[])
{

SDL_Init(SDL_INIT_VIDEO);

SDL_Window* window= SDL_CreateWindow("Double Pendulum", SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,SCREEN_WIDTH,SCREEN_HEIGHT,0);

SDL_Surface* surface = SDL_GetWindowSurface(window);


DoublePendulum p;
p.theta1=1.7;
p.theta2=1.3;
p.w1=0.0;
p.w2=0.0;
p.L1=200;
p.L2=200;
p.m1=40;
p.m2=20;

SDL_Event event;

bool quit=false;

while(!quit)
{
  while(SDL_PollEvent(&event))
  {
    if(event.type == SDL_QUIT)
      quit=true;
  }


  SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));

  p.update(p.dt);

double x2 = pivot_x + p.L1*sin(p.theta1) + p.L2*sin(p.theta2);
double y2 = pivot_y + p.L1*cos(p.theta1) + p.L2*cos(p.theta2);

p.trail.push_back({x2,y2});
//if (p.trail.size() > 3550)  // keep last 200 positions
//    p.trail.erase(p.trail.begin());

  Uint32 white=0xffffff;
  DrawPendulum(surface,p,white);

  SDL_UpdateWindowSurface(window);
}



}
