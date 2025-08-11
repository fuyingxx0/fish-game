#include "food.hpp"
#include "hitbox.hpp"

void food::move(){
	if(scene==1)posy-=1;
	if(!block_front)posx-=1;
}

bool food::bump(entity& p){
	int px=p.entity::get_posx(), py=p.entity::get_posy();
	if((type!=-1)&&hitbox::bump(0, px, py, type+1, posx, posy)){
		if(hp>max_hp)hp=max_hp;
		type=-1;
		return 1;
	}
}
