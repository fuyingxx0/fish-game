#include "enemy.hpp"
using namespace std;

void enemy::move(){
	if(scene==1&&!(count%2)){
		posy-=1;
	}
	if(!block_front)posx-=1;
}

bool enemy::bump(entity& p){
	int px=p.entity::get_posx(), py=p.entity::get_posy();
	if((type!=-1)&&hitbox::bump(0, px, py, type+2, posx, posy)){
		return 1;
	}
}

bool enemy::glow_bump(entity& p){
	if(type==-1)return 0;
	double x0=p.get_posx(), y0=p.get_posy(), x1=posx+60.0, y1=posy+60.0;
	double distance = sqrt((x1-x0)*(x1-x0)+(y1-y0)*(y1-y0));
	if(distance <= 60.0){
		return 1;
	}
	return 0;
}
