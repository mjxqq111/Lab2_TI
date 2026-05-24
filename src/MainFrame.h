#pragma once

#include <wx/wx.h>
#include <wx/textctrl.h>
#include <wx/button.h>
#include <wx/stattext.h>
#include <wx/filepicker.h>
#include <string>

class MainFrame : public wxFrame {
private:
    wxTextCtrl* initialStateCtrl;
    wxStaticText* bitCountText;
    wxTextCtrl* inputFileCtrl;
    wxButton* openButton;
    wxTextCtrl* keyStreamDisplay;
    wxTextCtrl* sourceBinaryDisplay;
    wxTextCtrl* encryptedBinaryDisplay;
    wxButton* encryptButton;
    wxButton* decryptButton;
    wxButton* saveButton;
    wxStaticText* statusText;

    std::string lastKey;
    std::string lastSourceBinary;
    std::string lastEncryptedBinary;
    bool hasData;
    std::vector<unsigned char> lastResultData;
    std::string lastResultBinary;

    void OnEncrypt(wxCommandEvent& event);
    void OnDecrypt(wxCommandEvent& event);
    void OnSave(wxCommandEvent& event);
    void OnOpenFile(wxCommandEvent& event);
    void OnInitialStateUpdate(wxCommandEvent& event);
    void OnSizeChanged(wxSizeEvent& event);
    void UpdateTextFields();
    void SaveResultToFile(const std::string& filename, const std::vector<unsigned char>& data);
    wxString FormatBinaryString(const std::string& binaryData, wxTextCtrl* displayControl);
    int CalculateCharsPerLine(wxTextCtrl* control);

public:
    MainFrame();
};