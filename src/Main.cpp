#include <wx/wx.h>
#include <wx/init.h>
#include <wx/intl.h>
#include "MainFrame.h"

class StreamCipherApp : public wxApp {
private:
    wxLocale m_locale;

public:
    virtual bool OnInit() {
        MainFrame* frame = new MainFrame();
        frame->Show(true);
        return true;
    }

    virtual int OnExit() {
        return wxApp::OnExit();
    }
};

wxIMPLEMENT_APP(StreamCipherApp);