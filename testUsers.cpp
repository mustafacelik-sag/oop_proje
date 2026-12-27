// testUsers.cpp
// Mustafa Çelik [11:19, 26.12.2026, User, Student ve Instructor testleri yazıldı]

#include "Student.h"
#include "Instructor.h"
using namespace std;

int failed = 0;

// Sonucu ekrana yazar, hatalı testleri sayar.
void check(string testName, bool result) {
    cout << (result ? "[OK]   " : "[HATA] ") << testName << endl;
    if (!result) failed++;
}

void testStudent() {
    Student s(1001, "Ali Kaya", "akaya", "12345", 30);
    check("Öğrenci numarası", s.getID() == 1001);
    check("Öğrenci adı", s.getName() == "Ali Kaya");
    check("Kredi sınırı", s.getMaxCredits() == 30);
    check("Öğrenci rolü", s.getRole() == "Student");
    s.printProperties();
}

void testInstructor() {
    Instructor i(1, "Zeynep Arslan", "zarslan", "abc", "Dr.");
    check("Unvan", i.getTitle() == "Dr.");
    check("Öğretim elemanı rolü", i.getRole() == "Instructor");
    i.printProperties();
}

void testLogin() {
    Student s(1001, "Ali Kaya", "akaya", "12345");
    check("Doğru giriş", s.checkAccount("akaya", "12345"));
    check("Yanlış şifre", !s.checkAccount("akaya", "11111"));
    check("Yanlış kullanıcı adı", !s.checkAccount("ali", "12345"));
}

// User pointer'ı üzerinden doğru sınıfın fonksiyonu çağrılıyor mu?
void testPolymorphism() {
    User* u1 = new Student(1002, "Ayşe Demir", "ademir", "123");
    User* u2 = new Instructor(2, "Can Yıldız", "cyildiz", "123", "Prof. Dr.");
    check("Polymorphism - Student", u1->getRole() == "Student");
    check("Polymorphism - Instructor", u2->getRole() == "Instructor");
    delete u1;
    delete u2;
}

// Hatalı bilgilerle nesne oluşturulursa exception gelmeli.
void testInvalid() {
    bool caught = false;
    try { Student s(1003, "", "user", "123"); }
    catch (const invalid_argument&) { caught = true; }
    check("Boş isim reddedildi", caught);

    caught = false;
    try { Student s(-5, "Ali", "user", "123"); }
    catch (const invalid_argument&) { caught = true; }
    check("Negatif numara reddedildi", caught);

    caught = false;
    try { Student s(1003, "Ali", "user", "123", 0); }
    catch (const invalid_argument&) { caught = true; }
    check("Sıfır kredi sınırı reddedildi", caught);
}

int main() {
    testStudent();
    testInstructor();
    testLogin();
    testPolymorphism();
    testInvalid();

    if (failed == 0) cout << "\nBütün testler geçti." << endl;
    else cout << "\nHatalı test sayısı: " << failed << endl;
    return failed;
}
