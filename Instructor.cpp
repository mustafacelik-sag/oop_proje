// Instructor.cpp
// Mustafa Çelik [04:45, 26.12.2026, öğretim elemanı menüsü ve işlemleri yazıldı]
// Mustafa Çelik [19:10, 28.12.2026, politika değiştirince program kapanırken çökmesi düzeltildi]

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <vector>
using namespace std;

Instructor::Instructor(int id, string n, string user, string pass, string t)
    : User(id, n, user, pass) {
    title = t;
}

string Instructor::getTitle() const { return title; }

string Instructor::getRole() const { return "Instructor"; }

void Instructor::printProperties() const {
    cout << getID() << " " << title << " " << getName() << " (Öğretim Elemanı)" << endl;
}

// Öğrenci menüsüyle aynı mantık: seçim al, işlemi yap, hata gelirse yazdır.
void Instructor::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 8) {
        cout << "\nÖğretim Elemanı Menüsü" << endl;
        cout << "1. Derslerimi göster" << endl;
        cout << "2. Değerlendirme ekle" << endl;
        cout << "3. Notlandırma politikasını değiştir" << endl;
        cout << "4. Not girişini başlat" << endl;
        cout << "5. Not gir" << endl;
        cout << "6. Notları kesinleştir" << endl;
        cout << "7. Not listesini göster" << endl;
        cout << "8. Oturumu kapat" << endl;
        choice = readNumber<int>("Seçiminiz: ");
        cout << endl;

        try {
            if (choice == 1) showMyCourses(dept);
            else if (choice == 2) addAssessment(dept);
            else if (choice == 3) changePolicy(dept);
            else if (choice == 4) startGrading(dept);
            else if (choice == 5) enterScore(dept);
            else if (choice == 6) finalizeGrades(dept);
            else if (choice == 7) showGradeList(dept);
            else if (choice == 8) cout << "Oturum kapatıldı." << endl;
            else cout << "Geçersiz seçim." << endl;
        }
        catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}

Course* Instructor::askMyCourse(Department& dept) {
    int id = readNumber<int>("Ders kimliği: ");
    Course* c = dept.findCourse(id);
    if (c->getInstructor()->getID() != getID())
        throw runtime_error("Bu ders size ait değil.");
    return c;
}

void Instructor::showMyCourses(Department& dept) {
    bool found = false;
    vector<Course*> courses = dept.getCourses();
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i]->getInstructor()->getID() == getID()) {
            courses[i]->printProperties();
            found = true;
        }
    }
    if (!found)
        cout << "Size ait ders yok." << endl;
}

void Instructor::addAssessment(Department& dept) {
    Course* c = askMyCourse(dept);

    int type = readNumber<int>("Tür (1-Sınav, 2-Ödev, 3-Proje): ");
    if (type < 1 || type > 3)
        throw invalid_argument("Geçersiz değerlendirme türü.");

    string name = readText("Adı: ");
    double weight = readNumber<double>("Ağırlığı (%): ");

    Assessment* a;
    if (type == 1)
        a = new Exam(name, weight, readNumber<double>("En düşük geçme notu (yoksa 0): "));
    else if (type == 2)
        a = new Homework(name, weight, readNumber<double>("En yüksek not: "));
    else
        a = new Project(name, weight, readNumber<double>("Ek puan sınırı (yoksa 0): "));

    // ders kabul ederse silme işi artık dersin, kabul etmezse biz siliyoruz
    try {
        c->addAssessment(a);
    }
    catch (...) {
        delete a;
        throw;
    }
    cout << name << " eklendi." << endl;
}

void Instructor::changePolicy(Department& dept) {
    Course* c = askMyCourse(dept);
    int type = readNumber<int>("Politika (1-Harf notu, 2-Geçti/Kaldı): ");

    GradingPolicy* p;
    if (type == 1)
        p = new LetterGrading();
    else if (type == 2)
        p = new PassFailGrading();
    else
        throw invalid_argument("Geçersiz politika.");

    // ders kabul ederse silme işi artık dersin, kabul etmezse biz siliyoruz
    try {
        c->setPolicy(p);
    }
    catch (...) {
        delete p;
        throw;
    }
    cout << "Notlandırma politikası değiştirildi." << endl;
}

void Instructor::startGrading(Department& dept) {
    askMyCourse(dept)->startGrading();
    cout << "Not girişi başladı." << endl;
}

void Instructor::enterScore(Department& dept) {
    Course* c = askMyCourse(dept);
    int studentID = readNumber<int>("Öğrenci numarası: ");

    // değerlendirmeler ekranda 1'den, vector'de 0'dan başlıyor
    vector<Assessment*> assessments = c->getAssessments();
    for (size_t i = 0; i < assessments.size(); i++)
        cout << i + 1 << ". " << assessments[i]->getName() << endl;
    int number = readNumber<int>("Değerlendirme: ");
    if (number < 1 || number > (int)assessments.size())
        throw invalid_argument("Geçersiz değerlendirme numarası.");

    double score = readNumber<double>("Not: ");
    c->enterScore(studentID, number - 1, score);
    cout << "Not kaydedildi." << endl;
}

void Instructor::finalizeGrades(Department& dept) {
    askMyCourse(dept)->finalizeGrades();
    cout << "Notlar kesinleşti." << endl;
}

void Instructor::showGradeList(Department& dept) {
    askMyCourse(dept)->printGradeList();
}