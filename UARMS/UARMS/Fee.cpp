#pragma once

#include "Fee.h"

Fee::Fee() : feeId(0), studentId(""), amountDue(0.0), amountPaid(0.0), paymentStatus("UNPAID") {}

Fee::Fee(int id, const std::string& student, double due, double paid)
    : feeId(id), studentId(student), amountDue(due), amountPaid(paid), paymentStatus("UNPAID") {
    refreshStatus();
}

int Fee::getFeeId() const { return feeId; }
std::string Fee::getStudentId() const { return studentId; }
double Fee::getAmountDue() const { return amountDue; }
double Fee::getAmountPaid() const { return amountPaid; }
std::string Fee::getPaymentStatus() const { return paymentStatus; }

void Fee::refreshStatus() {
    if (amountPaid >= amountDue - 0.005) paymentStatus = "PAID";
    else if (amountPaid > 0)             paymentStatus = "PARTIAL";
    else                                 paymentStatus = "UNPAID";
}

void Fee::recordPayment(double amount) {
    if (amount <= 0) return;
    amountPaid += amount;
    refreshStatus();
}

double Fee::calculateBalance() const {
    return amountDue - amountPaid;
}

bool Fee::checkClearance() const {
    return calculateBalance() <= 0.005;   // tolerance for rounding of money values
}

double Fee::totalBalance(const std::vector<Fee>& fees) {
    double total = 0.0;
    for (const Fee& f : fees) total += f.calculateBalance();
    return total;
}

bool Fee::isStudentCleared(const std::vector<Fee>& fees) {
    return totalBalance(fees) <= 0.005;
}
