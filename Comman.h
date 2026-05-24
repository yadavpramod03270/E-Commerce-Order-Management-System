#pragma once
#ifndef COMMON_H
#define COMMON_H
enum class OrderStatus {
    PENDING,
    PROCESSING,
    SHIPPED,
    DELIVERED,
    CANCELED
};
enum class PaymentType {
    UPI,
    CREDIT_CARD,
    DEBIT_CARD,
    CASH
};
#endif