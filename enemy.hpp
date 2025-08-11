#pragma once
#include "entity.hpp"
#include "hitbox.hpp"
#include <cmath>

extern int scene, count, score, h_score, hp, eat;
extern bool block_front;

class enemy: public entity{
	public:
		virtual void move();
		virtual bool bump(entity& p);
		bool glow_bump(entity& p);
		int type;
};
