// Instructor.h
// Mustafa Çelik [19:44, 27.12.2026, Instructor sınıfı yazıldı]

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Course;

// Ders veren kullanıcı. Sadece kendi dersleri üzerinde işlem yapabilir.
class Instructor : public User {
private:
    std::string title; // unvan (Dr. gibi)

    // ders kimliğini sorar, ders bu hocanın değilse hata fırlatır
    Course* askMyCourse(Department& dept);

    // menüdeki seçenekler
    void showMyCourses(Department& dept);
    void addAssessment(Department& dept);
    void changePolicy(Department& dept);
    void startGrading(Department& dept);
    void enterScore(Department& dept);
    void finalizeGrades(Department& dept);
    void showGradeList(Department& dept);

public:
    Instructor(int id, std::string n, std::string user, std::string pass, std::string t);

    std::string getTitle() const;

    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
