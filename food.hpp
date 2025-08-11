#include "entity.hpp"

extern int scene, count, score, h_score, hp, eat, max_hp;
extern bool block_front;

class food: public entity{
	public:
		virtual void move();
		virtual bool bump(entity& p);
		int type;
};
