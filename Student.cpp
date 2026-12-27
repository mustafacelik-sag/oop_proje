// Student.cpp
// Mustafa Çelik [19:44, 27.12.2026, öğrenci menüsü ve işlemleri yazıldı]

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Assessment.h"
#include <iomanip>
#include <vector>
using namespace std;

Student::Student(int id, string n, string user, string pass, int maxCr)
    : User(id, n, user, pass) {
    if (maxCr <= 0)
        throw invalid_argument("Kredi sınırı pozitif olmalıdır.");
    maxCredits = maxCr;
}

int Student::getMaxCredits() const { return maxCredits; }

string Student::getRole() const { return "Student"; }

void Student::printProperties() const {
    cout << getID() << " " << getName() << " (Öğrenci) - Kredi sınırı: "
         << maxCredits << endl;
}

// Oturum kapatılana kadar menü tekrar gösterilir.
// Kurallar (kapasite, kredi vs.) Course ve Department içinde kontrol ediliyor,
// kural bozulursa exception geliyor ve burada mesajı yazdırılıyor.
void Student::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 5) {
        cout << "\nÖğrenci Menüsü" << endl;
        cout << "1. Dersleri listele" << endl;
        cout << "2. Derse kaydol" << endl;
        cout << "3. Dersi bırak" << endl;
        cout << "4. Derslerimi ve notlarımı göster" << endl;
        cout << "5. Oturumu kapat" << endl;
        choice = readNumber<int>("Seçiminiz: ");
        cout << endl;

        try {
            if (choice == 1) listCourses(dept);
            else if (choice == 2) enrollCourse(dept);
            else if (choice == 3) dropCourse(dept);
            else if (choice == 4) showGrades(dept);
            else if (choice == 5) cout << "Oturum kapatıldı." << endl;
            else cout << "Geçersiz seçim." << endl;
        }
        catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}

void Student::listCourses(Department& dept) {
    vector<Course*> courses = dept.getCourses();
    for (size_t i = 0; i < courses.size(); i++)
        courses[i]->printProperties();
}

void Student::enrollCourse(Department& dept) {
    int id = readNumber<int>("Ders kimliği: ");
    dept.enroll(this, id);

    Course* c = dept.findCourse(id);
    cout << id << " " << c->getName() << " (" << c->getCredits()
         << " kredi) dersine kaydoldunuz." << endl;
    cout << "Toplam kredi: " << dept.totalCredits(getID()) << "/" << maxCredits << endl;
}

void Student::dropCourse(Department& dept) {
    int id = readNumber<int>("Ders kimliği: ");
    Course* c = dept.findCourse(id);
    c->drop(getID());

    cout << id << " " << c->getName() << " dersini bıraktınız." << endl;
    cout << "Toplam kredi: " << dept.totalCredits(getID()) << "/" << maxCredits << endl;
}

// Bütün derslerin kayıtlarına bakıp sadece bu öğrenciye ait olanları gösterir.
void Student::showGrades(Department& dept) {
    bool found = false;
    cout << fixed << setprecision(2);

    vector<Course*> courses = dept.getCourses();
    for (size_t i = 0; i < courses.size(); i++) {
        Course* c = courses[i];
        vector<Enrollment> enrollments = c->getEnrollments();

        for (size_t j = 0; j < enrollments.size(); j++) {
            if (enrollments[j].getStudent()->getID() != getID())
                continue;

            found = true;
            cout << c->getID() << " " << c->getName() << " (" << c->getCredits()
                 << " kredi)" << endl;

            if (c->getStatus() == CourseStatus::Open) {
                cout << "   Not girişi henüz başlamadı." << endl;
                continue;
            }

            vector<Assessment*> assessments = c->getAssessments();
            vector<double> scores = enrollments[j].getScores();
            for (size_t k = 0; k < assessments.size() && k < scores.size(); k++)
                cout << "   " << assessments[k]->getName() << ": " << scores[k] << endl;

            // ortalama ve harf notu ancak ders kesinleşince belli oluyor
            if (c->getStatus() == CourseStatus::Finalized)
                cout << "   Ortalama: " << enrollments[j].getAverage()
                     << "  Harf: " << enrollments[j].getLetterGrade() << endl;
            else
                cout << "   Notlar henüz kesinleşmedi." << endl;
        }
    }

    if (!found)
        cout << "Kayıtlı olduğunuz ders yok." << endl;
}
