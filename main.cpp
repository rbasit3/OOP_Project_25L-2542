#include <iostream>
#include <SFML/Graphics.hpp>
#include <ctime>
using namespace std;
#include "Person.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include "PatientMenu.h"
#include "DoctorMenu.h"
#include "AdminMenu.h"
 
//Colour Palette (because im a purple girl through and through)
static const sf::Color BG_DARK   (25,  15,  45);   // deep dark purple background
static const sf::Color BG_PANEL  (45,  30,  80);   // card / panel background
static const sf::Color ACCENT     (150, 80, 220);   // vivid purple for buttons
static const sf::Color ACCENT_HOV (180,110, 255);   // hover highlight
static const sf::Color TEXT_LIGHT (240,230,255);    // near-white for body text
static const sf::Color TEXT_HEAD  (210,170,255);    // soft lavender for headings
static const sf::Color INPUT_BG   (60,  40, 100);   // text-field fill
static const sf::Color INPUT_ACT  (80,  55, 130);   // active (focused) field fill
static const sf::Color ERROR_COL  (255, 100, 100);  // red-ish for error messages
static const sf::Color SUCCESS_COL(100, 230, 150);  // green for success
 
//  Helpers
 //round rectangle buttons
static sf::RectangleShape makeButton(float x, float y, float w, float h,
                                      sf::Color fill) {
    sf::RectangleShape btn(sf::Vector2f(w, h));
    btn.setPosition(x, y);
    btn.setFillColor(fill);
    btn.setOutlineColor(sf::Color(200, 160, 255, 120));
    btn.setOutlineThickness(1.5f);
    return btn;
}
 
//Center text horizontally inside a rectangle
static void centerText(sf::Text& t, float rectX, float rectW) {
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(rectX + rectW / 2.f, t.getPosition().y);
}
 
//True if the mouse is currently over a rectangle
static bool hovered(const sf::RectangleShape& r, const sf::RenderWindow& w) {
    sf::Vector2i m = sf::Mouse::getPosition(w);
    return r.getGlobalBounds().contains((float)m.x, (float)m.y);
}
 
//True if left-click just occurred inside rectangle
static bool clicked(const sf::RectangleShape& r, const sf::Event& e) {
    if (e.type != sf::Event::MouseButtonPressed) return false;
    if (e.mouseButton.button != sf::Mouse::Left)  return false;
    return r.getGlobalBounds().contains((float)e.mouseButton.x,
                                         (float)e.mouseButton.y);
}
 
//decorative header bar across the top of the window
static void drawHeader(sf::RenderWindow& win, const sf::Font& font,
                        const char* title) {
    sf::RectangleShape bar(sf::Vector2f(800.f, 70.f));
    bar.setFillColor(sf::Color(60, 30, 110));
    bar.setPosition(0, 0);
    win.draw(bar);
 
    sf::Text t(title, font, 28);
    t.setFillColor(TEXT_HEAD);
    t.setStyle(sf::Text::Bold);
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(400.f, 35.f);
    win.draw(t);
 
    // Thin accent line under header
    sf::RectangleShape line(sf::Vector2f(800.f, 2.f));
    line.setPosition(0, 70.f);
    line.setFillColor(ACCENT);
    win.draw(line);
}
 
