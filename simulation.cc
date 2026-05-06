//Lina Ben Sayah 95%
//Pauline Emma Michèle De Baets 5%
#include <cstdlib>
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <random>
#include <locale>
#include "message.h"
#include "simulation.h"
#include "lifeform.h"
#include "shape.h"

using namespace std;

static default_random_engine e(1);

std::vector<Algue> Simulation::tab_algue;
std::vector<Corail> Simulation::tab_corail;
std::vector<Scavenger> Simulation::tab_scavenger;
					 								

void  Simulation::test(string nom_fichier)
{
	static int counter (1);
	bool lecture_reussie=lecture(nom_fichier);
	if(lecture_reussie)
	{
		cout<<message::success();
		sauvegarde("lecture"+to_string(counter)+".txt");
	}
	else 
	{
		effacer_donnees();
		sauvegarde_vide("sauvegarde_vide.txt");
	}
	++counter;
}


bool Simulation:: lecture(string nom_fichier)
{
    string line;
    ifstream fichier(nom_fichier); 
    if(!fichier.fail()) 
    {
        // l’appel de getline filtre aussi les séparateurs
        while(getline(fichier >> ws,line)) 
        {
			// ligne de commentaire à ignorer, on passe à la suivante
			if(line[0]=='#')  continue;  
			decodage_ligne(line);
        }     
	}
	else 
	{ 
		erreur(LECTURE_OUVERTURE);
		return false;
	}
	if (no_errors_found()) {return true;}
	else {return false;}
}


void Simulation::decodage_ligne(string line)
{
	istringstream data(line);				 
	enum Etat_lecture {NB0,ALGUE,NB1,CORAIL,NB2,SCAVENGER,SEGMENT};
	static int etat(NB0), i(0), total(0), totalseg(0), j(0);
	static Corail corail_i;
	double x, y,a1;
	Scavenger scavenger_i;
	int age,id,dir_rot1, stat_dev1, stat_sca, stat_cor, rayon, nbseg1, s1, id_cible(0);
	static double x_origine , y_origine;
	switch(etat) 
	{
	case NB0: 
		if(!(data >> total)) erreur(LECTURE_NB0); 
		else i=0 ;
		etat=(total==0)?NB1:ALGUE;
		break;
	case ALGUE: 
		if(!(data >> x >> y >> age)) erreur(LECTURE_ALGUE);
		else ++i;
		push_tab_algue(Algue(x,y,age));
		if(i == total) etat=NB1 ;
	    break;
	case NB1: 
		if(!(data >> total)) erreur(LECTURE_NB1); 
		else i=0 ;
		etat=(total==0)?NB2:CORAIL;
		break;
	case CORAIL: 
		j=0;
		if( !(data >>x >>y>>age>>id>>stat_cor>>dir_rot1>>stat_dev1>>nbseg1)) 
			erreur(LECTURE_CORAIL);
		else ++i;
		corail_i=Corail(x,y,age,id,stat_cor,dir_rot1,stat_dev1,nbseg1);
		x_origine=x;
		y_origine=y;
		totalseg=nbseg1;
		etat=SEGMENT;              
	     break;
	case SEGMENT: 
		if(!(data >> a1 >> s1)) erreur(LECTURE_SEGMENT);
		else ++j;
		set_segment(corail_i, x_origine,y_origine,a1,s1);
		x_origine=x_origine+s1*cos(a1);
		y_origine=y_origine+s1*sin(a1);
		if (!(verification_extremite(corail_i.get_id(),x_origine,y_origine))) corail_i.add_error();
		if (j == totalseg)
		{
			push_tab_corail(corail_i);
			etat=(i==total)?NB2:CORAIL;
		}
	    break;
	case NB2: 
		if(!(data >> total)) erreur(LECTURE_NB2); 
		else i=0;
		etat=(total==0)?NB0:SCAVENGER;
	    break;
	case SCAVENGER: 
		if( !(data >>x>>y>>age>>rayon>>stat_sca)) erreur(LECTURE_SCAVENGER);
		else ++i;
		if (stat_sca==1) 
		{
			if (!(data>>id_cible)) erreur(LECTURE_CORAIL_ID_CIBLE);
		}
		scavenger_i=Scavenger(x, y, age, rayon, stat_sca, id_cible);
		if (stat_sca==1) {if (invalid_id(id_cible)) {scavenger_i.add_error();}}
		push_tab_scavenger(scavenger_i);
		if(i == total)
		 {
			etat=NB0 ;
			i=0;
			total=0; 
			totalseg=0;
			j=0;
		}
	    break;
	default: erreur(LECTURE_ETAT);
	}
}	


