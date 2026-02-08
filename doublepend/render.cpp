#include "render.h"
#include <cmath>
#include <SDL2/SDL.h>
#include "physics.h"

void DrawPendulum(SDL_Surface* surface, DoublePendulum& p,Uint32 color)
{
 double x1 = pivot_x + p.L1*sin(p.theta1);
 double y1 = pivot_y + p.L1*cos(p.theta1);

 double x2 = x1 + p.L2 * sin(p.theta2);
 double y2 = y1 + p.L2 * cos(p.theta2); 

for (auto &pos : p.trail)
{
    SDL_Rect pixel = {(int)pos.first, (int)pos.second, 2, 2};
    SDL_FillRect(surface, &pixel, 0x000080);
}
//drawing rod 1

  for(int i=0;i<p.L1;i++)
  {
    double x = pivot_x + i*sin(p.theta1);
    double y = pivot_y + i*cos(p.theta1);

    SDL_Rect pixel={(int)x,(int)y,1,1};
    SDL_FillRect(surface,&pixel,color);

  }


//drawing rod 2
  for(int i=0;i<p.L2;i++)
  {
    double x= x1 + i*sin(p.theta2);
    double y= y1 + i*cos(p.theta2);

    SDL_Rect pixel = {(int)x,(int)y,1,1};
    SDL_FillRect(surface,&pixel,color);
  }

//drawing mass1;
  int r=5;
    
  for(int dx=-r;dx<=r;dx++)
  {
    int dy=sqrt(r*r-dx*dx);

    for(int j=-dy;j<=dy;j++)
    {
      double x= x1+dx;
      double y= y1+j;

      SDL_Rect pixel={(int)x,(int)y,1,1};
      SDL_FillRect(surface,&pixel,color);
    }
  }

  for(int dx=-r;dx<=r;dx++)
  {
    int dy=sqrt(r*r-dx*dx);

    for(int j=-dy;j<=dy;j++)
    {
      double x= x2+dx;
      double y= y2+j;

      SDL_Rect pixel={(int)x,(int)y,1,1};
      SDL_FillRect(surface,&pixel,color);
    }
  }

}
