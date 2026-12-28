/**
 * @file test_course_enrollment.cpp
 * @author Emir Taha Aydın
 * @date 27.12.2026
 * @brief Course ve Enrollment sınıflarının yaşam döngüsü, kayıt/kapasite/ağırlık
 *        kuralları ve not kesinleştirme senaryolarını doğrulayan birim test programı.
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

#include "Course.h"
#include "Enrollment.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

int main() {
    std::cout << "=== COURSE & ENROLLMENT BIRIM TESTLERI BASLIYOR ===\n\n";

    // Test için örnek öğretim elemanı ve öğrenciler
    Instructor inst(100, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
    Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
    Student s3(1003, "Mehmet Can", "mcan", "12345", 30);

    // -------------------------------------------------------------------------
    // TEST 1: Ders oluşturma, kayıt, mükerrer kayıt ve kapasite kontrolü (Kural 1)
    // -------------------------------------------------------------------------
    std::cout << "[TEST 1] Kayit ve Kapasite Kurallari\n";
    Course ntp(101, "Nesne Tabanli Programlama I", 4, 2, &inst, new LetterGrading());
    ntp.printProperties();

    ntp.enroll(&s1);
    ntp.enroll(&s2);
    std::cout << "- Ali Kaya ve Ayse Demir basariyla kaydedildi.\n";

    // Mükerrer kayıt denemesi
    try {
        ntp.enroll(&s1);
        assert(false && "Mukerrer kayit engellenmeliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Mukerrer Kayit): " << e.what() << "\n";
    }

    // Kapasite aşımı denemesi (kapasite = 2)
    try {
        ntp.enroll(&s3);
        assert(false && "Kapasite asimi engellenmeliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Kapasite Dolu): " << e.what() << "\n";
    }

    // Dersi bırakıp tekrar kaydolma testi
    ntp.drop(1002);
    ntp.enroll(&s2);
    std::cout << "- Ders birakma (drop) ve yeniden kayit basarili.\n\n";

    // -------------------------------------------------------------------------
    // TEST 2: Değerlendirme ağırlık kuralları (Kural 3)
    // -------------------------------------------------------------------------
    std::cout << "[TEST 2] Degerlendirme Agirlik Kurallari\n";
    ntp.addAssessment(new Exam("Vize", 30.0, 0.0));
    ntp.addAssessment(new Homework("Odev", 20.0, 10.0));

    // Toplam ağırlık 50 iken not girişini başlatma denemesi
    try {
        ntp.startGrading();
        assert(false && "Agirlik 100 olmadan not girisi baslamamaliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Eksik Agirlik = 50): " << e.what() << "\n";
    }

    // Toplam ağırlığı 100'ün üzerine çıkarma denemesi (50 + 60 = 110)
    Exam* invalidExam = new Exam("FazlaSinav", 60.0, 0.0);
    try {
        ntp.addAssessment(invalidExam);
        assert(false && "Agirlik 100'u asmamaliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Agirlik > 100): " << e.what() << "\n";
        delete invalidExam; // Kural ihlalinde Course sahipliği almadığı için temizlenir
    }

    // Yönergedeki örnek: Final (%50, minScore = 40) ile toplamı 100'e tamamlama
    ntp.addAssessment(new Exam("Final", 50.0, 40.0));
    ntp.startGrading();
    assert(ntp.getStatus() == CourseStatus::Grading);
    std::cout << "- Toplam agirlik 100 oldu, ders Grading durumuna gecti.\n\n";

    // -------------------------------------------------------------------------
    // TEST 3: Durum geçişi kısıtları ve geçersiz not denetimi (Kural 4)
    // -------------------------------------------------------------------------
    std::cout << "[TEST 3] Grading Durumu Kisitlari ve Not Girisi\n";
    try {
        ntp.enroll(&s3);
        assert(false && "Grading durumunda kayit yapilamamaliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Grading'de Kayit): " << e.what() << "\n";
    }

    // Yönergedeki örnek notlar:
    // Ali Kaya: Vize 70, Ödev 8/10, Final 60 -> 21 + 16 + 30 = 67.00 -> DC
    ntp.enterScore(1001, 0, 70.0);
    ntp.enterScore(1001, 1, 8.0);
    ntp.enterScore(1001, 2, 60.0);

    // Ayşe Demir: Vize 85, Ödev 10/10, Final 35 (<40 baraj altı!) -> 63.00 -> FF
    ntp.enterScore(1002, 0, 85.0);
    ntp.enterScore(1002, 1, 10.0);
    ntp.enterScore(1002, 2, 35.0);

    // Geçersiz not girişi denemesi (10 üzerinden ödeve 15 verme)
    try {
        ntp.enterScore(1001, 1, 15.0);
        assert(false && "Gecersiz not reddedilmeliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Gecersiz Not = 15/10): " << e.what() << "\n";
    }
    // Kural ihlali önceki veriyi bozmamış olmalı (Ali'nin ödev notu hala 8.0 olmalı)
    assert(std::abs(ntp.getEnrollment(1001)->getScore(1) - 8.0) < 1e-6);

    // -------------------------------------------------------------------------
    // TEST 4: Not kesinleştirme ve tablo çıktısı (Grading -> Finalized)
    // -------------------------------------------------------------------------
    std::cout << "\n[TEST 4] Not Kesinlestirme ve Not Listesi\n";
    ntp.finalizeGrades();
    assert(ntp.getStatus() == CourseStatus::Finalized);
    assert(ntp.getEnrollment(1001)->getLetterGrade() == "DC");
    assert(ntp.getEnrollment(1002)->getLetterGrade() == "FF");

    ntp.printGradeList();

    // Finalized sonrasında not değiştirme denemesi
    try {
        ntp.enterScore(1001, 0, 95.0);
        assert(false && "Finalized durumunda not girilememeliydi!");
    } catch (const std::exception& e) {
        std::cout << "- Beklenen Hata (Finalized Sonrasi Not Girisi): " << e.what() << "\n";
    }

    // -------------------------------------------------------------------------
    // TEST 5: Bonuslu Project (100 tavan sınırı) ve PassFailGrading (YT / YZ)
    // -------------------------------------------------------------------------
    std::cout << "\n[TEST 5] Bonus Puan (100 Tavan) ve PassFailGrading Testi\n";
    Course seminer(102, "Muhendislik Semineri", 2, 10, &inst, new PassFailGrading());
    seminer.enroll(&s1);
    seminer.enroll(&s3); // Mehmet Can'a hiç not girmeyeceğiz (girilmeyen not = 0 -> YZ)

    // %100 ağırlıklı, +15 bonus limitli proje
    seminer.addAssessment(new Project("Donem Projesi", 100.0, 15.0));
    seminer.startGrading();

    // Ali Kaya 112 puan alıyor -> ortalama 100.00'da tavan yapmalı ve YT almalı
    seminer.enterScore(1001, 0, 112.0);
    seminer.finalizeGrades();

    assert(std::abs(seminer.getEnrollment(1001)->getAverage() - 100.0) < 1e-6);
    assert(seminer.getEnrollment(1001)->getLetterGrade() == "YT");
    assert(seminer.getEnrollment(1003)->getLetterGrade() == "YZ");

    seminer.printGradeList();

    std::cout << "\n=== TUM TESTLER BASARIYLA TAMAMLANDI ===\n";
    return 0;
}