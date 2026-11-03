#include "../include/HijaPrincipal.h"
#include "../include/ManagerDB.h"
#include "../GUI/Base.h"
#include <wx/utils.h>
#include <wx/msgdlg.h>
#include <wx/process.h>
#include <wx/mediactrl.h>

#include <wx/process.h>
#include <wx/txtstrm.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>
#include <wx/filefn.h>
//-----------------------------------------------
//<-------- CLASE VENTANA AGREGAR HIJA -------->
//----------------------------------------------- 
VentanaAgregarHija::VentanaAgregarHija(wxWindow* parent, const wxString& title) : VentanaAgregar(parent) { this->SetTitle(title);}

VentanaAgregarHija::~VentanaAgregarHija() {}

void VentanaAgregarHija::ClickBtnAceptar(wxCommandEvent& event) {
    m_nombreCancion = m_textCtrlNombre->GetValue().Trim(true).Trim(false); // Elimina espacios al inicio y final
    m_nombreArtista = m_textCtrlArtista->GetValue().Trim(true).Trim(false);
    m_nombreAlbum = m_textCtrlAlbum->GetValue().Trim(true).Trim(false);
    m_textCtrlDuracion->GetValue();
    m_textCtrlAnio->GetValue();
    m_nombreURL = m_textCtrlURL->GetValue().Trim(true).Trim(false);

    EndModal(wxID_OK);
}

void VentanaAgregarHija::ClickBtnCancelar(wxCommandEvent& event) {  EndModal(wxID_CANCEL); }
//-----------------------------------------------
//<-------- CLASE VENTANA PLAYLIST HIJA -------->
//-----------------------------------------------  
VentanaPlaylistHija:: VentanaPlaylistHija(wxWindow *parent, const wxString &title) : VentanaPlaylist(parent) {  this->SetTitle(title); }

void VentanaPlaylistHija:: ClickBtnAceptar(wxCommandEvent &event){  EndModal(wxID_OK); }
void VentanaPlaylistHija:: ClickBtnCancelar(wxCommandEvent &event){ EndModal(wxID_CANCEL); }

//-----------------------------------------------
//<-------- CLASE FRMAE HijaPrincipal HIJA -------->
//-----------------------------------------------
HijaPrincipal::HijaPrincipal(wxWindow* parent, ManagerDB& database)  : MyFrame1(parent), db(&database) {
    m_grilla->SetColLabelValue(0, "Nombre");
    m_grilla->SetColLabelValue(1, "Artista");
    m_grilla->SetColLabelValue(2, "Album");
    m_grilla->SetColLabelValue(3, "Duracion");
    
    m_btnPrev->SetLabel(L"⏮");
    m_btnPlay->SetLabel(L"▶");
    m_btnPause->SetLabel(L"⏸");
    m_btnStop->SetLabel(L"⏹");
    m_btnNext->SetLabel(L"⏭");
    m_btnRepet->SetLabel(L"🔁");
   

    m_media = new wxMediaCtrl(this, wxID_ANY);
    m_media->Bind(wxEVT_MEDIA_LOADED, &HijaPrincipal::OnMediaLoaded, this);
    m_media->Bind(wxEVT_MEDIA_FINISHED, &HijaPrincipal::OnMediaFinished, this);

    m_timerActualizador = new wxTimer(this, wxID_ANY);
    this->Bind(wxEVT_TIMER, &HijaPrincipal::OnTimerTick, this, m_timerActualizador->GetId());
    
    m_slider->Bind(wxEVT_SCROLL_THUMBTRACK, &HijaPrincipal::OnSliderScroll, this);
    m_slider->Bind(wxEVT_SCROLL_CHANGED, &HijaPrincipal::OnSliderScroll, this);

    m_usuarioArrastrandoSlider = false;

    this->SetStatusText("Listo para descargar.");

    m_grillaPlaylists->SetColLabelValue(0, "Nombre");
    m_grillaPlaylists->SetColLabelValue(1, "Artista");
    m_grillaPlaylists->SetColLabelValue(2, "Album");
    m_grillaPlaylists->SetColLabelValue(3, "Duracion");

    m_media->Bind(wxEVT_MEDIA_FINISHED, &HijaPrincipal::OnMediaFinished, this);
    m_timeEnd->SetLabel("00:00");

    db->Init();
    db->Read(); 
    ActualizarGrilla();
    ActualizarPlaylists();
}

