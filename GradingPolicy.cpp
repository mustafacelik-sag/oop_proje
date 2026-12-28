/*
 * Dosya: GradingPolicy.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: GradingPolicy soyut taban sınıfının yıkıcı ve ortak yardımcı
 *           fonksiyon gerçeklemeleri.
 */

#include "GradingPolicy.h"
#include <cmath>
#include <stdexcept>

// Sanal yıkıcı fonksiyon gövdesi
GradingPolicy::~GradingPolicy() = default;

// Ortalamayı sonlu ve negatif olmama açısından denetleyip iki ondalığa yuvarlar
double GradingPolicy::normalizeAverage(double average) {
    if (!std::isfinite(average)) {
        throw std::invalid_argument("Ortalama sonlu bir sayı olmalıdır.");
    }
    if (average < 0.0) {
        throw std::out_of_range("Ortalama negatif olamaz.");
    }

    double rounded = std::round(average * 100.0) / 100.0;
    if (rounded > 100.0) {
        return 100.0;
    }
    if (rounded == 0.0) {
        return 0.0; // -0.0 durumunu engelle
    }
    return rounded;
}