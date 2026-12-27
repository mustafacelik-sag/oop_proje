// Student.h
// Mustafa Çelik [21:34, 25.12.2026, Student sınıfı yazıldı]

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

// Derslere kaydolan kullanıcı.
class Student : public User {
private:
    int maxCredits; // dönemde alabileceği en fazla kredi

    // menüdeki seçenekler
    void listCourses(Department& dept);
    void enrollCourse(Department& dept);
    void dropCourse(Department& dept);
    void showGrades(Department& dept);

public:
    Student(int id, std::string n, std::string user, std::string pass, int maxCr = 30);

    int getMaxCredits() const;

    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