// affiche un message d'erreur puis quitte le programme
void Simulation::erreur(Erreur_lecture code)
{
	switch(code)
	{
	case LECTURE_ARG : cout << " nom de fichier manquant\n";  break;
	case LECTURE_OUVERTURE: cout << " ouverture impossible\n";break;
	case LECTURE_NB0 : 
	case LECTURE_NB1 : 
	case LECTURE_NB2 :   
	case LECTURE_ALGUE : 
	case LECTURE_CORAIL :
	case LECTURE_CORAIL_ID_CIBLE: 
	case LECTURE_SCAVENGER : cout << " lecture impossible \n";
	case LECTURE_ETAT : cout << " état inexistant\n";         break;
	case LECTURE_SEGMENT: cout<<" probleme lors de la lecture des segments \n"; break;
	default: cout << " erreur inconnue\n";
	}
}

void Simulation:: sauvegarde_vide(const std::string& nomFichier)
{
	ofstream fichier(nomFichier);
    if (fichier.is_open()) {
        fichier<<"\n 0 \n 0\n 0\n "<<endl;
    } else {
        cerr << "Erreur : Impossible d'ouvrir le fichier " << nomFichier << endl;
    }
}


void Simulation::sauvegarde(const string& nomFichier) {
    ofstream fichier(nomFichier);
    fichier.imbue(std::locale::classic());
    if (fichier.is_open()) {
		double nbalgue=get_tab_algue().size();
		fichier<<nbalgue<<endl;
        for (auto& algue_i :tab_algue)
         {
			vector<double> infos_algue_i(algue_i.infos_algue());
			for (auto& info : infos_algue_i) {fichier<<info<<" ";}
			fichier<<endl;
        }
        double nbcorail=tab_corail.size();
		fichier<<nbcorail<<endl;
        for (auto& corail_i :tab_corail)
        {
			vector<double> infos_corail_i(corail_i.infos_corail());
			for (auto& info : infos_corail_i) {fichier<<info<<" ";}
			fichier<<endl;
			vector<double> infos_des_segment(corail_i.infos_segment());
			int count(0);
			for(auto& infos_seg : infos_des_segment)
			{
				fichier << infos_seg;
				count++;
				if (count % 2 == 0 ) fichier << std::endl;
				else fichier << " ";     
			}                             
        }
        double nbscavenger=tab_scavenger.size();
		fichier<<nbscavenger<<endl;
        for (auto& scavenger_i : tab_scavenger)
        {
			vector<double> infos_scavenger_i(scavenger_i.infos_scavenger());
			for (auto& info : infos_scavenger_i) { fichier<<info<<" ";}
			fichier<<endl;
        }
        fichier.close();
    }else cerr << "Erreur : Impossible d'ouvrir le fichier " << nomFichier << endl;
}


void Simulation:: push_tab_algue(Algue algue1)
{
	tab_algue.push_back(algue1);
}


void Simulation:: push_tab_corail(Corail corail1)
{
	if((duplicated_id(corail1.get_id()))) 
	{
		corail1.add_error();
		tab_corail.push_back(corail1);
	}
	else 
	{
		tab_corail.push_back(corail1);
	}
}


void Simulation:: push_tab_scavenger(Scavenger sca1)
{
	tab_scavenger.push_back(sca1);
}


bool Simulation::duplicated_id(int id) 
{
    for (size_t i = 0; i < tab_corail.size(); ++i) 
    {
        if (id==tab_corail[i].get_id()) 
        {
			cout<<message::lifeform_duplicated_id(id);
			return true;
        }
    }
    return false; // Si on ne trouve aucune correspondance, on retourne false
}


bool Simulation::invalid_id(int id) //il faut qu'on affiche un monde vide
{
	bool exist=false; //l'ide n'existe pas dans les donnees 
    for (size_t i = 0; i < tab_corail.size(); ++i) 
    {
        if (id==tab_corail[i].get_id()) { exist=true;}
    }
	if (exist==false)
	{
		cout<<message::lifeform_invalid_id(id);
		return true;
	}		
    return false;
}


