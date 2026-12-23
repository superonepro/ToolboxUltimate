#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0601
#include <winsock2.h>
#include <windows.h>
#include <commdlg.h>
#include <powrprof.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <commctrl.h>
#include <bcrypt.h>
#include <gdiplus.h>
#include <iphlpapi.h>
#include <objbase.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace Gdiplus;

namespace {
constexpr int ID_SEARCH = 1001;
constexpr int ID_LIST = 1002;
constexpr int ID_TITLE = 1003;
constexpr int ID_DESC = 1004;
constexpr int ID_SHORTCUT_LABEL = 1005;
constexpr int ID_SHORTCUT_EDIT = 1006;
constexpr int ID_SHORTCUT_APPLY = 1007;
constexpr int ID_ENABLED = 1008;
constexpr int ID_OPTION_LABEL = 1009;
constexpr int ID_OPTION_EDIT = 1010;
constexpr int ID_RUN = 1011;
constexpr int ID_OUTPUT = 1012;
constexpr int ID_STATUS = 1013;
constexpr int ID_SETTINGS_BTN = 1014;
constexpr int ID_TOOLS_BTN = 1015;
constexpr int ID_LANG_EN = 1101;
constexpr int ID_LANG_IT = 1102;
constexpr int ID_AUTOSTART = 1103;
constexpr int ID_START_MIN = 1104;
constexpr int ID_CLOSE_TRAY = 1105;
constexpr int ID_NOTIFICATIONS = 1106;
constexpr int ID_SETTINGS_LIST = 1107;
constexpr int ID_SETTINGS_SHORTCUT = 1108;
constexpr int ID_SETTINGS_APPLY = 1109;
constexpr int ID_SETTINGS_RESET = 1110;
constexpr int ID_SETTINGS_TITLE = 1111;
constexpr int WM_TRAYICON = WM_APP + 1;
constexpr int ID_TRAY_OPEN = 5001;
constexpr int ID_TRAY_SETTINGS = 5002;
constexpr int ID_TRAY_EXIT = 5003;
constexpr int HOTKEY_BASE = 2000;

struct Tool {
    const wchar_t* nameEn;
    const wchar_t* nameIt;
    const wchar_t* descEn;
    const wchar_t* descIt;
    const wchar_t* catEn;
    const wchar_t* catIt;
    const wchar_t* optionEn;
    const wchar_t* optionIt;
    const wchar_t* defaultOption;
    const wchar_t* icon;
};

const std::vector<Tool> kTools = {
    {L"Color Picker", L"Selettore colore", L"Click anywhere to copy the pixel color as HEX and RGB.", L"Clicca ovunque per copiare il colore del pixel in HEX e RGB.", L"Capture", L"Cattura", L"", L"", L"", L"◐"},
    {L"Region Screenshot", L"Screenshot area", L"Drag to capture an area, save it as PNG and copy it.", L"Trascina per catturare un'area, salvarla in PNG e copiarla.", L"Capture", L"Cattura", L"", L"", L"", L"▣"},
    {L"Full Screenshot", L"Screenshot intero", L"Capture all monitors, save as PNG and copy.", L"Cattura tutti i monitor, salva in PNG e copia.", L"Capture", L"Cattura", L"", L"", L"", L"▦"},
    {L"Screen Ruler", L"Righello schermo", L"Show a pixel ruler at the top of the screen.", L"Mostra un righello in pixel in alto sullo schermo.", L"Capture", L"Cattura", L"", L"", L"", L"↔"},
    {L"Magnifier 2×", L"Lente 2×", L"Toggle Windows full-screen magnification.", L"Attiva o disattiva l'ingrandimento Windows a schermo intero.", L"Capture", L"Cattura", L"", L"", L"", L"⌕"},
    {L"Crosshair Overlay", L"Mirino overlay", L"Toggle a click-through center crosshair.", L"Attiva o disattiva un mirino centrale trasparente ai clic.", L"Capture", L"Cattura", L"", L"", L"", L"⊕"},
    {L"Clipboard History", L"Cronologia appunti", L"Show the last copied texts collected in background.", L"Mostra gli ultimi testi copiati raccolti in background.", L"Clipboard", L"Appunti", L"", L"", L"", L"▤"},
    {L"Strip Clipboard Formatting", L"Pulisci formattazione appunti", L"Keep only plain text in the clipboard.", L"Lascia solo testo semplice negli appunti.", L"Clipboard", L"Appunti", L"", L"", L"", L"T"},
    {L"Clipboard UPPERCASE", L"Appunti MAIUSCOLO", L"Convert copied text to uppercase.", L"Converti il testo copiato in maiuscolo.", L"Clipboard", L"Appunti", L"", L"", L"", L"AA"},
    {L"Clipboard lowercase", L"Appunti minuscolo", L"Convert copied text to lowercase.", L"Converti il testo copiato in minuscolo.", L"Clipboard", L"Appunti", L"", L"", L"", L"aa"},
    {L"Clipboard Title Case", L"Appunti Titolo", L"Capitalize Every Word In The Clipboard.", L"Rendi Maiuscola Ogni Parola Negli Appunti.", L"Clipboard", L"Appunti", L"", L"", L"", L"Aa"},
    {L"Clipboard Word Count", L"Conta parole appunti", L"Count words and characters in copied text.", L"Conta parole e caratteri nel testo copiato.", L"Clipboard", L"Appunti", L"", L"", L"", L"#"},
    {L"Quick Note", L"Nota rapida", L"Append a timestamped note. Empty option uses clipboard.", L"Aggiungi una nota con data. Se vuoto usa gli appunti.", L"Productivity", L"Produttività", L"Note", L"Nota", L"", L"✎"},
    {L"To-Do Capture", L"Attività rapida", L"Append a task. Empty option uses clipboard.", L"Aggiungi un'attività. Se vuoto usa gli appunti.", L"Productivity", L"Produttività", L"Task", L"Attività", L"", L"✓"},
    {L"Pomodoro", L"Pomodoro", L"Start or stop a 25-minute focus timer.", L"Avvia o ferma un timer di concentrazione da 25 minuti.", L"Productivity", L"Produttività", L"Minutes", L"Minuti", L"25", L"◷"},
    {L"Timer", L"Timer", L"Start a background countdown with notification.", L"Avvia un conto alla rovescia in background con notifica.", L"Productivity", L"Produttività", L"Minutes", L"Minuti", L"5", L"◔"},
    {L"Stopwatch", L"Cronometro", L"Start, stop and read elapsed time.", L"Avvia, ferma e leggi il tempo trascorso.", L"Productivity", L"Produttività", L"", L"", L"", L"◴"},
    {L"Break Reminder", L"Promemoria pausa", L"Toggle a recurring break reminder.", L"Attiva o disattiva un promemoria pausa ricorrente.", L"Productivity", L"Produttività", L"Every minutes", L"Ogni minuti", L"20", L"☕"},
    {L"Keep Awake", L"PC sempre sveglio", L"Prevent sleep and display turn-off while active.", L"Impedisci sospensione e spegnimento schermo mentre è attivo.", L"System", L"Sistema", L"", L"", L"", L"☀"},
    {L"Mouse Jiggler", L"Muovi mouse", L"Move the mouse slightly every few seconds.", L"Muove leggermente il mouse ogni pochi secondi.", L"System", L"Sistema", L"Seconds", L"Secondi", L"30", L"↝"},
    {L"Auto Clicker", L"Auto clicker", L"Toggle automatic clicks at the cursor. Run again to stop.", L"Attiva clic automatici sul cursore. Riesegui per fermare.", L"System", L"Sistema", L"Interval ms", L"Intervallo ms", L"500", L"◎"},
    {L"Always on Top", L"Sempre in primo piano", L"Toggle always-on-top for the last used window.", L"Attiva o disattiva sempre in primo piano per l'ultima finestra.", L"Windows", L"Finestre", L"", L"", L"", L"⬆"},
    {L"Window Opacity", L"Trasparenza finestra", L"Set opacity for the last used window.", L"Imposta la trasparenza dell'ultima finestra usata.", L"Windows", L"Finestre", L"Opacity %", L"Opacità %", L"85", L"◒"},
    {L"Media Play / Pause", L"Media Play / Pausa", L"Control the current media player.", L"Controlla il lettore multimediale corrente.", L"Media", L"Media", L"", L"", L"", L"▶"},
    {L"Next Track", L"Traccia successiva", L"Skip to the next media track.", L"Passa alla traccia multimediale successiva.", L"Media", L"Media", L"", L"", L"", L"⏭"},
    {L"Volume Up", L"Volume su", L"Raise system volume.", L"Alza il volume di sistema.", L"Media", L"Media", L"", L"", L"", L"🔊"},
    {L"Volume Down", L"Volume giù", L"Lower system volume.", L"Abbassa il volume di sistema.", L"Media", L"Media", L"", L"", L"", L"🔉"},
    {L"Mute", L"Muto", L"Toggle system mute.", L"Attiva o disattiva il muto di sistema.", L"Media", L"Media", L"", L"", L"", L"🔇"},
    {L"Turn Display Off", L"Spegni schermo", L"Turn off monitors immediately.", L"Spegni subito i monitor.", L"System", L"Sistema", L"", L"", L"", L"◼"},
    {L"Lock PC", L"Blocca PC", L"Lock Windows immediately.", L"Blocca subito Windows.", L"System", L"Sistema", L"", L"", L"", L"🔒"},
    {L"Sleep Timer", L"Timer sospensione", L"Put the PC to sleep after the chosen minutes. Run again to cancel.", L"Sospendi il PC dopo i minuti scelti. Riesegui per annullare.", L"System", L"Sistema", L"Minutes", L"Minuti", L"30", L"☾"},
    {L"Shutdown Timer", L"Timer spegnimento", L"Shut down after the chosen minutes. Run again to cancel.", L"Spegni dopo i minuti scelti. Riesegui per annullare.", L"System", L"Sistema", L"Minutes", L"Minuti", L"60", L"⏻"},
    {L"Empty Recycle Bin", L"Svuota cestino", L"Empty the Windows Recycle Bin.", L"Svuota il Cestino di Windows.", L"System", L"Sistema", L"", L"", L"", L"♻"},
    {L"System Info", L"Info sistema", L"Show Windows, CPU, RAM and uptime.", L"Mostra Windows, CPU, RAM e tempo di attività.", L"System", L"Sistema", L"", L"", L"", L"ⓘ"},
    {L"Battery Info", L"Info batteria", L"Show battery level and charging state.", L"Mostra livello batteria e stato di ricarica.", L"System", L"Sistema", L"", L"", L"", L"▰"},
    {L"Disk Space", L"Spazio dischi", L"Show free and total space for every drive.", L"Mostra spazio libero e totale di ogni disco.", L"System", L"Sistema", L"", L"", L"", L"◫"},
    {L"Network Info", L"Info rete", L"Show active adapters and local IP addresses.", L"Mostra schede attive e indirizzi IP locali.", L"System", L"Sistema", L"", L"", L"", L"⌘"},
    {L"Top Processes", L"Processi principali", L"Show processes using the most memory.", L"Mostra i processi che usano più memoria.", L"System", L"Sistema", L"", L"", L"", L"≣"},
    {L"Open Task Manager", L"Apri Gestione attività", L"Launch Windows Task Manager.", L"Avvia Gestione attività di Windows.", L"System", L"Sistema", L"", L"", L"", L"▥"},
    {L"File Hash SHA-256", L"Hash file SHA-256", L"Choose a file and calculate its SHA-256.", L"Scegli un file e calcola il suo SHA-256.", L"Files", L"File", L"", L"", L"", L"#"},
    {L"Folder Size", L"Dimensione cartella", L"Choose a folder and calculate total size and file count.", L"Scegli una cartella e calcola dimensione e numero file.", L"Files", L"File", L"", L"", L"", L"▱"},
    {L"Batch Rename", L"Rinomina in serie", L"Rename files in a folder with a prefix and numbers.", L"Rinomina i file di una cartella con prefisso e numeri.", L"Files", L"File", L"Prefix", L"Prefisso", L"file", L"✦"},
    {L"Duplicate Finder", L"Trova duplicati", L"Find duplicate files in a folder by SHA-256.", L"Trova file duplicati in una cartella tramite SHA-256.", L"Files", L"File", L"", L"", L"", L"⧉"},
    {L"Image Convert / Resize", L"Converti / ridimensiona immagine", L"Choose an image, resize by width and save as PNG.", L"Scegli un'immagine, ridimensionala e salvala in PNG.", L"Files", L"File", L"Width px", L"Larghezza px", L"1280", L"▧"},
    {L"ZIP Folder", L"ZIP cartella", L"Choose a folder and create a ZIP next to it.", L"Scegli una cartella e crea uno ZIP accanto.", L"Files", L"File", L"", L"", L"", L"▩"},
    {L"Password Generator", L"Generatore password", L"Generate a secure password and copy it.", L"Genera una password sicura e copiala.", L"Generators", L"Generatori", L"Length", L"Lunghezza", L"20", L"⚿"},
    {L"UUID Generator", L"Generatore UUID", L"Generate a UUID and copy it.", L"Genera un UUID e copialo.", L"Generators", L"Generatori", L"", L"", L"", L"◇"},
    {L"Web Search Clipboard", L"Cerca web appunti", L"Search the copied text in your browser.", L"Cerca il testo copiato nel browser.", L"Web", L"Web", L"", L"", L"", L"⌕"},
    {L"Translate Clipboard", L"Traduci appunti", L"Open copied text in Google Translate.", L"Apri il testo copiato in Google Traduttore.", L"Web", L"Web", L"", L"", L"", L"文"},
    {L"Open URL from Clipboard", L"Apri URL appunti", L"Open a copied web address.", L"Apri un indirizzo web copiato.", L"Web", L"Web", L"", L"", L"", L"↗"},
};

HWND g_window = nullptr, g_search = nullptr, g_list = nullptr;
HWND g_title = nullptr, g_description = nullptr;
HWND g_shortcutLabel = nullptr, g_shortcutEdit = nullptr, g_shortcutApply = nullptr;
HWND g_enabled = nullptr, g_optionLabel = nullptr, g_optionEdit = nullptr;
HWND g_run = nullptr, g_output = nullptr, g_status = nullptr;
HWND g_settingsBtn = nullptr, g_toolsBtn = nullptr;
HWND g_settingsTitle = nullptr, g_langEn = nullptr, g_langIt = nullptr;
HWND g_autostart = nullptr, g_startMin = nullptr, g_closeTray = nullptr, g_notifications = nullptr;
HWND g_settingsList = nullptr, g_settingsShortcut = nullptr;
HWND g_settingsApply = nullptr, g_settingsReset = nullptr;
HFONT g_titleFont = nullptr, g_headingFont = nullptr, g_bodyFont = nullptr;
HFONT g_smallFont = nullptr, g_buttonFont = nullptr, g_monoFont = nullptr;
HBRUSH g_bgBrush = nullptr, g_panelBrush = nullptr, g_inputBrush = nullptr;
NOTIFYICONDATAW g_tray{};
ULONG_PTR g_gdiplusToken = 0;

bool g_italian = false;
bool g_showSettings = false;
bool g_exiting = false;
bool g_autostartEnabled = false;
bool g_startMinimized = false;
bool g_closeToTray = true;
bool g_notificationsEnabled = true;
int g_selectedTool = 0;
std::vector<int> g_visibleTools;
std::wstring g_shortcuts[50];
bool g_hotkeyEnabled[50];
std::vector<std::wstring> g_clipboardHistory;
bool g_ignoreClipboard = false;
HWND g_lastForeground = nullptr;

bool g_keepAwake = false, g_jiggler = false, g_autoclicker = false;
bool g_magnifier = false, g_breakReminder = false;
HWND g_crosshair = nullptr, g_ruler = nullptr, g_picker = nullptr, g_region = nullptr;
HBITMAP g_pickerBitmap = nullptr;
POINT g_regionStart{}, g_regionCurrent{};
bool g_regionDragging = false;
std::chrono::steady_clock::time_point g_stopwatchStart;
bool g_stopwatchRunning = false;
bool g_sleepScheduled = false, g_shutdownScheduled = false;
std::map<HWND, bool> g_alwaysTopState;

std::wstring L(const wchar_t* en, const wchar_t* it) { return g_italian ? it : en; }
std::wstring ToolName(int i) { return g_italian ? kTools[i].nameIt : kTools[i].nameEn; }
std::wstring ToolDesc(int i) { return g_italian ? kTools[i].descIt : kTools[i].descEn; }
std::wstring ToolCategory(int i) { return g_italian ? kTools[i].catIt : kTools[i].catEn; }

std::wstring Trim(const std::wstring& value) {
    size_t first = 0;
    while (first < value.size() && iswspace(value[first])) first++;
    size_t last = value.size();
    while (last > first && iswspace(value[last - 1])) last--;
    return value.substr(first, last - first);
}
std::wstring Lower(std::wstring value) {
    for (auto& ch : value) ch = (wchar_t)towlower(ch);
    return value;
}
std::wstring Upper(std::wstring value) {
    for (auto& ch : value) ch = (wchar_t)towupper(ch);
    return value;
}
std::wstring GetText(HWND hwnd) {
    int length = GetWindowTextLengthW(hwnd);
    std::wstring text(length + 1, L'\0');
    GetWindowTextW(hwnd, text.data(), length + 1);
    text.resize(length);
    return text;
}
double ParseDouble(std::wstring text, double fallback) {
    text = Trim(text);
    std::replace(text.begin(), text.end(), L',', L'.');
    try { return std::stod(text); } catch (...) { return fallback; }
}
std::wstring Format(double value, int precision = 2) {
    std::wostringstream out;
    out << std::fixed << std::setprecision(precision) << value;
    std::wstring text = out.str();
    while (!text.empty() && text.back() == L'0') text.pop_back();
    if (!text.empty() && text.back() == L'.') text.pop_back();
    std::replace(text.begin(), text.end(), L'.', L',');
    return text;
}
std::string ToUtf8(const std::wstring& text) {
    if (text.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), size, nullptr, nullptr);
    return result;
}
std::wstring FromUtf8(const std::string& text) {
    if (text.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), size);
    return result;
}
std::wstring UrlEncode(const std::wstring& text) {
    std::string bytes = ToUtf8(text);
    std::string out;
    const char* hex = "0123456789ABCDEF";
    for (unsigned char ch : bytes) {
        if (isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~') out += (char)ch;
        else { out += '%'; out += hex[ch >> 4]; out += hex[ch & 15]; }
    }
    return FromUtf8(out);
}
fs::path AppDataDir() {
    wchar_t path[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, path);
    fs::path dir = fs::path(path) / L"ToolboxUltimate";
    fs::create_directories(dir);
    return dir;
}
fs::path SettingsPath() { return AppDataDir() / L"settings.ini"; }
fs::path DocumentsDir() {
    wchar_t path[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_PERSONAL, nullptr, 0, path);
    return path;
}
fs::path PicturesDir() {
    wchar_t path[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_MYPICTURES, nullptr, 0, path);
    fs::path dir = fs::path(path) / L"ToolboxUltimate";
    fs::create_directories(dir);
    return dir;
}
std::wstring DefaultShortcut(int index) {
    if (index < 26) return L"Ctrl+Alt+" + std::wstring(1, (wchar_t)(L'A' + index));
    if (index < 36) return L"Ctrl+Alt+" + std::wstring(1, (wchar_t)(L'0' + index - 26));
    return L"Ctrl+Shift+" + std::wstring(1, (wchar_t)(L'A' + index - 36));
}
bool ParseShortcut(const std::wstring& raw, UINT& modifiers, UINT& key) {
    std::wstring text = Lower(Trim(raw));
    if (text.empty() || text == L"none" || text == L"nessuna") return false;
    modifiers = MOD_NOREPEAT;
    key = 0;
    std::wstringstream stream(text);
    std::wstring part;
    while (std::getline(stream, part, L'+')) {
        part = Trim(part);
        if (part == L"ctrl" || part == L"control") modifiers |= MOD_CONTROL;
        else if (part == L"alt") modifiers |= MOD_ALT;
        else if (part == L"shift") modifiers |= MOD_SHIFT;
        else if (part == L"win") modifiers |= MOD_WIN;
        else if (part.size() == 1 && iswalnum(part[0])) key = (UINT)towupper(part[0]);
        else if (part.size() >= 2 && part[0] == L'f') {
            int number = _wtoi(part.c_str() + 1);
            if (number >= 1 && number <= 12) key = VK_F1 + number - 1;
        }
        else if (part == L"space") key = VK_SPACE;
        else if (part == L"enter") key = VK_RETURN;
        else if (part == L"esc" || part == L"escape") key = VK_ESCAPE;
        else if (part == L"tab") key = VK_TAB;
        else if (part == L"home") key = VK_HOME;
        else if (part == L"end") key = VK_END;
        else if (part == L"insert") key = VK_INSERT;
        else if (part == L"delete") key = VK_DELETE;
    }
    return key != 0 && (modifiers & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN)) != 0;
}
void RegisterAllHotkeys() {
    for (int i = 0; i < 50; i++) {
        UnregisterHotKey(g_window, HOTKEY_BASE + i);
        if (!g_hotkeyEnabled[i]) continue;
        UINT modifiers = 0, key = 0;
        if (ParseShortcut(g_shortcuts[i], modifiers, key)) {
            RegisterHotKey(g_window, HOTKEY_BASE + i, modifiers, key);
        }
    }
}
void SaveSettings() {
    fs::path path = SettingsPath();
    WritePrivateProfileStringW(L"General", L"Language", g_italian ? L"it" : L"en", path.c_str());
    WritePrivateProfileStringW(L"General", L"Autostart", g_autostartEnabled ? L"1" : L"0", path.c_str());
    WritePrivateProfileStringW(L"General", L"StartMinimized", g_startMinimized ? L"1" : L"0", path.c_str());
    WritePrivateProfileStringW(L"General", L"CloseToTray", g_closeToTray ? L"1" : L"0", path.c_str());
    WritePrivateProfileStringW(L"General", L"Notifications", g_notificationsEnabled ? L"1" : L"0", path.c_str());
    for (int i = 0; i < 50; i++) {
        std::wstring section = L"Tool" + std::to_wstring(i);
        WritePrivateProfileStringW(section.c_str(), L"Shortcut", g_shortcuts[i].c_str(), path.c_str());
        WritePrivateProfileStringW(section.c_str(), L"Enabled", g_hotkeyEnabled[i] ? L"1" : L"0", path.c_str());
    }
}
void LoadSettings() {
    fs::path path = SettingsPath();
    wchar_t buffer[128];
    GetPrivateProfileStringW(L"General", L"Language", L"en", buffer, 128, path.c_str());
    g_italian = Lower(buffer) == L"it";
    g_autostartEnabled = GetPrivateProfileIntW(L"General", L"Autostart", 0, path.c_str()) != 0;
    g_startMinimized = GetPrivateProfileIntW(L"General", L"StartMinimized", 0, path.c_str()) != 0;
    g_closeToTray = GetPrivateProfileIntW(L"General", L"CloseToTray", 1, path.c_str()) != 0;
    g_notificationsEnabled = GetPrivateProfileIntW(L"General", L"Notifications", 1, path.c_str()) != 0;
    for (int i = 0; i < 50; i++) {
        std::wstring section = L"Tool" + std::to_wstring(i);
        GetPrivateProfileStringW(section.c_str(), L"Shortcut", DefaultShortcut(i).c_str(), buffer, 128, path.c_str());
        g_shortcuts[i] = buffer;
        g_hotkeyEnabled[i] = GetPrivateProfileIntW(section.c_str(), L"Enabled", 1, path.c_str()) != 0;
    }
}
void SetAutostart(bool enabled) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                      0, KEY_SET_VALUE, &key) != ERROR_SUCCESS) return;
    if (enabled) {
        wchar_t exe[MAX_PATH];
        GetModuleFileNameW(nullptr, exe, MAX_PATH);
        std::wstring command = L"\"" + std::wstring(exe) + L"\" --minimized";
        RegSetValueExW(key, L"ToolboxUltimate", 0, REG_SZ,
                       (const BYTE*)command.c_str(), (DWORD)((command.size() + 1) * sizeof(wchar_t)));
    } else {
        RegDeleteValueW(key, L"ToolboxUltimate");
    }
    RegCloseKey(key);
}
void Notify(const std::wstring& title, const std::wstring& message) {
    if (!g_notificationsEnabled) return;
    g_tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_INFO;
    wcsncpy(g_tray.szInfoTitle, title.c_str(), 63);
    wcsncpy(g_tray.szInfo, message.c_str(), 255);
    g_tray.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_MODIFY, &g_tray);
}
void SetStatus(const std::wstring& text, bool notify = false) {
    if (g_status) SetWindowTextW(g_status, text.c_str());
    if (notify && (!IsWindowVisible(g_window) || IsIconic(g_window))) {
        Notify(L"ToolboxUltimate", text);
    }
}
void SetOutput(const std::wstring& text) {
    if (g_output) SetWindowTextW(g_output, text.c_str());
}
std::wstring ClipboardText() {
    if (!OpenClipboard(g_window)) return {};
    HANDLE data = GetClipboardData(CF_UNICODETEXT);
    std::wstring result;
    if (data) {
        const wchar_t* text = (const wchar_t*)GlobalLock(data);
        if (text) result = text;
        GlobalUnlock(data);
    }
    CloseClipboard();
    return result;
}
bool SetClipboardText(const std::wstring& text) {
    if (!OpenClipboard(g_window)) return false;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!memory) { CloseClipboard(); return false; }
    void* ptr = GlobalLock(memory);
    memcpy(ptr, text.c_str(), bytes);
    GlobalUnlock(memory);
    g_ignoreClipboard = true;
    SetClipboardData(CF_UNICODETEXT, memory);
    CloseClipboard();
    return true;
}
unsigned int SecureRandomBelow(unsigned int limit) {
    if (!limit) return 0;
    unsigned int value = 0;
    unsigned int threshold = (unsigned int)(-(int)limit) % limit;
    do {
        BCryptGenRandom(nullptr, (PUCHAR)&value, sizeof(value), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    } while (value < threshold);
    return value % limit;
}
std::wstring TimestampName(const wchar_t* prefix, const wchar_t* extension) {
    std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    wchar_t buffer[128];
    wcsftime(buffer, 128, L"%Y%m%d-%H%M%S", &local);
    return std::wstring(prefix) + L"-" + buffer + extension;
}
int GetEncoderClsid(const wchar_t* format, CLSID* clsid) {
    UINT count = 0, size = 0;
    GetImageEncodersSize(&count, &size);
    if (!size) return -1;
    std::vector<unsigned char> buffer(size);
    auto* codecs = (ImageCodecInfo*)buffer.data();
    GetImageEncoders(count, size, codecs);
    for (UINT i = 0; i < count; i++) {
        if (!wcscmp(codecs[i].MimeType, format)) {
            *clsid = codecs[i].Clsid;
            return (int)i;
        }
    }
    return -1;
}
bool SaveBitmapPng(HBITMAP bitmap, const fs::path& path) {
    Bitmap image(bitmap, nullptr);
    CLSID clsid;
    if (GetEncoderClsid(L"image/png", &clsid) < 0) return false;
    return image.Save(path.c_str(), &clsid, nullptr) == Ok;
}
void CopyBitmapToClipboard(HBITMAP bitmap) {
    if (!OpenClipboard(g_window)) return;
    EmptyClipboard();
    HBITMAP copy = (HBITMAP)CopyImage(bitmap, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
    g_ignoreClipboard = true;
    SetClipboardData(CF_BITMAP, copy);
    CloseClipboard();
}
HBITMAP CaptureRect(RECT rect) {
    int width = std::max(1L, rect.right - rect.left);
    int height = std::max(1L, rect.bottom - rect.top);
    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, width, height);
    HGDIOBJ old = SelectObject(memory, bitmap);
    BitBlt(memory, 0, 0, width, height, screen, rect.left, rect.top, SRCCOPY | CAPTUREBLT);
    SelectObject(memory, old);
    DeleteDC(memory);
    ReleaseDC(nullptr, screen);
    return bitmap;
}
RECT VirtualScreenRect() {
    int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    return {x, y, x + w, y + h};
}

LRESULT CALLBACK OverlayProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (hwnd == g_picker) {
        if (message == WM_LBUTTONDOWN) {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT screen = VirtualScreenRect();
            HDC dc = CreateCompatibleDC(nullptr);
            HGDIOBJ old = SelectObject(dc, g_pickerBitmap);
            COLORREF color = GetPixel(dc, pt.x, pt.y);
            SelectObject(dc, old);
            DeleteDC(dc);
            wchar_t hex[16];
            swprintf(hex, 16, L"#%02X%02X%02X", GetRValue(color), GetGValue(color), GetBValue(color));
            std::wstring result = std::wstring(hex) + L"  •  RGB " +
                std::to_wstring(GetRValue(color)) + L", " + std::to_wstring(GetGValue(color)) +
                L", " + std::to_wstring(GetBValue(color));
            SetClipboardText(hex);
            SetOutput(result);
            SetStatus(result + L" — " + L(L"copied", L"copiato"), true);
            DestroyWindow(hwnd);
            return 0;
        }
        if (message == WM_KEYDOWN && wParam == VK_ESCAPE) DestroyWindow(hwnd);
        if (message == WM_DESTROY) {
            g_picker = nullptr;
            if (g_pickerBitmap) DeleteObject(g_pickerBitmap);
            g_pickerBitmap = nullptr;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    if (hwnd == g_region) {
        if (message == WM_LBUTTONDOWN) {
            g_regionDragging = true;
            g_regionStart = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            g_regionCurrent = g_regionStart;
            SetCapture(hwnd);
            return 0;
        }
        if (message == WM_MOUSEMOVE && g_regionDragging) {
            g_regionCurrent = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        }
        if (message == WM_LBUTTONUP && g_regionDragging) {
            g_regionDragging = false;
            ReleaseCapture();
            RECT screen = VirtualScreenRect();
            RECT rect{
                screen.left + std::min(g_regionStart.x, g_regionCurrent.x),
                screen.top + std::min(g_regionStart.y, g_regionCurrent.y),
                screen.left + std::max(g_regionStart.x, g_regionCurrent.x),
                screen.top + std::max(g_regionStart.y, g_regionCurrent.y)
            };
            DestroyWindow(hwnd);
            if (rect.right - rect.left > 4 && rect.bottom - rect.top > 4) {
                Sleep(80);
                HBITMAP bitmap = CaptureRect(rect);
                fs::path path = PicturesDir() / TimestampName(L"screenshot", L".png");
                SaveBitmapPng(bitmap, path);
                CopyBitmapToClipboard(bitmap);
                DeleteObject(bitmap);
                SetOutput(path.wstring());
                SetStatus(L(L"Screenshot saved and copied", L"Screenshot salvato e copiato"), true);
            }
            return 0;
        }
        if (message == WM_PAINT) {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(hwnd, &paint);
            RECT client;
            GetClientRect(hwnd, &client);
            HBRUSH dim = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(dc, &client, dim);
            DeleteObject(dim);
            if (g_regionDragging) {
                RECT rect{std::min(g_regionStart.x, g_regionCurrent.x),
                          std::min(g_regionStart.y, g_regionCurrent.y),
                          std::max(g_regionStart.x, g_regionCurrent.x),
                          std::max(g_regionStart.y, g_regionCurrent.y)};
                HBRUSH clear = CreateSolidBrush(RGB(40, 40, 40));
                FillRect(dc, &rect, clear);
                DeleteObject(clear);
                HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 160, 255));
                HGDIOBJ oldPen = SelectObject(dc, pen);
                HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
                Rectangle(dc, rect.left, rect.top, rect.right, rect.bottom);
                SelectObject(dc, oldPen);
                SelectObject(dc, oldBrush);
                DeleteObject(pen);
            }
            EndPaint(hwnd, &paint);
            return 0;
        }
        if (message == WM_KEYDOWN && wParam == VK_ESCAPE) DestroyWindow(hwnd);
        if (message == WM_DESTROY) g_region = nullptr;
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    if (hwnd == g_ruler) {
        if (message == WM_LBUTTONDOWN || (message == WM_KEYDOWN && wParam == VK_ESCAPE)) {
            DestroyWindow(hwnd);
            return 0;
        }
        if (message == WM_PAINT) {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(hwnd, &paint);
            RECT client;
            GetClientRect(hwnd, &client);
            HBRUSH bg = CreateSolidBrush(RGB(24, 24, 27));
            FillRect(dc, &client, bg);
            DeleteObject(bg);
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(220, 220, 225));
            HGDIOBJ oldPen = SelectObject(dc, pen);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(240, 240, 245));
            SelectObject(dc, g_smallFont);
            for (int x = 0; x < client.right; x += 10) {
                int height = x % 100 == 0 ? 34 : x % 50 == 0 ? 24 : 13;
                MoveToEx(dc, x, client.bottom, nullptr);
                LineTo(dc, x, client.bottom - height);
                if (x % 100 == 0) {
                    std::wstring label = std::to_wstring(x);
                    TextOutW(dc, x + 3, 6, label.c_str(), (int)label.size());
                }
            }
            SelectObject(dc, oldPen);
            DeleteObject(pen);
            EndPaint(hwnd, &paint);
            return 0;
        }
        if (message == WM_DESTROY) g_ruler = nullptr;
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    if (hwnd == g_crosshair) {
        if (message == WM_PAINT) {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(hwnd, &paint);
            RECT client;
            GetClientRect(hwnd, &client);
            HBRUSH key = CreateSolidBrush(RGB(255, 0, 255));
            FillRect(dc, &client, key);
            DeleteObject(key);
            HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 255, 170));
            HGDIOBJ oldPen = SelectObject(dc, pen);
            int cx = client.right / 2, cy = client.bottom / 2;
            MoveToEx(dc, cx - 28, cy, nullptr); LineTo(dc, cx - 6, cy);
            MoveToEx(dc, cx + 6, cy, nullptr); LineTo(dc, cx + 28, cy);
            MoveToEx(dc, cx, cy - 28, nullptr); LineTo(dc, cx, cy - 6);
            MoveToEx(dc, cx, cy + 6, nullptr); LineTo(dc, cx, cy + 28);
            SelectObject(dc, oldPen);
            DeleteObject(pen);
            EndPaint(hwnd, &paint);
            return 0;
        }
        if (message == WM_DESTROY) g_crosshair = nullptr;
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

