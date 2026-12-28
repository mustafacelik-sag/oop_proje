/**
 * @file Course.cpp
 * @author Emir Taha Aydın
 * @date 27.12.2026
 * @brief Course sınıfının metot gerçeklemeleri (implementasyonu).
 *
 * Mustafa Çelik [17:47, 28.12.2026, not listesindeki sütun kayması düzeltildi]
 */

#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace {
    // Ondalıklı ağırlık toplamlarında kayan nokta (floating-point) hassasiyet toleransı
    const double WEIGHT_EPSILON = 1e-6;

    // Yazının ekranda kapladığı karakter sayısı. Türkçe harfler UTF-8'de 2 byte
    // olduğu için size() fazla sayıyor, devam byte'larını saymıyoruz.
    int textWidth(const std::string& text) {
        int count = 0;
        for (size_t i = 0; i < text.size(); ++i) {
            if ((text[i] & 0xC0) != 0x80) {
                ++count;
            }
        }
        return count;
    }

    // Yazının sonuna boşluk ekleyip istenen genişliğe tamamlar
    std::string pad(const std::string& text, int width) {
        int missing = width - textWidth(text);
        return missing > 0 ? text + std::string(missing, ' ') : text;
    }
}

// Dersi Open durumunda başlatır; politika verilmemişse varsayılan LetterGrading atar
Course::Course(int courseID,
               const std::string& name,
               int credits,
               int capacity,
               Instructor* instructor,
               GradingPolicy* policy)
    : courseID(courseID),
      name(name),
      credits(credits),
      capacity(capacity),
      status(CourseStatus::Open),
      instructor(instructor),
      policy(nullptr) {
    if (courseID <= 0) {
        throw std::invalid_argument("Ders kimligi (courseID) pozitif bir tam sayi olmalidir.");
    }
    if (name.empty()) {
        throw std::invalid_argument("Ders adi bos olamaz.");
    }
    if (credits <= 0) {
        throw std::invalid_argument("Ders kredisi pozitif bir tam sayi olmalidir.");
    }
    if (capacity <= 0) {
        throw std::invalid_argument("Ders kapasitesi en az 1 olmalidir.");
    }
    validateNotNull(instructor, "Dersi veren ogretim elemani bos (nullptr) olamaz.");

    // Yönerge kuralı: Her dersin bir notlandırma politikası olmalıdır
    if (policy != nullptr) {
        this->policy = policy;
    } else {
        this->policy = new LetterGrading();
    }
}

// Composition ilişkisi gereği Course'un sahip olduğu Assessment ve GradingPolicy nesnelerini temizler
Course::~Course() {
    for (Assessment* assessment : assessments) {
        delete assessment;
    }
    assessments.clear();

    delete policy;
    policy = nullptr;
}

Enrollment* Course::findEnrollmentMutable(int studentID) {
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return &enrollments[i];
        }
    }
    return nullptr;
}

const Enrollment* Course::findEnrollmentConst(int studentID) const {
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return &enrollments[i];
        }
    }
    return nullptr;
}

int Course::getID() const {
    return courseID;
}

// Derse yeni bir değerlendirme bileşeni (Exam, Homework, Project) ekler
void Course::addAssessment(Assessment* a) {
    validateNotNull(a, "Eklenecek degerlendirme nesnesi bos (nullptr) olamaz.");

    // Kural 4: Değerlendirmeler yalnızca ders Open iken değişir
    if (status != CourseStatus::Open) {
        throw std::logic_error("Degerlendirme yalnizca ders Open (Acik) durumundayken eklenebilir.");
    }

    // Aynı işaretçinin yanlışlıkla iki kez eklenip double-free oluşturmasını engelle
    for (const Assessment* existing : assessments) {
        if (existing == a) {
            throw std::invalid_argument("Ayni degerlendirme nesnesi derse tekrar eklenemez.");
        }
    }

    // Değerlendirme ağırlığı 0'dan büyük olmalıdır
    if (a->getWeight() <= 0.0) {
        throw std::invalid_argument("Degerlendirme agirligi 0'dan buyuk olmalidir.");
    }

    // Kural 3: Bir dersin değerlendirmelerinin toplam ağırlığı hiçbir zaman 100'ü aşmaz
    if (getTotalWeight() + a->getWeight() > 100.0 + WEIGHT_EPSILON) {
        throw std::logic_error("Degerlendirmelerin toplam agirligi 100'u asamaz.");
    }

    assessments.push_back(a);

    // Önceden kaydolmuş öğrencilerin not vektörlerini yeni değerlendirme sayısına uyarla
    for (size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i].resizeScores(assessments.size());
    }
}

