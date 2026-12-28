/*
 * Dosya: Project.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: 100 üzerinden değerlendirilen ve isteğe bağlı ek puan (bonusLimit)
 *           alabilen proje sınıfı tanımı.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit; // İsteğe bağlı özellikler için verilebilecek ek puan sınırı (ör. 10)

public:
    // Yapıcı fonksiyon: ek puan sınırı belirtilmezse varsayılan olarak 0 alınır
    Project(const std::string& name, double weight, double bonusLimit = 0.0);

    // Ek puan sınırını döndüren getter
    double getBonusLimit() const;

    // Assessment sınıfından gelen saf sanal fonksiyonların gerçeklemeleri
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif // PROJECT_H