HWND CreateOverlay(DWORD exStyle, int x, int y, int width, int height) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = OverlayProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"ToolboxUltimateOverlay";
        wc.hCursor = LoadCursorW(nullptr, IDC_CROSS);
        RegisterClassW(&wc);
        registered = true;
    }
    return CreateWindowExW(exStyle, L"ToolboxUltimateOverlay", L"",
                           WS_POPUP | WS_VISIBLE, x, y, width, height,
                           nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
}

std::optional<fs::path> PickFile(bool save = false) {
    wchar_t path[MAX_PATH] = L"";
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = g_window;
    dialog.lpstrFile = path;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrFilter = L"All files\0*.*\0Images\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0";
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    BOOL ok = save ? GetSaveFileNameW(&dialog) : GetOpenFileNameW(&dialog);
    if (!ok) return std::nullopt;
    return fs::path(path);
}
std::optional<fs::path> PickFolder() {
    wchar_t path[MAX_PATH] = L"";
    BROWSEINFOW info{};
    info.hwndOwner = g_window;
    info.pszDisplayName = path;
    info.lpszTitle = L"Select folder";
    info.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&info);
    if (!pidl) return std::nullopt;
    SHGetPathFromIDListW(pidl, path);
    CoTaskMemFree(pidl);
    return fs::path(path);
}
std::wstring HashFile(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0);
    char buffer[65536];
    while (in) {
        in.read(buffer, sizeof(buffer));
        std::streamsize count = in.gcount();
        if (count) BCryptHashData(hash, (PUCHAR)buffer, (ULONG)count, 0);
    }
    unsigned char digest[32];
    BCryptFinishHash(hash, digest, sizeof(digest), 0);
    BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(algorithm, 0);
    std::wostringstream out;
    out << std::hex << std::setfill(L'0');
    for (unsigned char byte : digest) out << std::setw(2) << (int)byte;
    return out.str();
}
std::wstring HumanBytes(unsigned long long bytes) {
    const wchar_t* units[] = {L"B", L"KB", L"MB", L"GB", L"TB"};
    double value = (double)bytes;
    int unit = 0;
    while (value >= 1024 && unit < 4) { value /= 1024; unit++; }
    return Format(value) + L" " + units[unit];
}
void SendKey(WORD key) {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = key;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = key;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}
void AppendTextFile(const fs::path& path, const std::wstring& text) {
    std::wofstream out(path, std::ios::app);
    std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    wchar_t stamp[64];
    wcsftime(stamp, 64, L"%d/%m/%Y %H:%M", &local);
    out << L"[" << stamp << L"] " << text << L"\n";
}
void OpenUrl(const std::wstring& url) {
    ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
void ShowMain(bool settings = false) {
    ShowWindow(g_window, SW_RESTORE);
    SetForegroundWindow(g_window);
    if (settings) {
        g_showSettings = true;
    }
}
void RunTool(int index, bool fromHotkey);

bool SetMagnifier(bool enabled) {
    using MagInitializeFn = BOOL(WINAPI*)();
    using MagUninitializeFn = BOOL(WINAPI*)();
    using MagSetFullscreenTransformFn = BOOL(WINAPI*)(float, int, int);
    static HMODULE library = LoadLibraryW(L"Magnification.dll");
    if (!library) return false;
    auto initialize = (MagInitializeFn)GetProcAddress(library, "MagInitialize");
    auto uninitialize = (MagUninitializeFn)GetProcAddress(library, "MagUninitialize");
    auto transform = (MagSetFullscreenTransformFn)GetProcAddress(library, "MagSetFullscreenTransform");
    if (!initialize || !uninitialize || !transform) return false;
    if (enabled) {
        initialize();
        return transform(2.0f, 0, 0) != FALSE;
    }
    transform(1.0f, 0, 0);
    uninitialize();
    return true;
}

void RunTool(int index, bool fromHotkey) {
    std::wstring option = g_optionEdit ? Trim(GetText(g_optionEdit)) : L"";
    if (option.empty()) option = kTools[index].defaultOption;
    try {
        switch (index) {
            case 0: {
                if (g_picker) { DestroyWindow(g_picker); break; }
                RECT screen = VirtualScreenRect();
                g_pickerBitmap = CaptureRect(screen);
                g_picker = CreateOverlay(WS_EX_TOPMOST | WS_EX_LAYERED,
                                         screen.left, screen.top,
                                         screen.right - screen.left, screen.bottom - screen.top);
                SetLayeredWindowAttributes(g_picker, 0, 1, LWA_ALPHA);
                SetFocus(g_picker);
                SetStatus(L(L"Click a pixel to copy its color", L"Clicca un pixel per copiarne il colore"));
                break;
            }
            case 1: {
                if (g_region) { DestroyWindow(g_region); break; }
                RECT screen = VirtualScreenRect();
                g_region = CreateOverlay(WS_EX_TOPMOST | WS_EX_LAYERED,
                                         screen.left, screen.top,
                                         screen.right - screen.left, screen.bottom - screen.top);
                SetLayeredWindowAttributes(g_region, 0, 110, LWA_ALPHA);
                SetFocus(g_region);
                break;
            }
            case 2: {
                RECT screen = VirtualScreenRect();
                HBITMAP bitmap = CaptureRect(screen);
                fs::path path = PicturesDir() / TimestampName(L"screenshot", L".png");
                SaveBitmapPng(bitmap, path);
                CopyBitmapToClipboard(bitmap);
                DeleteObject(bitmap);
                SetOutput(path.wstring());
                SetStatus(L(L"Screenshot saved and copied", L"Screenshot salvato e copiato"), true);
                break;
            }
            case 3: {
                if (g_ruler) DestroyWindow(g_ruler);
                else {
                    RECT screen = VirtualScreenRect();
                    g_ruler = CreateOverlay(WS_EX_TOPMOST | WS_EX_LAYERED,
                                            screen.left, screen.top, screen.right - screen.left, 72);
                    SetLayeredWindowAttributes(g_ruler, 0, 235, LWA_ALPHA);
                    SetFocus(g_ruler);
                }
                break;
            }
            case 4: {
                g_magnifier = !g_magnifier;
                SetMagnifier(g_magnifier);
                SetStatus(g_magnifier ? L(L"Magnifier on", L"Lente attiva") : L(L"Magnifier off", L"Lente disattivata"), true);
                break;
            }
            case 5: {
                if (g_crosshair) DestroyWindow(g_crosshair);
                else {
                    RECT screen = VirtualScreenRect();
                    g_crosshair = CreateOverlay(WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
                                                screen.left, screen.top,
                                                screen.right - screen.left, screen.bottom - screen.top);
                    SetLayeredWindowAttributes(g_crosshair, RGB(255, 0, 255), 0, LWA_COLORKEY);
                }
                break;
            }
            case 6: {
                ShowMain();
                std::wstring out;
                for (size_t i = 0; i < g_clipboardHistory.size(); i++) {
                    out += std::to_wstring(i + 1) + L". " + g_clipboardHistory[i] + L"\r\n\r\n";
                }
                SetOutput(out.empty() ? L(L"No clipboard history yet.", L"Nessuna cronologia appunti ancora.") : out);
                break;
            }
            case 7: {
                SetClipboardText(ClipboardText());
                SetStatus(L(L"Clipboard formatting removed", L"Formattazione appunti rimossa"), true);
                break;
            }
            case 8: SetClipboardText(Upper(ClipboardText())); SetStatus(L(L"Clipboard converted to UPPERCASE", L"Appunti convertiti in MAIUSCOLO"), true); break;
            case 9: SetClipboardText(Lower(ClipboardText())); SetStatus(L(L"Clipboard converted to lowercase", L"Appunti convertiti in minuscolo"), true); break;
            case 10: {
                std::wstring text = Lower(ClipboardText());
                bool start = true;
                for (auto& ch : text) {
                    if (start && iswalpha(ch)) { ch = (wchar_t)towupper(ch); start = false; }
                    else if (iswspace(ch)) start = true;
                }
                SetClipboardText(text);
                SetStatus(L(L"Clipboard converted to Title Case", L"Appunti convertiti in Titolo"), true);
                break;
            }
            case 11: {
                std::wstring text = ClipboardText();
                size_t words = 0; bool inWord = false;
                for (wchar_t ch : text) {
                    if (iswspace(ch)) inWord = false;
                    else if (!inWord) { words++; inWord = true; }
                }
                std::wstring result = std::to_wstring(words) + L" " + L(L"words", L"parole") + L", " +
                                      std::to_wstring(text.size()) + L" " + L(L"characters", L"caratteri");
                SetOutput(result);
                SetStatus(result, true);
                break;
            }
            case 12:
            case 13: {
                std::wstring text = option.empty() ? ClipboardText() : option;
                if (Trim(text).empty()) throw std::runtime_error("Nothing to save");
                fs::path path = DocumentsDir() / (index == 12 ? L"ToolboxUltimate Notes.txt" : L"ToolboxUltimate To-Do.txt");
                AppendTextFile(path, index == 13 ? L"[ ] " + text : text);
                SetOutput(path.wstring() + L"\r\n\r\n" + text);
                SetStatus(index == 12 ? L(L"Note saved", L"Nota salvata") : L(L"Task saved", L"Attività salvata"), true);
                break;
            }
            case 14:
            case 15: {
                double minutes = std::max(0.01, ParseDouble(option, index == 14 ? 25 : 5));
                UINT timerId = index == 14 ? 3001 : 3002;
                KillTimer(g_window, timerId);
                SetTimer(g_window, timerId, (UINT)(minutes * 60000), nullptr);
                SetStatus((index == 14 ? L(L"Pomodoro started", L"Pomodoro avviato") : L(L"Timer started", L"Timer avviato")) +
                          L": " + Format(minutes) + L" min", true);
                break;
            }
            case 16: {
                if (!g_stopwatchRunning) {
                    g_stopwatchStart = std::chrono::steady_clock::now();
                    g_stopwatchRunning = true;
                    SetStatus(L(L"Stopwatch started", L"Cronometro avviato"), true);
                } else {
                    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now() - g_stopwatchStart).count();
                    g_stopwatchRunning = false;
                    std::wstring result = Format(elapsed / 1000.0, 2) + L" s";
                    SetOutput(result);
                    SetStatus(L(L"Stopwatch", L"Cronometro") + L": " + result, true);
                }
                break;
            }
            case 17: {
                g_breakReminder = !g_breakReminder;
                KillTimer(g_window, 3003);
                if (g_breakReminder) {
                    double minutes = std::max(1.0, ParseDouble(option, 20));
                    SetTimer(g_window, 3003, (UINT)(minutes * 60000), nullptr);
                }
                SetStatus(g_breakReminder ? L(L"Break reminder on", L"Promemoria pausa attivo") :
                                            L(L"Break reminder off", L"Promemoria pausa disattivato"), true);
                break;
            }
            case 18: {
                g_keepAwake = !g_keepAwake;
                SetThreadExecutionState(g_keepAwake ? ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED
                                                    : ES_CONTINUOUS);
                SetStatus(g_keepAwake ? L(L"Keep Awake on", L"PC sempre sveglio attivo") :
                                        L(L"Keep Awake off", L"PC sempre sveglio disattivato"), true);
                break;
            }
            case 19: {
                g_jiggler = !g_jiggler;
                KillTimer(g_window, 3004);
                if (g_jiggler) SetTimer(g_window, 3004, (UINT)(std::max(1.0, ParseDouble(option, 30)) * 1000), nullptr);
                SetStatus(g_jiggler ? L(L"Mouse Jiggler on", L"Muovi mouse attivo") :
                                      L(L"Mouse Jiggler off", L"Muovi mouse disattivato"), true);
                break;
            }
            case 20: {
                g_autoclicker = !g_autoclicker;
                KillTimer(g_window, 3005);
                if (g_autoclicker) SetTimer(g_window, 3005, (UINT)std::max(50.0, ParseDouble(option, 500)), nullptr);
                SetStatus(g_autoclicker ? L(L"Auto Clicker on", L"Auto clicker attivo") :
                                          L(L"Auto Clicker off", L"Auto clicker disattivato"), true);
                break;
            }
            case 21: {
                HWND target = g_lastForeground && IsWindow(g_lastForeground) ? g_lastForeground : GetForegroundWindow();
                if (!target || target == g_window) throw std::runtime_error("No target window");
                bool current = (GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
                SetWindowPos(target, current ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                SetStatus(current ? L(L"Always on Top off", L"Sempre in primo piano disattivato") :
                                    L(L"Always on Top on", L"Sempre in primo piano attivo"), true);
                break;
            }
            case 22: {
                HWND target = g_lastForeground && IsWindow(g_lastForeground) ? g_lastForeground : GetForegroundWindow();
                if (!target || target == g_window) throw std::runtime_error("No target window");
                int opacity = std::clamp((int)ParseDouble(option, 85), 20, 100);
                LONG_PTR style = GetWindowLongPtrW(target, GWL_EXSTYLE);
                SetWindowLongPtrW(target, GWL_EXSTYLE, style | WS_EX_LAYERED);
                SetLayeredWindowAttributes(target, 0, (BYTE)(opacity * 255 / 100), LWA_ALPHA);
                SetStatus(L(L"Window opacity", L"Opacità finestra") + L": " + std::to_wstring(opacity) + L"%", true);
                break;
            }
            case 23: SendKey(VK_MEDIA_PLAY_PAUSE); break;
            case 24: SendKey(VK_MEDIA_NEXT_TRACK); break;
            case 25: SendKey(VK_VOLUME_UP); break;
            case 26: SendKey(VK_VOLUME_DOWN); break;
            case 27: SendKey(VK_VOLUME_MUTE); break;
            case 28: SendMessageW(HWND_BROADCAST, WM_SYSCOMMAND, SC_MONITORPOWER, 2); break;
            case 29: LockWorkStation(); break;
            case 30:
            case 31: {
                bool& scheduled = index == 30 ? g_sleepScheduled : g_shutdownScheduled;
                UINT timerId = index == 30 ? 3006 : 3007;
                if (scheduled) {
                    KillTimer(g_window, timerId);
                    scheduled = false;
                    SetStatus(L(L"Cancelled", L"Annullato"), true);
                } else {
                    double minutes = std::max(0.01, ParseDouble(option, index == 30 ? 30 : 60));
                    SetTimer(g_window, timerId, (UINT)(minutes * 60000), nullptr);
                    scheduled = true;
                    SetStatus((index == 30 ? L(L"Sleep scheduled", L"Sospensione programmata") :
                                             L(L"Shutdown scheduled", L"Spegnimento programmato")) +
                              L": " + Format(minutes) + L" min", true);
                }
                break;
            }
            case 32: {
                SHEmptyRecycleBinW(nullptr, nullptr, SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND);
                SetStatus(L(L"Recycle Bin emptied", L"Cestino svuotato"), true);
                break;
            }
            case 33: {
                MEMORYSTATUSEX memory{sizeof(memory)};
                GlobalMemoryStatusEx(&memory);
                wchar_t cpu[256] = L"Unknown";
                DWORD size = sizeof(cpu);
                HKEY key;
                if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                                  L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
                                  0, KEY_READ, &key) == ERROR_SUCCESS) {
                    RegQueryValueExW(key, L"ProcessorNameString", nullptr, nullptr, (BYTE*)cpu, &size);
                    RegCloseKey(key);
                }
                std::wstring out = L"Windows\r\nCPU: " + std::wstring(cpu) +
                    L"\r\nRAM: " + HumanBytes(memory.ullTotalPhys - memory.ullAvailPhys) + L" / " +
                    HumanBytes(memory.ullTotalPhys) + L" (" + std::to_wstring(memory.dwMemoryLoad) + L"%)" +
                    L"\r\nUptime: " + Format(GetTickCount64() / 3600000.0) + L" h";
                ShowMain(); SetOutput(out); break;
            }
            case 34: {
                SYSTEM_POWER_STATUS status{};
                GetSystemPowerStatus(&status);
                std::wstring out = L(L"Battery", L"Batteria") + L": " +
                    (status.BatteryLifePercent == 255 ? L"?" : std::to_wstring(status.BatteryLifePercent) + L"%") +
                    L"\r\n" + L(L"Charging", L"In carica") + L": " +
                    ((status.BatteryFlag & 8) ? L(L"Yes", L"Sì") : L"No");
                ShowMain(); SetOutput(out); SetStatus(out, true); break;
            }
            case 35: {
                std::wstring out;
                DWORD drives = GetLogicalDrives();
                for (int i = 0; i < 26; i++) if (drives & (1u << i)) {
                    std::wstring root = std::wstring(1, (wchar_t)(L'A' + i)) + L":\\";
                    ULARGE_INTEGER freeBytes{}, total{};
                    if (GetDiskFreeSpaceExW(root.c_str(), &freeBytes, &total, nullptr)) {
                        out += root + L"  " + HumanBytes(freeBytes.QuadPart) + L" / " +
                               HumanBytes(total.QuadPart) + L" " + L(L"free", L"liberi") + L"\r\n";
                    }
                }
                ShowMain(); SetOutput(out); break;
            }
            case 36: {
                ULONG size = 0;
                GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_PREFIX, nullptr, nullptr, &size);
                std::vector<unsigned char> buffer(size);
                auto* adapters = (IP_ADAPTER_ADDRESSES*)buffer.data();
                std::wstring out;
                if (GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_PREFIX, nullptr, adapters, &size) == NO_ERROR) {
                    for (auto* adapter = adapters; adapter; adapter = adapter->Next) {
                        if (adapter->OperStatus != IfOperStatusUp) continue;
                        out += adapter->FriendlyName;
                        out += L"\r\n";
                        for (auto* unicast = adapter->FirstUnicastAddress; unicast; unicast = unicast->Next) {
                            char ip[64] = {};
                            auto* sockaddr = (sockaddr_in*)unicast->Address.lpSockaddr;
                            inet_ntop(AF_INET, &sockaddr->sin_addr, ip, sizeof(ip));
                            out += L"  " + FromUtf8(ip) + L"\r\n";
                        }
                    }
                }
                ShowMain(); SetOutput(out.empty() ? L"No active adapter" : out); break;
            }
            case 37: {
                struct Proc { std::wstring name; SIZE_T memory; DWORD pid; };
                std::vector<Proc> processes;
                HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
                PROCESSENTRY32W entry{sizeof(entry)};
                if (Process32FirstW(snapshot, &entry)) {
                    do {
                        HANDLE process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, entry.th32ProcessID);
                        PROCESS_MEMORY_COUNTERS counters{};
                        SIZE_T memory = 0;
                        if (process && GetProcessMemoryInfo(process, &counters, sizeof(counters))) {
                            memory = counters.WorkingSetSize;
                        }
                        if (process) CloseHandle(process);
                        processes.push_back({entry.szExeFile, memory, entry.th32ProcessID});
                    } while (Process32NextW(snapshot, &entry));
                }
                CloseHandle(snapshot);
                std::sort(processes.begin(), processes.end(), [](const Proc& a, const Proc& b) { return a.memory > b.memory; });
                std::wstring out;
                for (size_t i = 0; i < std::min<size_t>(15, processes.size()); i++) {
                    out += processes[i].name + L"  •  " + HumanBytes(processes[i].memory) +
                           L"  •  PID " + std::to_wstring(processes[i].pid) + L"\r\n";
                }
                ShowMain(); SetOutput(out); break;
            }
            case 38: ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL); break;
            case 39: {
                ShowMain();
                auto file = PickFile();
                if (!file) break;
                std::wstring hash = HashFile(*file);
                SetOutput(file->wstring() + L"\r\n\r\nSHA-256:\r\n" + hash);
                SetClipboardText(hash);
                SetStatus(L(L"Hash copied", L"Hash copiato"), true);
                break;
            }
            case 40: {
                ShowMain();
                auto folder = PickFolder();
                if (!folder) break;
                unsigned long long total = 0;
                unsigned long long count = 0;
                for (auto& entry : fs::recursive_directory_iterator(*folder, fs::directory_options::skip_permission_denied)) {
                    if (entry.is_regular_file()) { total += entry.file_size(); count++; }
                }
                SetOutput(folder->wstring() + L"\r\n\r\n" + HumanBytes(total) + L"\r\n" +
                          std::to_wstring(count) + L" " + L(L"files", L"file"));
                break;
            }
            case 41: {
                ShowMain();
                auto folder = PickFolder();
                if (!folder) break;
                std::wstring prefix = option.empty() ? L"file" : option;
                if (MessageBoxW(g_window, L(L"Rename all files in this folder?", L"Rinominare tutti i file in questa cartella?").c_str(),
                                L"ToolboxUltimate", MB_YESNO | MB_ICONQUESTION) != IDYES) break;
                std::vector<fs::path> files;
                for (auto& entry : fs::directory_iterator(*folder)) if (entry.is_regular_file()) files.push_back(entry.path());
                std::sort(files.begin(), files.end());
                int renamed = 0;
                for (size_t i = 0; i < files.size(); i++) {
                    wchar_t number[16];
                    swprintf(number, 16, L"-%03zu", i + 1);
                    fs::path target = *folder / (prefix + number + files[i].extension().wstring());
                    std::error_code error;
                    fs::rename(files[i], target, error);
                    if (!error) renamed++;
                }
                SetOutput(std::to_wstring(renamed) + L" " + L(L"files renamed", L"file rinominati"));
                break;
            }
            case 42: {
                ShowMain();
                auto folder = PickFolder();
                if (!folder) break;
                std::map<unsigned long long, std::vector<fs::path>> bySize;
                for (auto& entry : fs::recursive_directory_iterator(*folder, fs::directory_options::skip_permission_denied)) {
                    if (entry.is_regular_file() && entry.file_size() > 0) bySize[entry.file_size()].push_back(entry.path());
                }
                std::map<std::wstring, std::vector<fs::path>> byHash;
                for (auto& group : bySize) if (group.second.size() > 1) {
                    for (auto& file : group.second) {
                        try { byHash[HashFile(file)].push_back(file); } catch (...) {}
                    }
                }
                std::wstring out;
                int groups = 0;
                for (auto& group : byHash) if (group.second.size() > 1) {
                    groups++;
                    out += L"Duplicate group " + std::to_wstring(groups) + L":\r\n";
                    for (auto& file : group.second) out += L"  " + file.wstring() + L"\r\n";
                    out += L"\r\n";
                }
                SetOutput(out.empty() ? L(L"No duplicates found.", L"Nessun duplicato trovato.") : out);
                break;
            }
            case 43: {
                ShowMain();
                auto file = PickFile();
                if (!file) break;
                Bitmap source(file->c_str());
                if (source.GetLastStatus() != Ok) throw std::runtime_error("Cannot open image");
                int width = std::clamp((int)ParseDouble(option, 1280), 16, 10000);
                int height = std::max(1, (int)std::round((double)source.GetHeight() * width / source.GetWidth()));
                Bitmap resized(width, height, PixelFormat32bppARGB);
                Graphics graphics(&resized);
                graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                graphics.DrawImage(&source, 0, 0, width, height);
                fs::path output = file->parent_path() / (file->stem().wstring() + L"-" + std::to_wstring(width) + L"px.png");
                CLSID clsid;
                GetEncoderClsid(L"image/png", &clsid);
                if (resized.Save(output.c_str(), &clsid, nullptr) != Ok) throw std::runtime_error("Cannot save image");
                SetOutput(output.wstring());
                SetStatus(L(L"Image saved", L"Immagine salvata"), true);
                break;
            }
            case 44: {
                ShowMain();
                auto folder = PickFolder();
                if (!folder) break;
                fs::path zip = folder->parent_path() / (folder->filename().wstring() + L".zip");
                std::wstring command = L"tar.exe -a -cf \"" + zip.wstring() + L"\" -C \"" +
                                       folder->parent_path().wstring() + L"\" \"" + folder->filename().wstring() + L"\"";
                STARTUPINFOW startup{sizeof(startup)};
                PROCESS_INFORMATION process{};
                std::vector<wchar_t> mutableCommand(command.begin(), command.end());
                mutableCommand.push_back(L'\0');
                if (!CreateProcessW(nullptr, mutableCommand.data(), nullptr, nullptr, FALSE,
                                    CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process)) {
                    throw std::runtime_error("Cannot start tar.exe");
                }
                WaitForSingleObject(process.hProcess, INFINITE);
                CloseHandle(process.hThread);
                CloseHandle(process.hProcess);
                SetOutput(zip.wstring());
                SetStatus(L(L"ZIP created", L"ZIP creato"), true);
                break;
            }
            case 45: {
                int length = std::clamp((int)ParseDouble(option, 20), 4, 128);
                std::wstring alphabet = L"ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789!@#$%^&*()-_=+";
                std::wstring password;
                for (int i = 0; i < length; i++) password += alphabet[SecureRandomBelow((unsigned)alphabet.size())];
                SetClipboardText(password);
                SetOutput(password);
                SetStatus(L(L"Password generated and copied", L"Password generata e copiata"), true);
                break;
            }
            case 46: {
                GUID guid;
                CoCreateGuid(&guid);
                wchar_t buffer[64];
                StringFromGUID2(guid, buffer, 64);
                std::wstring uuid = buffer;
                if (uuid.size() > 2) uuid = Lower(uuid.substr(1, uuid.size() - 2));
                SetClipboardText(uuid);
                SetOutput(uuid);
                SetStatus(L(L"UUID generated and copied", L"UUID generato e copiato"), true);
                break;
            }
            case 47: {
                std::wstring query = Trim(ClipboardText());
                if (query.empty()) throw std::runtime_error("Clipboard is empty");
                OpenUrl(L"https://www.google.com/search?q=" + UrlEncode(query));
                break;
            }
            case 48: {
                std::wstring text = Trim(ClipboardText());
                if (text.empty()) throw std::runtime_error("Clipboard is empty");
                OpenUrl(L"https://translate.google.com/?sl=auto&tl=" + std::wstring(g_italian ? L"it" : L"en") +
                        L"&text=" + UrlEncode(text) + L"&op=translate");
                break;
            }
            case 49: {
                std::wstring url = Trim(ClipboardText());
                if (url.rfind(L"http://", 0) != 0 && url.rfind(L"https://", 0) != 0) {
                    url = L"https://" + url;
                }
                OpenUrl(url);
                break;
            }
        }
    } catch (const std::exception& error) {
        SetOutput(L"Error: " + FromUtf8(error.what()));
        SetStatus(L(L"Something went wrong", L"Qualcosa è andato storto"), true);
        if (fromHotkey) ShowMain();
    }
}

