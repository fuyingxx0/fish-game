#include "box.hpp"
using namespace std;

bool box::bump(int x0, int y0, const box & hb, int x1, int y1)
{
	if(max(x0+l, x1+hb.l)>min(x0+r, x1+hb.r))return 0;
	if(max(y0+u, y1+hb.u)>min(y0+d, y1+hb.d))return 0;
	return 1;
}

void box::set(int ll, int uu, int rr, int dd)
{
	l=ll;
	u=uu;
	r=rr;
	d=dd;
}
