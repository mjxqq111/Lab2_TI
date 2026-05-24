#include "MainFrame.h"
#include "LFSRGenerator.h"
#include "StreamCipher.h"
#include <wx/msgdlg.h>
#include <wx/filedlg.h>
#include <sstream>

#define STR(x) wxString::FromUTF8(x)

// Конструктор MainFrame. GUI и события
MainFrame::MainFrame()
    : wxFrame(nullptr, wxID_ANY, STR("LFSR"),
        wxDefaultPosition, wxSize(1000, 680)),
    hasData(false) {

    SetSizeHints(800, 600, 1400, 680);

    wxPanel* panel = new wxPanel(this);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxFlexGridSizer* gridSizer = new wxFlexGridSizer(2, 5, 5);
    gridSizer->AddGrowableCol(1, 1);

    // Строка 1: Начальное состояние
    wxStaticText* initStateLabel = new wxStaticText(panel, wxID_ANY,
        STR("Начальное состояние регистра:"));
    gridSizer->Add(initStateLabel, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);

    // Поле ввода и счётчик бит
    wxBoxSizer* initStateSizer = new wxBoxSizer(wxHORIZONTAL);

    initialStateCtrl = new wxTextCtrl(panel, wxID_ANY, wxT(""),
        wxDefaultPosition, wxSize(300, -1));
    initialStateCtrl->SetMaxLength(34);
    initStateSizer->Add(initialStateCtrl, 1, wxRIGHT, 5);

    bitCountText = new wxStaticText(panel, wxID_ANY, STR("0 / 34 бит"));
    bitCountText->SetOwnForegroundColour(wxColour(120, 0, 0));  // Красный цвет
    initStateSizer->Add(bitCountText, 0, wxALIGN_CENTER_VERTICAL);

    gridSizer->Add(initStateSizer, 1, wxEXPAND | wxRIGHT, 5);
    initialStateCtrl->Bind(wxEVT_TEXT, &MainFrame::OnInitialStateUpdate, this);

    // Строка 2: Входной файл
    wxStaticText* inputLabel = new wxStaticText(panel, wxID_ANY, STR("Входной файл:"));
    gridSizer->Add(inputLabel, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, 5);

    wxBoxSizer* fileSizer = new wxBoxSizer(wxHORIZONTAL);
    inputFileCtrl = new wxTextCtrl(panel, wxID_ANY, wxT(""),
        wxDefaultPosition, wxSize(200, -1), wxTE_READONLY);
    fileSizer->Add(inputFileCtrl, 1, wxRIGHT, 5);

    openButton = new wxButton(panel, wxID_ANY, STR("Открыть"), wxDefaultPosition, wxSize(70, -1));
    fileSizer->Add(openButton, 0);

    gridSizer->Add(fileSizer, 1, wxEXPAND | wxRIGHT, 5);

    mainSizer->Add(gridSizer, 0, wxALL | wxEXPAND, 5);

    // Кнопки шифрования/дешифрования и сохранения в файл
    wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    encryptButton = new wxButton(panel, wxID_ANY, STR("Зашифровать"), wxDefaultPosition, wxSize(120, 35));
    decryptButton = new wxButton(panel, wxID_ANY, STR("Расшифровать"), wxDefaultPosition, wxSize(120, 35));
    saveButton = new wxButton(panel, wxID_ANY, STR("Сохранить в файл"), wxDefaultPosition, wxSize(120, 35));
    saveButton->Enable(false);
    buttonSizer->Add(encryptButton, 0, wxALL, 5);
    buttonSizer->Add(decryptButton, 0, wxALL, 5);
    buttonSizer->Add(saveButton, 0, wxALL, 5);
    mainSizer->Add(buttonSizer, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 10);

    // Три колонки
    wxBoxSizer* columnsSizer = new wxBoxSizer(wxHORIZONTAL);

    // Колонка 1
    wxBoxSizer* column1 = new wxBoxSizer(wxVERTICAL);
    wxStaticText* keyLabel = new wxStaticText(panel, wxID_ANY, STR("Сгенерированный ключ:"));
    column1->Add(keyLabel, 0, wxLEFT | wxRIGHT | wxTOP, 3);
    keyStreamDisplay = new wxTextCtrl(panel, wxID_ANY, wxT(""),
        wxDefaultPosition, wxSize(-1, 350), wxTE_MULTILINE | wxTE_READONLY);
    wxFont monoFont(9, wxFONTFAMILY_TELETYPE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
    keyStreamDisplay->SetFont(monoFont);
    column1->Add(keyStreamDisplay, 1, wxALL | wxEXPAND, 3);
    columnsSizer->Add(column1, 1, wxALL | wxEXPAND, 3);

    // Колонка 2
    wxBoxSizer* column2 = new wxBoxSizer(wxVERTICAL);
    wxStaticText* sourceLabel = new wxStaticText(panel, wxID_ANY, STR("Исходный файл (двоичный вид):"));
    column2->Add(sourceLabel, 0, wxLEFT | wxRIGHT | wxTOP, 3);
    sourceBinaryDisplay = new wxTextCtrl(panel, wxID_ANY, wxT(""),
        wxDefaultPosition, wxSize(-1, 350), wxTE_MULTILINE | wxTE_READONLY);
    sourceBinaryDisplay->SetFont(monoFont);
    column2->Add(sourceBinaryDisplay, 1, wxALL | wxEXPAND, 3);
    columnsSizer->Add(column2, 1, wxALL | wxEXPAND, 3);

    // Колонка 3
    wxBoxSizer* column3 = new wxBoxSizer(wxVERTICAL);
    wxStaticText* encryptedLabel = new wxStaticText(panel, wxID_ANY, STR("Результат (двоичный вид):"));
    column3->Add(encryptedLabel, 0, wxLEFT | wxRIGHT | wxTOP, 3);
    encryptedBinaryDisplay = new wxTextCtrl(panel, wxID_ANY, wxT(""),
        wxDefaultPosition, wxSize(-1, 350), wxTE_MULTILINE | wxTE_READONLY);
    encryptedBinaryDisplay->SetFont(monoFont);
    column3->Add(encryptedBinaryDisplay, 1, wxALL | wxEXPAND, 3);
    columnsSizer->Add(column3, 1, wxALL | wxEXPAND, 3);

    mainSizer->Add(columnsSizer, 1, wxALL | wxEXPAND, 3);

    statusText = new wxStaticText(panel, wxID_ANY, STR("Готов"));
    mainSizer->Add(statusText, 0, wxALL, 3);

    panel->SetSizer(mainSizer);

    encryptButton->Bind(wxEVT_BUTTON, &MainFrame::OnEncrypt, this);
    decryptButton->Bind(wxEVT_BUTTON, &MainFrame::OnDecrypt, this);
    saveButton->Bind(wxEVT_BUTTON, &MainFrame::OnSave, this);
    openButton->Bind(wxEVT_BUTTON, &MainFrame::OnOpenFile, this);
    this->Bind(wxEVT_SIZE, &MainFrame::OnSizeChanged, this);

    encryptButton->Enable(false);
    decryptButton->Enable(false);
}

// При обновлении строки ввода начального состояния
void MainFrame::OnInitialStateUpdate(wxCommandEvent& event) {
    // Отбрасываем лишние символы
    wxString text = initialStateCtrl->GetValue();
    wxString validated;

    for (size_t i = 0; i < text.Length(); i++) {
        if (text[i] == '0' || text[i] == '1') {
            validated += text[i];
        }
    }

    if (validated != text) {
        initialStateCtrl->SetValue(validated);
    }

    // Обновляем счётчик бит
    int bitCount = validated.Length();
    bitCountText->SetLabel(wxString::Format(STR("%d / 34 бит"), bitCount));

    // Если введено ровно 34 бита, делаем текст зелёным, иначе красным
    if (bitCount == 34) {
        bitCountText->SetOwnForegroundColour(wxColour(0, 120, 0));
    }
    else {
        bitCountText->SetOwnForegroundColour(wxColour(120, 0, 0));
    }

    bitCountText->Update();
    bitCountText->Refresh();

    encryptButton->Enable(validated.Length() == 34);
    decryptButton->Enable(validated.Length() == 34);
}

// При нажатии на кнопку "Открыть"
void MainFrame::OnOpenFile(wxCommandEvent& event) {
    wxFileDialog openDialog(this, STR("Выберите входной файл"), wxEmptyString, wxEmptyString,
        STR("Все файлы (*.*)|*.*"), wxFD_OPEN | wxFD_FILE_MUST_EXIST);

    if (openDialog.ShowModal() == wxID_CANCEL) {
        return;
    }

    wxString filePath = openDialog.GetPath();
    inputFileCtrl->SetValue(filePath);
}

// Расчёт количества символов на одну строку (для отображения двоичного представления)
int MainFrame::CalculateCharsPerLine(wxTextCtrl* control) {
    int width = control->GetSize().GetWidth();
    int availableWidth = width - 28;

    int charWidth = 7;
    int charsPerLine = availableWidth / charWidth;

    return charsPerLine;
}

// Форматирование строки для битового представления (первые и последние биты)
wxString MainFrame::FormatBinaryString(const std::string& binaryData, wxTextCtrl* displayControl) {
    if (binaryData.empty()) {
        return wxT("");
    }

    int charsPerLine = CalculateCharsPerLine(displayControl);
    if (charsPerLine <= 0) charsPerLine = 80;

    size_t totalLines = (binaryData.length() + charsPerLine - 1) / charsPerLine;

    if (totalLines <= 12) {
        std::ostringstream formatted;
        for (size_t i = 0; i < binaryData.length(); i += charsPerLine) {
            formatted << binaryData.substr(i, std::min((size_t)charsPerLine, binaryData.length() - i)) << "\n";
        }
        return wxString::FromUTF8(formatted.str());
    }

    std::ostringstream formatted;

    for (int line = 0; line < 6; line++) {
        size_t startPos = line * charsPerLine;
        if (startPos < binaryData.length()) {
            formatted << binaryData.substr(startPos, charsPerLine) << "\n";
        }
    }

    formatted << "...\n";

    size_t lastStartPos = binaryData.length() - (6 * charsPerLine);
    for (int line = 0; line < 6; line++) {
        size_t startPos = lastStartPos + (line * charsPerLine);
        if (startPos < binaryData.length()) {
            size_t length = std::min((size_t)charsPerLine, binaryData.length() - startPos);
            formatted << binaryData.substr(startPos, length) << "\n";
        }
    }

    return wxString::FromUTF8(formatted.str());
}

// Сохранение результатов в файл
void MainFrame::SaveResultToFile(const std::string& filename, const std::vector<unsigned char>& data) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot write to file: " + filename);
    }
    file.write(reinterpret_cast<const char*>(data.data()), data.size());
    file.close();
}

