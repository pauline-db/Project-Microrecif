//Lina Ben Sayah
//Pauline Emma Michèle De Baets
#ifndef SHAPE_H
#define SHAPE_H
#include <cmath>
#include <vector>
#include <iostream>


void draw_scavenger( double x, double y, double rayon);
void draw_algue( double x, double y );

class S2d
{
public:
	S2d(double x1=1, double y1=1):x(x1), y(y1)
	{}
	double get_x(){return x;}
	double get_y(){return y;}
	void set_x(double x1){x=x1;}
	void set_y(double y1){y=y1;}
private:
	double x;
	double y;
};
	
	
class Segment
{
public:
	Segment(S2d pos=S2d(), double angle1=0, double longueur1=13): position(pos), 
	angle(angle1), longueur(longueur1)
	{
	extremite.set_x(pos.get_x()+longueur1*cos(angle1));
	extremite.set_y(pos.get_y()+longueur1*sin(angle1));
	}
	//getteurs
	double get_angle(){return angle;}
	S2d get_position(){return position;}
	double get_longueur(){return longueur;}
	S2d get_extremite(){return extremite;}
	//modificateurs
	void set_angle(double angle1){angle=angle1;}
	void set_position(S2d pos1){position=pos1;}
	void set_longueur(double longueur1){ longueur=longueur1;}
	void reset_extremite();
	void dessiner_segment();
private:
	S2d position;
	double angle;
	double longueur;
	S2d extremite;
};


void draw_corail( double x, double y, std::vector <Segment> liste_segments );
double ecart_angulaire(Segment seg1, Segment seg2);
bool intersection_2seg(Segment seg1, Segment seg2);


#endif
