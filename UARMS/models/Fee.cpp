// Fee.cpp

#include "Fee.h"
#include "../data/AppDb.h"
#include "../util/TextUtil.h"
#include <stdexcept>

static const std::string SELECT_FEES =
    "SELECT fee_id, student_id, semester, academic_year, amount_due, amount_paid FROM fee ";

Fee Fee::fromRow(const Row& row) {
    Fee f;
    f.feeId        = toInt(row[0]);
    f.studentId    = row[1];
    f.semester     = toInt(row[2]);
    f.academicYear = row[3];
    f.amountDue    = toDouble(row[4]);
    f.amountPaid   = toDouble(row[5]);
    return f;
}

std::vector<Fee> Fee::load(const std::string& whereAndOrder, const std::vector<std::string>& params) {
    std::vector<Fee> list;
    for (const Row& row : appDb().query(SELECT_FEES + whereAndOrder, params)) {
        list.push_back(fromRow(row));
    }
    return list;
}

bool Fee::findById(int id, Fee& result) {
    std::vector<Fee> list = load("WHERE fee_id = ?", { std::to_string(id) });
    if (list.empty()) return false;
    result = list[0];
    return true;
}

std::vector<Fee> Fee::findByStudent(const std::string& student) {
    return load("WHERE student_id = ? ORDER BY academic_year, semester", { student });
}

std::vector<Fee> Fee::findBySemester(int sem, const std::string& year) {
    return load("WHERE semester = ? AND academic_year = ? ORDER BY student_id",
                { std::to_string(sem), year });
}

double Fee::totalBalanceForStudent(const std::string& student) {
    std::vector<Row> rows = appDb().query(
        "SELECT IFNULL(SUM(amount_due - amount_paid), 0) FROM fee WHERE student_id = ?", { student });
    return toDouble(rows[0][0]);
}

void Fee::addPayment(double amount) {
    if (amount <= 0.0)
        throw std::invalid_argument("The payment amount must be more than 0.");
    if (amount > getBalance() + 0.005)
        throw std::invalid_argument("The payment is more than the balance of GHS " +
                                    formatNumber(getBalance(), 2) + ".");
    amountPaid += amount;
    appDb().execute("UPDATE fee SET amount_paid = ? WHERE fee_id = ?",
                    { formatNumber(amountPaid, 2), std::to_string(feeId) });
}

bool Fee::exists(const std::string& student, int sem, const std::string& year) {
    return !appDb().query("SELECT 1 FROM fee WHERE student_id = ? AND semester = ? AND academic_year = ?",
                          { student, std::to_string(sem), year }).empty();
}

void Fee::remove() const {
    if (amountPaid > 0.005)
        throw std::invalid_argument("This fee record cannot be deleted because payments have been recorded on it.");
    appDb().execute("DELETE FROM fee WHERE fee_id = ?", { std::to_string(feeId) });
}

void Fee::insert() {
    if (studentId.empty())
        throw std::invalid_argument("Choose a student.");
    if (amountDue <= 0.0)
        throw std::invalid_argument("The amount due must be more than 0.");
    if (exists(studentId, semester, academicYear))
        throw std::invalid_argument("Student " + studentId + " already has a fee record for Semester " +
                                    std::to_string(semester) + ", " + academicYear + ".");
    appDb().execute(
        "INSERT INTO fee (student_id, semester, academic_year, amount_due, amount_paid) VALUES (?, ?, ?, ?, 0)",
        { studentId, std::to_string(semester), academicYear, formatNumber(amountDue, 2) });
    feeId = static_cast<int>(appDb().lastInsertId());
}