void Simulation::set_segment(Corail& cor1, double x1,double y1, double a1, int s1)
{
	Segment seg1;
	if (verification_position(x1,y1))
	{
		S2d pos(x1,y1);
		seg1.set_position(pos);
	}
	else{cor1.add_error();}
	if (good_angle(cor1.get_id(),a1)) {seg1.set_angle(a1);}
	else{cor1.add_error();}
	if (good_length(cor1.get_id(), s1)) {seg1.set_longueur(s1);}
	else{cor1.add_error();}
	seg1.reset_extremite();
	int index_derniere_case=cor1.get_segment_liste().size()-1;
	if (index_derniere_case>0)
	{ 	//test de superposition
		if(ecart_angulaire(cor1.get_segment_liste()[index_derniere_case], seg1)==0)
			{ 
				cout<<message::segment_superposition(cor1.get_id(),index_derniere_case,
				cor1.get_segment_liste().size());
				cor1.add_error();
			}
		for(size_t m(0);m<cor1.get_segment_liste().size()-1;++m)
		{
			if (intersection_2seg(cor1.get_segment_liste()[m], seg1) )
				{
					cout<<message::segment_collision(cor1.get_id(),m,cor1.get_id(), 
					cor1.get_segment_liste().size()) ; 
					cor1.add_error();     
				}
		}
	}
	for(size_t v(0);v<tab_corail.size();++v)
		{
			for(size_t j(0);j<tab_corail[v].get_segment_liste().size();++j)
			{
				if (intersection_2seg(tab_corail[v].get_segment_liste()[j], seg1))
				{
					cout<<message::segment_collision(cor1.get_id(), 
					cor1.get_segment_liste().size(),tab_corail[v].get_id(),j);
					cor1.add_error();
				}
			}
		}
	cor1.push_segment(seg1);
}


void Simulation::effacer_donnees()
{
	tab_algue.clear();
	tab_corail.clear();
	tab_scavenger.clear();
}


void Simulation::incrementer_age()
{
	for (auto& algue_i : tab_algue){ algue_i.incrementer_age_organisme();}
	for (auto& corail_i : tab_corail){ corail_i.incrementer_age_organisme();}
	for (auto& scavenger_i : tab_scavenger){ scavenger_i.incrementer_age_organisme();}
	
}


void Simulation::mort_organisme()
{
	for (size_t i(0);i<tab_algue.size();++i)
	{
		 if (mort_algue(tab_algue[i]))
		 { 
			 swap(tab_algue[i],tab_algue[tab_algue.size()-1]);
			 tab_algue.pop_back();
			 --i;
		}		 
	}
	for (auto& corail_i : tab_corail){ if(mort_corail(corail_i));}
	for (size_t i(0);i<tab_scavenger.size();++i)
	{
		 if (mort_scavenger(tab_scavenger[i]))
		 { 
			 swap(tab_scavenger[i],tab_scavenger[tab_scavenger.size()-1]);
			 tab_scavenger.pop_back();
			 --i;
		}		 
	}
}


bool  Simulation ::no_errors_found()
{
	for (auto& algue_i :tab_algue)
    { 
		if (!(algue_i.get_errors())) {return false;}
	}
	for (auto& corail_i :tab_corail)
    { 
		if (!(corail_i.get_errors())) {return false;}   
	}
	for (auto& scavenger_i :tab_scavenger)
    { 
		if (!(scavenger_i.get_errors())) {return false;}   
	}
	return true;	
}



void Simulation:: creation_algue(double & x, double & y)
{
	double p(alg_birth_rate);
	bernoulli_distribution b(p);
	uniform_int_distribution<unsigned> u (1, dmax-1);
	if (b(e))
	{
		double x=u(e);
		double y=u(e);
		unsigned age(1);
		Algue a1(x,y,age);
		push_tab_algue(a1);
	}
}	


void Simulation::generateur_vie()
{
	for (auto algue_i: tab_algue)
	{
		draw_algue(algue_i.get_x(), algue_i.get_y());
	}
	for (auto scavenger_i: tab_scavenger)
	{
		draw_scavenger(scavenger_i.get_x(), scavenger_i.get_y(), scavenger_i.get_rayon());
	}
	for (auto corail_i: tab_corail)
	{
		draw_corail(corail_i.get_x(), corail_i.get_y(), corail_i.get_segment_liste());
	}
}












