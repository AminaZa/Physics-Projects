#include <stdio.h>
#include <SDL2/SDL.h>
#include <math.h>
#include <complex.h>
#define WIDTH 900
#define HEIGHT 600
#define WHITE 0xffffff
#define MANDLE_LIMIT 1000
#define ZOOM 250
#define OFFSET_X 100

int check_mandlebrot(double real, double img)
{
  double _Complex c= real + img * I;
  double _Complex z =0;
  for (int i=0;i<100;i++){
    z = cpow(z,2) + c;
  }
  //is z exceeding a limit:
  return cabs(z)< MANDLE_LIMIT;
  }

double cabs(double _Complex nb )
{
  return sqrt(pow(creal(nb),2)+pow(cimag(nb),2));
}

void visualize_mandlebrot_screen(SDL_Surface *surface)
{
  for (int x=0;x<WIDTH;x++)
  {
    for (int y=0;y<HEIGHT;y++)
    {
      double r = ((double)(x -WIDTH/2- OFFSET_X  ))/ZOOM ;
      double i = - ((double) (y-HEIGHT/2))/ZOOM;
    if(check_mandlebrot(r,i))
      {
        SDL_Rect pixel = {x,y,1,1};
        SDL_FillRect(surface,&pixel,WHITE);
      }
    }
  }
}


int SDL_main(int argc, char* argv[]){
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window = SDL_CreateWindow("Mandlebrot set", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);

  SDL_Surface *surface=SDL_GetWindowSurface(window);
   int running =1;
  while(running){
    SDL_Event event;
    while(SDL_PollEvent(&event)){
      switch(event.type){
        case SDL_QUIT :
          running=0;
          break;
      }
    }
    
  
  visualize_mandlebrot_screen(surface);
  SDL_UpdateWindowSurface(window);
  SDL_Delay(40000);


  }

}
