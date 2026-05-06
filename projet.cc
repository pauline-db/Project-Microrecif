//Lina Ben Sayah 100%
//Pauline Emma Michèle De Baets 0%
#include <gtkmm/application.h>
#include <iostream>
#include <string>
#include "simulation.h"
#include "gui.h"


int main(int argc, char * argv[])
{
	char * filename=argv[1];
	if (filename==nullptr) 
	{
		char emptyString[] = ""; // Define an empty string
        filename = emptyString;
     }
	auto app = Gtk::Application::create();
	return app->make_window_and_run<Fenetre>(1, argv,filename);
}
