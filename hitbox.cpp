#include "hitbox.hpp"
using namespace std;

box* hitbox::mainbox=NULL;
box** hitbox::subbox=NULL;
int* hitbox::subbox_num=NULL;

void hitbox::load_data(){
	ifstream infile("data/hitbox.txt");
	if(!infile)cout<<"Failed to open hitbox.txt!\n";
	char c;
	int n, m, k=0, l, u, r, d, il, iu, ar, ad;
	mainbox = new box[typenum];
	subbox = new box*[typenum];
	subbox_num = new int[typenum];
	for(int i=0;i<4;i++){
		infile>>c;
		infile>>n;
		for(int j=0;j<n;j++){
			infile>>m;
			subbox_num[k]=m;
			subbox[k] = new box[m];
			infile>>l>>u>>r>>d;
			subbox[k][0].set(l, u, r, d);
			il=l;
			iu=u;
			ar=r;
			ad=d;
			for(int s=1;s<m;s++){
				infile>>l>>u>>r>>d;
				subbox[k][s].set(l, u, r, d);
				il=min(il, l);
				iu=min(iu, u);
				ar=max(ar, r);
				ad=max(ad, d);
			}
			mainbox[k].set(il, iu, ar, ad);
			k++;
		}			
	}
	infile.close();
}

bool hitbox::bump(int type0, int x0, int y0, int type1, int x1, int y1)
{
	if(!mainbox[type0].bump(x0, y0, mainbox[type1], x1, y1))return 0;
	for(int i=0;i<subbox_num[type0];i++){
		for(int j=0;j<subbox_num[type1];j++){
			if(subbox[type0][i].bump(x0, y0, subbox[type1][j], x1, y1)){
				return 1;
			}
		}
	}
	return 0;
}

