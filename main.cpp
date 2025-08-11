#include "SDL2/SDL.h" 
#include "SDL2/SDL_image.h"
#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "render.hpp"
#include "scene_info.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include "food.hpp"
#include "obstacle.hpp"

using namespace std;

Uint32 start_time = 0, current_time = 0, previous_time = 0;
long double change_time, change_rate = 0.9998;
int count=0, bg_x=0, scene_x=0;
int scene, next_scene;
int state;//-1: start page;  0: playing;  1: pause;  2: death page
bool press_up=0, press_down=0, block_up=0, block_down=0, block_front=0;
render window("GAME");
int score, hp, eat, h_score, max_hp=40, hurt_count=0;
int entity_set;//0 or 1.
bool first=0;
bool transitioning;
int volcano[30][3];

const int ENLARGEMENT = 3;
const int ART_WIDTH = 288;
const int ART_HEIGHT = 192;
const int WINDOW_WIDTH = ART_WIDTH * ENLARGEMENT;
const int WINDOW_HEIGHT = ART_HEIGHT * ENLARGEMENT;
const int BACKGROUND_HEIGHT = ART_HEIGHT;
const int BACKGROUND_WIDTH = 512;
const int SCENE_WIDTH = 550;
extern const int max_scene_num;//10
extern const int max_obj_num;//15

player Player;
food Food[max_obj_num];
enemy Enemy[max_obj_num];
obstacle Obstacle[max_obj_num];

bool timing();
void reset();
void draw();
void draw_start();
void draw_end();
void move();
void scene_control();
//void load_next_scene(int);
void scene_reset();

int main( int argc, char* args[] ){
	
	//initioalization of the whole program
	srand(time(NULL));
	SDL_Event event;
	bool gameRunning=1;
	hitbox::load_data();
	scene_info::load_info();
	state=-1;
	scene=0;
	int delay=0;
	bg_x=0;
	reset();
	window.load_all();
	
	int tt=0;
	cout<<"\n  RULES:\n\tYour HP goes down with time,\n\tand bumping into a larger fish or jellyfish will also hurt you.\n\tEat a smaller fish to recover.\n\n";
	for(int i=0;i<50;i++)cout<<"*^";cout<<endl;
	cout<<"\n  MANIPULATION:\n\tPress w and s to move up and down.\n\tPress spacebar to pause and resume.\n\tIf you die, press any key other than w and s to go back to start page.\n\n";
	for(int i=0;i<50;i++)cout<<"*^";cout<<endl;
	cout<<"\n  HAVE FUN!\n";
	
	while(gameRunning){
		while(SDL_PollEvent(&event)){
			if(event.type == SDL_QUIT)gameRunning=0;
			else if(event.type == SDL_KEYDOWN){
				if(state==-1){
					state=0;
					reset();
					break;
				} 
				else if(state==2){
					if(event.key.keysym.sym!=SDLK_w&&event.key.keysym.sym!=SDLK_s){
						state=-1;
					}
				}
                else switch(event.key.keysym.sym){
					case SDLK_w:
						press_up=1;
						press_down=0;
                    	break;
                    case SDLK_s:
                    	press_down=1;
                    	press_up=0;
                    	break;
				    case SDLK_SPACE:
						if(state==0)state=1;
						else if(state==1)state=0;
						break;
                    default:
                    	break;
                }
			}
			if(press_up&&event.type==SDL_KEYUP)press_up=0;
			if(press_down&&event.type==SDL_KEYUP)press_down=0;
		}
		//render, move player
		if(timing()){
			switch(state){
				case -1:
					draw_start();
					break;
				case 0:
					move();
					if(scene_x==0)scene_control();
					draw();
					break;
				case 1:
					draw();
					break;
				case 2:
					draw_end();
					break;
			}
		}
	}
	window.cleanUp();
	SDL_Quit();
	return 0;
}

