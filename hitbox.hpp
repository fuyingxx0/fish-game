#include <stdio.h>
#include <iostream>
#include <fstream>
#include "box.hpp"

const int typenum = 9;

class hitbox
{
	public:
		static void load_data();
		static bool bump(int type0, int x0, int y0, int type1, int x1, int y1);
		/*
		0 				player
		1 				food
		2 				big fish
		3 				jellyfish (not correct)
		4 to 8 			obstacle in scene 0
		*/
	protected:
	private:
		static box* mainbox;
		static box** subbox;
		static int* subbox_num;
};