//  Screen 1 — Splash
//  Returns false only if the window was closed (exit).
static bool runSplash(sf::RenderWindow& win, const sf::Font& font) {
    // Background gradient approximated with two layered rectangles
    sf::RectangleShape bg(sf::Vector2f(800, 600));
    bg.setFillColor(BG_DARK);
 
    // Decorative blobs
    sf::CircleShape blob1(200.f);
    blob1.setFillColor(sf::Color(80, 30, 150, 60));
    blob1.setPosition(-80.f, 200.f);
 
    sf::CircleShape blob2(160.f);
    blob2.setFillColor(sf::Color(120, 50, 200, 50));
    blob2.setPosition(520.f, 300.f);
 
    // Hospital cross icon (simple two rectangles)
    sf::RectangleShape crossH(sf::Vector2f(60.f, 18.f));
    crossH.setFillColor(TEXT_HEAD);
    crossH.setPosition(370.f, 155.f);
 
    sf::RectangleShape crossV(sf::Vector2f(18.f, 60.f));
    crossV.setFillColor(TEXT_HEAD);
    crossV.setPosition(391.f, 134.f);
 
    // Title
    sf::Text title("MediCore", font, 52);
    title.setFillColor(TEXT_HEAD);
    title.setStyle(sf::Text::Bold);
    {
        sf::FloatRect b = title.getLocalBounds();
        title.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        title.setPosition(400.f, 240.f);
    }
 
    sf::Text sub("Hospital Management System", font, 20);
    sub.setFillColor(sf::Color(180, 150, 220));
    {
        sf::FloatRect b = sub.getLocalBounds();
        sub.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        sub.setPosition(400.f, 295.f);
    }
 
    // Divider line
    sf::RectangleShape divider(sf::Vector2f(300.f, 1.5f));
    divider.setFillColor(sf::Color(150, 100, 220, 150));
    divider.setPosition(250.f, 330.f);
 
    // "Enter System" button
    sf::RectangleShape btn = makeButton(275.f, 370.f, 250.f, 55.f, ACCENT);
 
    sf::Text btnTxt("Enter System", font, 22);
    btnTxt.setFillColor(TEXT_LIGHT);
    btnTxt.setStyle(sf::Text::Bold);
    btnTxt.setPosition(0, 382.f);
    centerText(btnTxt, 275.f, 250.f);
 
    sf::Text footer("v1.0  |  OOP Spring 2026", font, 13);
    footer.setFillColor(sf::Color(130, 110, 160));
    {
        sf::FloatRect b = footer.getLocalBounds();
        footer.setOrigin(b.left + b.width / 2.f, b.top);
        footer.setPosition(400.f, 550.f);
    }
 
    while (win.isOpen()) {
        sf::Event ev;
        while (win.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) { win.close(); return false; }
            if (clicked(btn, ev)) return true;
        }
 
        // Hover effect
        btn.setFillColor(hovered(btn, win) ? ACCENT_HOV : ACCENT);
 
        win.clear(BG_DARK);
        win.draw(bg);
        win.draw(blob1);
        win.draw(blob2);
        win.draw(crossH);
        win.draw(crossV);
        win.draw(title);
        win.draw(sub);
        win.draw(divider);
        win.draw(btn);
        win.draw(btnTxt);
        win.draw(footer);
        win.display();
    }
    return false;
}