// Обновление текстовых полей с битовыми представлениями
void MainFrame::UpdateTextFields() {
    if (!hasData) return;

    if (!lastKey.empty()) {
        keyStreamDisplay->SetValue(FormatBinaryString(lastKey, keyStreamDisplay));
    }
    if (!lastSourceBinary.empty()) {
        sourceBinaryDisplay->SetValue(FormatBinaryString(lastSourceBinary, sourceBinaryDisplay));
    }
    if (!lastEncryptedBinary.empty()) {
        encryptedBinaryDisplay->SetValue(FormatBinaryString(lastEncryptedBinary, encryptedBinaryDisplay));
    }
}

// При изменении размеров окна
void MainFrame::OnSizeChanged(wxSizeEvent& event) {
    event.Skip();
    UpdateTextFields();
}

// При нажатии на кнопку "Зашифровать"
void MainFrame::OnEncrypt(wxCommandEvent& event) {
    try {
        wxString inputFile = inputFileCtrl->GetValue();
        wxString initialState = initialStateCtrl->GetValue();

        if (inputFile.IsEmpty()) {
            wxMessageBox(STR("Пожалуйста, выберите входной файл"), STR("Ошибка"), wxOK | wxICON_ERROR);
            return;
        }

        if (initialState.Length() != 34) {
            wxMessageBox(STR("Начальное состояние должно содержать ровно 34 бита"), STR("Ошибка"), wxOK | wxICON_ERROR);
            return;
        }

        statusText->SetLabel(STR("Чтение файла..."));

        StreamCipher cipher;
        std::vector<unsigned char> plaintext = cipher.readFile(inputFile.ToStdString());

        lastSourceBinary = cipher.bytesToBinaryString(plaintext);

        statusText->SetLabel(STR("Генерация ключа..."));
        LFSRGenerator lfsr(initialState.ToStdString());

        size_t dataBits = plaintext.size() * 8;
        lastKey = lfsr.generateKey(dataBits);

        statusText->SetLabel(STR("Шифрование..."));
        std::vector<unsigned char> ciphertext = cipher.encrypt(plaintext, lastKey);

        lastResultData = ciphertext;
        lastResultBinary = cipher.bytesToBinaryString(ciphertext);
        lastEncryptedBinary = lastResultBinary;

        saveButton->Enable(true);

        statusText->SetLabel(STR("Файл успешно зашифрован"));

        hasData = true;
        UpdateTextFields();

    }
    catch (const std::exception& e) {
        wxString errorMsg = wxString::Format(STR("Ошибка: %s"), e.what());
        wxMessageBox(errorMsg, STR("Ошибка"), wxOK | wxICON_ERROR);
        statusText->SetLabel(STR("Ошибка при шифровании"));
    }
}

