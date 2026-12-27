// User.h
// Mustafa Çelik [19:44, 27.12.2026, User soyut sınıfı yazıldı]

#ifndef USER_H
#define USER_H

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Department; // Department.h ile birbirini include etmesinler diye

// Sisteme giriş yapan herkesin ortak özellikleri burada.
// Abstract class olduğu için User nesnesi oluşturulamaz,
// Student ve Instructor bu sınıftan türetilir.
class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int id, std::string n, std::string user, std::string pass);
    virtual ~User();

    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    bool checkAccount(std::string user, std::string pass) const;

    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;

protected:
    static std::string readText(std::string message);

    // Klavyeden sayı okur, yanlış girilirse tekrar sorar.
    // int ve double için ayrı ayrı yazmamak için template yaptım.
    template <class T>
    static T readNumber(std::string message) {
        while (true) {
            std::stringstream ss(readText(message));
            T value;
            char extra;
            // sayıdan sonra başka karakter varsa (12abc gibi) kabul etme
            if (ss >> value && !(ss >> extra))
                return value;
            std::cout << "Geçersiz giriş, lütfen sayı giriniz." << std::endl;
        }
    }
};

#endif
