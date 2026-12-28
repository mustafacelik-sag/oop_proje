// 4. Uye Mehmet Can Gün
// Tarih: 2026-12-28
// Mustafa Çelik [19:28, 28.12.2026, ayni numara veya kullanici adiyla ikinci kayit engellendi]

#include "Department.h"

#include <stdexcept>
#include <string>
#include <vector>

Department::Department(const std::string& name)
    : name(name) {}

Department::~Department() {
    // Bolume ait dinamik kullanici ve ders nesnelerini temizler.
    for (User* user : users) {
        delete user;
    }
    users.clear();

    for (Course* course : courses) {
        delete course;
    }
    courses.clear();
}

std::string Department::getName() const {
    return name;
}

void Department::addUser(User* user) {
    // Gecersiz kullanici isaretcisini reddeder.
    if (user == nullptr) {
        throw std::invalid_argument("Kullanici nesnesi bos olamaz.");
    }
    // Kullanici numarasi ve kullanici adi benzersiz olmalidir.
    for (User* u : users) {
        if (u->getID() == user->getID()) {
            throw std::invalid_argument("Bu kullanici numarasi zaten kayitli.");
        }
        if (u->getUsername() == user->getUsername()) {
            throw std::invalid_argument("Bu kullanici adi zaten kullaniliyor.");
        }
    }
    users.push_back(user);
}

void Department::addCourse(Course* course) {
    // Gecersiz ders isaretcisini reddeder.
    if (course == nullptr) {
        throw std::invalid_argument("Ders nesnesi bos olamaz.");
    }
    // Ders kimligi benzersiz olmalidir.
    for (Course* c : courses) {
        if (c->getID() == course->getID()) {
            throw std::invalid_argument("Bu ders kimligi zaten kayitli.");
        }
    }
    courses.push_back(course);
}

const std::vector<Course*>& Department::getCourses() const {
    return courses;
}

User* Department::login(const std::string& user, const std::string& pass) {
    // Kimlik bilgilerini dogrulayan kullaniciyi dondurur.
    for (User* u : users) {
        if (u != nullptr && u->checkAccount(user, pass)) {
            return u;
        }
    }
    throw std::runtime_error("Gecersiz kullanici adi veya sifre.");
}

Course* Department::findCourse(int courseID) {
    // ID eslesmezse istisna firlatir.
    for (Course* c : courses) {
        if (c != nullptr && c->getID() == courseID) {
            return c;
        }
    }
    throw std::runtime_error("Belirtilen ID ile ders bulunamadi: " + std::to_string(courseID));
}

void Department::enroll(Student* s, int courseID) {
    // Kredi siniri asiminda durumu degistirmeden istisna firlatir.
    if (s == nullptr) {
        throw std::invalid_argument("Ogrenci nesnesi bos olamaz.");
    }

    Course* course = findCourse(courseID);

    int currentCredits = totalCredits(s->getID());
    if (currentCredits + course->getCredits() > s->getMaxCredits()) {
        throw std::runtime_error("Ogrencinin maksimum kredi siniri asildi.");
    }

    course->enroll(s);
}

int Department::totalCredits(int studentID) const {
    // Ogrencinin kayitli oldugu derslerin toplam kredisini hesaplar.
    int sum = 0;
    for (const Course* c : courses) {
        if (c != nullptr && c->isEnrolled(studentID)) {
            sum += c->getCredits();
        }
    }
    return sum;
}
