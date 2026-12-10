#include <wx/wxprec.h>
#include "GUIMyFrame1.h"

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
    virtual int OnExit() { return 0; }
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
    wxInitAllImageHandlers();
#ifdef __WXMSW__
    SetProcessDPIAware();
#endif
    wxFrame* mainFrame = new GUIMyFrame1(NULL);
    mainFrame->Show(true);
    SetTopWindow(mainFrame);
    return true;
}