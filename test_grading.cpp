/*
 * Dosya: test_grading.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Assessment (Exam, Homework, Project) ve GradingPolicy
 *           (LetterGrading, PassFailGrading) sınıfları için bağımsız
 *           birim test programı.
 */

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "Assessment.h"
#include "Exam.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

namespace {

int passedTests = 0;
int failedTests = 0;

// Koşulu doğrular ve sonucu ekrana yazdırır
void checkCondition(bool condition, const std::string& testName) {
    if (condition) {
        ++passedTests;
        std::cout << "[PASS] " << testName << '\n';
    } else {
        ++failedTests;
        std::cout << "[FAIL] " << testName << '\n';
    }
}

// Kayan noktalı sayıların tolerans içinde eşitliğini kontrol eder
bool almostEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

// Verilen işlemin beklenen türde exception fırlatıp fırlatmadığını sınar
template <typename ExceptionType, typename Func>
void checkThrows(Func fn, const std::string& testName) {
    try {
        fn();
        checkCondition(false, testName + " (beklenen exception fırlatılmadı)");
    } catch (const ExceptionType&) {
        checkCondition(true, testName);
    } catch (const std::exception& e) {
        checkCondition(false, testName + " (farklı exception: " + e.what() + ")");
    }
}

// Polimorfik değerlendirme listesi üzerinden ortalama ve baraj sonucunu hesaplar
double computeStudentResult(const std::vector<Assessment*>& assessments,
                            const std::vector<double>& scores,
                            bool& allPassed) {
    double total = 0.0;
    allPassed = true;

    for (size_t i = 0; i < assessments.size(); ++i) {
        total += assessments[i]->contribution(scores[i]);
        if (!assessments[i]->isPassing(scores[i])) {
            allPassed = false;
        }
    }
    return total;
}

} // namespace

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Değerlendirme ve Notlandırma Birim Testleri ===\n\n";

    // Polimorfik kullanım: Course sınıfındaki gibi taban pointer vektörleri
    std::vector<Assessment*> assessments;
    assessments.push_back(new Exam("Midterm", 30.0));
    assessments.push_back(new Homework("Homework 1", 20.0, 10.0));
    assessments.push_back(new Exam("Final", 50.0, 40.0));

    const GradingPolicy* letterPolicy = new LetterGrading();
    const GradingPolicy* passFailPolicy = new PassFailGrading();

    // 1. PDF'teki sayısal örnekler (Ali Kaya ve Ayşe Demir)
    std::cout << "--- 1. PDF Örnek Senaryoları ---\n";
    std::vector<double> aliScores = {70.0, 8.0, 60.0};
    bool aliPassed = false;
    double aliAvg = computeStudentResult(assessments, aliScores, aliPassed);
    std::string aliLetter = letterPolicy->letterFor(aliAvg, aliPassed);
    std::string aliPF = passFailPolicy->letterFor(aliAvg, aliPassed);

    std::cout << "Ali Kaya   -> Ortalama: " << aliAvg
              << ", Baraj Geçti mi: " << (aliPassed ? "Evet" : "Hayır")
              << ", Harf: " << aliLetter << ", YT/YZ: " << aliPF << '\n';

    checkCondition(almostEqual(aliAvg, 67.00), "Ali Kaya ortalaması 67.00");
    checkCondition(aliPassed, "Ali Kaya tüm barajları geçti");
    checkCondition(aliLetter == "DC", "Ali Kaya harf notu DC");
    checkCondition(aliPF == "YT", "Ali Kaya YT/YZ sonucu YT");

    std::vector<double> ayseScores = {85.0, 10.0, 35.0};
    bool aysePassed = false;
    double ayseAvg = computeStudentResult(assessments, ayseScores, aysePassed);
    std::string ayseLetter = letterPolicy->letterFor(ayseAvg, aysePassed);
    std::string aysePF = passFailPolicy->letterFor(ayseAvg, aysePassed);

    std::cout << "Ayşe Demir -> Ortalama: " << ayseAvg
              << ", Baraj Geçti mi: " << (aysePassed ? "Evet" : "Hayır")
              << ", Harf: " << ayseLetter << ", YT/YZ: " << aysePF << '\n';

    checkCondition(almostEqual(ayseAvg, 63.00), "Ayşe Demir ortalaması 63.00");
    checkCondition(!aysePassed, "Ayşe Demir final barajından kaldı");
    checkCondition(ayseLetter == "FF", "Ayşe Demir harf notu FF (baraj nedeniyle)");
    checkCondition(aysePF == "YZ", "Ayşe Demir YT/YZ sonucu YZ");

    // 2. Project bonus puanı ve ortalamanın 100 ile sınırlandırılması
    std::cout << "\n--- 2. Project Bonus ve 100 Tavan Kontrolü ---\n";
    Project termProject("Term Project", 40.0, 10.0);
    Exam bonusFinal("Final", 60.0, 40.0);
    double bonusTotal = termProject.contribution(110.0) + bonusFinal.contribution(100.0);

    checkCondition(almostEqual(termProject.getBonusLimit(), 10.0), "Project bonusLimit == 10.0");
    checkCondition(almostEqual(termProject.getMaxScore(), 110.0), "Project getMaxScore() == 110.0");
    checkCondition(almostEqual(termProject.contribution(110.0), 44.0), "Project(110) katkısı 44.00");
    checkCondition(termProject.isPassing(110.0), "Project varsayılan isPassing() true");
    checkCondition(almostEqual(bonusTotal, 104.0), "Bonuslu toplam 104.00");
    checkCondition(letterPolicy->letterFor(bonusTotal, true) == "AA", "104.00 -> 100.00 (AA)");
    checkCondition(passFailPolicy->letterFor(bonusTotal, true) == "YT", "104.00 -> 100.00 (YT)");

    // 3. Varsayılan parametre ve baraj sınır testleri
    std::cout << "\n--- 3. Varsayılan Değer ve Baraj Sınırları ---\n";
    Exam defaultExam("Quiz", 10.0);
    Project defaultProject("Mini Project", 20.0);
    const Exam* finalExam = dynamic_cast<const Exam*>(assessments[2]);

    checkCondition(almostEqual(defaultExam.getMinScore(), 0.0), "Exam varsayılan minScore == 0.0");
    checkCondition(defaultExam.isPassing(0.0), "minScore=0 iken 0.0 geçer");
    checkCondition(finalExam != nullptr && finalExam->isPassing(40.0), "minScore=40 iken 40.0 geçer");
    checkCondition(finalExam != nullptr && !finalExam->isPassing(39.99), "minScore=40 iken 39.99 kalır");
    checkCondition(almostEqual(defaultProject.getBonusLimit(), 0.0), "Project varsayılan bonusLimit == 0.0");
    checkCondition(almostEqual(defaultProject.getMaxScore(), 100.0), "bonusLimit=0 iken getMaxScore() == 100.0");

    // 4. LetterGrading ve yuvarlama sınır testleri
    std::cout << "\n--- 4. LetterGrading ve Yuvarlama Sınırları ---\n";
    checkCondition(letterPolicy->letterFor(100.00, true) == "AA", "100.00 -> AA");
    checkCondition(letterPolicy->letterFor(90.00, true) == "AA", "90.00 -> AA");
    checkCondition(letterPolicy->letterFor(89.995, true) == "AA", "89.995 -> 90.00 (AA)");
    checkCondition(letterPolicy->letterFor(89.994, true) == "BA", "89.994 -> 89.99 (BA)");
    checkCondition(letterPolicy->letterFor(85.00, true) == "BA", "85.00 -> BA");
    checkCondition(letterPolicy->letterFor(84.99, true) == "BB", "84.99 -> BB");
    checkCondition(letterPolicy->letterFor(80.00, true) == "BB", "80.00 -> BB");
    checkCondition(letterPolicy->letterFor(79.99, true) == "CB", "79.99 -> CB");
    checkCondition(letterPolicy->letterFor(75.00, true) == "CB", "75.00 -> CB");
    checkCondition(letterPolicy->letterFor(74.99, true) == "CC", "74.99 -> CC");
    checkCondition(letterPolicy->letterFor(70.00, true) == "CC", "70.00 -> CC");
    checkCondition(letterPolicy->letterFor(69.99, true) == "DC", "69.99 -> DC");
    checkCondition(letterPolicy->letterFor(65.00, true) == "DC", "65.00 -> DC");
    checkCondition(letterPolicy->letterFor(64.99, true) == "DD", "64.99 -> DD");
    checkCondition(letterPolicy->letterFor(60.00, true) == "DD", "60.00 -> DD");
    checkCondition(letterPolicy->letterFor(59.99, true) == "FD", "59.99 -> FD");
    checkCondition(letterPolicy->letterFor(50.00, true) == "FD", "50.00 -> FD");
    checkCondition(letterPolicy->letterFor(49.99, true) == "FF", "49.99 -> FF");
    checkCondition(letterPolicy->letterFor(0.00, true) == "FF", "0.00 -> FF");
    checkCondition(letterPolicy->letterFor(95.00, false) == "FF", "95.00 ama passed=false -> FF");

    // 5. PassFailGrading sınır testleri
    std::cout << "\n--- 5. PassFailGrading Sınırları ---\n";
    checkCondition(passFailPolicy->letterFor(100.00, true) == "YT", "100.00, true -> YT");
    checkCondition(passFailPolicy->letterFor(60.00, true) == "YT", "60.00, true -> YT");
    checkCondition(passFailPolicy->letterFor(59.995, true) == "YT", "59.995 -> 60.00, true -> YT");
    checkCondition(passFailPolicy->letterFor(59.994, true) == "YZ", "59.994 -> 59.99, true -> YZ");
    checkCondition(passFailPolicy->letterFor(0.00, true) == "YZ", "0.00, true -> YZ");
    checkCondition(passFailPolicy->letterFor(90.00, false) == "YZ", "90.00, false -> YZ");

    // 6. Exception (geçersiz parametre ve sınır dışı not) testleri
    std::cout << "\n--- 6. Exception Testleri ---\n";
    checkThrows<std::invalid_argument>([] { Exam("", 30.0); }, "Boş değerlendirme adı reddedilir");
    checkThrows<std::invalid_argument>([] { Homework("HW", 0.0, 10.0); }, "Ağırlık = 0 reddedilir");
    checkThrows<std::invalid_argument>([] { Homework("HW", -5.0, 10.0); }, "Negatif ağırlık reddedilir");
    checkThrows<std::invalid_argument>([] { Exam("Midterm", 105.0); }, "Ağırlık > 100 reddedilir");
    checkThrows<std::invalid_argument>([] { Exam("Final", 50.0, -1.0); }, "Negatif minScore reddedilir");
    checkThrows<std::invalid_argument>([] { Exam("Final", 50.0, 101.0); }, "minScore > 100 reddedilir");
    checkThrows<std::invalid_argument>([] { Homework("HW", 20.0, 0.0); }, "Homework maxScore = 0 reddedilir");
    checkThrows<std::invalid_argument>([] { Project("Proj", 30.0, -5.0); }, "Negatif bonusLimit reddedilir");

    checkThrows<std::out_of_range>([&] { assessments[0]->validateScore(-1.0); }, "Exam notu < 0 reddedilir");
    checkThrows<std::out_of_range>([&] { assessments[0]->contribution(101.0); }, "Exam notu > 100 reddedilir");
    checkThrows<std::out_of_range>([&] { assessments[1]->contribution(10.1); }, "Homework notu > maxScore reddedilir");
    checkThrows<std::out_of_range>([&] { termProject.contribution(110.1); }, "Project notu > 100+bonusLimit reddedilir");

    checkThrows<std::out_of_range>([&] { letterPolicy->letterFor(-0.1, true); }, "Negatif ortalama reddedilir");
    checkThrows<std::invalid_argument>([&] {
        passFailPolicy->letterFor(std::numeric_limits<double>::quiet_NaN(), true);
    }, "NaN ortalama reddedilir");
    checkThrows<std::invalid_argument>([&] {
        letterPolicy->letterFor(std::numeric_limits<double>::infinity(), false);
    }, "Sonsuz ortalama reddedilir");

    // 7. Sanal yıkıcı (virtual destructor) üzerinden bellek temizliği
    for (size_t i = 0; i < assessments.size(); ++i) {
        delete assessments[i];
    }
    assessments.clear();
    delete letterPolicy;
    delete passFailPolicy;

    std::cout << "\n=== Test Özeti ===\n";
    std::cout << "Başarılı: " << passedTests << " | Başarısız: " << failedTests << '\n';

    return (failedTests == 0) ? 0 : 1;
}