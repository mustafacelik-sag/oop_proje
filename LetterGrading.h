/*
 * Dosya: LetterGrading.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: İki ondalığa yuvarlanmış ortalamayı AA-FF harf notu tablosuna
 *           dönüştüren somut Strategy sınıfı tanımı.
 */

#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    // Ortalamayı ve baraj durumunu kullanarak harf notunu (AA-FF) döndürür
    std::string letterFor(double average, bool passed) const override;
};

#endif // LETTER_GRADING_H