//  Screen 2 — Role Selection
//  Returns 1 (Patient), 2 (Doctor), 3 (Admin), 0 (Exit / closed)
static int runRoleSelect(sf::RenderWindow& win, const sf::Font& font) {
    sf::RectangleShape bg(sf::Vector2f(800, 600));
    bg.setFillColor(BG_DARK);
 
    // Panel card
    sf::RectangleShape card = makeButton(150.f, 100.f, 500.f, 400.f, BG_PANEL);
 
    sf::Text prompt("Select your role", font, 26);
    prompt.setFillColor(TEXT_HEAD);
    prompt.setStyle(sf::Text::Bold);
    {
        sf::FloatRect b = prompt.getLocalBounds();
        prompt.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        prompt.setPosition(400.f, 155.f);
    }
    // Role buttons — evenly spaced inside card
    const float BW = 300.f, BH = 52.f, BX = 250.f;
    sf::RectangleShape btnPatient = makeButton(BX, 210.f, BW, BH, ACCENT);
    sf::RectangleShape btnDoctor  = makeButton(BX, 282.f, BW, BH, ACCENT);
    sf::RectangleShape btnAdmin   = makeButton(BX, 354.f, BW, BH, ACCENT);
    sf::RectangleShape btnExit    = makeButton(BX, 430.f, BW, BH,
                                               sf::Color(80, 50, 80));
 
    // Button labels
    struct BtnLabel { sf::RectangleShape* btn; sf::Text txt; };
    auto makeLbl = [&](const char* s, float y) -> sf::Text {
        sf::Text t(s, font, 21);
        t.setFillColor(TEXT_LIGHT);
        t.setStyle(sf::Text::Bold);
        t.setPosition(0, y + 14.f);
        centerText(t, BX, BW);
        return t;
    };
    sf::Text lblPatient = makeLbl("Patient",  210.f);
    sf::Text lblDoctor  = makeLbl("Doctor",   282.f);
    sf::Text lblAdmin   = makeLbl("Admin",    354.f);
    sf::Text lblExit    = makeLbl("Exit",     430.f);
    lblExit.setFillColor(sf::Color(200, 170, 200));
    // Small role icons as coloured circles
    auto dot = [](float x, float y, sf::Color c) {
        sf::CircleShape ci(8.f);
        ci.setFillColor(c);
        ci.setPosition(x, y);
        return ci;
    };
    sf::CircleShape dotP = dot(255.f, 225.f, sf::Color(100,220,180));
    sf::CircleShape dotD = dot(255.f, 297.f, sf::Color(100,180,255));
    sf::CircleShape dotA = dot(255.f, 369.f, sf::Color(255,180,100));
    while (win.isOpen()) {
        sf::Event ev;
        while (win.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) { win.close(); return 0; }
            if (clicked(btnPatient, ev)) return 1;
            if (clicked(btnDoctor,  ev)) return 2;
            if (clicked(btnAdmin,   ev)) return 3;
            if (clicked(btnExit,    ev)) return 0;
        }
        // Hover colours
        btnPatient.setFillColor(hovered(btnPatient, win) ? ACCENT_HOV : ACCENT);
        btnDoctor .setFillColor(hovered(btnDoctor,  win) ? ACCENT_HOV : ACCENT);
        btnAdmin  .setFillColor(hovered(btnAdmin,   win) ? ACCENT_HOV : ACCENT);
        btnExit   .setFillColor(hovered(btnExit,    win)
                                ? sf::Color(110, 70, 110) : sf::Color(80, 50, 80));
 
        win.clear(BG_DARK);
        win.draw(bg);
        drawHeader(win, font, "MediCore Hospital Management System");
        win.draw(card);
        win.draw(prompt);
        win.draw(btnPatient); win.draw(lblPatient); win.draw(dotP);
        win.draw(btnDoctor);  win.draw(lblDoctor);  win.draw(dotD);
        win.draw(btnAdmin);   win.draw(lblAdmin);   win.draw(dotA);
        win.draw(btnExit);    win.draw(lblExit);
        win.display();
    }
    return 0;
}
//  Thin text-input widget
struct InputBox {
    sf::RectangleShape box;
    sf::Text           display;  // what is drawn (masked for password)
    char               buf[128]; // raw input
    int                len;
    bool               focused;
    bool               isPassword;
 
    InputBox() : len(0), focused(false), isPassword(false) { buf[0] = '\0'; }
 
    void init(float x, float y, float w, float h,
              const sf::Font& font, bool pw = false) {
        box = makeButton(x, y, w, h, INPUT_BG);
        box.setOutlineColor(sf::Color(160, 120, 220, 180));
        box.setOutlineThickness(1.5f);
        display.setFont(font);
        display.setCharacterSize(18);
        display.setFillColor(TEXT_LIGHT);
        display.setPosition(x + 10.f, y + 11.f);
        isPassword = pw;
    }
    void handleEvent(const sf::Event& ev) {
        if (!focused) return;
        if (ev.type == sf::Event::TextEntered) {
            unsigned c = ev.text.unicode;
            if (c == 8 && len > 0) {           // backspace
                buf[--len] = '\0';
            } else if (c >= 32 && c < 127 && len < 127) {
                buf[len++] = (char)c;
                buf[len]   = '\0';
            }
        }
    }
    void handleClick(const sf::Event& ev) {
        if (ev.type != sf::Event::MouseButtonPressed) return;
        focused = box.getGlobalBounds().contains((float)ev.mouseButton.x,
                                                  (float)ev.mouseButton.y);
    }
    void update() {
        box.setFillColor(focused ? INPUT_ACT : INPUT_BG);
        box.setOutlineColor(focused
            ? sf::Color(200, 150, 255) : sf::Color(160, 120, 220, 180));
 
        // Build display string
        char shown[128];
        if (isPassword) {
            for (int i = 0; i < len; i++) shown[i] = '*';
            shown[len] = '\0';
        } else {
            for (int i = 0; i <= len; i++) shown[i] = buf[i];
        }
        // Append blinking cursor placeholder when focused
        if (focused) {
            shown[len] = '|'; shown[len+1] = '\0';
        }
        display.setString(shown);
    }
 
