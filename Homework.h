/*
 * Dosya: Homework.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Belirlenen bir üst sınır (maxScore) üzerinden değerlendirilen
 *           ödev sınıfı tanımı.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore; // Ödevin alınabilecek en yüksek notu (ör. 10)

public:
    // Yapıcı fonksiyon: ödev adı, ağırlığı ve en yüksek notunu alır
    Homework(const std::string& name, double weight, double maxScore);

    // Assessment sınıfından gelen saf sanal fonksiyonların gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif // HOMEWORK_H