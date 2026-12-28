// main.cpp
// Mustafa Çelik [15:28, 28.12.2026, örnek veriler ve ana menü yazıldı]

#include "Department.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <cstdlib>
#include <iostream>
using namespace std;

// Programı denemek için örnek kullanıcılar ve dersler.
// new ile oluşturulan nesneleri Department ve Course kendi destructor'larında siliyor.
// Her derse ayrı policy veriyoruz, çünkü her ders kendi policy'sini siliyor.
void loadSampleData(Department& dept) {
    Instructor* zeynep = new Instructor(1, "Zeynep Arslan", "zarslan", "12345", "Dr.");
    Instructor* can = new Instructor(2, "Can Yıldız", "cyildiz", "12345", "Prof. Dr.");
    dept.addUser(zeynep);
    dept.addUser(can);

    Student* ali = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* ayse = new Student(1002, "Ayşe Demir", "ademir", "12345", 30);
    Student* burak = new Student(1003, "Burak Şahin", "bsahin", "12345", 30);
    Student* elif = new Student(1004, "Elif Çetin", "ecetin", "12345", 4); // kredi sınırını denemek için
    Student* deniz = new Student(1005, "Deniz Koç", "dkoc", "12345", 30);
    dept.addUser(ali);
    dept.addUser(ayse);
    dept.addUser(burak);
    dept.addUser(elif);
    dept.addUser(deniz);

    // 101: notları kesinleşmiş ders
    Course* oop = new Course(101, "Nesne Tabanlı Programlama I", 4, 30, zeynep, new LetterGrading());
    dept.addCourse(oop);
    oop->addAssessment(new Exam("Vize", 30, 0));
    oop->addAssessment(new Homework("Ödev", 20, 10));
    oop->addAssessment(new Exam("Final", 50, 40));
    dept.enroll(ali, 101);
    dept.enroll(ayse, 101);
    oop->startGrading();
    oop->enterScore(1001, 0, 70);
    oop->enterScore(1001, 1, 8);
    oop->enterScore(1001, 2, 60);
    oop->enterScore(1002, 0, 85);
    oop->enterScore(1002, 1, 10);
    oop->enterScore(1002, 2, 35); // final barajının altında, FF alıyor
    oop->finalizeGrades();

    // 102: kayıtlara açık ders
    Course* data = new Course(102, "Veri Yapıları", 5, 30, can, new LetterGrading());
    dept.addCourse(data);
    data->addAssessment(new Exam("Vize", 30, 0));
    data->addAssessment(new Project("Dönem Projesi", 30, 10));
    data->addAssessment(new Exam("Final", 40, 45));
    dept.enroll(ali, 102);

    // 103: kontenjanı dolu ders
    Course* seminar = new Course(103, "Mühendislik Semineri", 2, 1, can, new PassFailGrading());
    dept.addCourse(seminar);
    seminar->addAssessment(new Homework("Ödev 1", 25, 10));
    seminar->addAssessment(new Homework("Ödev 2", 25, 10));
    seminar->addAssessment(new Project("Sunum", 50, 0));
    dept.enroll(burak, 103);

    // 104: not girişi başlamış ders
    Course* logic = new Course(104, "Mantık Devreleri", 4, 30, zeynep, new LetterGrading());
    dept.addCourse(logic);
    logic->addAssessment(new Exam("Vize", 40, 0));
    logic->addAssessment(new Homework("Ödev", 10, 100));
    logic->addAssessment(new Exam("Final", 50, 35));
    dept.enroll(burak, 104);
    dept.enroll(deniz, 104);
    logic->startGrading();
    logic->enterScore(1003, 0, 55);
}

// Kullanıcı bulunursa kendi menüsü açılır.
// Student mı Instructor mı olduğuna bakmıyoruz, showMenu virtual olduğu için doğrusu çalışıyor.
void login(Department& dept) {
    string username, password;
    cout << "\nKullanıcı adını giriniz: ";
    getline(cin, username);
    cout << "Şifreyi giriniz: ";
    getline(cin, password);

    User* user = dept.login(username, password);
    string role = user->getRole() == "Student" ? "Öğrenci" : "Öğretim Elemanı";
    cout << "Hoş geldiniz, " << user->getName() << " (" << role << ")" << endl;
    user->showMenu(dept);
}

void listCourses(Department& dept) {
    cout << endl;
    vector<Course*> courses = dept.getCourses();
    for (size_t i = 0; i < courses.size(); i++)
        courses[i]->printProperties();
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul"); // Windows konsolunda Türkçe karakterler için
#endif

    Department dept("Bilgisayar Mühendisliği");
    try {
        loadSampleData(dept);
    }
    catch (const exception& e) {
        cout << "Örnek veriler yüklenemedi: " << e.what() << endl;
        return 1;
    }

    string choice;
    while (choice != "3") {
        cout << "\nAna Menü" << endl;
        cout << "1. Giriş yap" << endl;
        cout << "2. Dersleri listele" << endl;
        cout << "3. Çıkış" << endl;
        cout << "Seçiminiz: ";
        if (!getline(cin, choice))
            break;

        try {
            if (choice == "1") login(dept);
            else if (choice == "2") listCourses(dept);
            else if (choice == "3") cout << "Güle güle." << endl;
            else cout << "Geçersiz seçim." << endl;
        }
        catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
    return 0;
}
