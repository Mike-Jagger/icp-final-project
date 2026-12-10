#pragma once
// Represents a fee charged to a student.
// amountPaid comes from the payment rows linked to this fee.
// A later version could split fees by semester instead of charging for the whole programme.
#include <string>
#include <vector>

class Fee {
private:
    int feeId;
    std::string studentId;
    double amountDue;
    double amountPaid;
    std::string paymentStatus;   // Paid, partial or unpaid.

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
    double calculateBalance() const;   // Amount due minus amount paid.
    bool checkClearance() const;       // True if this fee is fully paid.

    // The student is cleared when the total balance across all fees is zero or less.
    static double totalBalance(const std::vector<Fee>& fees);
    static bool isStudentCleared(const std::vector<Fee>& fees);
};
