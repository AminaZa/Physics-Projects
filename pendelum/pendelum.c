#include <stdio.h>
#include <SDL2\SDL.h>
#include <math.h>
#define WIDTH 900
#define HEIGHT 600
#define theta0 M_PI/2
#define rod 100
#define OMEGA sqrt(9.8/rod)
#define WHITE 0xffffff
#define BLACK 0x000000
#define delay 20

void lagrange_pen(double *acc, double *vlc, double *theta, double dt)
{
  *acc = -(9.8/rod)*sin(*theta);
  *vlc += dt*(*acc);
  *theta += dt*(*vlc);

}

Uint32 get_trail_color(SDL_PixelFormat* format, int frame)
{
  int r = (int)(128+ 127*sin(frame*0.02));
  int g = (int)(128+127*sin(frame*0.02+2));
  int b = (int)(128 + 127 * sin(frame*0.02+4));
  return  SDL_MapRGB(format,r,g,b);
}

void draw_rod(SDL_Surface* surface,double theta)
{
  for (int i=0;i<=rod;i++)
  {
   double x=450+i*sin(theta);
   double y=200+i*cos(theta);

   SDL_Rect pixel={x,y,1,1};
   SDL_FillRect(surface,&pixel,WHITE);
  }
}

void delete_rod(SDL_Surface* surface,double theta)
{
  for (int i=0;i<=rod-1;i++)
  {
   double x=450+i*sin(theta);
   double y=200+i*cos(theta);

   SDL_Rect pixel={x,y,1,1};
   SDL_FillRect(surface,&pixel,BLACK);
  }
}

int main(int argc, char *argv[]){
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window* window = SDL_CreateWindow("pendelum", SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);
  SDL_Surface* surface = SDL_GetWindowSurface(window);

  SDL_PixelFormat* format = SDL_AllocFormat(SDL_PIXELFORMAT_RGB888);

  double dt = 0.01;
  double t=0;
  double theta =theta0;
  SDL_Rect pixel ={0,0,0,0};

  double accptr=0;
  double vlcptr=0;
  double theta_old=theta0;
  int count =0;
  int running =1;
  while (running)
  {

    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      if(event.type ==SDL_QUIT)
        running=0;
    }
    
    count++;

    delete_rod(surface,theta_old);
    if (count>=delay)
    {
      //double theta_to_delete = theta0*cos(OMEGA*(t-delay*dt));
      double theta_to_delete=theta_old;
      SDL_Rect pixel_to_delete = {450+rod*sin(theta_to_delete),200+rod*cos(theta_to_delete),2,2};
      SDL_FillRect(surface,&pixel_to_delete,BLACK);
    }

    //theta = theta0*cos(OMEGA*t);
    lagrange_pen(&accptr,&vlcptr,&theta,dt);
    t=t+dt;

    double x=450+rod*sin(theta);
    double y=200+rod*cos(theta);
    
    pixel ={x,y,2,2};
    draw_rod(surface,theta);
    Uint32 color = get_trail_color(format,count);
    SDL_FillRect(surface,&pixel,color);
    //SDL_Delay(0.75;

    theta_old=theta;

    SDL_UpdateWindowSurface(window);
  }


}

