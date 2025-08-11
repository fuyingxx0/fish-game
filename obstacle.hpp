#include "entity.hpp"

extern int scene, count, score, h_score, hp, eat;
extern bool block_up, block_down, block_front, press_up, press_down;

class obstacle: public entity{
	public:
		virtual void move();
		bool bump_up(entity& p);
		bool bump_down(entity& p);
		bool bump_front(entity& p);
		int type;
};