COLORREF CategoryColor(int index) {
    std::wstring category = kTools[index].catEn;
    if (category == L"Capture") return RGB(10, 132, 255);
    if (category == L"Clipboard") return RGB(191, 90, 242);
    if (category == L"Productivity") return RGB(48, 209, 88);
    if (category == L"System") return RGB(255, 159, 10);
    if (category == L"Windows") return RGB(100, 210, 255);
    if (category == L"Media") return RGB(255, 55, 95);
    if (category == L"Files") return RGB(255, 214, 10);
    if (category == L"Generators") return RGB(94, 92, 230);
    return RGB(10, 132, 255);
}
void DrawRounded(HDC dc, RECT rect, COLORREF fill, COLORREF border, int radius = 18) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}
RECT ControlRect(HWND hwnd) {
    RECT rect;
    GetWindowRect(hwnd, &rect);
    MapWindowPoints(HWND_DESKTOP, g_window, (POINT*)&rect, 2);
    return rect;
}
void PaintBackground(HDC dc) {
    RECT client;
    GetClientRect(g_window, &client);
    HBRUSH bg = CreateSolidBrush(RGB(15, 15, 17));
    FillRect(dc, &client, bg);
    DeleteObject(bg);

    RECT rail{0, 0, 68, client.bottom};
    HBRUSH railBrush = CreateSolidBrush(RGB(18, 18, 20));
    FillRect(dc, &rail, railBrush);
    DeleteObject(railBrush);
    HPEN divider = CreatePen(PS_SOLID, 1, RGB(38, 38, 42));
    HGDIOBJ oldPen = SelectObject(dc, divider);
    MoveToEx(dc, 68, 0, nullptr); LineTo(dc, 68, client.bottom);
    MoveToEx(dc, 392, 0, nullptr); LineTo(dc, 392, client.bottom);
    SelectObject(dc, oldPen);
    DeleteObject(divider);

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(245, 245, 247));
    SelectObject(dc, g_headingFont);
    RECT logo{92, 24, 368, 62};
    DrawTextW(dc, L"ToolboxUltimate", -1, &logo, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, g_smallFont);
    SetTextColor(dc, RGB(142, 142, 150));
    RECT subtitle{92, 58, 368, 84};
    std::wstring sub = L(L"50 background tools", L"50 strumenti in background");
    DrawTextW(dc, sub.c_str(), -1, &subtitle, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    auto borderControl = [&](HWND hwnd, int radius = 16) {
        if (!hwnd || !IsWindowVisible(hwnd)) return;
        RECT rect = ControlRect(hwnd);
        InflateRect(&rect, 1, 1);
        DrawRounded(dc, rect, RGB(28, 28, 31), RGB(48, 48, 54), radius);
    };
    borderControl(g_search, 24);
    if (!g_showSettings) {
        borderControl(g_shortcutEdit, 14);
        borderControl(g_optionEdit, 14);
        borderControl(g_output, 18);
        RECT card{424, 104, client.right - 32, client.bottom - 32};
        DrawRounded(dc, card, RGB(24, 24, 27), RGB(42, 42, 47), 26);
        borderControl(g_shortcutEdit, 14);
        borderControl(g_optionEdit, 14);
        borderControl(g_output, 18);
    } else {
        RECT card{424, 104, client.right - 32, client.bottom - 32};
        DrawRounded(dc, card, RGB(24, 24, 27), RGB(42, 42, 47), 26);
        borderControl(g_settingsShortcut, 14);
    }
}

