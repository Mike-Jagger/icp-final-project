#pragma once
// One bill charged to a student. UML class: Fee.
// amountPaid = SUM of the payment rows for this fee, so payments are the source of truth.
// TODO: Extending later to have a bill for each semester, rather than a single bill for the entire program.
#include <string>
#include <vector>

class Fee {
private:
    int feeId;
    std::string studentId;
    double amountDue;
    double amountPaid;
    std::string paymentStatus;   // PAID, PARTIAL or UNPAID

    void refreshStatus();

public:
    Fee();
    Fee(int id, const std::string& student, double due, double paid);

    int getFeeId() const;
    std::string getStudentId() const;
    double getAmountDue() const;
    double getAmountPaid() const;
    std::string getPaymentStatus() const;

    void recordPayment(double amount);
    double calculateBalance() const;   // amountDue - amountPaid
    bool checkClearance() const;       // true when this fee is fully paid

    // A student is cleared when the total balance of ALL their fees is zero or less.
    static double totalBalance(const std::vector<Fee>& fees);
    static bool isStudentCleared(const std::vector<Fee>& fees);
};
