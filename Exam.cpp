/*
 * Dosya: Exam.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Exam sınıfının metot gerçeklemeleri.
 */

#include "Exam.h"
#include <stdexcept>

// Yapıcı fonksiyon: taban sınıfı başlatır ve minScore aralığını denetler
Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw std::invalid_argument("Sınav baraj notu (minScore) 0 ile 100 arasında olmalıdır.");
    }
}

// Baraj notunu döndürür
double Exam::getMinScore() const {
    return minScore;
}

// Sınavlar her zaman 100 üzerinden notlandırılır
double Exam::getMaxScore() const {
    return 100.0;
}

// Sınav notunun ortalamaya katkısı: weight * score / 100
double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

// Sınav baraj kontrolü: not en az minScore ise true döner
bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}