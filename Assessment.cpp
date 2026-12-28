/*
 * Dosya: Assessment.cpp
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Assessment soyut taban sınıfının metot gerçeklemeleri.
 */

#include "Assessment.h"
#include <sstream>
#include <stdexcept>

// Yapıcı fonksiyon: boş isim veya geçersiz ağırlık durumunda exception fırlatır
Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if (name.empty()) {
        throw std::invalid_argument("Değerlendirme adı boş olamaz.");
    }
    if (weight <= 0.0 || weight > 100.0) {
        throw std::invalid_argument("Değerlendirme ağırlığı 0 ile 100 arasında olmalıdır (0 hariç).");
    }
}

// Sanal yıkıcı fonksiyon gövdesi
Assessment::~Assessment() = default;

// Değerlendirme adını döndürür
std::string Assessment::getName() const {
    return name;
}

// Değerlendirme ağırlığını döndürür
double Assessment::getWeight() const {
    return weight;
}

// Notun 0 ile alt sınıfın belirlediği getMaxScore() aralığında olup olmadığını denetler
void Assessment::validateScore(double score) const {
    double maxAllowed = getMaxScore();
    if (score < 0.0 || score > maxAllowed) {
        std::ostringstream oss;
        oss << name << " için geçersiz not (" << score
            << "). Not 0 ile " << maxAllowed << " arasında olmalıdır.";
        throw std::out_of_range(oss.str());
    }
}

// Varsayılan baraj kontrolü: alt sınıf özel bir kural koymadıkça geçerli sayılır
bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}