/*
 * Dosya: Homework.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Homework sınıfının metot gerçeklemeleri.
 */

#include "Homework.h"
#include <stdexcept>

// Yapıcı fonksiyon: maxScore değerinin 0'dan büyük olmasını zorunlu kılar
Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw std::invalid_argument("Ödev en yüksek notu (maxScore) 0'dan büyük olmalıdır.");
    }
}

// Ödevin geçerli en yüksek notunu döndürür
double Homework::getMaxScore() const {
    return maxScore;
}

// Ödev notunun ortalamaya katkısı: weight * score / maxScore
double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}