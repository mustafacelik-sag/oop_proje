/*
 * Dosya: LetterGrading.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: LetterGrading sınıfının harf notu dönüşüm gerçeklemesi.
 */

#include "LetterGrading.h"

// Önce ortalamayı doğrular ve yuvarlar; baraj geçilmemişse doğrudan FF döndürür
std::string LetterGrading::letterFor(double average, bool passed) const {
    double rounded = normalizeAverage(average);

    if (!passed) {
        return "FF";
    }

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";
    return "FF";
}