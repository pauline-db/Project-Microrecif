//Lina Ben Sayah 80%
//Pauline Emma Michèle De Baets 20%
#include <iostream>
#include <cmath>
#include <random>
#include "lifeform.h"
#include "message.h"
#include "shape.h"
#include "constantes.h"

using namespace std;

//prototypes fonctions
namespace
{
	bool verification_age(int age);
	bool bon_rayon (double r);
}


void Organisme::incrementer_age_organisme(){++age;}
bool Organisme::get_errors(){return no_errors;}
void Organisme::add_error(){no_errors=false;}
 
 
//constructeur de la superclasse organisme
Organisme::Organisme(int age1, double x1, double y1)
{
	if(verification_age(age1)){age=age1;}
	else {no_errors=false;}
	if (verification_position(x1,y1)) 
	{
		S2d pos(x1,y1);
		position=pos;
	}
	else {no_errors=false;}
}


//constructeur algue
Algue::Algue(double x1,double y1,int age1): Organisme(age1, x1, y1)
{}


//constructeur corail
Corail::Corail(double x1,double y1, int age1, int id1, int statut_cor1,int dir_rot1,
	int statut_dev1,unsigned nbseg1 ):Organisme(age1,x1,y1), nbseg(nbseg1) 
{
	id=id1;
	if (statut_cor1==0) statut_cor=DEAD;
	else statut_cor=ALIVE;
	if (statut_dev1==0) statut_dev=EXTEND;
	else statut_dev=REPRO;
	if(dir_rot1==0) dir_rot=TRIGO;
	else dir_rot1=INVTRIGO;
}
	

// constructeur scavenger
Scavenger::Scavenger(double x1, double y1, int age1,double rayon1,int statut_sca1,
	int corail_id_cible1): Organisme(age1,x1,y1)
{
	if (bon_rayon(rayon1)){rayon=rayon1;}
	else {no_errors=false;}
	if (statut_sca1==0) statut_sca=FREE;
	if(statut_sca1==1) 
	{
		statut_sca=EATING;
		corail_id_cible=corail_id_cible1;
	}
	else corail_id_cible1=0 ;	
}


bool verification_position(double x, double y)
{
	if (!(x >= 1 && x <= dmax - 1 && y >= 1 && y <= dmax - 1))
	{
		cout<<message::lifeform_center_outside(x,y);
		return false;
	}
	else{return true;}
}


bool good_angle(int id, double a)
{
	if (a>=(-M_PI) && a<=M_PI){return true;}       
	else
	{
		cout<<message::segment_angle_outside(id, a);
		return false;
	}
}


bool good_length(int id,unsigned int l)
{
	if ((l<l_repro)&&(l>=l_repro-l_seg_interne)) {return true;}
	else
	{
		cout<<message::segment_length_outside(id,l);
		return false;
	}
}


bool verification_extremite(int id, double x, double y)
{
	if(!( (x>0) && (x<dmax) && (y>0) && (y<dmax) ) )
	{ 
		cout<<message::lifeform_computed_outside(id,x,y);
		return false;
	}
	else return true;
}


vector<double> Algue::infos_algue ()
{
	vector<double> infos;
	infos.push_back(position.get_x());
	infos.push_back(position.get_y());
	infos.push_back(age);
	return infos;
}


vector<double> Scavenger::infos_scavenger ()
{
	vector<double> infos;
	infos.push_back(position.get_x());
	infos.push_back(position.get_y());
	infos.push_back(age);
	infos.push_back(rayon);
	infos.push_back(statut_sca);
	if (statut_sca==1){infos.push_back(corail_id_cible);}
	return infos;
}


vector<double> Corail::infos_corail ()
{
	vector<double> infos;
	infos.push_back(position.get_x());
	infos.push_back(position.get_y());
	infos.push_back(age);
	infos.push_back(id);
    infos.push_back(statut_cor);
    infos.push_back (dir_rot);
	infos.push_back (statut_dev);
	infos.push_back (nbseg);
	return infos;
}


vector<double> Corail::infos_segment ()
{
	vector<double> infos;
	for (auto& segment_i : segment_liste)
	{
		infos.push_back(segment_i.get_angle());
		infos.push_back(segment_i.get_longueur());
	}
	return infos;
}


void Corail::change_status_cor(int statut_cor1)
{
	if (statut_cor1==0) statut_cor=DEAD;
	else statut_cor=ALIVE;
}


void Corail::push_segment(Segment seg1)
{ 
	segment_liste.push_back(seg1);
}


bool mort_algue(Algue algue1)
{
	if (algue1.get_age()>=max_life_alg) return true;
	else return false;
}


bool mort_scavenger(Scavenger scavenger1)
{
	if (scavenger1.get_age()>=max_life_sca) return true;
	else return false;
}


bool mort_corail(Corail corail1)
{
	if(corail1.get_age()>=max_life_cor) 
	{ 
		corail1.change_status_cor(0);
		return true; 
	}
	return false;
}

	
namespace
{
	bool verification_age(int age)
	{
		if(age<=0)
		{
			cout<<message::lifeform_age(age);
			return false;
		}
		else{return true;}
	}
	bool bon_rayon (double r)
	{
		if (r>=r_sca && r<r_sca_repro) return true;
		else
		{
			cout<<message::scavenger_radius_outside(r);
			return false;
		}	
	}
}