void Layout() {
    if (!g_window) return;
    RECT client;
    GetClientRect(g_window, &client);
    int width = client.right;
    int height = client.bottom;
    int contentX = 456;
    int contentWidth = std::max(430, width - contentX - 64);

    MoveWindow(g_toolsBtn, 12, 92, 44, 44, TRUE);
    MoveWindow(g_settingsBtn, 12, height - 64, 44, 44, TRUE);
    MoveWindow(g_search, 92, 96, 276, 44, TRUE);
    MoveWindow(g_list, 84, 154, 292, std::max(200, height - 178), TRUE);

    bool detail = !g_showSettings;
    ShowWindow(g_title, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_description, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_shortcutLabel, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_shortcutEdit, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_shortcutApply, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_enabled, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_optionLabel, detail && kTools[g_selectedTool].optionEn[0] ? SW_SHOW : SW_HIDE);
    ShowWindow(g_optionEdit, detail && kTools[g_selectedTool].optionEn[0] ? SW_SHOW : SW_HIDE);
    ShowWindow(g_run, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_output, detail ? SW_SHOW : SW_HIDE);
    ShowWindow(g_status, detail ? SW_SHOW : SW_HIDE);

    MoveWindow(g_title, contentX, 34, contentWidth, 46, TRUE);
    MoveWindow(g_description, contentX, 80, contentWidth, 28, TRUE);
    MoveWindow(g_shortcutLabel, contentX, 132, contentWidth, 24, TRUE);
    MoveWindow(g_shortcutEdit, contentX + 12, 166, 230, 36, TRUE);
    MoveWindow(g_shortcutApply, contentX + 264, 160, 110, 44, TRUE);
    MoveWindow(g_enabled, contentX + 390, 160, 190, 44, TRUE);
    MoveWindow(g_optionLabel, contentX, 222, contentWidth, 24, TRUE);
    MoveWindow(g_optionEdit, contentX + 12, 256, 260, 36, TRUE);
    MoveWindow(g_run, contentX, 312, 170, 48, TRUE);
    MoveWindow(g_output, contentX + 12, 386, contentWidth - 24, std::max(110, height - 470), TRUE);
    MoveWindow(g_status, contentX, height - 58, contentWidth, 24, TRUE);

    ShowWindow(g_settingsTitle, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_langEn, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_langIt, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_autostart, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_startMin, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_closeTray, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_notifications, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_settingsList, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_settingsShortcut, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_settingsApply, g_showSettings ? SW_SHOW : SW_HIDE);
    ShowWindow(g_settingsReset, g_showSettings ? SW_SHOW : SW_HIDE);

    MoveWindow(g_settingsTitle, contentX, 34, contentWidth, 46, TRUE);
    MoveWindow(g_langEn, contentX, 132, 130, 44, TRUE);
    MoveWindow(g_langIt, contentX + 144, 132, 130, 44, TRUE);
    MoveWindow(g_autostart, contentX, 192, 360, 34, TRUE);
    MoveWindow(g_startMin, contentX, 230, 360, 34, TRUE);
    MoveWindow(g_closeTray, contentX, 268, 420, 34, TRUE);
    MoveWindow(g_notifications, contentX, 306, 360, 34, TRUE);
    MoveWindow(g_settingsList, contentX, 358, contentWidth, std::max(120, height - 520), TRUE);
    int settingsBottom = height - 132;
    MoveWindow(g_settingsShortcut, contentX + 12, settingsBottom + 6, 260, 36, TRUE);
    MoveWindow(g_settingsApply, contentX + 292, settingsBottom, 120, 44, TRUE);
    MoveWindow(g_settingsReset, contentX + 426, settingsBottom, 170, 44, TRUE);
    InvalidateRect(g_window, nullptr, TRUE);
}