bool timing(){
	current_time = SDL_GetTicks() - start_time;
	//main time
	if(current_time - previous_time >= change_time){
		if(change_time>6.0)change_time *= change_rate;
		previous_time = current_time;
		count++;
		count%=512;
		if(state==0&&(!block_front)){
			scene_x++;
			scene_x%=SCENE_WIDTH;			
		}
		if((state==0||state==-1||state==2)&&!block_front){
			if(count%2)bg_x++;
			bg_x%=BACKGROUND_WIDTH;
		}
		//add score and hp
		if((!(count%30))&&state==0){
			Player.add_hp(-1);
			Player.add_score(3);
		}
		return 1;
	}
	return 0;
}

void reset(){
	first=0;
	hurt_count=0;
	next_scene=0;
	start_time = 0;
	current_time = 0;
	previous_time = 0;
	change_time = 20.0;
	count=0;
	scene_x=0;
	scene=0;
	press_up=0;
	press_down=0;
	block_up=0;
	block_down=0;
	block_front=0;
	Player.reset();
	for(int i=0;i<max_obj_num;i++){
		Food[i].type=-1;
		Enemy[i].type=-1;
		Obstacle[i].type=-1;
	}
	scene_reset();
}

void move(){
	
	if(hurt_count)hurt_count++;
	if(hurt_count>100)hurt_count=0;
	if(scene==1)for(int i=0;i<20;i++)volcano[i][0]--;
	
	bool bf=0, bu=0, bd=0;
	Player.move();
	
	for(int i=0;i<max_obj_num;i++){
		
		Enemy[i].move();
		Food[i].move();
		Obstacle[i].move();
		
		if(Food[i].food::bump(Player)){
			Player.add_hp(6);
			Player.add_eat();
		}
		
		if(Enemy[i].enemy::bump(Player)&&!hurt_count){
			hurt_count=1;
			Player.add_hp(-15);
		}
		
		if(Obstacle[i].obstacle::bump_front(Player))bf=1;
		if(Obstacle[i].obstacle::bump_up(Player))bu=1;
		if(Obstacle[i].obstacle::bump_down(Player))bd=1;	
	}	
	
	if(!bf)block_front=0;
	if(!bu)block_up=0;
	if(!bd)block_down=0;
	
	if(scene==2&&(count%2==0)){
		for(int i=0;i<max_obj_num;i++){
			if(Enemy[i].glow_bump(Player)){
				double x0=Player.get_posx(), x1=Enemy[i].get_posx()+60, y0=Player.get_posy(), y1=Enemy[i].get_posy()+60;
				int glow_move_x, glow_move_y;
				if(x1>x0)glow_move_x=1;
				else if(x1==x0)glow_move_x=0;
				else glow_move_y=-1;
				if(y1>y0)glow_move_y=1;
				else if(y1==y0)glow_move_y=0;
				else glow_move_y=-1;
				for(int j=0;j<max_obj_num;j++){
					Food[j].entity::glow_move(glow_move_x);
					Enemy[j].entity::glow_move(glow_move_x);
					Obstacle[j].entity::glow_move(glow_move_x);
				}
				Player.player::glow_move(glow_move_y);
			}
		}
	}
	
}