HijaPrincipal::~HijaPrincipal(){        }
//<--- BOTONES CRUD --->
void HijaPrincipal::BtnAgregarCancion( wxCommandEvent& event ) {
    VentanaAgregarHija *win = new VentanaAgregarHija(this,"Ventana de Agregar Cancion");
    int resultado = win->ShowModal();

    if (resultado == wxID_OK) {
        wxString nombre=  win->GetNombreCancion(); // Elimina espacios al inicio y final
        wxString artista=   win->GetNombreArtista();
        wxString album=  win->GetNombreAlbum();
        double duracion =  win->GetDuracion();
        int lanzamiento = win->GetLanzamiento();
        wxString url= win->GetNombreURL();

        Cancion cadd(0, nombre.ToStdString(), artista.ToStdString(), album.ToStdString(), duracion, lanzamiento, url.ToStdString());
            
        if (db->Add(cadd)) {
            db->Read(); 
            ActualizarGrilla();
            wxMessageBox("Cancion guardada con exito.", "Confirmado", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Error al guardar en la base de datos.", "Error", wxOK | wxICON_ERROR);
        }
    } 
    win->Destroy();
}

void HijaPrincipal::BtnActualizarCancion( wxCommandEvent& event ) {
    int f = m_grilla->GetGridCursorRow();
    if (f < 0 || f >= (int)db->GetTamanio()) {
        wxMessageBox("Por favor, selecciona una cancion valida de la lista.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    Cancion* seleccionada = db->GetCancion(f);
    if (seleccionada == nullptr) return;

    VentanaAgregarHija *win = new VentanaAgregarHija(this, "Ventana de Actualizar Cancion");
    
    win->setNombre(seleccionada->VerNombre());
    win->setArtista(seleccionada->VerArtista());
    win->setAlbum(seleccionada->VerAlbum());
    win->setDuracion(seleccionada->VerDuracion());
    win->setLanzamiento(seleccionada->VerLanzamiento());
    win->setURL(seleccionada->VerUrl());


    if (win->ShowModal() == wxID_OK) {
        Cancion cModificada(
            seleccionada->VerId(),
            win->GetNombreCancion().ToStdString(),
            win->GetNombreAlbum().ToStdString(),
            win->GetNombreArtista().ToStdString(),
            win->GetDuracion(),
            win->GetLanzamiento(),
            win->GetNombreURL().ToStdString()
        );

        if (db->Update(cModificada)) { 
            db->Read();          // Vuelve a leer la base de datos actualizada
            ActualizarGrilla(); // Refresca visualmente la tabla gráfica
            wxMessageBox("Cancion actualizada con exito.", "Confirmado", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Error al guardar en la base de datos.", "Error", wxOK | wxICON_ERROR);
        }
    }
    win->Destroy();
}

void HijaPrincipal::BtnEliminarCancion( wxCommandEvent& event ) {
    int f = m_grilla->GetGridCursorRow();

    if (f < 0 || f >= db->GetTamanio()) {
        wxMessageBox("Por favor, selecciona una canción valida de la lista.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    if (db->GetCancion(f) == nullptr) {
        wxMessageBox("Error: Los datos de la cancion no son validos.", "Error interno", wxOK | wxICON_ERROR);
        return;
    }

    Cancion* seleccionada = db->GetCancion(f);
    int idRealCancion = seleccionada->VerId();
    int respuesta = wxMessageBox("Estas seguro de que deseas eliminar esta cancion", "Confirmar eliminacion", wxYES_NO | wxICON_QUESTION);
                                
    if (respuesta == wxYES) {
        wxString url_youtube = wxString::FromUTF8(seleccionada->VerUrl().c_str()); 
        wxString nombre = wxString::FromUTF8(seleccionada->VerNombre().c_str()); 
        wxString artista = wxString::FromUTF8(seleccionada->VerArtista().c_str()); 

        wxString nombre_limpio = nombre + " - " + artista; 
        nombre_limpio.Replace("/", "_"); 
        nombre_limpio.Replace("\\", "_"); 
        nombre_limpio.Replace(":", "_"); 
        nombre_limpio.Replace("\"", ""); 

        wxString ruta_ejecutable = wxStandardPaths::Get().GetExecutablePath(); 
        wxFileName fn_base(ruta_ejecutable); 
        wxString carpeta_proyecto = fn_base.GetPath(); 

        wxFileName fn_carpeta(carpeta_proyecto + "/../assets/canciones/", ""); 
        fn_carpeta.Normalize(); 
        wxString ruta_carpeta = fn_carpeta.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR); 
        wxString ruta_archivo_completa = ruta_carpeta + nombre_limpio + ".mp3";

        // Detener el reproductor evita que el archivo se quede bloqueado por el sistema operativo
        if (m_media->GetState() != wxMEDIASTATE_STOPPED) {
            m_media->Stop();
            // Opcional: Cargar un stream vacío o resetear para liberar totalmente el archivo físico
            m_media->Load(""); 
        }

        bool archivo_eliminado = false;
        if (wxFileExists(ruta_archivo_completa)) {
            archivo_eliminado = wxRemoveFile(ruta_archivo_completa);
        }

        if (db->Delete(idRealCancion)) {
            m_grilla->ClearSelection();
            db->Read();
            
            if (archivo_eliminado) {
                wxMessageBox("Cancion y archivo de audio eliminados correctamente.", "Exito", wxOK | wxICON_INFORMATION);
            } else {
                wxMessageBox("Cancion eliminada de la lista, pero el archivo MP3 no se encontro o no pudo ser borrado.", "Aviso", wxOK | wxICON_INFORMATION);
            }
        } else {
            wxMessageBox("No se pudo eliminar de la base de datos.", "Error", wxOK | wxICON_ERROR);
        }
    }
    ActualizarGrilla();
}

wxString HijaPrincipal::FormatearTiempo(long milisegundos) {
    long segundosTotales = milisegundos / 1000;
    long minutos = segundosTotales / 60;
    long segundos = segundosTotales % 60;
    return wxString::Format("%02ld:%02ld", minutos, segundos);
}

void HijaPrincipal::ActualizarInterfazTiempo() {
    if (!m_media) return;
    
    long posicionActualMs = (long)m_media->Tell();
    
    if (posicionActualMs >= 0 && posicionActualMs <= m_slider->GetMax()) {// Solo actualizamos si estamos dentro del rango para evitar desbordes visuales
        m_slider->SetValue(posicionActualMs);
    }
    
    m_timeAct->SetLabel(FormatearTiempo(posicionActualMs));
}

void HijaPrincipal::OnTimerTick(wxTimerEvent& event) {
    if (!m_media || m_media->GetState() != wxMEDIASTATE_PLAYING) {    return;   }

    if (!m_usuarioArrastrandoSlider) {      ActualizarInterfazTiempo();  }

    long duracionRealMs = (long)m_media->Length();
    if (duracionRealMs > 0) {
        long maximoActualSlider = m_slider->GetMax();
        if (maximoActualSlider != duracionRealMs) {
            m_slider->SetRange(0, duracionRealMs);
            m_timeEnd->SetLabel(FormatearTiempo(duracionRealMs));
        }
    }
}

void HijaPrincipal::OnSliderScroll(wxScrollEvent& event) {
    long nuevaPosicionMs = event.GetPosition();

    if (event.GetEventType() == wxEVT_SCROLL_THUMBTRACK) {
        m_usuarioArrastrandoSlider = true;  // el slider se mueve con el mouse
        m_timeAct->SetLabel(FormatearTiempo(nuevaPosicionMs));
    } 
    else if (event.GetEventType() == wxEVT_SCROLL_CHANGED) {
        if (m_media) {//se suelta el mouse y queda el slider en la nueva posicion
            m_media->Seek(nuevaPosicionMs);
        }
        m_usuarioArrastrandoSlider = false;
    }
}
//BOTONES DE CONTROL DE MUSICA  
void HijaPrincipal::ClickBtnPrev( wxCommandEvent& event ) {
    if (indice_cancion_actual < 0 || db->GetTamanio() == 0) return;
    int nueva_fila = indice_cancion_actual - 1;

    if (nueva_fila < 0) {   nueva_fila = (int)db->GetTamanio() - 1;   }

    m_grilla->SetGridCursor(nueva_fila, m_grilla->GetGridCursorCol());
    m_grilla->SelectRow(nueva_fila);

    m_media->Stop(); 
    ClickBtnPlay(event); 
}

void HijaPrincipal::ClickBtnPlay( wxCommandEvent& event ) {
    if (m_media && m_media->GetState() == wxMEDIASTATE_PAUSED) {
        m_media->Play();
        m_timerActualizador->Start(250); 
        this->SetStatusText("Reproduciendo (Reanudado)");
        return;
    }

    int f = m_grilla->GetGridCursorRow();
    indice_cancion_actual = f;
    if (f < 0 || f >= (int)db->GetTamanio()) {
        wxMessageBox("Por favor, selecciona una cancion valida de la lista.", "Atencion", wxOK | wxICON_INFORMATION);
        return;
    }

    Cancion* seleccionada = db->GetCancion(f);
    if (seleccionada == nullptr) return;

    wxString url_youtube = wxString::FromUTF8(seleccionada->VerUrl().c_str());
    wxString nombre = wxString::FromUTF8(seleccionada->VerNombre().c_str());
    wxString artista = wxString::FromUTF8(seleccionada->VerArtista().c_str());

    if (url_youtube.IsEmpty()) {
        wxMessageBox("La cancion seleccionada no tiene una URL valida.", "Error", wxOK | wxICON_WARNING);
        return;
    }

    wxString nombre_limpio = nombre + " - " + artista;
    nombre_limpio.Replace("/", "_");
    nombre_limpio.Replace("\\", "_");
    nombre_limpio.Replace(":", "_");
    nombre_limpio.Replace("\"", ""); // Quitar comillas dobles

    wxString ruta_ejecutable = wxStandardPaths::Get().GetExecutablePath();
    wxFileName fn_base(ruta_ejecutable);
    wxString carpeta_proyecto = fn_base.GetPath(); // Ruta del directorio 'build'

    wxFileName fn_carpeta(carpeta_proyecto + "/../assets/canciones/", "");
    fn_carpeta.Normalize(); // Limpia los relativos tipo '/../' convirtiéndolos en ruta real absoluta
    
    wxString ruta_carpeta = fn_carpeta.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR);
    wxString ruta_archivo_completa = ruta_carpeta + nombre_limpio + ".mp3";

    if (!wxDirExists(ruta_carpeta)) {
        wxFileName::Mkdir(ruta_carpeta, 0777, wxPATH_MKDIR_FULL);
    }

    if (wxFileExists(ruta_archivo_completa)) {
        this->SetStatusText("Archivo local encontrado. Cargando...");
        if (m_media->Load(ruta_archivo_completa)) {
            m_LabelActual->SetLabel(nombre + " - " + artista);
            return;
        }
    }

    this->SetStatusText("Descargando audio... Por favor espere (Puede tardar unos segundos).");

    wxString comando = wxString::Format(
    "/usr/local/bin/yt-dlp -x --audio-format mp3 -o \"%s\" \"%s\"",
    ruta_archivo_completa,
    url_youtube
    );

    wxArrayString salida_consola;
    wxArrayString salida_errores;

    long resultado = wxExecute(comando, salida_consola, salida_errores, wxEXEC_SYNC | wxEXEC_NODISABLE);

    if (resultado == 0 && wxFileExists(ruta_archivo_completa)) {
        this->SetStatusText("¡Descarga completada! Iniciando audio.");
        if (m_media->Load(ruta_archivo_completa)) {
            m_LabelActual->SetLabel(nombre + " - " + artista);
        } else {
            this->SetStatusText("Error al cargar el archivo de audio descargado.");
            wxMessageBox("El archivo se descargó, pero no se pudo cargar en wxMediaCtrl.", "Error de reproducción", wxICON_ERROR);
        }
    } else {
        wxString msg_error = "Error al descargar el contenido de YouTube.";
        if (!salida_errores.IsEmpty()) {
            msg_error += "\n\nDetalle del sistema:\n";
            for (size_t i = 0; i < salida_errores.GetCount(); ++i) {
                msg_error += salida_errores[i] + "\n";
            }
        }
        this->SetStatusText("Error en la descarga.");
        wxMessageBox(msg_error, "Error de red o configuración", wxOK | wxICON_ERROR);
    }
}

void HijaPrincipal::OnMediaLoaded(wxMediaEvent& event) {
    if (m_media->Play()) {
        this->SetStatusText("Reproduciendo música con éxito.");
        
        m_slider->SetRange(0, 0);
        m_slider->SetValue(0);
        m_timeAct->SetLabel("00:00");
        m_timeEnd->SetLabel("00:00");

        m_timerActualizador->Start(250); 
    } else {
        this->SetStatusText("Error al iniciar reproducción.");
    }
}

void HijaPrincipal::OnMediaFinished(wxMediaEvent& event) {
    if (m_repetir_activa) {
        m_media->Seek(0);
        m_media->Play();
    
        m_slider->SetValue(0);
        m_timeAct->SetLabel("00:00");
        
        this->SetStatusText("Repitiendo cancion actual de forma automatica");
    } else {
        wxCommandEvent dummy;
        ClickBtnNext(dummy); 
    }
}

void HijaPrincipal::ClickBtnPause( wxCommandEvent& event ) {    
    if (m_media && m_media->GetState() == wxMEDIASTATE_PLAYING) {
        m_media->Pause();
        m_timerActualizador->Stop(); // Detiene el temporizador en pausa para optimizar hilos
        this->SetStatusText("Reproducción Pausada.");
    }
}

void HijaPrincipal::ClickBtnStop( wxCommandEvent& event ) {
    if (m_media) {
        m_media->Stop();
        m_timerActualizador->Stop();
        m_slider->SetValue(0);
        m_timeAct->SetLabel("00:00");
        this->SetStatusText("Reproducción Detenida.");
    }
}

void HijaPrincipal::ClickBtnNext( wxCommandEvent& event ) {
    if (indice_cancion_actual < 0 || db->GetTamanio() == 0) return;

    int nueva_fila = indice_cancion_actual + 1;

    if (nueva_fila >= (int)db->GetTamanio()) {  nueva_fila = 0;   }

    m_grilla->SetGridCursor(nueva_fila, m_grilla->GetGridCursorCol());
    m_grilla->SelectRow(nueva_fila);

    m_media->Stop(); 
    ClickBtnPlay(event);
}

void HijaPrincipal::ClickBtnRepet(wxCommandEvent& event) {
    m_repetir_activa = !m_repetir_activa; //invierte el estado actual (true/false)

    if (m_repetir_activa) {
        this->SetStatusText("Repetición de canción: ACTIVADA");
        m_btnRepet->SetLabel(L"🔂"); //cambia el icono a repetir una sola cancion
    } else {
        this->SetStatusText("Repetición de canción: DESACTIVADA");
        m_btnRepet->SetLabel(L"🔁"); //vuelve al emoji de bucle normal
    }
}

void HijaPrincipal::ActualizarGrilla() {
    if (m_grilla == nullptr) return;

    m_grilla->BeginBatch();

    int filasActuales = m_grilla->GetNumberRows();
    if (filasActuales > 0) {    m_grilla->DeleteRows(0, filasActuales);    }

    if (m_grilla->GetNumberCols() < 4) {    m_grilla->AppendCols(4 - m_grilla->GetNumberCols());    }
    
    m_grilla->SetColLabelValue(0, "Nombre");
    m_grilla->SetColLabelValue(1, "Artista");
    m_grilla->SetColLabelValue(2, "Album");
    m_grilla->SetColLabelValue(3, "Duracion");

    int cantidadNueva = db->GetTamanio();
    if (cantidadNueva > 0) {    m_grilla->AppendRows(cantidadNueva);    }
    for (int i = 0; i < cantidadNueva; i++) {
        Cancion* cancionActual = db->GetCancion(i);
        if (cancionActual != nullptr) {
            m_grilla->SetCellValue(i, 0, wxString::FromUTF8(cancionActual->VerNombre()));
            m_grilla->SetCellValue(i, 1, wxString::FromUTF8(cancionActual->VerArtista()));
            m_grilla->SetCellValue(i, 2, wxString::FromUTF8(cancionActual->VerAlbum()));
            m_grilla->SetCellValue(i, 3, wxString::Format("%.2f min", cancionActual->VerDuracion()));
        }
    }
    m_grilla->ClearSelection();
    m_grilla->AutoSizeColumns();
    m_grilla->EndBatch();
    m_grilla->ForceRefresh(); 
}

void HijaPrincipal::ActualizarPlaylists() {
    db->ReadPlaylists(); // ManagerDB limpia y vuelve a cargar m_playlists desde SQLite
    m_listBox->Clear();  // Limpiamos visualmente el control de wxWidgets
    
    int totalPlaylists = db->GetTamanioPlaylists();
    for (int i = 0; i < totalPlaylists; i++) {
        Playlist* pl = db->GetPlaylistPorIndice(i); // Reemplaza por tu método real
        if (pl != nullptr) {
            wxString nombre = wxString::FromUTF8(pl->getNombre());
            int idReal = pl->getId(); // El ID autoincremental de la base de datos
            m_listBox->Append(nombre, (void*)(wxUIntPtr)idReal);
        }
    }
}

void HijaPrincipal:: ActualizarGrillaPlaylists() {
    int seleccion = m_listBox->GetSelection();
    if (seleccion == wxNOT_FOUND) return;

    wxUIntPtr idPlaylistReal = (wxUIntPtr)m_listBox->GetClientData(seleccion);
    db->ListarCancionesDePlaylist(idPlaylistReal);

    if (m_grillaPlaylists == nullptr) {
        wxMessageBox("Error: No se pudo encontrar el control de la grilla de playlists en la interfaz.", "Error de GUI", wxOK | wxICON_ERROR);
        return;
    }

    m_grillaPlaylists->BeginBatch();

    int filasActuales = m_grillaPlaylists->GetNumberRows();
    if (filasActuales > 0) {    m_grillaPlaylists->DeleteRows(0, filasActuales);    }

    int columnasActuales = m_grillaPlaylists->GetNumberCols();
    if (columnasActuales > 0) { m_grillaPlaylists->DeleteCols(0, columnasActuales);   }
    m_grillaPlaylists->AppendCols(4);
    
    m_grillaPlaylists->SetColLabelValue(0, "Nombre");
    m_grillaPlaylists->SetColLabelValue(1, "Artista");
    m_grillaPlaylists->SetColLabelValue(2, "Album");
    m_grillaPlaylists->SetColLabelValue(3, "Duracion");

    int cantidadCanciones = db->GetTamanioCancionesPlaylist();

    for (int i = 0; i < cantidadCanciones; i++) {
        Cancion* cancionActual = db->GetCancionPlaylist(i);
        if (cancionActual != nullptr) {
            m_grillaPlaylists->AppendRows(1);
            m_grillaPlaylists->SetCellValue(i, 0, wxString::FromUTF8(cancionActual->VerNombre()));
            m_grillaPlaylists->SetCellValue(i, 1, wxString::FromUTF8(cancionActual->VerArtista()));
            m_grillaPlaylists->SetCellValue(i, 2, wxString::FromUTF8(cancionActual->VerAlbum()));
            m_grillaPlaylists->SetCellValue(i, 3, wxString::Format("%.2f min", cancionActual->VerDuracion()));
        }
    }

    m_grillaPlaylists->ClearSelection();
    m_grillaPlaylists->AutoSizeColumns();
    m_grillaPlaylists->EndBatch();
    m_grillaPlaylists->ForceRefresh(); 
}

void HijaPrincipal::OnPlaylistSelected(wxCommandEvent& event) {
    int seleccion = m_listBox->GetSelection();
    if (seleccion == wxNOT_FOUND) return;

    wxString nombrePlaylist = m_listBox->GetString(seleccion);
    this->SetStatusText("Playlist seleccionada: " + nombrePlaylist);

    ActualizarGrillaPlaylists();
}

void HijaPrincipal::ClickBtnAgregarPlaylist(wxCommandEvent& event){
    VentanaPlaylistHija *win = new VentanaPlaylistHija(this, "Ventana de Agregar Playlist");
    int resultado = win->ShowModal();
    
    if(resultado == wxID_OK){
        wxString nombrePlaylist = win->GetNombrePlaylist();
        if(!nombrePlaylist.IsEmpty()){
            if(db->AddPlaylist(nombrePlaylist.ToStdString())){
                ActualizarPlaylists();
                wxMessageBox("Playlist agregada con exito.", "Confirmado", wxOK | wxICON_INFORMATION);
            } else {
                wxMessageBox("Error al agregar la playlist en la base de datos.", "Error", wxOK | wxICON_ERROR);
            }
        } else {
            wxMessageBox("El nombre de la playlist no puede estar vacio.", "Error", wxOK | wxICON_WARNING);
        }
    }
    win->Destroy();
}

void HijaPrincipal::ClickBtnActualizarPlaylist(wxCommandEvent& event){
    int selectedIndex = m_listBox->GetSelection();
    if(selectedIndex == wxNOT_FOUND){
        wxMessageBox("Por favor, selecciona una playlist para actualizar.", "Error", wxOK | wxICON_WARNING);
        return;
    }

    VentanaPlaylistHija *win = new VentanaPlaylistHija(this, "Ventana de Actualizar Playlist");

    int resultado = win->ShowModal();
    if(resultado == wxID_OK){
        wxString nombrePlaylist = win->GetNombrePlaylist();
        if(!nombrePlaylist.IsEmpty()){
            wxUIntPtr idPlaylistReal = (wxUIntPtr)m_listBox->GetClientData(selectedIndex);
            
            if(db->UpdatePlaylist(nombrePlaylist.ToStdString(), idPlaylistReal)){
                ActualizarPlaylists();
                wxMessageBox("Playlist actualizada con éxito.", "Confirmado", wxOK | wxICON_INFORMATION);
            } else {
                wxMessageBox("Error al actualizar la playlist en la base de datos.", "Error", wxOK | wxICON_ERROR);
            }
        } else {
            wxMessageBox("El nombre de la playlist no puede estar vacío.", "Error", wxOK | wxICON_WARNING);
        }
    }
    win->Destroy();
}

void HijaPrincipal::ClickBtnEliminarPlaylist(wxCommandEvent& event){
    int f = m_listBox->GetSelection();

    if (f == wxNOT_FOUND) {
        wxMessageBox("Por favor, selecciona una playlist valida de la lista.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    wxUIntPtr idPlaylistReal = (wxUIntPtr)m_listBox->GetClientData(f);
    
    int respuesta = wxMessageBox("¿Estas seguro de que deseas eliminar esta playlist?", "Confirmar eliminacion", wxYES_NO | wxICON_QUESTION);
                                
    if (respuesta == wxYES) {
        m_listBox->SetSelection(wxNOT_FOUND);

        if (m_grillaPlaylists != nullptr) {
            m_grillaPlaylists->BeginBatch();
            int filasActuales = m_grillaPlaylists->GetNumberRows();
            if (filasActuales > 0) {    m_grillaPlaylists->DeleteRows(0, filasActuales);   }
            m_grillaPlaylists->EndBatch();
            m_grillaPlaylists->ForceRefresh();
        }

        if (db->DeletePlaylist(idPlaylistReal)) {
            ActualizarPlaylists(); 
            wxMessageBox("Playlist eliminada correctamente.", "Exito", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("No se pudo eliminar de la base de datos.", "Error", wxOK | wxICON_ERROR);
        }
    }
}

void HijaPrincipal:: AgregarCancionA_Playlist( wxCommandEvent& event ){
    int f = m_grilla->GetGridCursorRow();
    if (f < 0 || f >= (int)db->GetTamanio()) {
        wxMessageBox("Por favor, selecciona una cancion valida de la lista.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    Cancion* seleccionada = db->GetCancion(f);
    if (seleccionada == nullptr) return;

    int selectedIndex = m_listBox->GetSelection();
    if (selectedIndex == wxNOT_FOUND) {
        wxMessageBox("Por favor, selecciona una playlist para agregar la cancion.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    wxUIntPtr idPlaylistReal = (wxUIntPtr)m_listBox->GetClientData(selectedIndex);
    if (db->AddCancionPlaylist(seleccionada->VerId(), idPlaylistReal)) {
        wxMessageBox("Cancion agregada a la playlist con exito.", "Confirmado", wxOK | wxICON_INFORMATION);
        ActualizarGrillaPlaylists();
    } else {
        wxMessageBox("Error al agregar la cancion a la playlist en la base de datos.", "Error", wxOK | wxICON_ERROR);
    }
}

void HijaPrincipal:: EliminarCancionDePlaylist( wxCommandEvent& event ){
    int f = m_grillaPlaylists->GetGridCursorRow();
    if (f < 0 || f >= (int)db->GetTamanioCancionesPlaylist()) return;
    Cancion* seleccionada = db->GetCancionPlaylist(f); // Accede al vector correcto de la playlist
    if (seleccionada == nullptr) return;

    int selectedIndex = m_listBox->GetSelection();
    if (selectedIndex == wxNOT_FOUND) {
        wxMessageBox("Por favor, selecciona una playlist para eliminar la cancion.", "Error de seleccion", wxOK | wxICON_WARNING);
        return;
    }

    wxUIntPtr idPlaylistReal = (wxUIntPtr)m_listBox->GetClientData(selectedIndex);
    if (db->DeleteCancionPlaylist(seleccionada->VerId(), idPlaylistReal)) {
        wxMessageBox("Cancion eliminada de la playlist con exito.", "Confirmado", wxOK | wxICON_INFORMATION);
        ActualizarGrillaPlaylists();
    } else {
        wxMessageBox("Error al eliminar la cancion de la playlist en la base de datos.", "Error", wxOK | wxICON_ERROR);
    }
}