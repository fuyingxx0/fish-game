#include "entity.hpp"
#include <stdio.h>
#include <iostream>
#include <fstream>
#include "render.hpp"
#include "entity.hpp"
using namespace std;

extern int scene, count, score, h_score, hp, eat, max_hp, state;
extern const int ART_HEIGHT;
extern bool press_up, press_down, block_up, block_down;
extern render window;

class player : public entity{
	public:
		
		virtual void move();
		virtual void glow_move(int);
		
		void reset();
		player();
		~player();
		
		void add_score(int);
		void add_hp(int);
		void add_eat();
		
		int get_score();
		int get_hp();
		int get_eat();
		int get_h_score();
		
	private:
		bool new_h_score;
};
