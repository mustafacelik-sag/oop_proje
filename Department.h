// 4. Uye Mehmet Can Gün
// Tarih: 2026-12-28

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

#include "Course.h"
#include "Student.h"

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department();

    std::string getName() const;
    void addUser(User* user);
    void addCourse(Course* course);

    const std::vector<Course*>& getCourses() const;

    User* login(const std::string& user, const std::string& pass);
    Course* findCourse(int courseID);
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;
};

#endif // DEPARTMENT_H
