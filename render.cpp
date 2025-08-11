#include "render.hpp"
#include <iostream>
using namespace std;

extern int bg_x;

render::render(const char* p_title)	:window(NULL), renderer(NULL)
{
	window = SDL_CreateWindow(p_title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
	if(window==NULL)cout<<"Window failed to init! Error: "<<SDL_GetError()<<endl;
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if(renderer==NULL)cout<<"Renderer failed to init! Error: "<<SDL_GetError()<<endl;
}

SDL_Texture* render::loadTexture(const char* p_filePath){
	//Load the pic in the file path.
	SDL_Texture* texture = NULL;
	texture = IMG_LoadTexture(renderer, p_filePath);
	if(texture == NULL)cout<<"Failed to load texture! Error: "<<SDL_GetError()<<endl;
	return texture;
}

void render::cleanUp(){
	SDL_DestroyWindow(window);
	//Close the window
}

void render::clear(){
	SDL_RenderClear(renderer);
	//Clear the renderer
}

void render::render_copy(SDL_Texture* p_tex, int x1, int y1, int w1, int h1){
	SDL_Rect dst;
	dst.x = x1 * ENLARGEMENT; //win
	dst.y = y1 * ENLARGEMENT; //win
	dst.w = w1 * ENLARGEMENT; //show
	dst.h = h1 * ENLARGEMENT; //show
	SDL_RenderCopy(renderer, p_tex, NULL, &dst);
}

void render::render_copy(SDL_Texture* p_tex, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1){
	SDL_Rect src, dst;
	src.x = x0; // png
	src.y = y0; // png
	src.w = w0; // choose png
	src.h = h0; // choose png
	dst.x = x1 * ENLARGEMENT; //win
	dst.y = y1 * ENLARGEMENT; //win
	dst.w = w1 * ENLARGEMENT; //show
	dst.h = h1 * ENLARGEMENT; //show
	SDL_RenderCopy(renderer, p_tex, &src, &dst);
}

void render::display(){
	SDL_RenderPresent(renderer);
}

void render::load_all(){
	
	bg_d[0] = loadTexture("pic/bg0.png");//size (256, 96)
	bg_d[1] = loadTexture("pic/bg1.png");
	bg_d[2] = loadTexture("pic/bg2.png");
	player_d[0] = loadTexture("pic/player0.png");//size (40*3, 20*8)
	player_d[1] = loadTexture("pic/player1.png");
	player_d[2] = loadTexture("pic/player2.png");
	obstacle_d[0] = loadTexture("pic/obstacle0.png");//size (150, 96*5)
	obstacle_d[1] = loadTexture("pic/scene1_volcano.png");//size(96, 96*4)
	enemy_d[0] = loadTexture("pic/enemy0.png");//size(192, 144)
	enemy_d[1] = loadTexture("pic/enemy1.png");
	enemy_d[2] = loadTexture("pic/enemy2.png");
	enemy_d[3] = loadTexture("pic/jellyfish0.png");//size(30, 30*4)
	food_d[0] = loadTexture("pic/food0.png");//size(16, 8)
	food_d[1] = loadTexture("pic/food1.png");
	food_d[2] = loadTexture("pic/food2.png");
	volcano = loadTexture("pic/scene1_volcano.png");//size(96, 96*5)
	
	startpic=loadTexture("pic/start_smaller.png");//size(144, 96)
	press_any_pic=loadTexture("pic/press_any.png");//size(144, 96)
	bloodframe=loadTexture("pic/blood_frame.png");//size (44*6)
	blood=loadTexture("pic/blood.png");//size (44, 6)*2
	pause=loadTexture("pic/pause.png");//size(144, 96)
	
	num=loadTexture("pic/num.png");//size(5*2, 7*10)
	died=loadTexture("pic/u died.png");//size(144,96)*3
	New=loadTexture("pic/new.png");//size(144,96)

}

void render::set_alpha( SDL_Texture* t, Uint8 alpha )
{
    //Modulate texture alpha
    SDL_SetTextureAlphaMod( t, alpha );
}
