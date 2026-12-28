/**
 * @file Enrollment.cpp
 * @author Emir Taha Aydın
 * @date 27.12.2026
 * @brief Enrollment sınıfının metot gerçeklemeleri (implementasyonu).
 */

#include "Enrollment.h"
#include "Student.h"
#include "Assessment.h"
#include <cmath>
#include <stdexcept>

// Öğrenci kaydını oluşturur; başlangıçta girilmemiş tüm notlar 0.0 olarak başlatılır
Enrollment::Enrollment(Student* student, size_t assessmentCount)
    : student(student),
      scores(assessmentCount, 0.0),
      average(0.0),
      letterGrade("") {
    if (student == nullptr) {
        throw std::invalid_argument("Kayit olusturmak icin gecerli bir ogrenci nesnesi gereklidir.");
    }
}

// Student nesnesinin bellek sahipliği Department sınıfında olduğu için burada silinmez
Enrollment::~Enrollment() = default;

// Belirtilen değerlendirme indeksine öğrencinin notunu kaydeder
void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw std::out_of_range("Gecersiz degerlendirme indeksi.");
    }
    if (score < 0.0) {
        throw std::invalid_argument("Not degeri 0'dan kucuk olamaz.");
    }
    scores[index] = score;
}

// Nesne verisini değiştirmeden kurallara uygun ortalama hesabını yapar
double Enrollment::previewAverage(const std::vector<Assessment*>& assessments) const {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == nullptr) {
            continue;
        }
        // Yönerge kuralı: Girilmemiş bir not 0 sayılır
        double currentScore = (i < scores.size()) ? scores[i] : 0.0;
        total += assessments[i]->contribution(currentScore);
    }

    // Yönerge kuralı: Bonus puanlarla ortalama 100'ü geçerse 100 alınır
    if (total > 100.0) {
        total = 100.0;
    } else if (total < 0.0) {
        total = 0.0;
    }

    // Yönerge kuralı: Harf notu, iki ondalığa yuvarlanmış ortalamaya göre verilir
    double rounded = std::round(total * 100.0) / 100.0;
    if (rounded == 0.0) {
        rounded = 0.0; // -0.00 gösterimini engeller
    }
    return rounded;
}

// Değerlendirmelerden ortalamayı hesaplar, kaydeder ve döndürür
double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    average = previewAverage(assessments);
    return average;
}

// Harf notunu günceller
void Enrollment::setLetterGrade(const std::string& g) {
    letterGrade = g;
}

Student* Enrollment::getStudent() const {
    return student;
}

double Enrollment::getScore(int index) const {
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw std::out_of_range("Gecersiz degerlendirme indeksi.");
    }
    return scores[index];
}

const std::vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getAverage() const {
    return average;
}

std::string Enrollment::getLetterGrade() const {
    return letterGrade;
}

// Ders Open durumundayken yeni değerlendirme eklendiğinde eksik not yuvalarını 0.0 ile tamamlar
void Enrollment::resizeScores(size_t assessmentCount) {
    if (scores.size() < assessmentCount) {
        scores.resize(assessmentCount, 0.0);
    }
}

// Herhangi bir değerlendirmenin isPassing() kontrolü başarısız olursa false döndürür
bool Enrollment::isPassingAll(const std::vector<Assessment*>& assessments) const {
    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] != nullptr) {
            double currentScore = (i < scores.size()) ? scores[i] : 0.0;
            if (!assessments[i]->isPassing(currentScore)) {
                return false;
            }
        }
    }
    return true;
}