void RefreshTexts() {
    SetWindowTextW(g_search, L"");
    SendMessageW(g_search, EM_SETCUEBANNER, TRUE,
                 (LPARAM)L(L"Search 50 tools...", L"Cerca tra 50 strumenti...").c_str());
    SetWindowTextW(g_shortcutLabel, L(L"Global shortcut", L"Scorciatoia globale").c_str());
    SetWindowTextW(g_shortcutApply, L(L"Apply", L"Applica").c_str());
    SetWindowTextW(g_enabled, L(L"Shortcut enabled", L"Scorciatoia attiva").c_str());
    SetWindowTextW(g_run, (L"▶  " + L(L"Run tool", L"Esegui")).c_str());
    SetWindowTextW(g_settingsTitle, L(L"Settings", L"Impostazioni").c_str());
    SetWindowTextW(g_langEn, g_italian ? L"English" : L"● English");
    SetWindowTextW(g_langIt, g_italian ? L"● Italiano" : L"Italiano");
    SetWindowTextW(g_autostart, L(L"Start with Windows", L"Avvia con Windows").c_str());
    SetWindowTextW(g_startMin, L(L"Start minimized in tray", L"Avvia minimizzato nella tray").c_str());
    SetWindowTextW(g_closeTray, L(L"Close button hides to tray (tools keep working)", L"Chiudi nasconde nella tray (gli strumenti restano attivi)").c_str());
    SetWindowTextW(g_notifications, L(L"Notifications", L"Notifiche").c_str());
    SetWindowTextW(g_settingsApply, L(L"Apply shortcut", L"Applica scorciatoia").c_str());
    SetWindowTextW(g_settingsReset, L(L"Reset all shortcuts", L"Ripristina scorciatoie").c_str());
}