void draw(){
	window.clear();
	//draw background
	if(scene!=2){
		window.render_copy(window.bg_d[scene], 0, 0, 256, 96, -bg_x, 0, 512, 192);
		window.render_copy(window.bg_d[scene], 0, 0, 256, 96, -bg_x+512, 0, 512, 192);
	}
	else {
		window.render_copy(window.bg_d[scene], 0, 0, 256*2, 2*96, -bg_x, 0, 512, 192);
		window.render_copy(window.bg_d[scene], 0, 0, 256*2, 96*2, -bg_x+512, 0, 512, 192);
	}
	
	//draw sea volcano in scene 1
	if(scene==1)for(int i=0;i<20;i++)window.render_copy(window.volcano, 0, 96*(((count)/8+volcano[i][2])%5), 96, 96, volcano[i][0], volcano[i][1], 96*2, 96*2);
	
	//draw player
	int p_wid = 40, p_hei=20, t=0;
	if(press_up)t=p_wid;
	if(press_down)t=p_wid*2;
	window.render_copy(window.player_d[scene], t, p_hei*((count/5)%8), p_wid, p_hei, Player.entity::get_posx(), Player.entity::get_posy(), p_wid, p_hei);
	
	for(int i=0;i<max_obj_num;i++){
		//draw food
		if(Food[i].type!=-1)window.render_copy(window.food_d[scene], 0, 0, 16, 8, Food[i].get_posx(), Food[i].get_posy(), 16, 8);
		
		//draw enemy
		if(scene==0){
			if(Enemy[i].type==0)window.render_copy(window.enemy_d[0], 0, 0, 192, 144, Enemy[i].get_posx(), Enemy[i].get_posy(), 192, 144);
			if(Enemy[i].type==1)window.render_copy(window.enemy_d[3], 0, 30*((count/20)%4), 30, 30, Enemy[i].get_posx(), Enemy[i].get_posy(), 30, 30);
		}
		if(scene==1||scene==2){
			if(Enemy[i].type!=-1)window.render_copy(window.enemy_d[scene], 0, 0, 192, 144, Enemy[i].get_posx(), Enemy[i].get_posy(), 192, 144);
		}
		
		//draw obstacle
		if(scene==0){
			if(Obstacle[i].type!=-1)window.render_copy(window.obstacle_d[0], 0, 96*(Obstacle[i].type), 150, 96, Obstacle[i].get_posx(), Obstacle[i].get_posy(), 150, 96);
		}
		
	}
	
	window.render_copy(window.bloodframe, 0, 6*scene, 44, 6, ART_WIDTH-108, 6, 88, 12);
	window.render_copy(window.blood, 0, 6*scene, 2+hp, 6, ART_WIDTH-108, 6, (2+hp)*2, 12);
	if(state==1)window.render_copy(window.pause, 0, 0, 144, 96, 0, 0, 288, 192);
	
	window.display();
}

void draw_start(){
	
	window.clear();
	
	//background
	window.render_copy(window.bg_d[0], 0, 0, 256, 96, -bg_x, 0, 512, 192);
	window.render_copy(window.bg_d[0], 0, 0, 256, 96, -bg_x+512, 0, 512, 192);
	
	window.render_copy(window.startpic, 0, 0, 144, 96, 0, 0, 288, 192);
	static int yyy=0;
	yyy+=7;
	yyy%=(512);
	if(yyy<256)window.set_alpha(window.press_any_pic, yyy);
	else window.set_alpha(window.press_any_pic, 511-yyy);
	window.render_copy(window.press_any_pic, 0, 0, 144, 96, 0, 20, 288, 192);
	
	window.display();
	
}

void draw_end(){
	window.clear();
	//draw background
	if(scene!=2){
		window.render_copy(window.bg_d[scene], 0, 0, 256, 96, -bg_x, 0, 512, 192);
		window.render_copy(window.bg_d[scene], 0, 0, 256, 96, -bg_x+512, 0, 512, 192);
	}
	else {
		window.render_copy(window.bg_d[scene], 0, 0, 256*2, 2*96, -bg_x, 0, 512, 192);
		window.render_copy(window.bg_d[scene], 0, 0, 256*2, 96*2, -bg_x+512, 0, 512, 192);
	}
	
	window.render_copy(window.died, 0, 96*scene, 144, 96, 0, 0, 288, 192);
	int s=Player.get_score(), tmp=0, hs=Player.get_h_score(), etn=Player.get_eat();
	bool nw=0;
	int strtx = 250, strty=136;
	if(!s)window.render_copy(window.num, 5*scene, 0, 5, 7, strtx-tmp*12, strty, 10, 14);
	if(!hs)window.render_copy(window.num, 5*scene, 0, 5, 7, strtx-tmp*12, strty+19, 10, 14);
	if(!etn)window.render_copy(window.num, 5*scene, 0, 5, 7, strtx-tmp*12, strty+38, 10, 14);
	while(s){
		window.render_copy(window.num, 5*scene, (s%10)*7, 5, 7, strtx-tmp*12, strty, 10, 14);
		s/=10;
		tmp++;
	}
	tmp=0;
	while(hs){
		window.render_copy(window.num, 5*scene, (hs%10)*7, 5, 7, strtx-tmp*12, strty+19, 10, 14);
		hs/=10;
		tmp++;
	}
	tmp=0;
	while(etn){
		window.render_copy(window.num, 5*scene, (etn%10)*7, 5, 7, strtx-tmp*12, strty+38, 10, 14);
		etn/=10;
		tmp++;
	}
	
	window.display();
}

