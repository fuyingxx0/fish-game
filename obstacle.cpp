#include "obstacle.hpp"
#include "hitbox.hpp"
void obstacle::move(){
	if(!block_front)posx-=1;
}

bool obstacle::bump_front(entity& p){
	bool b=0;
	int px=p.entity::get_posx(), py=p.entity::get_posy();
	if((type!=-1)&&hitbox::bump(0, px+2, py, type+4, posx, posy)){
		b=1;
		block_front=1;
	}
	return b;
}

bool obstacle::bump_up(entity& p){
	bool b=0;
	int px=p.entity::get_posx(), py=p.entity::get_posy();
	if(press_up&&(type!=-1)&&hitbox::bump(0, px, py-1, type+4, posx, posy)){
		b=1;
		block_up=1;
	}
	return b;
}

bool obstacle::bump_down(entity& p){
	bool b=0;
	int px=p.entity::get_posx(), py=p.entity::get_posy();
	if(press_down&&(type!=-1)&&hitbox::bump(0, px, py+1, type+4, posx, posy)){
		b=1;
		block_down=1;
	}
	return b;
}
