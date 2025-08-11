#include "scene_info.hpp"

int scene_info::scene_num=0;
int scene_info::food_s[max_scene_num][max_obj_num][3]={};
int scene_info::enemy_s[max_scene_num][max_obj_num][3]={};
int scene_info::obstacle_s[max_scene_num][max_obj_num][3]={};

void scene_info::load_info(){
	ifstream infile("data/scene0_info.txt");
	if(!infile)cout<<"Failed to open scene_info.txt!\n";
	char c;
	int obj_num;
	infile>>scene_info::scene_num;
	for(int i=0;i<scene_info::scene_num;i++){
		infile>>c>>obj_num;
		for(int j=0;j<obj_num;j++)for(int k=0;k<3;k++)infile>>food_s[i][j][k];
		for(int j=obj_num;j<max_obj_num;j++)food_s[i][j][2]=-1;
		infile>>c>>obj_num;
		for(int j=0;j<obj_num;j++)for(int k=0;k<3;k++)infile>>enemy_s[i][j][k];
		for(int j=obj_num;j<max_obj_num;j++)enemy_s[i][j][2]=-1;
		infile>>c>>obj_num;
		for(int j=0;j<obj_num;j++)for(int k=0;k<3;k++)infile>>obstacle_s[i][j][k];
		for(int j=obj_num;j<max_obj_num;j++)obstacle_s[i][j][2]=-1;
	}
	infile.close();
	
}