// Dersin notlandırma politikasını değiştirir (Strategy tasarım deseni)
void Course::setPolicy(GradingPolicy* p) {
    validateNotNull(p, "Notlandirma politikasi bos (nullptr) olamaz.");

    // Kural 4: Notlandırma politikası yalnızca ders Open iken değişir
    if (status != CourseStatus::Open) {
        throw std::logic_error("Notlandirma politikasi yalnizca ders Open (Acik) durumundayken degistirilebilir.");
    }

    if (policy != p) {
        delete policy;
        policy = p;
    }
}

// Öğrenciyi derse kaydeder
void Course::enroll(Student* s) {
    validateNotNull(s, "Kaydedilecek ogrenci nesnesi bos (nullptr) olamaz.");

    // Kural 4: Kayıtlar yalnızca ders Open iken değişir
    if (status != CourseStatus::Open) {
        throw std::logic_error("Ders kayitlara kapali; yalnizca Open (Acik) durumundaki derse kaydolunabilir.");
    }

    // Kural 1: Bir öğrenci aynı derse en fazla bir kez kayıtlı olur
    if (isEnrolled(s->getID())) {
        throw std::logic_error("Ogrenci bu derse zaten kayitli.");
    }

    // Kural 1: Bir dersin öğrenci sayısı hiçbir zaman kapasitesini aşmaz
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw std::logic_error("Ders kapasitesi dolu oldugu icin kayit yapilamaz.");
    }

    enrollments.push_back(Enrollment(s, assessments.size()));
}

// Öğrenciyi dersten çıkarır
void Course::drop(int studentID) {
    // Kural 4: Kayıtlar yalnızca ders Open iken değişir
    if (status != CourseStatus::Open) {
        throw std::logic_error("Ders birakma islemi yalnizca ders Open (Acik) durumundayken yapilabilir.");
    }

    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + static_cast<std::ptrdiff_t>(i));
            return;
        }
    }

    throw std::invalid_argument("Belirtilen numaraya sahip ogrenci bu derse kayitli degil.");
}

// Not giriş sürecini başlatır (Open -> Grading)
void Course::startGrading() {
    // Kural 4: Dersin durumu yalnızca ileri gider (Open -> Grading)
    if (status != CourseStatus::Open) {
        throw std::logic_error("Not girisi yalnizca Open (Acik) durumundaki dersler icin baslatilabilir.");
    }

    // Kural 3: Not girişi yalnızca toplam ağırlık tam 100 olduğunda başlayabilir
    if (std::abs(getTotalWeight() - 100.0) > WEIGHT_EPSILON) {
        throw std::logic_error("Not girisini baslatmak icin degerlendirmelerin toplam agirligi tam 100 olmalidir.");
    }

    validateNotNull(policy, "Dersin notlandirma politikasi tanimli degil.");

    for (size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i].resizeScores(assessments.size());
    }

    status = CourseStatus::Grading;
}

// Kayıtlı bir öğrencinin belirli bir değerlendirmedeki notunu girer
void Course::enterScore(int studentID, int index, double score) {
    // Kural 4: Notlar yalnızca Grading iken girilir
    if (status != CourseStatus::Grading) {
        throw std::logic_error("Not girisi yalnizca ders Grading (Not Girisi) durumundayken yapilabilir.");
    }

    if (index < 0 || index >= static_cast<int>(assessments.size())) {
        throw std::out_of_range("Gecersiz degerlendirme indeksi.");
    }

    Enrollment* enrollment = findEnrollmentMutable(studentID);
    if (enrollment == nullptr) {
        throw std::invalid_argument("Belirtilen numaraya sahip ogrenci bu derse kayitli degil.");
    }

    // Assessment üzerindeki doğrulama metodunu çağır ve sınırları savunmacı olarak denetle
    assessments[index]->validateScore(score);
    if (score < 0.0 || score > assessments[index]->getMaxScore()) {
        throw std::out_of_range("Girilen not gecerli puan araliginda degil.");
    }

    enrollment->resizeScores(assessments.size());
    enrollment->setScore(index, score);
}

