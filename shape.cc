//Lina Ben Sayah 0%
//Pauline Emma Michèle De Baets 100%
#include <iostream>
#include "shape.h"
#include "constantes.h"
#include "graphic.h"

using namespace std;
constexpr double epsil_zero(0);

//fonctions
namespace
{
	bool onSegment(S2d p, S2d q, S2d r);
	int orientation(S2d p, S2d q, S2d r);
	bool doIntersect(S2d p1, S2d q1, S2d p2, S2d q2);
}


void Segment::reset_extremite()
	{
		extremite.set_x(position.get_x()+longueur*cos(angle));
		extremite.set_y(position.get_y()+longueur*sin(angle));
	}


//première fonction qui renvoie l'ecart angulaire
double ecart_angulaire(Segment seg1, Segment seg2)
{
	double val_ecart_angulaire;
	S2d v1(seg1.get_extremite().get_x()-seg1.get_position().get_x(),
	seg1.get_extremite().get_y()-seg1.get_position().get_y());
	S2d v2(seg2.get_extremite().get_x()-seg2.get_position().get_x(),
	seg2.get_extremite().get_y()-seg2.get_position().get_y());
	double produit_scalaire;
	double norme_v1 = sqrt(pow(v1.get_x(), 2) + pow(v1.get_y(), 2));
    double norme_v2 = sqrt(pow(v2.get_x(), 2) + pow(v2.get_y(), 2));
	produit_scalaire= (v1.get_x()*v2.get_x())+
	(v1.get_y()*v2.get_y());
	double cos_angle(produit_scalaire/(norme_v1*norme_v2));
	if (cos_angle>1) cos_angle=1;         
	if (cos_angle<-1) cos_angle=-1;
	val_ecart_angulaire=M_PI-acos(cos_angle);
	return val_ecart_angulaire;
}


bool intersection_2seg(Segment seg1, Segment seg2)
{
	bool bool_intersection=false;
	//si les segments n'appartiennent pas au même corail
	if(doIntersect(seg1.get_position(),seg1.get_extremite(),
	seg2.get_position(), seg2.get_extremite()))
	{
		bool_intersection=true;
	}
	return bool_intersection;
}


void draw_scavenger( double x, double y, double rayon)
{
	draw_cercle(1, x, y, rayon);
}


void draw_corail( double x, double y, vector <Segment> liste_segments )
{
	draw_carre( x, y, d_cor);
	for (size_t i(0); i<liste_segments.size(); ++i)
	{
		draw_ligne(liste_segments[i].get_position().get_x(), 
			liste_segments[i].get_position().get_y(), liste_segments[i].get_angle(),
			liste_segments[i].get_longueur());
	}
}


void draw_algue( double x, double y )
{
	draw_cercle(0, x, y, r_alg);
}

namespace
{
	bool onSegment(S2d p, S2d q, S2d r) 
	{ 
		double x_vecteur_pr=p.get_x()-r.get_x();
		double y_vecteur_pr=p.get_y()-r.get_y();
		double x_vecteur_pq=p.get_x()-q.get_x();
		double y_vecteur_pq=p.get_y()-q.get_y();
		double s=((x_vecteur_pr*x_vecteur_pq)+ (y_vecteur_pr*y_vecteur_pq));
		double norme_pr=sqrt(pow( p.get_x()-r.get_x(),2)+pow((p.get_y()-
		r.get_y()),2)); 
		double projx_pq=s/norme_pr;
		if ((-epsil_zero<=projx_pq)and (projx_pq<=(norme_pr+epsil_zero)))
		   return true; 
		return false; 
	} 
	
	int orientation(S2d p, S2d q, S2d r) 
	{ 
		double val = (q.get_y() - p.get_y()) * (r.get_x() - q.get_x()) - 
				  (q.get_x() - p.get_x()) * (r.get_y() - q.get_y()); 
		double distance= val/sqrt(pow( (p.get_x() + q.get_x()),2) + 
		pow( (p.get_y() + q.get_y()),2));
		if (abs(distance) <= epsil_zero) return 0;  // collinear        
		return (val >0+epsil_zero)? 1: 2; // clock or counterclock wise 
	} 
	
	bool doIntersect(S2d p1, S2d q1, S2d p2, S2d q2) 
	{ 
		// Find the four orientations needed for general and 
		// special cases 
		int o1 = orientation(p1, q1, p2); 
		int o2 = orientation(p1, q1, q2); 
		int o3 = orientation(p2, q2, p1); 
		int o4 = orientation(p2, q2, q1); 
	  
		// General case 
		if (o1 != o2 && o3 != o4) 
			return true; 
	  
		// Special Cases 
		// p1, q1 and p2 are collinear and p2 lies on segment p1q1 
		if (o1 == 0 && onSegment(p1, p2, q1)) return true; 
	  
		// p1, q1 and q2 are collinear and q2 lies on segment p1q1 
		if (o2 == 0 && onSegment(p1, q2, q1)) return true; 
	  
		// p2, q2 and p1 are collinear and p1 lies on segment p2q2 
		if (o3 == 0 && onSegment(p2, p1, q2)) return true; 
	  
		 // p2, q2 and q1 are collinear and q1 lies on segment p2q2 
		if (o4 == 0 && onSegment(p2, q1, q2)) return true; 
	  
		return false; // Doesn't fall in any of the above cases 
	} 
}




	
	
