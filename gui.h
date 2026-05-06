//Lina Ben Sayah
//Pauline Emma Michèle De Baets
#ifndef GUI_H
#define GUI_H
#include <string>
#include <gtkmm/window.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/drawingarea.h>
#include <map>
#include <gtkmm.h>
#include <iostream>
#include <gtkmm/label.h>
#include <gtkmm/checkbutton.h>
#include "simulation.h"
#include "graphic.h"

class MyArea : public Gtk::DrawingArea
{
public:
	MyArea();
	virtual ~MyArea();
    void setFrame(Frame x); 
    void adjustFrame(int width, int height);
protected:
	void on_draw(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height);
	static Simulation sim;
private:
    Frame frame;
};


class Fenetre :public Gtk::Window
{
public:
	Fenetre(char * filename);
protected:
	MyArea m_area;
	static Simulation sim;    
	//signal handlers
	void on_button_clicked_exit();
	void on_button_clicked_open();
	void on_button_clicked_save();
	void on_button_clicked_start();
	void on_button_clicked_step();
	void on_check_algue_clicked();
	//fonction de open et save
	void on_file_dialog_response(int response_id, Gtk::FileChooserDialog* dialog);
	// This is the standard prototype of the Timer callback function
	bool on_timeout();
	//event clavier
	bool on_window_key_pressed(guint keyval, guint keycode, Gdk::ModifierType state);
	
	Gtk::Box m_Main_Box,m_Second_Box,m_Third_Box,m_Buttons_Box;
	Gtk::Button m_Button_Exit,m_Button_Open,m_Button_Save,m_Button_Start, m_Button_Step;
	Gtk::CheckButton m_check_algue;
	Gtk::Label m_Label_General, m_Label_Info,m_Label_Algues,m_Label_Corails,
				m_Label_Charognards,m_Label_Mise_a_jour;
	// to handle a single timer
	bool timer_added; 
	// to store a single timer disconnect request
	bool disconnect; 
	const int timeout_value;
	bool open_clicked; 	
	bool save_clicked;
	bool bool_creation_algue;
	static int nbr_mise_a_jour;
};


#endif // GTKMM_EXAMPLE_MYAREA_H
