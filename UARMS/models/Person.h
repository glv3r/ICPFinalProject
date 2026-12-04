// Person.h
// Person is the ABSTRACT base class: the app never creates a plain Person,
// only a Student, Faculty or AdminStaff. It holds what every user has in common.
// Attributes are protected (# in the class diagram) so the child classes can use them.

#pragma once
#include <string>
#include "../data/Database.h"   // for Row

class Person {
public:
    Person() = default;

    // virtual destructor: deleting a Student through a Person* cleans up the Student part too
    virtual ~Person() = default;

    // "Ama Boateng"
    std::string getFullName() const;

    // Pure virtual (= 0): every child class MUST write its own version.
    // This makes Person abstract, and it is the polymorphism the brief asks for:
    // a Person* pointing at a Student calls Student's version.
    virtual std::string displayProfile() const = 0;
    virtual std::string getRole() const = 0;

    // Saving the shared "person" row. Every kind of person uses these (inheritance = reuse).
    void insertPersonRow();          // INSERT, then stores the new personId in this object
    void updatePersonRow() const;    // UPDATE ... WHERE person_id = personId
    void deletePersonRow() const;    // DELETE ... WHERE person_id = personId

    // Getters
    int getPersonId() const { return personId; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getDateOfBirth() const { return dateOfBirth; }
    std::string getGender() const { return gender; }
    std::string getNationality() const { return nationality; }
    std::string getEmail() const { return email; }
    std::string getPhone() const { return phone; }
    std::string getAddress() const { return address; }

    // Setters
    void setPersonId(int value) { personId = value; }
    void setFirstName(const std::string& value) { firstName = value; }
    void setLastName(const std::string& value) { lastName = value; }
    void setDateOfBirth(const std::string& value) { dateOfBirth = value; }   // "YYYY-MM-DD"
    void setGender(const std::string& value) { gender = value; }
    void setNationality(const std::string& value) { nationality = value; }
    void setEmail(const std::string& value) { email = value; }
    void setPhone(const std::string& value) { phone = value; }
    void setAddress(const std::string& value) { address = value; }

protected:
    int personId = 0;
    std::string firstName;
    std::string lastName;
    std::string dateOfBirth;
    std::string gender;
    std::string nationality;
    std::string email;
    std::string phone;
    std::string address;

    // For child classes' SELECTs: the 9 person columns, in the order loadPersonColumns() reads them.
    static std::string personColumns();

    // Reads row[0] to row[8] (the person columns) into this object.
    void loadPersonColumns(const Row& row);
};