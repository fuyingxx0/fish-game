#include "player.hpp"

player::player(){
	ifstream infile("data/memory.txt");
	if(!infile)cout<<"Failed to open memory.txt!\n";
	infile>>h_score;
	infile.close();
}

player::~player(){
	ofstream outfile("data/memory.txt");
	if(!outfile)cout<<"Failed to open memory.txt!\n";
	outfile<<h_score;
	outfile.close();
}

void player::reset(){
	posx=20;
	posy=90;
	score=0;
	hp=max_hp;
	eat=0;
	new_h_score=0;
}

void player::move(){
	if(scene==1){
		if(count%2==0)posy-=1;
	}
	if(press_up&&(!block_up)&&(count%2==0))posy-=2;
	if(press_down&&(!block_down)&&(count%2==0))posy+=2;
	if(posy<13)posy=13;
	if(posy>ART_HEIGHT-13)posy=ART_HEIGHT-13;
}

void player::add_eat(){
	eat++;
}

void player::add_hp(int x){
	hp+=x;
	if(hp>=max_hp)hp=max_hp;
	if(hp<=0)state = 2;
}

void player::add_score(int x){
	score+=x;
	if(score>h_score){
		h_score=score;
		new_h_score=1;
	}
}

int player::get_eat(){
	return eat;
}

int player::get_hp(){
	return hp;
}

int player::get_h_score(){
	return h_score;
}

int player::get_score(){
	return score;
}

void player::glow_move(int y){
	posy+=y;
	if(posy<13)posy=13;
	if(posy>ART_HEIGHT-13)posy=ART_HEIGHT-13;
}