// При нажатии на кнопку "Расшифровать"
void MainFrame::OnDecrypt(wxCommandEvent& event) {
    try {
        wxString inputFile = inputFileCtrl->GetValue();
        wxString initialState = initialStateCtrl->GetValue();

        if (inputFile.IsEmpty()) {
            wxMessageBox(STR("Пожалуйста, выберите входной файл"), STR("Ошибка"), wxOK | wxICON_ERROR);
            return;
        }

        if (initialState.Length() != 34) {
            wxMessageBox(STR("Начальное состояние должно содержать ровно 34 бита"), STR("Ошибка"), wxOK | wxICON_ERROR);
            return;
        }

        statusText->SetLabel(STR("Чтение файла..."));

        StreamCipher cipher;
        std::vector<unsigned char> ciphertext = cipher.readFile(inputFile.ToStdString());

        lastSourceBinary = cipher.bytesToBinaryString(ciphertext);

        statusText->SetLabel(STR("Генерация ключа..."));
        LFSRGenerator lfsr(initialState.ToStdString());

        size_t dataBits = ciphertext.size() * 8;
        lastKey = lfsr.generateKey(dataBits);

        statusText->SetLabel(STR("Расшифрование..."));
        std::vector<unsigned char> plaintext = cipher.decrypt(ciphertext, lastKey);

        lastResultData = plaintext;
        lastResultBinary = cipher.bytesToBinaryString(plaintext);
        lastEncryptedBinary = lastResultBinary;

        saveButton->Enable(true);

        statusText->SetLabel(STR("Файл успешно расшифрован"));

        hasData = true;
        UpdateTextFields();

    }
    catch (const std::exception& e) {
        wxString errorMsg = wxString::Format(STR("Ошибка: %s"), e.what());
        wxMessageBox(errorMsg, STR("Ошибка"), wxOK | wxICON_ERROR);
        statusText->SetLabel(STR("Ошибка при расшифровании"));
    }
}