    void draw(sf::RenderWindow& w) { w.draw(box); w.draw(display); }
    void clear() { len = 0; buf[0] = '\0'; }
};
//  Screen 3 — Login
//  Returns true on successful authentication, false on exit/close.
//  Sets outID and outRole on success.
static bool runLogin(sf::RenderWindow& win, const sf::Font& font,
                     int role,                      // 1=Patient 2=Doctor 3=Admin
                     Storage<Patient>& patients,
                     Storage<Doctor>&  doctors,
                     Admin&            admin,
                     int& outID) {
    const char* roleName = (role == 1) ? "Patient"
                         : (role == 2) ? "Doctor"
                                       : "Admin";
 
    sf::RectangleShape bg(sf::Vector2f(800, 600));
    bg.setFillColor(BG_DARK);
 
    // Card
    sf::RectangleShape card = makeButton(175.f, 110.f, 450.f, 380.f, BG_PANEL);
 
    // Title inside card
    char cardTitle[60];
    // build: "Patient Login" etc.
    int ti = 0;
    for (int i = 0; roleName[i]; i++) cardTitle[ti++] = roleName[i];
    const char* sfx = " Login";
    for (int i = 0; sfx[i]; i++) cardTitle[ti++] = sfx[i];
    cardTitle[ti] = '\0';
 
    sf::Text titleTxt(cardTitle, font, 26);
    titleTxt.setFillColor(TEXT_HEAD);
    titleTxt.setStyle(sf::Text::Bold);
    {
        sf::FloatRect b = titleTxt.getLocalBounds();
        titleTxt.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        titleTxt.setPosition(400.f, 150.f);
    }
 
    // Labels
    sf::Text lblID("ID:", font, 17);
    lblID.setFillColor(sf::Color(190, 160, 220));
    lblID.setPosition(195.f, 200.f);
 
    sf::Text lblPW("Password:", font, 17);
    lblPW.setFillColor(sf::Color(190, 160, 220));
    lblPW.setPosition(195.f, 272.f);
 
    // Input fields
    InputBox idBox, pwBox;
    idBox.init(195.f, 222.f, 410.f, 38.f, font, false);
    pwBox.init(195.f, 294.f, 410.f, 38.f, font, true);
 
    // Login button
    sf::RectangleShape btnLogin = makeButton(275.f, 355.f, 250.f, 50.f, ACCENT);
    sf::Text lblLogin("Login", font, 21);
    lblLogin.setFillColor(TEXT_LIGHT);
    lblLogin.setStyle(sf::Text::Bold);
    lblLogin.setPosition(0, 367.f);
    centerText(lblLogin, 275.f, 250.f);
 
    // Back button (top-left)
    sf::RectangleShape btnBack = makeButton(15.f, 80.f, 90.f, 32.f,
                                             sf::Color(60, 40, 90));
    sf::Text lblBack("< Back", font, 15);
    lblBack.setFillColor(sf::Color(190, 160, 220));
    lblBack.setPosition(0, 88.f);
    centerText(lblBack, 15.f, 90.f);
 
    // Feedback message
    sf::Text msgTxt("", font, 15);
    msgTxt.setPosition(0, 420.f);
 
    // Attempt counter
    int failCount = 0;
    bool locked   = false;
 
    while (win.isOpen()) {
        sf::Event ev;
        while (win.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) { win.close(); return false; }
 
            if (clicked(btnBack, ev)) return false;
 
            idBox.handleClick(ev);
            pwBox.handleClick(ev);
            idBox.handleEvent(ev);
            pwBox.handleEvent(ev);
 
            if (clicked(btnLogin, ev) && !locked) {
                // Parse ID
                int uid = Validator::parseInt(idBox.buf);
 
                // Authenticate
                bool ok = false;
                if (role == 1) {
                    Patient* p = patients.findByID(uid);
                    ok = p && p->checkPassword(pwBox.buf);
                    if (!ok) FileHandler::logSecurityEvent("Patient", idBox.buf, "FAILED");
                    else     { FileHandler::logSecurityEvent("Patient", idBox.buf, "SUCCESS"); outID = uid; }
                } else if (role == 2) {
                    Doctor* d = doctors.findByID(uid);
                    ok = d && d->checkPassword(pwBox.buf);
                    if (!ok) FileHandler::logSecurityEvent("Doctor", idBox.buf, "FAILED");
                    else     { FileHandler::logSecurityEvent("Doctor", idBox.buf, "SUCCESS"); outID = uid; }
                } else {
                    ok = (admin.getID() == uid) && admin.checkPassword(pwBox.buf);
                    if (!ok) FileHandler::logSecurityEvent("Admin", idBox.buf, "FAILED");
                    else     { FileHandler::logSecurityEvent("Admin", idBox.buf, "SUCCESS"); outID = uid; }
                }
 
                if (ok) {
                    // Brief success flash then return
                    msgTxt.setFillColor(SUCCESS_COL);
                    msgTxt.setString("Login successful!");
                    {
                        sf::FloatRect b = msgTxt.getLocalBounds();
                        msgTxt.setOrigin(b.left + b.width / 2.f, b.top);
                        msgTxt.setPosition(400.f, 420.f);
                    }
                    idBox.update(); pwBox.update();
                    win.clear(BG_DARK); win.draw(bg);
                    drawHeader(win, font, "MediCore Hospital Management System");
                    win.draw(card); win.draw(titleTxt);
                    win.draw(lblID); win.draw(lblPW);
                    idBox.draw(win); pwBox.draw(win);
                    win.draw(btnLogin); win.draw(lblLogin);
                    win.draw(btnBack);  win.draw(lblBack);
                    win.draw(msgTxt);
                    win.display();
                    sf::sleep(sf::milliseconds(600));
                    return true;
                }
 
                // Failed attempt
                failCount++;
                if (failCount >= 3) {
                    locked = true;
                    FileHandler::logSecurityEvent(
                        role == 1 ? "Patient" : role == 2 ? "Doctor" : "Admin",
                        idBox.buf, "LOCKED");
                    msgTxt.setFillColor(ERROR_COL);
                    msgTxt.setString("Account locked. Contact admin.");
                } else {
                    char tmp[80];
                    // build: "Invalid credentials. X attempt(s) left."
                    const char* p1 = "Invalid credentials. ";
                    int ti2 = 0;
                    for (int i = 0; p1[i]; i++) tmp[ti2++] = p1[i];
                    tmp[ti2++] = (char)('0' + (3 - failCount));
                    const char* p2 = " attempt(s) left.";
                    for (int i = 0; p2[i]; i++) tmp[ti2++] = p2[i];
                    tmp[ti2] = '\0';
                    msgTxt.setFillColor(ERROR_COL);
                    msgTxt.setString(tmp);
                }
                {
                    sf::FloatRect b = msgTxt.getLocalBounds();
                    msgTxt.setOrigin(b.left + b.width / 2.f, b.top);
                    msgTxt.setPosition(400.f, 420.f);
                }
                pwBox.clear();
            }
        }
 
        idBox.update();
        pwBox.update();
        btnLogin.setFillColor(locked
            ? sf::Color(80, 60, 80)
            : (hovered(btnLogin, win) ? ACCENT_HOV : ACCENT));
        btnBack.setFillColor(hovered(btnBack, win)
            ? sf::Color(90, 60, 120) : sf::Color(60, 40, 90));
 
        win.clear(BG_DARK);
        win.draw(bg);
        drawHeader(win, font, "MediCore Hospital Management System");
        win.draw(card);
        win.draw(titleTxt);
        win.draw(lblID);
        win.draw(lblPW);
        idBox.draw(win);
        pwBox.draw(win);
        win.draw(btnLogin);
        win.draw(lblLogin);
        win.draw(btnBack);
        win.draw(lblBack);
        win.draw(msgTxt);
        win.display();
    }
    return false;
}
//  Console login helpers
static void loadAllData(Storage<Patient>&      patients,
                         Storage<Doctor>&       doctors,
                         Admin&                 admin,
                         Storage<Appointment>&  appointments,
                         Storage<Bill>&         bills,
                         Storage<Prescription>& prescriptions) {
    try { FileHandler::loadPatients(patients); }
    catch (FileNotFoundException& e) {
        cout << e.what() << " - starting with empty patient list." << endl;
        ofstream f("patients.txt"); f.close();
    }
    try { FileHandler::loadDoctors(doctors); }
    catch (FileNotFoundException& e) {
        cout << e.what() << " - starting with empty doctor list." << endl;
        ofstream f("doctors.txt"); f.close();
    }
    try { FileHandler::loadAdmin(admin); }
    catch (FileNotFoundException& e) {
        cout << e.what() << " - admin not loaded." << endl;
    }
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);
}


 int main(){
    // ---- In-memory stores (no global variables) ----
    Storage<Patient>      patients;
    Storage<Doctor>       doctors;
    Admin                 admin;
    Storage<Appointment>  appointments;
    Storage<Bill>         bills;
    Storage<Prescription> prescriptions;
    // ---- Load all persisted data from .txt files ----
    loadAllData(patients, doctors, admin, appointments, bills, prescriptions);
    // ---- Create SFML window ----
    sf::RenderWindow window(sf::VideoMode(800, 600),
                            "MediCore Hospital Management System",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
 
    // ---- Load font ----
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Warning: arial.ttf not found. Text may not render." << endl;
    }
 
    // ---- Screen 1: Splash ----
    if (!runSplash(window, font)) return 0;
 
    // ---- Main loop: role select → login → console session ----
    while (window.isOpen()) {
        // Screen 2: Role selection
        int role = runRoleSelect(window, font);
        if (role == 0 || !window.isOpen()) break;
 
        // Screen 3: Login (up to 3 attempts handled inside runLogin)
        int loggedInID = -1;
        bool ok = runLogin(window, font, role,
                           patients, doctors, admin, loggedInID);
 
        if (!ok || !window.isOpen()) continue;  // back button or window closed
 
        // ---- Successful login: close SFML window, run console session ----
        window.close();
 
        if (role == 1) {
            Patient* p = patients.findByID(loggedInID);
            if (p) runPatientMenu(*p, patients, doctors,
                                  appointments, bills, prescriptions);
        } else if (role == 2) {
            Doctor* d = doctors.findByID(loggedInID);
            if (d) runDoctorMenu(*d, patients, doctors,
                                 appointments, bills, prescriptions);
        } else {
            runAdminMenu(patients, doctors, appointments, bills, prescriptions);
        }
 
        // Re-open window for another session
        window.create(sf::VideoMode(800, 600),
                      "MediCore Hospital Management System",
                      sf::Style::Titlebar | sf::Style::Close);
        window.setFramerateLimit(60);
        // Font is still valid — no reload needed
 
        // Return to splash after console session ends
        if (!runSplash(window, font)) break;
    }
 
    return 0;
}