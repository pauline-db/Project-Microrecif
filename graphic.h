//Lina Ben Sayah
//Pauline Emma Michèle De Baets
#ifndef GTKMM_EXAMPLE_GRAPHIC_H
#define GTKMM_EXAMPLE_GRAPHIC_H

struct Frame // Model Framing and window parameters
{
	double xMin; // frame parameters
	double xMax;
	double yMin;
	double yMax;
	double asp;  // frame aspect ratio
	int height;  // window height   
	int width;   // window width
};


void orthographic_projection(Frame frame);
void draw_frame();
void draw_cercle(int color,double x,double y, int rayon);
void draw_carre(double x,double y,double cote);
void draw_ligne(double x,double y,double angle, double longueur);

#endif // GTKMM_EXAMPLE_GRAPHIC_H
