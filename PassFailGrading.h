/*
 * Dosya: PassFailGrading.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Ortalamayı ve baraj durumunu YT (yeterli) / YZ (yetersiz) olarak
 *           değerlendiren somut Strategy sınıfı tanımı.
 */

#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    // Ortalama >= 60.00 ve barajlar sağlanmışsa "YT", aksi halde "YZ" döndürür
    std::string letterFor(double average, bool passed) const override;
};

#endif // PASS_FAIL_GRADING_H