void scene_reset(){
	int r=2, a=ART_WIDTH;
	int s = SCENE_WIDTH;
	for(int i=0;i<max_obj_num;i++){
		Food[i].set_posx(scene_info::food_s[r][i][0]);
		Enemy[i].set_posx(scene_info::enemy_s[r][i][0]);
		Obstacle[i].set_posx(scene_info::obstacle_s[r][i][0]);
		Food[i].set_posy(scene_info::food_s[r][i][1]);
		Enemy[i].set_posy(scene_info::enemy_s[r][i][1]);
		Obstacle[i].set_posy(scene_info::obstacle_s[r][i][1]);
		Food[i].type=scene_info::food_s[r][i][2];
		Enemy[i].type=scene_info::enemy_s[r][i][2];
		Obstacle[i].type=scene_info::obstacle_s[r][i][2];
	}
}

void scene_control(){

	int r, a=ART_WIDTH;
	int s = SCENE_WIDTH;
	int cut;
	
	int tmp=4;
	if(scene)r=rand()%(tmp);
	else r=rand()%2 + tmp;
	if(r==tmp){
		for(int i=0;i<max_obj_num;i++){
			Food[i].type=-1;
			Enemy[i].type=-1;
			Obstacle[i].type=-1;
		}
		cut = (s)/4;
		for(int i=0;i<4;i++){
			Food[3*i].set_posx(80+cut*i+20);
			Food[3*i+1].set_posx(80+cut*i+77);
			Food[3*i+2].set_posx(80+cut*i+130);
			Enemy[i].set_posx(cut*i+100);
			Food[3*i].set_posy(rand()%(a-70)+30);
			Food[3*i+1].set_posy(rand()%(a-70)+30);
			Food[3*i+2].set_posy(rand()%(a-70)+30);
			Enemy[i].set_posy(rand()%(a/3)-30);
			Food[3*i].type=0;
			Food[3*i+1].type=0;
			Food[3*i+2].type=0;
			Enemy[i].type=0;
		}
		scene=2;
	}
	else if(r==tmp+1){
		for(int i=0;i<max_obj_num;i++){
			Food[i].type=-1;
			Enemy[i].type=-1;
			Obstacle[i].type=-1;
		}
		cut = (s)/4;
		for(int i=0;i<4;i++){
			Food[3*i].set_posx(70+cut*i+20);
			Food[3*i+1].set_posx(70+cut*i+50);
			Food[3*i+2].set_posx(70+cut*i+95);
			Enemy[i].set_posx(80+cut*i+50);
			Food[3*i].set_posy(rand()%(a)+(i)*a/2);
			Food[3*i+1].set_posy(rand()%(a)+(i)*a/2);
			Food[3*i+2].set_posy(rand()%(a)+(i)*a/2);
			Enemy[i].set_posy(rand()%(a/2)+(i)*a/2-50);
			Food[3*i].type=0;
			Food[3*i+1].type=0;
			Food[3*i+2].type=0;
			Enemy[i].type=0;
		}
		//volcano
		for(int i=0;i<20;i++){
			volcano[i][0]=(i-1)*50+rand()%5;
			volcano[i][1]=rand()%30;
			volcano[i][2]=rand()%5;
		}
		scene=1;
	}
	else{
		for(int i=0;i<max_obj_num;i++){
			Food[i].set_posx(scene_info::food_s[r][i][0]);
			Enemy[i].set_posx(scene_info::enemy_s[r][i][0]);
			Obstacle[i].set_posx(scene_info::obstacle_s[r][i][0]);
			Food[i].set_posy(scene_info::food_s[r][i][1]);
			Enemy[i].set_posy(scene_info::enemy_s[r][i][1]);
			Obstacle[i].set_posy(scene_info::obstacle_s[r][i][1]);
			Food[i].type=scene_info::food_s[r][i][2];
			Enemy[i].type=scene_info::enemy_s[r][i][2];
			Obstacle[i].type=scene_info::obstacle_s[r][i][2];
		}
		scene=0;
	}
	
	
}
