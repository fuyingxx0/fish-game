#include "SDL2/SDL.h" 
#include "SDL2/SDL_image.h"
#include <iostream>

class box{
	friend class hitbox;
	public:
		void set(int, int, int, int);
	protected:
	private:
		bool bump(int, int, const box &, int, int);
		int l, u, r, d;
};
