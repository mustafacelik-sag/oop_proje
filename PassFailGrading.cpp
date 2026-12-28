/*
 * Dosya: PassFailGrading.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: PassFailGrading sınıfının YT/YZ dönüşüm gerçeklemesi.
 */

#include "PassFailGrading.h"

// Önce ortalamayı doğrular ve yuvarlar; geçme koşuluna göre YT veya YZ döndürür
std::string PassFailGrading::letterFor(double average, bool passed) const {
    double rounded = normalizeAverage(average);

    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}