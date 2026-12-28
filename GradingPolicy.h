/*
 * Dosya: GradingPolicy.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Strategy tasarım deseninin soyut arayüzü; ortalamayı harf notuna
 *           veya geçme/kalma sonucuna çeviren politikalar için taban sınıf.
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

class GradingPolicy {
protected:
    // Ortalamayı doğrular, iki ondalığa yuvarlar ve 100'ü aşarsa 100'e sabitler
    static double normalizeAverage(double average);

public:
    // Polimorfik bellek temizliği için sanal yıkıcı fonksiyon (virtual destructor)
    virtual ~GradingPolicy();

    // Alt sınıfların zorunlu olarak tanımlayacağı not dönüştürme metodu
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif // GRADING_POLICY_H