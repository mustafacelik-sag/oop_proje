/**
 * @file Enrollment.h
 * @author Emir Taha Aydın
 * @date 27.12.2026
 * @brief Bir öğrencinin bir derse kaydını, değerlendirme notlarını,
 *        ortalamasını ve harf notunu tutan Enrollment sınıfının tanımı.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>

// Döngüsel bağımlılığı (circular dependency) önlemek için ileri bildirimler
class Student;
class Assessment;

class Enrollment {
private:
    Student* student;               // Kayıtlı öğrenci (sahiplik Department'tadır)
    std::vector<double> scores;     // Değerlendirme sırasıyla öğrencinin notları
    double average;                 // Hesaplanan dönem sonu ortalaması
    std::string letterGrade;        // Kesinleşen harf notu

public:
    // Constructor & Destructor
    Enrollment(Student* student, size_t assessmentCount = 0);
    ~Enrollment();

    // UML diyagramındaki temel metotlar
    void setScore(int index, double score);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    void setLetterGrade(const std::string& g);

    // Yardımcı metotlar ve getter'lar
    Student* getStudent() const;
    double getScore(int index) const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    std::string getLetterGrade() const;

    // Derse sonradan değerlendirme eklendiğinde not vektörünü güvenli şekilde büyütür
    void resizeScores(size_t assessmentCount);

    // Nesne durumunu değiştirmeden anlık ortalama önizlemesi hesaplar
    double previewAverage(const std::vector<Assessment*>& assessments) const;

    // Öğrencinin tüm değerlendirmelerdeki alt baraj (isPassing) koşullarını kontrol eder
    bool isPassingAll(const std::vector<Assessment*>& assessments) const;
};

#endif // ENROLLMENT_H