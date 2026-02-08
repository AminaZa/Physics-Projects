#include <stdio.h>
#include <SDL2\SDL.h>
#include <time.h>
#include <math.h>
#define WIDTH 900
#define HEIGHT 600
#define WHITE 0xffffff
#define FRACT (1.0/2.0)

 struct point {
  double x;
  double y;
};

void generating_points(SDL_Surface * surface, point vertices[], point* pptr)
{
 
  point choice = vertices[rand()%(3)];
  
  pptr->x= pptr->x + (-pptr->x+choice.x)*FRACT; 
  pptr->y= pptr->y +(-pptr->y+choice.y)*FRACT;
  SDL_Rect rpoint = {(int)pptr->x,(int)pptr->y,1,1};
  SDL_FillRect(surface,&rpoint,WHITE);

}

int main(int argc, char* argv[])
{
  srand(time(NULL));
  
      SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window = SDL_CreateWindow("Chaos Game", SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH, HEIGHT,0);
  SDL_Surface *surface = SDL_GetWindowSurface(window);

//generating the first points.
    double size = 900; // size of the triangle side
double centerX = WIDTH / 2;
double centerY = HEIGHT / 2;
  double height = size* sqrt(3)/2.0;

// Coordinates for equilateral triangle
point pointA = {centerX, centerY -1.1* height/3.0};
point pointB = {centerX - size / 2.0, centerY + height/3.0};
point pointC = {centerX + size / 2.0, centerY + height/3.0};   
  SDL_Rect pA = {pointA.x, pointA.y,1,1};
    SDL_FillRect(surface,&pA,WHITE);
    SDL_Rect pB = {pointB.x, pointB.y,1,1};
    SDL_FillRect(surface,&pB,WHITE);
    SDL_Rect pC = {pointC.x, pointC.y,1,1};
    SDL_FillRect(surface,&pC,WHITE);

  point vertices[]={pointA,pointB,pointC};

  point rp = {rand()%(900), rand()%(600)};
  point* pptr = &rp;
  SDL_Rect rpoint = {rp.x,rp.y,1,1};
  SDL_FillRect(surface,&rpoint,WHITE);


  int running=1;
  while(running)
  {
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      if(event.type == SDL_QUIT)
      {
        running =0;
        break;
      }
    }

    //generating the first points.
    generating_points(surface, vertices, pptr);
    SDL_UpdateWindowSurface(window);
  }

}
