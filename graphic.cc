//Lina Ben Sayah 10%
//Pauline Emma Michèle De Baets 90%
#include <cmath>
#include <iostream>
#include "graphic_gui.h"
#include "graphic.h"
#include "constantes.h"

using namespace std;
static const Cairo::RefPtr<Cairo::Context>* ptcr(nullptr); 
 

void graphic_set_context(const Cairo::RefPtr<Cairo::Context>& cr)
{
	// (re-)initializing ptcr
	ptcr = &cr;
}


void orthographic_projection(Frame frame)
{
	// déplace l'origine au centre de la fenêtre
	(*ptcr)->translate(frame.width/2, frame.height/2);
	// normalise la largeur et hauteur aux valeurs fournies par le cadrage
	// ET inverse la direction de l'axe Y
	(*ptcr)->scale(frame.width/(frame.xMax - frame.xMin), 
             -frame.height/(frame.yMax - frame.yMin));
	// décalage au centre du cadrage
	(*ptcr)->translate(-(frame.xMin + frame.xMax)/2, -(frame.yMin + frame.yMax)/2);
}


void draw_frame()
{
	//display a rectangular frame around the drawing area
	(*ptcr)->set_line_width(3.0);
	// draw greenish lines
	(*ptcr)->set_source_rgb(0.5, 0.5, 0.5);
	(*ptcr)->rectangle(0,0, dmax, dmax);
	(*ptcr)->stroke();
}


void draw_cercle( int color,double x,double y, int rayon)
{
		(*ptcr)->set_line_width(0.8);
		// set color
		if (color==1){
			(*ptcr)->set_source_rgb(0.8, 0.0, 0.0);
			}
		 //red=1 for scavenger
		if (color==0) {(*ptcr)->set_source_rgb(0.0, 0.8, 0.0);}  //green=0 for algue
		//draw circle
		(*ptcr)->move_to(x+rayon,y);
		(*ptcr)->arc(x,y,rayon, 0, 2*M_PI);
		(*ptcr)->stroke();
}


void draw_carre(double x,double y,double cote)
{
		(*ptcr)->set_line_width(0.5);
		// draw red lines out from the center of the window
		(*ptcr)->set_source_rgb(0, 0.0, 0.8);
		(*ptcr)->move_to(x+(cote/2),y+(cote/2));
		(*ptcr)->line_to(x-(cote/2),y+(cote/2));
		(*ptcr)->line_to(x-(cote/2),y-(cote/2));
		(*ptcr)->line_to(x+(cote/2),y-(cote/2));
		(*ptcr)->line_to(x+(cote/2), y+(cote/2));
		(*ptcr)->stroke();
}


void draw_ligne(double x,double y,double angle, double longueur)
{
		(*ptcr)->set_line_width(0.5);
		// draw red lines out from the center of the window
		(*ptcr)->set_source_rgb(0, 0.0, 0.8);
		(*ptcr)->move_to(x, y);
		(*ptcr)->line_to(x+(longueur*cos(angle)),y+(longueur*sin(angle)));
		(*ptcr)->stroke();
}
