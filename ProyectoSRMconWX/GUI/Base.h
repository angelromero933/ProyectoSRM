///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/intl.h>
#include <wx/string.h>
#include <wx/stattext.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/listbox.h>
#include <wx/grid.h>
#include <wx/button.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/sizer.h>
#include <wx/srchctrl.h>
#include <wx/slider.h>
#include <wx/mediactrl.h>
#include <wx/statusbr.h>
#include <wx/frame.h>
#include <wx/textctrl.h>
#include <wx/dialog.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class MyFrame1
///////////////////////////////////////////////////////////////////////////////
class MyFrame1 : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText16;
		wxListBox* m_listBox;
		wxStaticText* m_LabelPlaylist;
		wxGrid* m_grillaPlaylists;
		wxButton* m_button15;
		wxButton* m_button16;
		wxButton* m_button17;
		wxButton* m_AgregarApl;
		wxButton* m_ElimnarDePl;
		wxStaticText* m_titulo;
		wxSearchCtrl* m_searchCtrl;
		wxGrid* m_grilla;
		wxButton* m_Agregar;
		wxButton* m_Actualizar;
		wxButton* m_Borrar;
		wxButton* m_btnPrev;
		wxButton* m_btnPlay;
		wxButton* m_btnPause;
		wxButton* m_btnStop;
		wxButton* m_btnNext;
		wxButton* m_btnRepet;
		wxStaticText* m_staticText9;
		wxStaticText* m_LabelActual;
		wxStaticText* m_timeAct;
		wxSlider* m_slider;
		wxStaticText* m_timeEnd;
		wxMediaCtrl* m_media;
		wxStatusBar* m_statusBar;

		// Virtual event handlers, override them in your derived class
		virtual void OnPlaylistSelected( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnAgregarPlaylist( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnActualizarPlaylist( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnEliminarPlaylist( wxCommandEvent& event ) { event.Skip(); }
		virtual void AgregarCancionA_Playlist( wxCommandEvent& event ) { event.Skip(); }
		virtual void EliminarCancionDePlaylist( wxCommandEvent& event ) { event.Skip(); }
		virtual void BtnAgregarCancion( wxCommandEvent& event ) { event.Skip(); }
		virtual void BtnActualizarCancion( wxCommandEvent& event ) { event.Skip(); }
		virtual void BtnEliminarCancion( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnPrev( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnPlay( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnPause( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnStop( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnNext( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnRepet( wxCommandEvent& event ) { event.Skip(); }


	public:

		MyFrame1( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Simulador Reproductor de Musica"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1088,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~MyFrame1();

};

///////////////////////////////////////////////////////////////////////////////
/// Class VentanaAgregar
///////////////////////////////////////////////////////////////////////////////
class VentanaAgregar : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText3;
		wxTextCtrl* m_textCtrlNombre;
		wxStaticText* m_staticText4;
		wxTextCtrl* m_textCtrlArtista;
		wxStaticText* m_staticText5;
		wxTextCtrl* m_textCtrlAlbum;
		wxStaticText* m_staticText6;
		wxTextCtrl* m_textCtrlDuracion;
		wxStaticText* m_staticText7;
		wxTextCtrl* m_textCtrlAnio;
		wxStaticText* m_staticText8;
		wxTextCtrl* m_textCtrlURL;
		wxButton* m_button13;
		wxButton* m_button14;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBtnAceptar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		VentanaAgregar( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Agregar Cancion"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 489,348 ), long style = wxDEFAULT_DIALOG_STYLE );

		~VentanaAgregar();

};

///////////////////////////////////////////////////////////////////////////////
/// Class VentanaPlaylist
///////////////////////////////////////////////////////////////////////////////
class VentanaPlaylist : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText12;
		wxTextCtrl* m_InputPlaylist;
		wxButton* m_button18;
		wxButton* m_button19;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBtnAceptar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		VentanaPlaylist( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = _("Playlists"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 416,330 ), long style = wxDEFAULT_DIALOG_STYLE );

		~VentanaPlaylist();

};

