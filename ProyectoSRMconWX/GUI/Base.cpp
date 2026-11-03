///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "Base.h"

///////////////////////////////////////////////////////////////////////////

MyFrame1::MyFrame1( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer1;
	bSizer1 = new wxBoxSizer( wxHORIZONTAL );

	wxBoxSizer* bSizer24;
	bSizer24 = new wxBoxSizer( wxVERTICAL );

	m_staticText16 = new wxStaticText( this, wxID_ANY, _("Mis Playlists"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText16->Wrap( -1 );
	bSizer24->Add( m_staticText16, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	m_listBox = new wxListBox( this, wxID_ANY, wxDefaultPosition, wxSize( 100,150 ), 0, NULL, 0 );
	bSizer24->Add( m_listBox, 0, wxALL|wxEXPAND, 5 );

	m_LabelPlaylist = new wxStaticText( this, wxID_ANY, _("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_LabelPlaylist->Wrap( -1 );
	bSizer24->Add( m_LabelPlaylist, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	m_grillaPlaylists = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaPlaylists->CreateGrid( 5, 4 );
	m_grillaPlaylists->EnableEditing( true );
	m_grillaPlaylists->EnableGridLines( true );
	m_grillaPlaylists->EnableDragGridSize( false );
	m_grillaPlaylists->SetMargins( 0, 0 );

	// Columns
	m_grillaPlaylists->EnableDragColMove( false );
	m_grillaPlaylists->EnableDragColSize( true );
	m_grillaPlaylists->SetColLabelSize( wxGRID_AUTOSIZE );
	m_grillaPlaylists->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaPlaylists->EnableDragRowSize( true );
	m_grillaPlaylists->SetRowLabelSize( wxGRID_AUTOSIZE );
	m_grillaPlaylists->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaPlaylists->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizer24->Add( m_grillaPlaylists, 1, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* bSizer16;
	bSizer16 = new wxBoxSizer( wxHORIZONTAL );

	m_button15 = new wxButton( this, wxID_ANY, _("Crear"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_button15, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_button16 = new wxButton( this, wxID_ANY, _("Actualizar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_button16, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_button17 = new wxButton( this, wxID_ANY, _("Borrrar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_button17, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_AgregarApl = new wxButton( this, wxID_ANY, _("Agregar a PL"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_AgregarApl, 0, wxALL, 5 );

	m_ElimnarDePl = new wxButton( this, wxID_ANY, _("Eliminar de PL"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_ElimnarDePl, 0, wxALL, 5 );


	bSizer24->Add( bSizer16, 0, wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );


	bSizer1->Add( bSizer24, 0, wxEXPAND, 5 );

	wxBoxSizer* TODO;
	TODO = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );

	m_titulo = new wxStaticText( this, wxID_ANY, _("SRM"), wxDefaultPosition, wxDefaultSize, 0 );
	m_titulo->Wrap( -1 );
	bSizer7->Add( m_titulo, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_searchCtrl = new wxSearchCtrl( this, wxID_ANY, _("Ingrese a Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	#ifndef __WXMAC__
	m_searchCtrl->ShowSearchButton( true );
	#endif
	m_searchCtrl->ShowCancelButton( false );
	bSizer7->Add( m_searchCtrl, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	TODO->Add( bSizer7, 0, wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );

	m_grilla = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grilla->CreateGrid( 10, 4 );
	m_grilla->EnableEditing( true );
	m_grilla->EnableGridLines( true );
	m_grilla->EnableDragGridSize( false );
	m_grilla->SetMargins( 0, 0 );

	// Columns
	m_grilla->EnableDragColMove( false );
	m_grilla->EnableDragColSize( true );
	m_grilla->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grilla->EnableDragRowSize( true );
	m_grilla->SetRowLabelSize( wxGRID_AUTOSIZE );
	m_grilla->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grilla->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	TODO->Add( m_grilla, 1, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* bSizer8;
	bSizer8 = new wxBoxSizer( wxHORIZONTAL );

	m_Agregar = new wxButton( this, wxID_ANY, _("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer8->Add( m_Agregar, 0, wxALL, 5 );

	m_Actualizar = new wxButton( this, wxID_ANY, _("Actualizar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer8->Add( m_Actualizar, 0, wxALL, 5 );

	m_Borrar = new wxButton( this, wxID_ANY, _("Borrar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer8->Add( m_Borrar, 0, wxALL, 5 );


	TODO->Add( bSizer8, 0, wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* bSizer9;
	bSizer9 = new wxBoxSizer( wxHORIZONTAL );

	m_btnPrev = new wxButton( this, wxID_ANY, _("⏮"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnPrev->SetMaxSize( wxSize( 40,40 ) );

	bSizer9->Add( m_btnPrev, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_btnPlay = new wxButton( this, wxID_ANY, _("▶"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnPlay->SetMaxSize( wxSize( 50,40 ) );

	bSizer9->Add( m_btnPlay, 0, wxALL, 5 );

	m_btnPause = new wxButton( this, wxID_ANY, _("⏸"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnPause->SetMaxSize( wxSize( 50,40 ) );

	bSizer9->Add( m_btnPause, 0, wxALL, 5 );

	m_btnStop = new wxButton( this, wxID_ANY, _("⏹"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnStop->SetMaxSize( wxSize( 50,40 ) );

	bSizer9->Add( m_btnStop, 0, wxALL, 5 );

	m_btnNext = new wxButton( this, wxID_ANY, _("⏭"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnNext->SetMaxSize( wxSize( 50,40 ) );

	bSizer9->Add( m_btnNext, 0, wxALL, 5 );

	m_btnRepet = new wxButton( this, wxID_ANY, _("🔁"), wxDefaultPosition, wxDefaultSize, 0 );
	m_btnRepet->SetMaxSize( wxSize( 50,40 ) );

	bSizer9->Add( m_btnRepet, 0, wxALL, 5 );


	TODO->Add( bSizer9, 0, wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* bSizer22;
	bSizer22 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText9 = new wxStaticText( this, wxID_ANY, _("Cancion"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText9->Wrap( -1 );
	bSizer22->Add( m_staticText9, 0, wxALL, 5 );

	m_LabelActual = new wxStaticText( this, wxID_ANY, _("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_LabelActual->Wrap( -1 );
	bSizer22->Add( m_LabelActual, 0, wxALL, 5 );


	TODO->Add( bSizer22, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer20;
	bSizer20 = new wxBoxSizer( wxHORIZONTAL );

	m_timeAct = new wxStaticText( this, wxID_ANY, _("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_timeAct->Wrap( -1 );
	bSizer20->Add( m_timeAct, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_slider = new wxSlider( this, wxID_ANY, 50, 0, 100, wxDefaultPosition, wxDefaultSize, wxSL_HORIZONTAL );
	m_slider->SetMinSize( wxSize( 50,50 ) );

	bSizer20->Add( m_slider, 1, wxALL|wxEXPAND, 5 );

	m_timeEnd = new wxStaticText( this, wxID_ANY, _("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_timeEnd->Wrap( -1 );
	bSizer20->Add( m_timeEnd, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	TODO->Add( bSizer20, 0, wxEXPAND, 5 );

	m_media = new wxMediaCtrl( this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
	m_media->SetPlaybackRate(1);
	m_media->SetVolume(1);

	m_media->Stop();
	TODO->Add( m_media, 0, wxALL|wxEXPAND, 5 );


	bSizer1->Add( TODO, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer1 );
	this->Layout();
	m_statusBar = this->CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_ANY );
	m_statusBar->SetForegroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT ) );
	m_statusBar->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_GRAYTEXT ) );


	this->Centre( wxBOTH );

	// Connect Events
	m_listBox->Connect( wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler( MyFrame1::OnPlaylistSelected ), NULL, this );
	m_button15->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnAgregarPlaylist ), NULL, this );
	m_button16->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnActualizarPlaylist ), NULL, this );
	m_button17->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnEliminarPlaylist ), NULL, this );
	m_AgregarApl->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::AgregarCancionA_Playlist ), NULL, this );
	m_ElimnarDePl->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::EliminarCancionDePlaylist ), NULL, this );
	m_Agregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::BtnAgregarCancion ), NULL, this );
	m_Actualizar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::BtnActualizarCancion ), NULL, this );
	m_Borrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::BtnEliminarCancion ), NULL, this );
	m_btnPrev->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnPrev ), NULL, this );
	m_btnPlay->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnPlay ), NULL, this );
	m_btnPause->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnPause ), NULL, this );
	m_btnStop->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnStop ), NULL, this );
	m_btnNext->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnNext ), NULL, this );
	m_btnRepet->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::ClickBtnRepet ), NULL, this );
}

MyFrame1::~MyFrame1()
{
}

VentanaAgregar::VentanaAgregar( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer5;
	bSizer5 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText3 = new wxStaticText( this, wxID_ANY, _("Nombre Cancion"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	bSizer6->Add( m_staticText3, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlNombre = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer6->Add( m_textCtrlNombre, 1, wxALL, 5 );


	bSizer5->Add( bSizer6, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer13;
	bSizer13 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText4 = new wxStaticText( this, wxID_ANY, _("Nombre Artista"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText4->Wrap( -1 );
	bSizer13->Add( m_staticText4, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlArtista = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer13->Add( m_textCtrlArtista, 1, wxALL, 5 );


	bSizer5->Add( bSizer13, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer15;
	bSizer15 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText5 = new wxStaticText( this, wxID_ANY, _("Nombre Album"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText5->Wrap( -1 );
	bSizer15->Add( m_staticText5, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlAlbum = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer15->Add( m_textCtrlAlbum, 1, wxALL, 5 );


	bSizer5->Add( bSizer15, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer16;
	bSizer16 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText6 = new wxStaticText( this, wxID_ANY, _("Duracion"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText6->Wrap( -1 );
	bSizer16->Add( m_staticText6, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlDuracion = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_textCtrlDuracion, 0, wxALL, 5 );


	bSizer5->Add( bSizer16, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer17;
	bSizer17 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText7 = new wxStaticText( this, wxID_ANY, _("Lanzamiento"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText7->Wrap( -1 );
	bSizer17->Add( m_staticText7, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlAnio = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer17->Add( m_textCtrlAnio, 0, wxALL, 5 );


	bSizer5->Add( bSizer17, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer18;
	bSizer18 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText8 = new wxStaticText( this, wxID_ANY, _("URL"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText8->Wrap( -1 );
	bSizer18->Add( m_staticText8, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textCtrlURL = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer18->Add( m_textCtrlURL, 1, wxALL, 5 );


	bSizer5->Add( bSizer18, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer19;
	bSizer19 = new wxBoxSizer( wxHORIZONTAL );

	m_button13 = new wxButton( this, wxID_ANY, _("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer19->Add( m_button13, 1, wxALL|wxEXPAND, 5 );

	m_button14 = new wxButton( this, wxID_ANY, _("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer19->Add( m_button14, 1, wxALL|wxEXPAND, 5 );


	bSizer5->Add( bSizer19, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer5 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_button13->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaAgregar::ClickBtnAceptar ), NULL, this );
	m_button14->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaAgregar::ClickBtnCancelar ), NULL, this );
}

VentanaAgregar::~VentanaAgregar()
{
}

VentanaPlaylist::VentanaPlaylist( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer17;
	bSizer17 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer19;
	bSizer19 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText12 = new wxStaticText( this, wxID_ANY, _("Nombre Playlist"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText12->Wrap( -1 );
	bSizer19->Add( m_staticText12, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_InputPlaylist = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer19->Add( m_InputPlaylist, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer17->Add( bSizer19, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer18;
	bSizer18 = new wxBoxSizer( wxHORIZONTAL );

	m_button18 = new wxButton( this, wxID_ANY, _("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer18->Add( m_button18, 1, wxALL, 5 );

	m_button19 = new wxButton( this, wxID_ANY, _("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer18->Add( m_button19, 1, wxALL, 5 );


	bSizer17->Add( bSizer18, 0, wxEXPAND, 5 );


	this->SetSizer( bSizer17 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_button18->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaPlaylist::ClickBtnAceptar ), NULL, this );
	m_button19->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaPlaylist::ClickBtnCancelar ), NULL, this );
}

VentanaPlaylist::~VentanaPlaylist()
{
}
