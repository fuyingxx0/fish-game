#include <stdio.h>
#include <iostream>
#include <fstream>
using namespace std;

const int max_scene_num = 10, max_obj_num = 20;

class scene_info{
	public:
		static void load_info();
		static int scene_num, food_s[max_scene_num][max_obj_num][3], enemy_s[max_scene_num][max_obj_num][3], obstacle_s[max_scene_num][max_obj_num][3];
};
