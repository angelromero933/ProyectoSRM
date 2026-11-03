#ifndef MYAPP_H
#define MYAPP_H
#include <wx/wx.h>
#include "HijaPrincipal.h"
#include "ManagerDB.h"

class MyApp : public wxApp{
public:
    virtual bool OnInit() override{
        ManagerDB *database = new ManagerDB("../assets/SRM.db");
        HijaPrincipal* frame = new HijaPrincipal(nullptr, *database);
        frame->Show(true);
        
        // Establecer la ventana principal
        SetTopWindow(frame);
        
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);
#endif // MYAPP_H