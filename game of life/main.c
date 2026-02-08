#include <stdio.h>
#include<SDL2/SDL.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 900
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_GRAY 0x2f2f2f2f
#define COLOR_BLACK 0x00000000
#define CELL_WIDTH 20
#define COLUMS (WIDTH/CELL_WIDTH)
#define ROWS (HEIGHT/CELL_WIDTH)
#define LINE_WIDTH 1


void draw_cell(SDL_Surface* surface, int cell_x,int cell_y,int cell_value)
{
    int pixel_x = cell_x * CELL_WIDTH;
    int pixel_y = cell_y * CELL_WIDTH;
    Uint32 color = cell_value==0? COLOR_BLACK:COLOR_WHITE;
    SDL_Rect cell_rect = (SDL_Rect){pixel_x,pixel_y,CELL_WIDTH,CELL_WIDTH};
    SDL_FillRect(surface,&cell_rect,color);
}

void draw_grid(SDL_Surface* surface,int cell_width,int columns, int rows, int surface_width,int surface_height)
{
    for (int i=0;i<rows;i++)
    {
        SDL_Rect line = (SDL_Rect) {0,i*cell_width,surface_width,LINE_WIDTH};
        SDL_FillRect(surface,&line,COLOR_GRAY);
    }
    for (int i=0;i<columns;i++)
    {
        SDL_Rect line = (SDL_Rect) {i*cell_width,0,LINE_WIDTH,surface_height};
        SDL_FillRect(surface,&line,COLOR_GRAY);
    }
}
void randomize_game_matrix(int rows, int columns,int game_matrix[] )
{
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            game_matrix[j+columns*i]=rand()%2 && rand()%2 ;
            
        }
    }
}

void blank_game_matrix(int rows, int columns,int game_matrix[] )
{
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            game_matrix[j+columns*i]=0 ;
            
        }
    }
}


void draw_game_matrix(SDL_Surface* surface,int rows,int columns,int game_matrix[])
{
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            int cell_value = game_matrix[j+columns*i];
            draw_cell(surface,j,i,cell_value);
            
        } 
    }

}

int count_neighbors(int i, int j , int rows, int columns, int game_matrix[])
{
    int neighbor_counter=0;
    //lefthand neighbor
    if (j>0)
        neighbor_counter += game_matrix[j-1 + columns*i];
    //righthand neighbpr
    if (j<columns-1)
        neighbor_counter += game_matrix[j+1 + columns*i];
    //above neighbor
    if (i>0)
        neighbor_counter += game_matrix[j + columns*(i-1)];
    //aboveleft neighbor
    if (i>0 && j>0)
        neighbor_counter += game_matrix[j-1 + columns*(i-1)];
    //aboveright neighbor
    if (i>0 && j<(columns-1))
        neighbor_counter += game_matrix[j+1 + columns*(i-1)];

    //below neighbor
    if (i<(rows-1))
        neighbor_counter += game_matrix[j + columns*(i+1)];
    //belowleft neighbor
    if ((j>0) && i<(rows-1))
        neighbor_counter += game_matrix[j-1 + columns*(i+1)];
    //belowright neighbor
    if ((j<columns-1) && i<(rows-1))
        neighbor_counter += game_matrix[j+1 + columns*(i+1)];  
    return neighbor_counter;
}
void simulation_step(int rows,int columns,int game_matrix[])
{
    int new_matrix[ROWS * COLUMS];
    memcpy(new_matrix, game_matrix, sizeof(int) * ROWS * COLUMS);
    for(int i=0;i<rows;i++)
        {
            for(int j=0;j<columns;j++)
            {
                int neighbor_count = count_neighbors(i, j, rows, columns, game_matrix);
            int current_cell_value = game_matrix[j + columns * i];
            if (current_cell_value == 1 && (neighbor_count < 2 || neighbor_count > 3)) {
                new_matrix[j + columns * i] = 0;
            } else if (current_cell_value == 0 && neighbor_count == 3) {
                new_matrix[j + columns * i] = 1;
            }

            } 
        }  
        memcpy(game_matrix, new_matrix, sizeof(int) * ROWS * COLUMS);  
}


void set_cell_in_game_matrix(int rows, int columns ,Sint32 mouse_x , Sint32 mouse_y,int game_matrix[])
{
    int j = mouse_x/CELL_WIDTH;
    int i = mouse_y/CELL_WIDTH; 
    game_matrix[j+columns*i]= !game_matrix[j+columns*i];

}


int main(int argc, char* argv[])
{
    

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Game Of Life",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);
    
    SDL_Surface* surface = SDL_GetWindowSurface(window);

    int game_matrix[ROWS*COLUMS];
    randomize_game_matrix(ROWS,COLUMS,game_matrix);
    draw_game_matrix(surface,ROWS,COLUMS,game_matrix);
    draw_grid(surface,CELL_WIDTH,COLUMS,ROWS,WIDTH,HEIGHT);
    SDL_UpdateWindowSurface(window);
    int game_loop =1;
    int simulation_paused = 1;
    SDL_Event event;
    
    while(game_loop)
    {
        while(SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
            {
                game_loop=0;
            }
            else if(event.type == SDL_KEYDOWN)
            {
                if(event.key.keysym.sym == SDLK_SPACE)
                {
                    simulation_paused=!simulation_paused;
                        
                }
            
            
                if(event.key.keysym.sym == SDLK_RETURN)
                {
                    randomize_game_matrix(ROWS,COLUMS,game_matrix);
                    draw_game_matrix(surface,ROWS,COLUMS,game_matrix);
                    draw_grid(surface,CELL_WIDTH,COLUMS,ROWS,WIDTH,HEIGHT);
                    SDL_UpdateWindowSurface(window);   
                }

                if(event.key.keysym.sym == SDLK_BACKSPACE)
                {
                    blank_game_matrix(ROWS,COLUMS,game_matrix);
                    draw_game_matrix(surface,ROWS,COLUMS,game_matrix);
                    draw_grid(surface,CELL_WIDTH,COLUMS,ROWS,WIDTH,HEIGHT);
                    SDL_UpdateWindowSurface(window); 
                }
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                Sint32 mouse_x = event.button.x;
                Sint32 mouse_y = event.button.y;
                set_cell_in_game_matrix(ROWS,COLUMS,mouse_x,mouse_y,game_matrix);
                draw_game_matrix(surface,ROWS,COLUMS,game_matrix);
                draw_grid(surface,CELL_WIDTH,COLUMS,ROWS,WIDTH,HEIGHT);
                SDL_UpdateWindowSurface(window);
            }
        }   
        if (!simulation_paused)
        {
            simulation_step(ROWS,COLUMS,game_matrix);
            draw_game_matrix(surface,ROWS,COLUMS,game_matrix);
            draw_grid(surface,CELL_WIDTH,COLUMS,ROWS,WIDTH,HEIGHT);
            SDL_UpdateWindowSurface(window);
            SDL_Delay(100);
        }
        else
        {
            SDL_Delay(200);
        }

        
    }

     

    
}