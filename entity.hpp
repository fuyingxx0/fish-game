#pragma once

extern int scene;

class entity{
	public:
		virtual void move();
		virtual bool bump(entity& p); //Detect collision with player.
		int get_posx();
		int get_posy();
		void set_posx(int);
		void set_posy(int);
		virtual void glow_move(int);
	protected:
		int posx, posy;
};

