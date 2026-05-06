//Lina Ben Sayah
//Pauline Emma Michèle De Baets
#ifndef SIMULATION_H
#define SIMULATION_H
#include <string>
#include <vector>
#include <iostream>
#include "lifeform.h"
#include "shape.h"
#include "message.h"


// symboles et type pour codes d'erreurs
enum Erreur_lecture {LECTURE_ARG, LECTURE_OUVERTURE, 
					 LECTURE_NB0, LECTURE_ALGUE,
					 LECTURE_NB1, LECTURE_CORAIL,
					 LECTURE_NB2, LECTURE_SCAVENGER,
					 LECTURE_FIN, LECTURE_ETAT,
					 LECTURE_SEGMENT,LECTURE_CORAIL_ID_CIBLE};
			
					 
class Simulation
{
private:
	static std:: vector<Algue> tab_algue;
	static std:: vector<Corail> tab_corail;
	static std:: vector<Scavenger> tab_scavenger;
	void push_tab_algue(Algue algue1);
	void push_tab_corail(Corail corail1);
	void push_tab_scavenger(Scavenger sca1);
	void set_segment(Corail& cor1, double x1,double y1, double a1, int s1);
	bool duplicated_id(int id);
	bool invalid_id(int id);
	bool lecture(std::string nom_fichier);
	void decodage_ligne(std::string line);
	void erreur(Erreur_lecture code);
	void sauvegarde_vide(const std::string& nomFichier);
	bool no_errors_found();
public: 
	std::vector<Algue> get_tab_algue(){return tab_algue;}
	std::vector<Corail> get_tab_corail(){return tab_corail;}
	std::vector<Scavenger> get_tab_scavenger(){return tab_scavenger;}
	void effacer_donnees();
	void incrementer_age();
	void mort_organisme();
	void creation_algue(double & x, double & y);
	void generateur_vie();
	void test(std::string nom_fichier);
	void sauvegarde(const std::string& nomFichier);
	
	
};
	



#endif

