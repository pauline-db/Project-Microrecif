//Lina Ben Sayah
//Pauline Emma Michèle De Baets
#ifndef LIFEFORM_H
#define LIFEFORM_H
#include <vector>
#include <string>
#include <iostream>
#include "shape.h"
#include "constantes.h"


bool verification_position(double x, double y);
bool good_angle(int id, double a);
bool good_length(int id, unsigned int l);
bool verification_extremite(int id, double x, double y);


class Organisme //superclasse
{
protected:
	S2d position;
	unsigned int age;
	bool no_errors=true;
	
public:
	Organisme(int age1=1, double x1=1, double y1=1);
	unsigned int get_age(){return age;}
	double  get_x(){return position.get_x();}
	double  get_y(){return position.get_y();}
	void incrementer_age_organisme();
	bool get_errors();
	void add_error();
};


class Algue: public Organisme
{
public:
	Algue(double x1=1,double y1=1,int age1=1);   
	std::vector<double> infos_algue ();
	
};


class Corail: public Organisme 
{
private: 
	Segment segment_principal;
	int id;
	Status_cor statut_cor;  //dead 0 or alive
	Status_dev statut_dev;  // EXTEND ou REPRO
	Dir_rot_cor dir_rot;
	unsigned nbseg;
	std::vector <Segment> segment_liste;
	
	
public:
	//new
	std::vector<double> infos_corail ();
	std::vector<double> infos_segment ();
	void change_status_cor(int status);
	Corail(double x1=1,double y1=1, int age1=1, int id1=0, int statut_cor1=0,
	int dir_rot1=0, int statut_dev1=0,unsigned nbseg1=0 );
	int get_id() {return id;} 
	std::vector <Segment> get_segment_liste(){return segment_liste;}
	void push_segment(Segment seg1);
	
};


class Scavenger: public Organisme
{
private:
	double rayon;
	Status_sca statut_sca;   //libre ou mange
	int corail_id_cible;
public:
	//new
	double get_rayon(){return rayon;}
	std::vector<double> infos_scavenger ();
	Scavenger(double x1=1, double y1=1, int age1=1,double rayon1=4,int statut_sca1=0,
	int corail_id_cible1=0);
};


bool mort_algue(Algue algue1);
bool mort_scavenger(Scavenger scavenger1);
bool mort_corail(Corail corail1);


#endif