void SelectTool(int index) {
    if (index < 0 || index >= 50) return;
    g_selectedTool = index;
    g_showSettings = false;
    SetWindowTextW(g_title, ToolName(index).c_str());
    SetWindowTextW(g_description, (ToolCategory(index) + L"  •  " + ToolDesc(index)).c_str());
    SetWindowTextW(g_shortcutEdit, g_shortcuts[index].c_str());
    SendMessageW(g_enabled, BM_SETCHECK, g_hotkeyEnabled[index] ? BST_CHECKED : BST_UNCHECKED, 0);
    SetWindowTextW(g_optionLabel, g_italian ? kTools[index].optionIt : kTools[index].optionEn);
    SetWindowTextW(g_optionEdit, kTools[index].defaultOption);
    SetOutput(L(L"Ready. This tool also works from its global shortcut while the app is hidden in the tray.",
                L"Pronto. Questo strumento funziona anche con la scorciatoia globale mentre l'app è nascosta nella tray."));
    SetStatus(L(L"Background service active", L"Servizio in background attivo"));
    Layout();
}

void RebuildList() {
    std::wstring query = Lower(Trim(GetText(g_search)));
    SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    g_visibleTools.clear();
    for (int i = 0; i < 50; i++) {
        std::wstring haystack = Lower(ToolName(i) + L" " + ToolCategory(i) + L" " + ToolDesc(i));
        if (query.empty() || haystack.find(query) != std::wstring::npos) {
            int item = (int)SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)ToolName(i).c_str());
            SendMessageW(g_list, LB_SETITEMDATA, item, i);
            g_visibleTools.push_back(i);
        }
    }
    if (!g_visibleTools.empty()) {
        int selectedItem = 0;
        for (int i = 0; i < (int)g_visibleTools.size(); i++) {
            if (g_visibleTools[i] == g_selectedTool) selectedItem = i;
        }
        SendMessageW(g_list, LB_SETCURSEL, selectedItem, 0);
    }
    InvalidateRect(g_list, nullptr, TRUE);
}

