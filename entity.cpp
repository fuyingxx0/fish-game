#include "entity.hpp"
#include <iostream>
using namespace std;

void entity::move(){
	
}

bool entity::bump(entity& p){
	
}

int entity::get_posx(){
	return posx;
}

int entity::get_posy(){
	return posy;
}

void entity::set_posx(int x){
	posx=x;
}

void entity::set_posy(int y){
	posy=y;
}

void entity::glow_move(int x){
	posx-=x;
}

