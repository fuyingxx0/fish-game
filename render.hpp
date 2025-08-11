#pragma once
#include "SDL2/SDL.h" 
#include "SDL2/SDL_image.h"
#include <stdio.h>

extern int scene;
extern const int ENLARGEMENT;
extern const int ART_WIDTH;
extern const int ART_HEIGHT;
extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;
extern const int BACKGROUND_HEIGHT;
extern const int BACKGROUND_WIDTH;

class render{
	public:
		render(const char* p_title);
		SDL_Texture* loadTexture(const char* p_filePath);
		void load_all();
		void render_start(int); // render starting page
		void render_end(int); // render end page
		void cleanUp();
		void render_copy(SDL_Texture* p_tex, int x1, int y1, int w1, int h1);
		void render_copy(SDL_Texture* p_tex, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1);
		SDL_Texture *player_d[3], *food_d[3], *obstacle_d[2], *enemy_d[4], *volcano;
		SDL_Texture *bg_d[3], *startpic, *press_any_pic, *pause, *bloodframe, *blood, *num, *died, *New;
		void clear();
		void display();
		void set_alpha(SDL_Texture*, Uint8);
	protected:
	private:
		SDL_Window* window;
		SDL_Renderer* renderer;
};
