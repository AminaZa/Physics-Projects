#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>
#define WIDTH 1200
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000
#define COLOR_GRAY 0xefefefef
#define COLOR_RAY 0xffd43b
#define BLUR_COLOR 0xbd6800
#define RAYS_NUMBERS 700
#define RAY_THICKNESS 1

struct Circle{
    double x;
    double y;
    double r;
};

struct Ray{
    double x_start,y_start;
    double angle;
};

void FillCircle(SDL_Surface* surface, struct Circle circle, Uint32 color)
{
    double radius_squared = pow(circle.r,2);
    for(double x=circle.x-circle.r; x<=circle.x+circle.r;x++)
    {
        for(double y=circle.y-circle.r; y<=circle.y+circle.r;y++)
        {
            double distance_squared = pow(x-circle.x,2)+pow(y-circle.y,2);
            if (distance_squared <radius_squared)
            {
                SDL_Rect pixel = (SDL_Rect){x,y,3,3};
                SDL_FillRect(surface,&pixel,color);
            }
        }
    }
}

void generate_rays(struct Circle circle,struct Ray rays[RAYS_NUMBERS])
{
    for (int i=0; i<RAYS_NUMBERS;i++)
    {
        double angle = ((double)i/ RAYS_NUMBERS)*2* M_PI;
        struct Ray ray = { circle.x,circle.y,angle};
        rays[i]=ray;
        
    }
}

void FillRays(SDL_Surface* surface, struct Ray rays[RAYS_NUMBERS],Uint32 color,Uint32 blur_color, struct Circle object)
{
    double radius_squared = pow(object.r,2);
    for (int i=0;i<RAYS_NUMBERS;i++)
    {
       struct Ray ray=rays[i];
       int end_of_screen =0;
       int object_hit =0;

       double step=1;
       double x_draw =ray.x_start;
       double y_draw= ray.y_start;
       while (!end_of_screen && !object_hit)
       {
            x_draw += step*cos(ray.angle);
            y_draw += step*sin(ray.angle);
            
            SDL_Rect ray_point = (SDL_Rect){x_draw,y_draw,RAY_THICKNESS,RAY_THICKNESS};
            double blur_size = 1.5*RAY_THICKNESS;
            SDL_Rect ray_blur = (SDL_Rect){x_draw,y_draw,blur_size,blur_size};
            SDL_FillRect(surface,&ray_blur,blur_color);   
            SDL_FillRect(surface,&ray_point,color);   

            if(x_draw<0 || x_draw>WIDTH)
                end_of_screen = 1;
            if(y_draw<0 || y_draw>HEIGHT)
                end_of_screen=1;

            //Does the ray hit an object?
            double distance_squared = pow(x_draw-object.x,2)+pow(y_draw-object.y,2);
            if(distance_squared<radius_squared)
            {
                break;
            }   
       } 
    }
}



int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Raytracing",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);

    SDL_Surface* surface = SDL_GetWindowSurface(window);
    
    
    struct Circle circle = {200,200,40};
    struct Circle shadow = {650,300,140};
    SDL_Rect erase_rect ={0,0,WIDTH,HEIGHT};
    
    struct Ray rays[RAYS_NUMBERS];
    generate_rays(circle,rays);

    double obstacle_speed_y=3;
    int simulation_running = 1;
    SDL_Event event;
    while(simulation_running)
    {
        while(SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                simulation_running = 0;
            }
            if(event.type == SDL_MOUSEMOTION && event.motion.state!=0)
            {
                circle.x = event.motion.x;
                circle.y = event.motion.y;
                generate_rays(circle,rays);

            }
        }
        SDL_FillRect(surface,&erase_rect, COLOR_BLACK);
        FillRays(surface,rays,COLOR_RAY,BLUR_COLOR,shadow);

        FillCircle(surface,circle, COLOR_WHITE);
        
 
        FillCircle(surface,shadow, COLOR_WHITE);
        shadow.y += obstacle_speed_y;
        if (shadow.y-shadow.r<0)
            obstacle_speed_y =- obstacle_speed_y;
        if(shadow.y+shadow.r>HEIGHT)
            obstacle_speed_y =- obstacle_speed_y;
        SDL_UpdateWindowSurface(window);
        SDL_Delay(10);
    }

    

    return 0;
}