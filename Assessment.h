/*
 * Dosya: Assessment.h
 * Yazar: Kerem Özdemir
 * Tarih: 28.12.2026
 * Açıklama: Bir dersin notlandırılan bileşenleri (Exam, Homework, Project) için
 *           soyut taban sınıf (abstract base class) tanımı.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
private:
    std::string name;   // Değerlendirmenin adı (ör. Midterm, Final, Homework 1)
    double weight;      // Ortalamadaki ağırlık yüzdesi (0 < weight <= 100)

public:
    // Yapıcı fonksiyon: ad ve ağırlık geçerliliğini denetleyerek nesneyi oluşturur
    Assessment(const std::string& name, double weight);

    // Polimorfik bellek temizliği için sanal yıkıcı fonksiyon (virtual destructor)
    virtual ~Assessment();

    // Rutin erişim (getter) fonksiyonları
    std::string getName() const;
    double getWeight() const;

    // Alt sınıfların zorunlu olarak tanımlayacağı saf sanal (pure virtual) fonksiyonlar
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;

    // Template Method: Notun [0, getMaxScore()] aralığında olduğunu doğrular, geçersizse exception fırlatır
    void validateScore(double score) const;

    // Asgari geçme koşulu kontrolü (varsayılan: true; Exam sınıfında override edilir)
    virtual bool isPassing(double score) const;
};

#endif // ASSESSMENT_H