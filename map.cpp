#include "map.hpp"

int map::map_n[]={};
int map::total_map_n=5;

map::map(int I, int px):type(I), posx(px)
{cout<<I<<"con\n";
	fstream infile("data/scene_info.txt");
	if(!infile)cout<<"Failed to open scene_info.txt!\n";
	char c;
	
	for(int i=0;i<3;i++){
		infile>>map::map_n[i];
	}
	int x, y, t, l, f, e, o;
	for(int i=0;i<I;i++){
		infile>>l>>f>>e>>o;
		infile>>c;
		for(int j=0;j<f;j++)infile>>x>>y>>t;
		infile>>c;
		for(int j=0;j<e;j++)infile>>x>>y>>t;
		infile>>c;
		for(int j=0;j<o;j++)infile>>x>>y>>t;
	}
	infile>>length>>food_n>>enemy_n>>obstacle_n;
	Food = new food*[food_n];
	Enemy = new enemy*[enemy_n];
	Obstacle = new obstacle*[obstacle_n];
	infile>>c;
	for(int j=0;j<food_n;j++){
		infile>>x>>y>>t;
		Food[j]= new food(x, y, t);
	}
	infile>>c;
	for(int j=0;j<enemy_n;j++){
		infile>>x>>y>>t;
		Enemy[j]= new enemy(x, y, t);
	}
	infile>>c;
	for(int j=0;j<food_n;j++){
		infile>>x>>y>>t;
		Obstacle[j]= new obstacle(x, y, t);
	}
	infile.close();
}

map::map(map& m, int px)
	:type(m.type), length(m.length), food_n(m.food_n), enemy_n(m.enemy_n), obstacle_n(m.obstacle_n), posx(px)
{	cout<<"cpy\n";
	Food = new food*[food_n];
	Enemy = new enemy*[enemy_n];
	Obstacle = new obstacle*[obstacle_n];
	for(int j=0;j<food_n;j++){
		Food[j]= new food(m.Food[j]->get_posx(), m.Food[j]->get_posy(), m.Food[j]->type);
	}
	for(int j=0;j<enemy_n;j++){
		Enemy[j]= new enemy(m.Enemy[j]->get_posx(), m.Enemy[j]->get_posy(), m.Enemy[j]->type);
	}
	for(int j=0;j<obstacle_n;j++){
		Obstacle[j]= new obstacle(m.Obstacle[j]->get_posx(), m.Obstacle[j]->get_posy(), m.Obstacle[j]->type);
	}
}

map::~map(){cout<<"de\n";
	for(int i=0;i<total_map_n;i++){
		if(i==type){
			for(int j=0;j<food_n;j++){
				delete Food[j];
			}
			for(int j=0;j<enemy_n;j++){
				delete Enemy[j];
			}
			for(int j=0;j<obstacle_n;j++){
				delete Obstacle[j];
			}
		}
		
	}
	delete Food;
	delete Enemy;
	delete Obstacle;
}

map map::operator=(map& m){
	map mmm(m, 0);
	return mmm;
}

void map::bump(entity& p){
	for(int i=0;i<food_n;i++)Food[i]->food::bump(p);
	for(int i=0;i<enemy_n;i++)Enemy[i]->enemy::bump(p);
	for(int i=0;i<obstacle_n;i++)Obstacle[i]->obstacle::bump(p);
}

void map::draw(){
	
}

void map::move(){
	posx-=1;
	//
}

/*
map::map(){
	fstream infile("data/scene0_info.txt");
	if(!infile)cout<<"Failed to open scene_info.txt!\n";
	char c;
	total_map_n=0;
	for(int i=0;i<3;i++){
		infile>>map_n[i];
		total_map_n+=map_n[i];
	}
	length = new int[total_map_n];
	food_n = new int[total_map_n];
	enemy_n = new int[total_map_n];
	obstacle_n = new int[total_map_n];
	Food = new food**[total_map_n];
	Enemy = new enemy**[total_map_n];
	Obstacle = new obstacle**[total_map_n];
	
	int x, y, t;
	for(int i=0;i<total_map_n;i++){
		infile>>length[i]>>food_n[i]>>enemy_n[i]>>obstacle_n[i];
		Food[i] = new food*[food_n[i]];
		Enemy[i] = new enemy*[enemy_n[i]];
		Obstacle[i] = new obstacle*[obstacle_n[i]];
		infile>>c;
		for(int j=0;j<food_n[i];j++){
			infile>>x>>y>>t;
			Food[i][j]= new food(x, y, t);
		}
		for(int j=0;j<enemy_n[i];j++){
			infile>>x>>y>>t;
			Enemy[i][j]= new enemy(x, y, t);
		}
		for(int j=0;j<food_n[i];j++){
			infile>>x>>y>>t;
			Obstacle[i][j]= new obstacle(x, y, t);
		}
	}
}

map::map(map& m)
	:total_map_n(m.total_map_n)
{
	for(int i=0;i<3;i++)map_n[i]=m.map_n[i];
	length = new int[total_map_n];
	food_n = new int[total_map_n];
	enemy_n = new int[total_map_n];
	obstacle_n = new int[total_map_n];
	Food = new food**[total_map_n];
	Enemy = new enemy**[total_map_n];
	Obstacle = new obstacle**[total_map_n];
	for(int i=0;i<total_map_n;i++){
		length[i] = m.length[i];
		food_n[i] = m.food_n[i];
		enemy_n[i] = m.enemy_n[i];
		obstacle_n[i] = m.obstacle_n[i];
		Food[i] = new food*[food_n[i]];
		Enemy[i] = new enemy*[enemy_n[i]];
		Obstacle[i] = new obstacle*[obstacle_n[i]];
		for(int j=0;j<food_n[i];j++){
			Food[i][j]= new food(m.Food[i][j]->get_posx(), m.Food[i][j]->get_posy(), m.Food[i][j]->type);
		}
		for(int j=0;j<enemy_n[i];j++){
			Enemy[i][j]= new enemy(m.Enemy[i][j]->get_posx(), m.Enemy[i][j]->get_posy(), m.Enemy[i][j]->type);
		}
		for(int j=0;j<obstacle_n[i];j++){
			Obstacle[i][j]= new obstacle(m.Obstacle[i][j]->get_posx(), m.Obstacle[i][j]->get_posy(), m.Obstacle[i][j]->type);
		}
	}
}

map::~map(){
	for(int i=0;i<total_map_n;i++){
		for(int j=0;j<food_n[i];j++){
			delete Food[i][j];
		}
		for(int j=0;j<enemy_n[i];j++){
			delete Enemy[i][j];
		}
		for(int j=0;j<obstacle_n[i];j++){
			delete Obstacle[i][j];
		}
		delete Food[i];
		delete Enemy[i];
		delete Obstacle[i];
	}
	delete Food;
	delete Enemy;
	delete Obstacle;
	delete length;
	delete food_n;
	delete enemy_n;
	delete obstacle_n;
}
*/
