// User.cpp
// Mustafa Çelik [19:15, 26.12.2026, constructor, hesap kontrolü ve okuma fonksiyonu yazıldı]

#include "User.h"
using namespace std;

User::User(int id, string n, string user, string pass) {
    if (id <= 0)
        throw invalid_argument("Kullanıcı numarası pozitif olmalıdır.");
    if (n == "" || user == "" || pass == "")
        throw invalid_argument("Ad, kullanıcı adı ve şifre boş olamaz.");

    userID = id;
    name = n;
    username = user;
    password = pass;
}

User::~User() {}

int User::getID() const { return userID; }
string User::getName() const { return name; }
string User::getUsername() const { return username; }

bool User::checkAccount(string user, string pass) const {
    return username == user && password == pass;
}

string User::readText(string message) {
    string text;
    cout << message;
    // ws, önceki cin >> işleminden kalan enter karakterini atlar
    if (!getline(cin >> ws, text))
        throw runtime_error("Giriş okunamadı.");
    return text;
}
