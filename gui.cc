//Lina Ben Sayah 50%
//Pauline Emma Michèle De Baets 50%
#include <cairomm/context.h>
#include <iostream>
#include <string>
#include <vector>
#include "gui.h"
#include "constantes.h"
#include "simulation.h"
#include "graphic_gui.h"
#include "graphic.h"

using namespace std;

namespace
{
	static Frame default_frame = {0, dmax, 0, dmax, 1.,500 ,500};
	constexpr int area_side(500);
}


Simulation Fenetre::sim; 
Simulation MyArea::sim; 
int Fenetre:: nbr_mise_a_jour(0);


MyArea::MyArea()
{
	set_content_width(area_side);
	set_content_height(area_side);
	set_draw_func(sigc::mem_fun(*this, &MyArea::on_draw));
}


MyArea::~MyArea()
{
}


void MyArea::setFrame(Frame f)
{
	if((f.xMin <= f.xMax) and (f.yMin <= f.yMax) and (f.height > 0))
	{
		f.asp = f.width/f.height;
		frame = f;
	}
	else
		std::cout << "incorrect Model framing or window parameters" << std::endl;
} 


void MyArea::adjustFrame(int width, int height)
{
	frame.width  = width;
	frame.height = height;
    double new_aspect_ratio((double)width/height);
    if( new_aspect_ratio > default_frame.asp)
    { // keep yMax and yMin. Adjust xMax and xMin
	    frame.yMax = default_frame.yMax ;
	    frame.yMin = default_frame.yMin ;	
	  
	    double delta(default_frame.xMax - default_frame.xMin);
	    double mid((default_frame.xMax + default_frame.xMin)/2);
        // the new frame is centered on the mid-point along X
	    frame.xMax = mid + 0.5*(new_aspect_ratio/default_frame.asp)*delta ;
	    frame.xMin = mid - 0.5*(new_aspect_ratio/default_frame.asp)*delta ;		  	  
    }
    else
    { // keep xMax and xMin. Adjust yMax and yMin
	    frame.xMax = default_frame.xMax ;
	    frame.xMin = default_frame.xMin ;
	  	  
 	    double delta(default_frame.yMax - default_frame.yMin);
	    double mid((default_frame.yMax + default_frame.yMin)/2);
        // the new frame is centered on the mid-point along Y
	    frame.yMax = mid + 0.5*(default_frame.asp/new_aspect_ratio)*delta ;
	    frame.yMin = mid - 0.5*(default_frame.asp/new_aspect_ratio)*delta ;		  	  
    }
}


void MyArea::on_draw(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height)
{
		graphic_set_context(cr);
		adjustFrame(width, height);
		orthographic_projection(frame); 
		draw_frame();              // drawing the drawingArea space
		sim.generateur_vie();
}


//------------ end of MyArea class definition -----------------