// При нажатии на кнопку "Сохранить в файл"
void MainFrame::OnSave(wxCommandEvent& event) {
    try {
        if (!hasData || lastResultData.empty()) {
            wxMessageBox(STR("Нет данных для сохранения. Сначала выполните шифрование или расшифрование."), STR("Ошибка"), wxOK | wxICON_ERROR);
            return;
        }

        wxFileDialog saveDialog(this, STR("Сохранить файл"), wxEmptyString, wxEmptyString,
            STR("Все файлы (*.*)|*.*"), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

        if (saveDialog.ShowModal() == wxID_CANCEL) {
            return;
        }

        wxString outputFile = saveDialog.GetPath();

        statusText->SetLabel(STR("Сохранение файла..."));

        SaveResultToFile(outputFile.ToStdString(), lastResultData);

        statusText->SetLabel(STR("Файл успешно сохранен"));
        wxMessageBox(STR("Файл успешно сохранен!"), STR("Успех"), wxOK);

    }
    catch (const std::exception& e) {
        wxString errorMsg = wxString::Format(STR("Ошибка при сохранении: %s"), e.what());
        wxMessageBox(errorMsg, STR("Ошибка"), wxOK | wxICON_ERROR);
        statusText->SetLabel(STR("Ошибка при сохранении"));
    }
}