void RebuildSettingsList() {
    SendMessageW(g_settingsList, LB_RESETCONTENT, 0, 0);
    for (int i = 0; i < 50; i++) {
        std::wstring item = ToolName(i) + L"    —    " + g_shortcuts[i] +
                            (g_hotkeyEnabled[i] ? L"" : L"  (off)");
        int added = (int)SendMessageW(g_settingsList, LB_ADDSTRING, 0, (LPARAM)item.c_str());
        SendMessageW(g_settingsList, LB_SETITEMDATA, added, i);
    }
    SendMessageW(g_settingsList, LB_SETCURSEL, g_selectedTool, 0);
    SetWindowTextW(g_settingsShortcut, g_shortcuts[g_selectedTool].c_str());
}

void ApplyShortcut(int index, const std::wstring& shortcut) {
    UINT modifiers = 0, key = 0;
    if (!shortcut.empty() && Lower(shortcut) != L"none" && !ParseShortcut(shortcut, modifiers, key)) {
        MessageBoxW(g_window,
                    L(L"Use a format like Ctrl+Alt+P, Ctrl+Shift+F9, or None.",
                      L"Usa un formato come Ctrl+Alt+P, Ctrl+Shift+F9 oppure None.").c_str(),
                    L"ToolboxUltimate", MB_OK | MB_ICONWARNING);
        return;
    }
    g_shortcuts[index] = shortcut;
    SaveSettings();
    RegisterAllHotkeys();
    RebuildSettingsList();
    if (index == g_selectedTool) SetWindowTextW(g_shortcutEdit, shortcut.c_str());
    SetStatus(L(L"Shortcut saved", L"Scorciatoia salvata"), true);
}

