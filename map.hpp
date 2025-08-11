#include <stdio.h>
#include <iostream>
#include <fstream>
#include "food.hpp"
#include "enemy.hpp"
#include "obstacle.hpp"
#include "render.hpp"
using namespace std;

class map{
	public:
		map(int, int);
		map(map&, int);
		~map();
		map operator=(map&);
		int posx;
		void bump(entity& p);
		void draw();
		void move();
		static int map_n[3], total_map_n;
		int length;
	private:
		int food_n, enemy_n, obstacle_n, type;
		food **Food;
		enemy **Enemy;
		obstacle **Obstacle;
};
