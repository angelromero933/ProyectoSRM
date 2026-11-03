#include "../GUI/Base.h"
#include "ManagerDB.h"
#include <wx/wx.h>
#include <wx/string.h>
class VentanaAgregar;
class VentanaPlaylist;

class HijaPrincipal : public MyFrame1 {
public:
    HijaPrincipal(wxWindow* parent, ManagerDB& database);
    virtual ~HijaPrincipal();
protected:
    // Eventos del CRUD (Botones heredados de MyFrame1)
    virtual void BtnAgregarCancion(wxCommandEvent& event) override;
    virtual void BtnActualizarCancion(wxCommandEvent& event) override;
    virtual void BtnEliminarCancion(wxCommandEvent& event) override;

    // Eventos de Control de Música (Botones heredados de MyFrame1)
    virtual void ClickBtnPrev(wxCommandEvent& event) override;
    virtual void ClickBtnPlay(wxCommandEvent& event) override;
    virtual void ClickBtnPause(wxCommandEvent& event) override;
    virtual void ClickBtnStop(wxCommandEvent& event) override;
    virtual void ClickBtnNext(wxCommandEvent& event) override;
    virtual void ClickBtnRepet(wxCommandEvent& event) override;


    // Eventos de Playlist (Botones heredados de MyFrame1)
    virtual void ClickBtnAgregarPlaylist(wxCommandEvent& event) override;
    virtual void ClickBtnActualizarPlaylist(wxCommandEvent& event) override;
    virtual void ClickBtnEliminarPlaylist(wxCommandEvent& event) override;
    virtual void AgregarCancionA_Playlist( wxCommandEvent& event ) override;
    virtual void EliminarCancionDePlaylist( wxCommandEvent& event ) override;

    void OnPlaylistSelected( wxCommandEvent& event );
    void OnMediaLoaded(wxMediaEvent& event);
    void OnMediaFinished(wxMediaEvent& event);

    void OnTimerTick(wxTimerEvent& event);
    void OnSliderScroll(wxScrollEvent& event);
private:
    ManagerDB* db;
    wxMediaCtrl* m_media;
    int indice_cancion_actual = -1;
    bool m_repetir_activa = false; //controla la repetición de canciones

    wxTimer* m_timerActualizador;
    bool m_usuarioArrastrandoSlider = false;//para que no funcione con el scroll del slider del mouse, era un caos sino

    // Funciones auxiliares para el calculo del tiempo
    wxString FormatearTiempo(long milisegundos);
    void ActualizarInterfazTiempo();

    void ActualizarGrilla();
    void ActualizarGrillaPlaylists();
    void ActualizarPlaylists();
};

class VentanaAgregarHija : public VentanaAgregar {
private:
    wxString m_nombreCancion;
    wxString m_nombreArtista;
    wxString m_nombreAlbum;
    double m_duracion;
    int m_lanzamiento;
    wxString m_nombreURL;
public:
    VentanaAgregarHija(wxWindow* parent, const wxString& title = "Agregar Cancion");
    virtual ~VentanaAgregarHija();
    wxString GetNombreCancion() const { return m_textCtrlNombre->GetValue(); }
    wxString GetNombreArtista() const { return m_textCtrlArtista->GetValue(); }
    wxString GetNombreAlbum() const { return m_textCtrlAlbum->GetValue(); }
    double GetDuracion() const { 
        double duracion;
        m_textCtrlDuracion->GetValue().ToDouble(&duracion);
        return duracion;
    }
    int GetLanzamiento() const { 
        long lanzamiento;
        m_textCtrlAnio->GetValue().ToLong(&lanzamiento);
        return (int)lanzamiento;
    }
    wxString GetNombreURL() const { return m_textCtrlURL->GetValue(); }

    void setNombre(const wxString& nombre) { m_textCtrlNombre->SetValue(nombre); }
    void setArtista(const wxString& artista) { m_textCtrlArtista->SetValue(artista); }
    void setAlbum(const wxString& album) { m_textCtrlAlbum->SetValue(album); }
    void setDuracion(const double duracion) { m_textCtrlDuracion->SetValue(wxString::Format("%.2f", duracion)); }
    void setLanzamiento(const int lanzamiento) { m_textCtrlAnio->SetValue(wxString::Format("%d", lanzamiento)); }
    void setURL(const wxString& url) { m_textCtrlURL->SetValue(url); }
protected:
    // Eventos de los botones Aceptar y Cancelar
    virtual void ClickBtnAceptar(wxCommandEvent& event) override;
    virtual void ClickBtnCancelar(wxCommandEvent& event) override;
};

class VentanaPlaylistHija : public VentanaPlaylist{
public:
    VentanaPlaylistHija(wxWindow *parent, const wxString &title = "Agregar Playlist");
    virtual ~VentanaPlaylistHija(){}
    wxString GetNombrePlaylist() const { return m_InputPlaylist->GetValue(); }

protected:
    virtual void ClickBtnAceptar(wxCommandEvent &event) override;
    virtual void ClickBtnCancelar(wxCommandEvent &event) override;
};