/*
 * Dosya: Exam.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: 100 üzerinden değerlendirilen ve isteğe bağlı baraj notu (minScore)
 *           bulunan sınav sınıfı tanımı.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore; // Dersi geçmek için gereken en düşük sınav notu (yoksa 0)

public:
    // Yapıcı fonksiyon: alt sınır belirtilmezse varsayılan olarak 0 alınır
    Exam(const std::string& name, double weight, double minScore = 0.0);

    // Baraj notunu döndüren getter
    double getMinScore() const;

    // Assessment sınıfından gelen sanal fonksiyonların gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif // EXAM_H