// Tüm öğrencilerin ortalamalarını ve harf notlarını hesaplayıp kesinleştirir (Grading -> Finalized)
void Course::finalizeGrades() {
    // Kural 4: Yalnızca Grading durumundan Finalized durumuna geçilebilir
    if (status != CourseStatus::Grading) {
        throw std::logic_error("Notlar yalnizca ders Grading (Not Girisi) durumundayken kesinlestirilebilir.");
    }

    validateNotNull(policy, "Dersin notlandirma politikasi tanimli degil.");

    for (size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i].resizeScores(assessments.size());
        double avg = enrollments[i].calculateAverage(assessments);
        bool passed = enrollments[i].isPassingAll(assessments);
        std::string letter = policy->letterFor(avg, passed);
        enrollments[i].setLetterGrade(letter);
    }

    status = CourseStatus::Finalized;
}

// Tüm öğrencilerin değerlendirme notlarını, ortalamalarını ve harf notlarını tablo halinde yazdırır
void Course::printGradeList() const {
    std::ios_base::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();

    std::cout << courseID << " " << name << " (" << getStatusText() << ")\n";

    if (enrollments.empty()) {
        std::cout << "Bu derse kayitli ogrenci bulunmamaktadir.\n";
        std::cout.flags(oldFlags);
        std::cout.precision(oldPrecision);
        return;
    }

    // Uzun isimler yan sütuna taşmasın diye sütun genişlikleri isme göre ayarlanır
    int nameWidth = 20;
    for (size_t i = 0; i < enrollments.size(); ++i) {
        nameWidth = std::max(nameWidth, textWidth(enrollments[i].getStudent()->getName()) + 2);
    }
    std::vector<int> widths;
    for (size_t i = 0; i < assessments.size(); ++i) {
        widths.push_back(std::max(10, textWidth(assessments[i]->getName()) + 2));
    }

    // Tablo başlıkları
    std::cout << std::left
              << std::setw(8) << "No"
              << pad("Ad Soyad", nameWidth);

    for (size_t i = 0; i < assessments.size(); ++i) {
        std::cout << pad(assessments[i]->getName(), widths[i]);
    }

    std::cout << std::setw(10) << "Ortalama"
              << std::setw(6) << "Harf" << "\n";

    // Öğrenci satırları (iki ondalık basamak ile)
    std::cout << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < enrollments.size(); ++i) {
        const Enrollment& e = enrollments[i];
        Student* s = e.getStudent();

        std::cout << std::left
                  << std::setw(8) << s->getID()
                  << pad(s->getName(), nameWidth);

        for (size_t j = 0; j < assessments.size(); ++j) {
            double sc = (j < e.getScores().size()) ? e.getScore(static_cast<int>(j)) : 0.0;
            std::cout << std::setw(widths[j]) << sc;
        }

        double shownAvg = (status == CourseStatus::Finalized)
                              ? e.getAverage()
                              : e.previewAverage(assessments);
        std::string shownLetter = (status == CourseStatus::Finalized && !e.getLetterGrade().empty())
                                      ? e.getLetterGrade()
                                      : "-";

        std::cout << std::setw(10) << shownAvg
                  << std::setw(6) << shownLetter << "\n";
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

// Dersin temel özelliklerini konsola yazdırır
void Course::printProperties() const {
    std::cout << "[" << courseID << "] " << name
              << " | Kredi: " << credits
              << " | Kontenjan: " << enrollments.size() << "/" << capacity
              << " | Ogretim Elemani: " << instructor->getTitle() << " " << instructor->getName()
              << " | Durum: " << getStatusText() << "\n";
}

std::string Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

int Course::getEnrolledCount() const {
    return static_cast<int>(enrollments.size());
}

CourseStatus Course::getStatus() const {
    return status;
}

std::string Course::getStatusText() const {
    switch (status) {
        case CourseStatus::Open:
            return "Acik";
        case CourseStatus::Grading:
            return "Not Girisi";
        case CourseStatus::Finalized:
            return "Kesinlesti";
        default:
            return "Bilinmiyor";
    }
}

Instructor* Course::getInstructor() const {
    return instructor;
}

GradingPolicy* Course::getPolicy() const {
    return policy;
}

double Course::getTotalWeight() const {
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] != nullptr) {
            total += assessments[i]->getWeight();
        }
    }
    return total;
}

bool Course::isEnrolled(int studentID) const {
    return findEnrollmentConst(studentID) != nullptr;
}

const Enrollment* Course::getEnrollment(int studentID) const {
    return findEnrollmentConst(studentID);
}

const std::vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

const std::vector<Enrollment>& Course::getEnrollments() const {
    return enrollments;
}