Fenetre::Fenetre(char * filename):
	m_Main_Box(Gtk::Orientation::HORIZONTAL, 0),
	m_Second_Box(Gtk::Orientation::VERTICAL, 0),
	m_Third_Box(Gtk::Orientation::VERTICAL, 5),
	m_Buttons_Box(Gtk::Orientation::VERTICAL, 5),
	m_Button_Exit("exit"),
	m_Button_Open("open"),
	m_Button_Save("save"),
	m_Button_Start("start"),
	m_Button_Step("step"),
	m_check_algue("Naissance algue"),
	m_Label_General("General"),
	m_Label_Info("Info : nombre de..."),
	m_Label_Algues("algues: "),
	m_Label_Corails("corails: "),
	m_Label_Charognards("charognards: "),
	m_Label_Mise_a_jour("mise à jour: "),
	timer_added(false),// to handle a single timer
	disconnect(true), // to handle a single timer
	timeout_value(25),  // 500 ms = 0.5 seconds
	open_clicked(false),
	save_clicked(false),
	bool_creation_algue(false)
{
	//pour la simulation
    sim.test(filename);
    
	set_default_size(750, 750);
	set_title("Microrécif");
	set_resizable(true);
	set_child(m_Main_Box);
	m_Main_Box.append(m_Second_Box);
	m_Main_Box.append(m_area);
	m_area.set_expand();
	m_Second_Box.append(m_Label_General);
	m_Second_Box.append(m_Buttons_Box);
	m_Buttons_Box.append(m_Button_Exit);
	m_Buttons_Box.append(m_Button_Open);
	m_Buttons_Box.append(m_Button_Save);
	m_Buttons_Box.append(m_Button_Start);
	m_Buttons_Box.append(m_Button_Step);
	m_Buttons_Box.append(m_check_algue);
	m_Second_Box.append(m_Third_Box);
	m_Third_Box.append(m_Label_Info);
	m_Third_Box.append(m_Label_Mise_a_jour);
	m_Third_Box.append(m_Label_Algues);
	m_Third_Box.append(m_Label_Corails);
	m_Third_Box.append(m_Label_Charognards);
	
	m_Button_Exit.signal_clicked().connect(
		sigc::mem_fun(*this, &Fenetre::on_button_clicked_exit));
		
    m_Button_Open.signal_clicked().connect(
		sigc::mem_fun(*this, &Fenetre::on_button_clicked_open));
	
	m_Button_Save.signal_clicked().connect(
		sigc::mem_fun(*this, &Fenetre::on_button_clicked_save));
		
    m_Button_Start.signal_clicked().connect(
		sigc::mem_fun(*this, &Fenetre::on_button_clicked_start));
		
	m_Button_Step.signal_clicked().connect(
		sigc::mem_fun(*this, &Fenetre::on_button_clicked_step));
		
	m_check_algue.signal_toggled().connect(
		sigc::mem_fun(*this, &Fenetre::on_check_algue_clicked));

	// Handling Keyboard Events.
    auto controller = Gtk::EventControllerKey::create();
    controller->signal_key_pressed().connect(
                  sigc::mem_fun(*this, &Fenetre::on_window_key_pressed), false);
    add_controller(controller);
    
    m_Label_Algues.set_text(" algues: "+ std::to_string(sim.get_tab_algue().size()));
	m_Label_Corails.set_text("corails: "+std::to_string(sim.get_tab_corail().size()));
	m_Label_Charognards.set_text("charognards: "
		+std::to_string(sim.get_tab_scavenger().size()));
}


void Fenetre::on_button_clicked_exit()
{
	hide();
}


void Fenetre::on_button_clicked_open()
{
	open_clicked=true;
	auto dialog = new Gtk::FileChooserDialog("Please choose a file",
		  Gtk::FileChooser::Action::OPEN);
	dialog->set_transient_for(*this);
	dialog->set_modal(true);
	dialog->signal_response().connect(sigc::bind(
	sigc::mem_fun(*this, &Fenetre::on_file_dialog_response), dialog));
	dialog->add_button("_Cancel", Gtk::ResponseType::CANCEL);
	dialog->add_button("_Open", Gtk::ResponseType::OK);
	auto filter_text = Gtk::FileFilter::create();
	filter_text->set_name("Text files");
	filter_text->add_mime_type("text/plain");
	dialog->add_filter(filter_text);
	auto filter_cpp = Gtk::FileFilter::create();
	filter_cpp->set_name("C/C++ files");
	filter_cpp->add_mime_type("text/x-c");
	filter_cpp->add_mime_type("text/x-c++");
	filter_cpp->add_mime_type("text/x-c-header");
	dialog->add_filter(filter_cpp);
	auto filter_any = Gtk::FileFilter::create();
	filter_any->set_name("Any files");
	filter_any->add_pattern("*");
	dialog->add_filter(filter_any);
	dialog->show();
}


