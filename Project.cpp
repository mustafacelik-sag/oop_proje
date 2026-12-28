/*
 * Dosya: Project.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Project sınıfının metot gerçeklemeleri.
 */

#include "Project.h"
#include <stdexcept>

// Yapıcı fonksiyon: bonusLimit değerinin negatif olmamasını denetler
Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw std::invalid_argument("Proje ek puan sınırı (bonusLimit) negatif olamaz.");
    }
}

// Ek puan sınırını döndürür
double Project::getBonusLimit() const {
    return bonusLimit;
}

// Proje için geçerli en yüksek not: 100 + bonusLimit
double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

// Proje notunun ortalamaya katkısı: weight * score / 100
double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}