// test_department.cpp
// Mustafa Çelik [12:47, 28.12.2026, Department testleri ve uçtan uca senaryo yazıldı]

#include "Department.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include <iostream>
using namespace std;

int failed = 0;

// Sonucu ekrana yazar, hatalı testleri sayar.
void check(string testName, bool result) {
    cout << (result ? "[OK]   " : "[HATA] ") << testName << endl;
    if (!result) failed++;
}

// Kayıt reddedilirse true döner.
bool enrollFails(Department& d, Student* s, int courseID) {
    try { d.enroll(s, courseID); }
    catch (const exception&) { return true; }
    return false;
}

// Kullanıcı eklenemezse true döner. Eklenemeyen nesneyi bizim silmemiz gerekiyor.
bool addUserFails(Department& d, User* u) {
    try { d.addUser(u); }
    catch (const exception&) { delete u; return true; }
    return false;
}

int main() {
    Department d("Bilgisayar Mühendisliği");
    Instructor* hoca = new Instructor(1, "Zeynep Arslan", "zarslan", "abc", "Dr.");
    Student* ali = new Student(1001, "Ali Kaya", "akaya", "123", 8);
    Student* ayse = new Student(1002, "Ayşe Demir", "ademir", "123", 30);
    d.addUser(hoca);
    d.addUser(ali);
    d.addUser(ayse);
    d.addCourse(new Course(101, "Nesne Tabanlı Programlama I", 4, 2, hoca, new LetterGrading()));
    d.addCourse(new Course(102, "Veri Yapıları", 5, 1, hoca, new LetterGrading()));

    // Giriş
    check("Doğru giriş", d.login("akaya", "123") == ali);
    bool caught = false;
    try { d.login("akaya", "yanlis"); }
    catch (const exception&) { caught = true; }
    check("Yanlış şifre reddedildi", caught);

    // Ders arama
    check("Ders bulundu", d.findCourse(101)->getID() == 101);
    caught = false;
    try { d.findCourse(999); }
    catch (const exception&) { caught = true; }
    check("Olmayan ders bildirildi", caught);

    // Aynı numara, kullanıcı adı veya ders kimliği ikinci kez eklenemez
    check("Aynı numara reddedildi", addUserFails(d, new Student(1001, "Veli", "veli", "123")));
    check("Aynı kullanıcı adı reddedildi", addUserFails(d, new Student(1003, "Veli", "akaya", "123")));
    Course* copy = new Course(101, "Kopya", 3, 5, hoca, new LetterGrading());
    caught = false;
    try { d.addCourse(copy); }
    catch (const exception&) { caught = true; delete copy; }
    check("Aynı ders kimliği reddedildi", caught);

    // Kredi sınırı ve kapasite (Ali'nin sınırı 8)
    d.enroll(ali, 101);
    check("Toplam kredi 4", d.totalCredits(1001) == 4);
    check("Aynı derse ikinci kayıt reddedildi", enrollFails(d, ali, 101));
    check("Kredi sınırı aşılamadı", enrollFails(d, ali, 102));
    check("Reddedilen kayıt krediyi değiştirmedi", d.totalCredits(1001) == 4);
    d.enroll(ayse, 102);
    d.findCourse(101)->drop(1001);
    check("Ders bırakınca kredi düştü", d.totalCredits(1001) == 0);
    check("Dolu derse kayıt reddedildi", enrollFails(d, ali, 102));

    // Uçtan uca: yönergedeki örnek (67.00 -> DC, final 35 olunca FF)
    Course* c = d.findCourse(101);
    d.enroll(ali, 101);
    d.enroll(ayse, 101);
    c->addAssessment(new Exam("Vize", 30, 0));
    c->addAssessment(new Homework("Ödev", 20, 10));
    c->addAssessment(new Exam("Final", 50, 40));
    c->startGrading();
    c->enterScore(1001, 0, 70);
    c->enterScore(1001, 1, 8);
    c->enterScore(1001, 2, 60);
    c->enterScore(1002, 0, 85);
    c->enterScore(1002, 1, 10);
    c->enterScore(1002, 2, 35);
    c->finalizeGrades();
    c->printGradeList();
    check("Ali DC aldı", c->getEnrollment(1001)->getLetterGrade() == "DC");
    check("Ayşe barajdan FF aldı", c->getEnrollment(1002)->getLetterGrade() == "FF");

    if (failed == 0) cout << "\nBütün testler geçti." << endl;
    else cout << "\nHatalı test sayısı: " << failed << endl;
    return failed;
}