void DrawOwnerButton(DRAWITEMSTRUCT* item) {
    bool pressed = (item->itemState & ODS_SELECTED) != 0;
    bool primary = item->CtlID == ID_RUN || item->CtlID == ID_SHORTCUT_APPLY ||
                   item->CtlID == ID_SETTINGS_APPLY;
    bool rail = item->CtlID == ID_TOOLS_BTN || item->CtlID == ID_SETTINGS_BTN;
    COLORREF fill = primary ? (pressed ? RGB(0, 102, 204) : RGB(10, 132, 255)) :
                    rail ? (pressed ? RGB(48, 48, 54) : RGB(32, 32, 36)) :
                           (pressed ? RGB(52, 52, 58) : RGB(38, 38, 43));
    COLORREF border = primary ? RGB(80, 180, 255) : RGB(58, 58, 66);
    DrawRounded(item->hDC, item->rcItem, fill, border, rail ? 16 : 22);
    wchar_t label[96];
    GetWindowTextW(item->hwndItem, label, 96);
    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, RGB(248, 248, 250));
    SelectObject(item->hDC, rail ? g_headingFont : g_buttonFont);
    DrawTextW(item->hDC, label, -1, &item->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void DrawListItem(DRAWITEMSTRUCT* item) {
    if (item->itemID == (UINT)-1) return;
    int toolIndex = (int)SendMessageW(g_list, LB_GETITEMDATA, item->itemID, 0);
    if (toolIndex < 0 || toolIndex >= 50) return;
    bool selected = (item->itemState & ODS_SELECTED) != 0;
    RECT rect = item->rcItem;
    InflateRect(&rect, -3, -3);
    DrawRounded(item->hDC, rect, selected ? RGB(42, 42, 47) : RGB(24, 24, 27),
                selected ? RGB(64, 64, 72) : RGB(34, 34, 39), 16);

    RECT iconRect{rect.left + 10, rect.top + 9, rect.left + 46, rect.bottom - 9};
    DrawRounded(item->hDC, iconRect, RGB(32, 32, 38), RGB(50, 50, 58), 12);
    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, CategoryColor(toolIndex));
    SelectObject(item->hDC, g_buttonFont);
    DrawTextW(item->hDC, kTools[toolIndex].icon, -1, &iconRect,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SetTextColor(item->hDC, RGB(245, 245, 247));
    RECT nameRect{rect.left + 58, rect.top + 5, rect.right - 10, rect.top + 30};
    DrawTextW(item->hDC, ToolName(toolIndex).c_str(), -1, &nameRect,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(item->hDC, g_smallFont);
    SetTextColor(item->hDC, RGB(142, 142, 150));
    std::wstring sub = ToolCategory(toolIndex) + L"  •  " + g_shortcuts[toolIndex];
    RECT subRect{rect.left + 58, rect.top + 29, rect.right - 10, rect.bottom - 4};
    DrawTextW(item->hDC, sub.c_str(), -1, &subRect,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE: {
            g_window = hwnd;
            g_bgBrush = CreateSolidBrush(RGB(15, 15, 17));
            g_panelBrush = CreateSolidBrush(RGB(24, 24, 27));
            g_inputBrush = CreateSolidBrush(RGB(28, 28, 31));
            g_titleFont = CreateFontW(-36, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Variable Display");
            g_headingFont = CreateFontW(-25, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Variable Display");
            g_bodyFont = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Variable Text");
            g_smallFont = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Variable Text");
            g_buttonFont = CreateFontW(-17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Variable Text");
            g_monoFont = CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Cascadia Mono");

            HINSTANCE inst = GetModuleHandleW(nullptr);
            auto create = [&](const wchar_t* cls, const wchar_t* text, DWORD style, int id) {
                return CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
                                       0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)id, inst, nullptr);
            };
            g_toolsBtn = create(L"BUTTON", L"⌂", BS_OWNERDRAW, ID_TOOLS_BTN);
            g_settingsBtn = create(L"BUTTON", L"⚙", BS_OWNERDRAW, ID_SETTINGS_BTN);
            g_search = create(L"EDIT", L"", ES_AUTOHSCROLL, ID_SEARCH);
            g_list = create(L"LISTBOX", nullptr,
                            WS_VSCROLL | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_NOINTEGRALHEIGHT, ID_LIST);
            SendMessageW(g_list, LB_SETITEMHEIGHT, 0, 56);
            g_title = create(L"STATIC", L"", 0, ID_TITLE);
            g_description = create(L"STATIC", L"", 0, ID_DESC);
            g_shortcutLabel = create(L"STATIC", L"", 0, ID_SHORTCUT_LABEL);
            g_shortcutEdit = create(L"EDIT", L"", ES_AUTOHSCROLL, ID_SHORTCUT_EDIT);
            g_shortcutApply = create(L"BUTTON", L"Apply", BS_OWNERDRAW, ID_SHORTCUT_APPLY);
            g_enabled = create(L"BUTTON", L"Shortcut enabled", BS_AUTOCHECKBOX, ID_ENABLED);
            g_optionLabel = create(L"STATIC", L"", 0, ID_OPTION_LABEL);
            g_optionEdit = create(L"EDIT", L"", ES_AUTOHSCROLL, ID_OPTION_EDIT);
            g_run = create(L"BUTTON", L"▶  Run tool", BS_OWNERDRAW, ID_RUN);
            g_output = create(L"EDIT", L"", ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL, ID_OUTPUT);
            g_status = create(L"STATIC", L"", 0, ID_STATUS);

            g_settingsTitle = create(L"STATIC", L"Settings", 0, ID_SETTINGS_TITLE);
            g_langEn = create(L"BUTTON", L"English", BS_OWNERDRAW, ID_LANG_EN);
            g_langIt = create(L"BUTTON", L"Italiano", BS_OWNERDRAW, ID_LANG_IT);
            g_autostart = create(L"BUTTON", L"Start with Windows", BS_AUTOCHECKBOX, ID_AUTOSTART);
            g_startMin = create(L"BUTTON", L"Start minimized in tray", BS_AUTOCHECKBOX, ID_START_MIN);
            g_closeTray = create(L"BUTTON", L"Close hides to tray", BS_AUTOCHECKBOX, ID_CLOSE_TRAY);
            g_notifications = create(L"BUTTON", L"Notifications", BS_AUTOCHECKBOX, ID_NOTIFICATIONS);
            g_settingsList = create(L"LISTBOX", nullptr, WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT, ID_SETTINGS_LIST);
            g_settingsShortcut = create(L"EDIT", L"", ES_AUTOHSCROLL, ID_SETTINGS_SHORTCUT);
            g_settingsApply = create(L"BUTTON", L"Apply shortcut", BS_OWNERDRAW, ID_SETTINGS_APPLY);
            g_settingsReset = create(L"BUTTON", L"Reset all shortcuts", BS_OWNERDRAW, ID_SETTINGS_RESET);

            for (HWND control : {g_search, g_description, g_shortcutEdit, g_optionEdit, g_settingsShortcut}) {
                SendMessageW(control, WM_SETFONT, (WPARAM)g_bodyFont, TRUE);
                SendMessageW(control, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELONG(12, 12));
            }
            SendMessageW(g_title, WM_SETFONT, (WPARAM)g_titleFont, TRUE);
            SendMessageW(g_settingsTitle, WM_SETFONT, (WPARAM)g_titleFont, TRUE);
            for (HWND control : {g_shortcutLabel, g_optionLabel, g_status, g_enabled, g_autostart,
                                 g_startMin, g_closeTray, g_notifications, g_settingsList}) {
                SendMessageW(control, WM_SETFONT, (WPARAM)g_smallFont, TRUE);
            }
            SendMessageW(g_output, WM_SETFONT, (WPARAM)g_monoFont, TRUE);
            SendMessageW(g_output, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELONG(12, 12));

            SendMessageW(g_autostart, BM_SETCHECK, g_autostartEnabled ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(g_startMin, BM_SETCHECK, g_startMinimized ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(g_closeTray, BM_SETCHECK, g_closeToTray ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(g_notifications, BM_SETCHECK, g_notificationsEnabled ? BST_CHECKED : BST_UNCHECKED, 0);

            memset(&g_tray, 0, sizeof(g_tray));
            g_tray.cbSize = sizeof(g_tray);
            g_tray.hWnd = hwnd;
            g_tray.uID = 1;
            g_tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
            g_tray.uCallbackMessage = WM_TRAYICON;
            g_tray.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
            wcscpy(g_tray.szTip, L"ToolboxUltimate — background tools");
            Shell_NotifyIconW(NIM_ADD, &g_tray);
            AddClipboardFormatListener(hwnd);
            RegisterAllHotkeys();
            SetTimer(hwnd, 3999, 500, nullptr);

            RefreshTexts();
            RebuildList();
            RebuildSettingsList();
            SelectTool(0);
            Layout();
            return 0;
        }
        case WM_SIZE:
            Layout();
            return 0;
        case WM_GETMINMAXINFO: {
            auto* info = (MINMAXINFO*)lParam;
            info->ptMinTrackSize.x = 1080;
            info->ptMinTrackSize.y = 720;
            return 0;
        }
        case WM_HOTKEY: {
            int index = (int)wParam - HOTKEY_BASE;
            if (index >= 0 && index < 50) {
                g_selectedTool = index;
                SetWindowTextW(g_optionEdit, kTools[index].defaultOption);
                RunTool(index, true);
            }
            return 0;
        }
        case WM_CLIPBOARDUPDATE: {
            if (g_ignoreClipboard) {
                g_ignoreClipboard = false;
                return 0;
            }
            std::wstring text = Trim(ClipboardText());
            if (!text.empty() && text.size() < 2000) {
                g_clipboardHistory.erase(
                    std::remove(g_clipboardHistory.begin(), g_clipboardHistory.end(), text),
                    g_clipboardHistory.end());
                g_clipboardHistory.insert(g_clipboardHistory.begin(), text);
                if (g_clipboardHistory.size() > 30) g_clipboardHistory.resize(30);
            }
            return 0;
        }
        case WM_TIMER: {
            switch (wParam) {
                case 3001:
                    KillTimer(hwnd, 3001);
                    Notify(L"ToolboxUltimate", L(L"Pomodoro complete. Take a break.", L"Pomodoro finito. Fai una pausa."));
                    SetStatus(L(L"Pomodoro complete", L"Pomodoro finito"), true);
                    break;
                case 3002:
                    KillTimer(hwnd, 3002);
                    Notify(L"ToolboxUltimate", L(L"Timer finished.", L"Timer finito."));
                    SetStatus(L(L"Timer finished", L"Timer finito"), true);
                    break;
                case 3003:
                    Notify(L"ToolboxUltimate", L(L"Break time: look away and stretch.", L"Pausa: guarda lontano e allungati."));
                    break;
                case 3004: {
                    POINT pt;
                    GetCursorPos(&pt);
                    SetCursorPos(pt.x + 1, pt.y);
                    SetCursorPos(pt.x, pt.y);
                    break;
                }
                case 3005: {
                    INPUT inputs[2]{};
                    inputs[0].type = INPUT_MOUSE;
                    inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
                    inputs[1].type = INPUT_MOUSE;
                    inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
                    SendInput(2, inputs, sizeof(INPUT));
                    break;
                }
                case 3006:
                    KillTimer(hwnd, 3006);
                    g_sleepScheduled = false;
                    SetSuspendState(FALSE, FALSE, FALSE);
                    break;
                case 3007: {
                    KillTimer(hwnd, 3007);
                    g_shutdownScheduled = false;
                    HANDLE token = nullptr;
                    if (OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) {
                        TOKEN_PRIVILEGES privileges{};
                        LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME, &privileges.Privileges[0].Luid);
                        privileges.PrivilegeCount = 1;
                        privileges.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
                        AdjustTokenPrivileges(token, FALSE, &privileges, 0, nullptr, nullptr);
                        CloseHandle(token);
                    }
                    ExitWindowsEx(EWX_SHUTDOWN | EWX_FORCEIFHUNG, SHTDN_REASON_MAJOR_OTHER);
                    break;
                }
                case 3999: {
                    HWND foreground = GetForegroundWindow();
                    if (foreground && foreground != hwnd && IsWindowVisible(foreground)) {
                        g_lastForeground = foreground;
                    }
                    break;
                }
            }
            return 0;
        }
        case WM_TRAYICON:
            if (lParam == WM_LBUTTONDBLCLK || lParam == WM_LBUTTONUP) {
                ShowMain();
            } else if (lParam == WM_RBUTTONUP) {
                POINT pt;
                GetCursorPos(&pt);
                HMENU menu = CreatePopupMenu();
                AppendMenuW(menu, MF_STRING, ID_TRAY_OPEN, L(L"Open Toolbox", L"Apri Toolbox").c_str());
                AppendMenuW(menu, MF_STRING, ID_TRAY_SETTINGS, L(L"Settings", L"Impostazioni").c_str());
                AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
                AppendMenuW(menu, MF_STRING, ID_TRAY_EXIT, L(L"Exit", L"Esci").c_str());
                SetForegroundWindow(hwnd);
                TrackPopupMenu(menu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, nullptr);
                DestroyMenu(menu);
            }
            return 0;
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if (id == ID_TRAY_OPEN) ShowMain();
            else if (id == ID_TRAY_SETTINGS) {
                g_showSettings = true;
                ShowMain(true);
                RebuildSettingsList();
                Layout();
            } else if (id == ID_TRAY_EXIT) {
                g_exiting = true;
                DestroyWindow(hwnd);
            } else if (id == ID_TOOLS_BTN) {
                g_showSettings = false;
                Layout();
            } else if (id == ID_SETTINGS_BTN) {
                g_showSettings = true;
                RebuildSettingsList();
                Layout();
            } else if (id == ID_SEARCH && code == EN_CHANGE) {
                RebuildList();
            } else if (id == ID_LIST && code == LBN_SELCHANGE) {
                int item = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
                if (item != LB_ERR) {
                    SelectTool((int)SendMessageW(g_list, LB_GETITEMDATA, item, 0));
                }
            } else if (id == ID_RUN) {
                RunTool(g_selectedTool, false);
            } else if (id == ID_SHORTCUT_APPLY) {
                ApplyShortcut(g_selectedTool, Trim(GetText(g_shortcutEdit)));
            } else if (id == ID_ENABLED) {
                g_hotkeyEnabled[g_selectedTool] =
                    SendMessageW(g_enabled, BM_GETCHECK, 0, 0) == BST_CHECKED;
                SaveSettings();
                RegisterAllHotkeys();
                RebuildList();
                RebuildSettingsList();
            } else if (id == ID_LANG_EN || id == ID_LANG_IT) {
                g_italian = id == ID_LANG_IT;
                SaveSettings();
                RefreshTexts();
                RebuildList();
                RebuildSettingsList();
                SelectTool(g_selectedTool);
                g_showSettings = true;
                Layout();
            } else if (id == ID_AUTOSTART) {
                g_autostartEnabled = SendMessageW(g_autostart, BM_GETCHECK, 0, 0) == BST_CHECKED;
                SetAutostart(g_autostartEnabled);
                SaveSettings();
            } else if (id == ID_START_MIN) {
                g_startMinimized = SendMessageW(g_startMin, BM_GETCHECK, 0, 0) == BST_CHECKED;
                SaveSettings();
            } else if (id == ID_CLOSE_TRAY) {
                g_closeToTray = SendMessageW(g_closeTray, BM_GETCHECK, 0, 0) == BST_CHECKED;
                SaveSettings();
            } else if (id == ID_NOTIFICATIONS) {
                g_notificationsEnabled = SendMessageW(g_notifications, BM_GETCHECK, 0, 0) == BST_CHECKED;
                SaveSettings();
            } else if (id == ID_SETTINGS_LIST && code == LBN_SELCHANGE) {
                int item = (int)SendMessageW(g_settingsList, LB_GETCURSEL, 0, 0);
                if (item != LB_ERR) {
                    int toolIndex = (int)SendMessageW(g_settingsList, LB_GETITEMDATA, item, 0);
                    SetWindowTextW(g_settingsShortcut, g_shortcuts[toolIndex].c_str());
                }
            } else if (id == ID_SETTINGS_APPLY) {
                int item = (int)SendMessageW(g_settingsList, LB_GETCURSEL, 0, 0);
                if (item != LB_ERR) {
                    int toolIndex = (int)SendMessageW(g_settingsList, LB_GETITEMDATA, item, 0);
                    ApplyShortcut(toolIndex, Trim(GetText(g_settingsShortcut)));
                }
            } else if (id == ID_SETTINGS_RESET) {
                for (int i = 0; i < 50; i++) {
                    g_shortcuts[i] = DefaultShortcut(i);
                    g_hotkeyEnabled[i] = true;
                }
                SaveSettings();
                RegisterAllHotkeys();
                RebuildList();
                RebuildSettingsList();
                SelectTool(g_selectedTool);
                g_showSettings = true;
                Layout();
            }
            return 0;
        }
        case WM_DRAWITEM: {
            auto* item = (DRAWITEMSTRUCT*)lParam;
            if (item->CtlID == ID_LIST) DrawListItem(item);
            else DrawOwnerButton(item);
            return TRUE;
        }
        case WM_CTLCOLORSTATIC: {
            HDC dc = (HDC)wParam;
            SetBkMode(dc, TRANSPARENT);
            HWND ctrl = (HWND)lParam;
            SetTextColor(dc, ctrl == g_title || ctrl == g_settingsTitle ? RGB(248, 248, 250) :
                             ctrl == g_description ? RGB(165, 165, 175) : RGB(150, 150, 160));
            return (LRESULT)g_panelBrush;
        }
        case WM_CTLCOLOREDIT: {
            HDC dc = (HDC)wParam;
            SetBkColor(dc, RGB(28, 28, 31));
            SetTextColor(dc, RGB(245, 245, 247));
            return (LRESULT)g_inputBrush;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC dc = (HDC)wParam;
            SetBkColor(dc, RGB(24, 24, 27));
            SetTextColor(dc, RGB(245, 245, 247));
            return (LRESULT)g_panelBrush;
        }
        case WM_CTLCOLORBTN: {
            HDC dc = (HDC)wParam;
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(235, 235, 240));
            return (LRESULT)g_panelBrush;
        }
        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(hwnd, &paint);
            PaintBackground(dc);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_ERASEBKGND:
            return TRUE;
        case WM_CLOSE:
            if (g_closeToTray && !g_exiting) {
                ShowWindow(hwnd, SW_HIDE);
                Notify(L"ToolboxUltimate",
                       L(L"Still running in the tray. Global shortcuts remain active.",
                         L"Resta attiva nella tray. Le scorciatoie globali restano attive."));
                return 0;
            }
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            for (int i = 0; i < 50; i++) UnregisterHotKey(hwnd, HOTKEY_BASE + i);
            RemoveClipboardFormatListener(hwnd);
            Shell_NotifyIconW(NIM_DELETE, &g_tray);
            if (g_magnifier) SetMagnifier(false);
            SetThreadExecutionState(ES_CONTINUOUS);
            DeleteObject(g_titleFont);
            DeleteObject(g_headingFont);
            DeleteObject(g_bodyFont);
            DeleteObject(g_smallFont);
            DeleteObject(g_buttonFont);
            DeleteObject(g_monoFont);
            DeleteObject(g_bgBrush);
            DeleteObject(g_panelBrush);
            DeleteObject(g_inputBrush);
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

bool HandleKeyboard(MSG* msg) {
    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    if (msg->message == WM_KEYDOWN && ctrl && (msg->wParam == 'F' || msg->wParam == 'K')) {
        SetFocus(g_search);
        SendMessageW(g_search, EM_SETSEL, 0, -1);
        return true;
    }
    if (msg->message == WM_KEYDOWN && ctrl && msg->wParam == VK_RETURN && !g_showSettings) {
        RunTool(g_selectedTool, false);
        return true;
    }
    return false;
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR commandLine, int showCommand) {
    SetProcessDPIAware();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    GdiplusStartupInput gdiplusInput;
    GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr);
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    LoadSettings();

    const wchar_t* className = L"ToolboxUltimateV2Window";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    RegisterClassW(&wc);

    DWORD style = WS_OVERLAPPEDWINDOW;
    RECT rect{0, 0, 1220, 780};
    AdjustWindowRect(&rect, style, FALSE);
    g_window = CreateWindowExW(0, className, L"ToolboxUltimate", style,
                               CW_USEDEFAULT, CW_USEDEFAULT,
                               rect.right - rect.left, rect.bottom - rect.top,
                               nullptr, nullptr, instance, nullptr);
    if (!g_window) return 1;
    bool minimized = g_startMinimized ||
        (commandLine && wcsstr(commandLine, L"--minimized") != nullptr);
    ShowWindow(g_window, minimized ? SW_HIDE : showCommand);
    UpdateWindow(g_window);
    if (!minimized) SetFocus(g_search);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!HandleKeyboard(&msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    GdiplusShutdown(g_gdiplusToken);
    CoUninitialize();
    return (int)msg.wParam;
}
