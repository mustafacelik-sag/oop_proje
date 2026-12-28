/**
 * @file Course.h
 * @author Emir Taha Aydın
 * @date 27.12.2026
 * @brief Ders yaşam döngüsünü (Open -> Grading -> Finalized), öğrenci kayıtlarını,
 *        değerlendirme ağırlık kurallarını ve not kesinleştirme işlemlerini
 *        yöneten Course sınıfı ve CourseStatus veri tipinin tanımı.
 */

#ifndef COURSE_H
#define COURSE_H

#include <stdexcept>
#include <string>
#include <vector>
#include "Enrollment.h"

// İleri bildirimler
class Student;
class Instructor;
class Assessment;
class GradingPolicy;

// UML diyagramındaki ders durumları (enumeration)
enum CourseStatus {
    Open,
    Grading,
    Finalized
};

class Course {
private:
    int courseID;                           // Dersin benzersiz kimliği
    std::string name;                       // Dersin adı
    int credits;                            // Dersin kredisi
    int capacity;                           // En fazla kayıt olabilecek öğrenci sayısı
    CourseStatus status;                    // Dersin mevcut durumu
    Instructor* instructor;                 // Dersi veren öğretim elemanı (association)
    std::vector<Assessment*> assessments;   // Dersin değerlendirmeleri (composition)
    std::vector<Enrollment> enrollments;    // Derse kayıtlı öğrenciler (composition)
    GradingPolicy* policy;                  // Notlandırma politikası (composition - Strategy)

    // İşaretçi (pointer) doğrulaması için yardımcı fonksiyon şablonu (template)
    template <typename T>
    static void validateNotNull(const T* ptr, const std::string& errorMessage) {
        if (ptr == nullptr) {
            throw std::invalid_argument(errorMessage);
        }
    }

    // Öğrenci numarasına göre kayıt arayan iç yardımcı metotlar
    Enrollment* findEnrollmentMutable(int studentID);
    const Enrollment* findEnrollmentConst(int studentID) const;

public:
    // Constructor & Destructor
    Course(int courseID,
           const std::string& name,
           int credits,
           int capacity,
           Instructor* instructor,
           GradingPolicy* policy = nullptr);
    ~Course();

    // Polimorfik pointer sahipliği (composition) nedeniyle kopyalama kapatılmıştır
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // UML diyagramındaki temel metotlar
    int getID() const;
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printProperties() const;

    // Diğer modüllerin (Department, Student, Instructor menüleri) ihtiyaç duyacağı getter'lar
    std::string getName() const;
    int getCredits() const;
    int getCapacity() const;
    int getEnrolledCount() const;
    CourseStatus getStatus() const;
    std::string getStatusText() const;
    Instructor* getInstructor() const;
    GradingPolicy* getPolicy() const;
    double getTotalWeight() const;
    bool isEnrolled(int studentID) const;
    const Enrollment* getEnrollment(int studentID) const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
};

#endif // COURSE_H