void Fenetre::on_button_clicked_save()
{
	save_clicked=true;
	auto dialog = new Gtk::FileChooserDialog("Please choose a file",
		  Gtk::FileChooser::Action::SAVE);
	dialog->set_transient_for(*this);
	dialog->set_modal(true);
	dialog->signal_response().connect(sigc::bind(
	sigc::mem_fun(*this, &Fenetre::on_file_dialog_response), dialog));
	
	dialog->add_button("_Cancel", Gtk::ResponseType::CANCEL);
	dialog->add_button("_Save", Gtk::ResponseType::OK);

	auto filter_text = Gtk::FileFilter::create();
	filter_text->set_name("Text files");
	filter_text->add_mime_type("text/plain");
	dialog->add_filter(filter_text);
	
	auto filter_cpp = Gtk::FileFilter::create();
	filter_cpp->set_name("C/C++ files");
	filter_cpp->add_mime_type("text/x-c");
	filter_cpp->add_mime_type("text/x-c++");
	filter_cpp->add_mime_type("text/x-c-header");
	dialog->add_filter(filter_cpp);
	
	auto filter_any = Gtk::FileFilter::create();
	filter_any->set_name("Any files");
	filter_any->add_pattern("*");
	dialog->add_filter(filter_any);
	
	dialog->show();
}


void Fenetre::on_button_clicked_start()
{
	disconnect=!disconnect;
	if((not timer_added) && (disconnect==false))
	{	  
		sigc::slot<bool()> my_slot = sigc::bind(sigc::mem_fun(*this,
		                                        &Fenetre::on_timeout));
		// This is where we connect the slot to the Glib::signal_timeout()
		auto conn = Glib::signal_timeout().connect(my_slot,timeout_value);
		timer_added = true;
		m_Button_Start.set_label("stop");
	}
	else
	{
		m_Button_Start.set_label("start"); 
		timer_added = false;
	}
}


void Fenetre::on_button_clicked_step()
{
	if(disconnect==true)
			 { 
				 disconnect=false;
				 on_timeout();
				 disconnect=true;
				}
}


bool Fenetre::on_window_key_pressed(guint keyval, guint, Gdk::ModifierType state)
{
	switch(gdk_keyval_to_unicode(keyval))
	{
		case 's':
			on_button_clicked_start();
			
			return true;
		case '1':
			on_button_clicked_step();
			return true;
	}
    //the event has not been handled
    return false;
}


bool Fenetre::on_timeout()
{
	++nbr_mise_a_jour;
	if(disconnect){return false;} // End of Timer
	m_Label_Mise_a_jour.set_text("mise à jour: "+std::to_string(nbr_mise_a_jour)); 
	sim.incrementer_age();
	sim.mort_organisme();
	if (bool_creation_algue) 
	{
		double x,y;
		sim.creation_algue(x,y);
	}
	m_area.queue_draw();
	sim.sauvegarde("sauvegarde_etat_courant");
	m_Label_Algues.set_text(" algues: "+ std::to_string(sim.get_tab_algue().size()));
	m_Label_Corails.set_text("corails: "+std::to_string(sim.get_tab_corail().size()));
	m_Label_Charognards.set_text("charognards: "
		+std::to_string(sim.get_tab_scavenger().size()));
	return true; 
}


void Fenetre::on_file_dialog_response(int response_id, 
										    Gtk::FileChooserDialog* dialog)
{
	m_area.queue_draw();
	switch (response_id)
	{
		case Gtk::ResponseType::OK:
		{
		    //Notice that this is a std::string, not a Glib::ustring.
		    auto filename = dialog->get_file()->get_path();
		    if (save_clicked)
		    {
				sim.sauvegarde(filename);
				save_clicked=false;
			}
			if(open_clicked)
			{
				nbr_mise_a_jour=0;
				m_Label_Mise_a_jour.set_text("mise à jour: "
					+std::to_string(nbr_mise_a_jour));
				sim.effacer_donnees();
				sim.test(filename);
				m_Label_Algues.set_text(" algues: "
					+ std::to_string(sim.get_tab_algue().size()));
				m_Label_Corails.set_text("corails: "
					+std::to_string(sim.get_tab_corail().size()));
				m_Label_Charognards.set_text("charognards: "
					+std::to_string(sim.get_tab_scavenger().size()));
				open_clicked=false;
			}
		    break;
		}
		case Gtk::ResponseType::CANCEL:
		    break;
		default:
		    std::cout << "Unexpected button clicked." << std::endl;
		    break;
	}
	delete dialog;
}


void Fenetre::on_check_algue_clicked() 
{
    if (m_check_algue.get_active()) {

        bool_creation_algue=(true);
    } else {
        bool_creation_algue=(false);
    }
}
