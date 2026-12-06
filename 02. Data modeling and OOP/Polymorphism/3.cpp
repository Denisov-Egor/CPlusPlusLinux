#include <iostream>
#include <memory>
#include <string>

class Payment {
private:
  double amount_;

public:
  explicit Payment(double amount) : amount_(amount) {}

  virtual ~Payment() = default;

  double getAmount() const { return amount_; }

  virtual void processPayment() const = 0;
  virtual std::string getPaymentName() const = 0;
};

class CardPayment : public Payment {
public:
  explicit CardPayment(double amount) : Payment(amount) {}

  void processPayment() const override {
    std::cout << "Оплата банковской картой...\n"
              << "Платёж успешно обработан\n";
  }

  std::string getPaymentName() const override { return "Банковская карта"; }
};

class WalletPayment : public Payment {
public:
  explicit WalletPayment(double amount) : Payment(amount) {}

  void processPayment() const override {
    std::cout << "Оплата электронным кошельком...\n"
              << "Платёж успешно обработан\n";
  }

  std::string getPaymentName() const override { return "Электронный кошелёк"; }
};

class BankTransfer : public Payment {
public:
  explicit BankTransfer(double amount) : Payment(amount) {}

  void processPayment() const override {
    std::cout << "Выполняется банковский перевод...\n"
              << "Платёж успешно обработан\n";
  }

  std::string getPaymentName() const override { return "Банковский перевод"; }
};

bool readPositiveAmount(double &amount) {
  std::cout << "Введите сумму: ";

  if (!(std::cin >> amount)) {
    std::cout << "Ошибка: некорректный ввод\n";
    return false;
  }

  if (amount <= 0.0) {
    std::cout << "Ошибка: сумма должна быть положительной\n";
    return false;
  }

  return true;
}

void runApplication() {
  int choice = 0;
  double amount = 0.0;

  std::cout << "=== ПЛАТЁЖНАЯ СИСТЕМА ===\n"
            << "1. Банковская карта\n"
            << "2. Электронный кошелёк\n"
            << "3. Банковский перевод\n"
            << "Выберите способ оплаты: ";

  if (!(std::cin >> choice)) {
    std::cout << "Ошибка: некорректный ввод\n";
    return;
  }

  if (choice < 1 || choice > 3) {
    std::cout << "Ошибка: неизвестный способ оплаты\n";
    return;
  }

  if (!readPositiveAmount(amount)) {
    return;
  }

  std::unique_ptr<Payment> payment;

  switch (choice) {
  case 1: 
    payment = std::make_unique<CardPayment>(amount);
    break;

  case 2:
    payment = std::make_unique<WalletPayment>(amount);
    break;

  case 3:
    payment = std::make_unique<BankTransfer>(amount);
    break;

  default:
    break;
  }

  std::cout << "\nСпособ оплаты: " << payment->getPaymentName() << '\n'
            << "Сумма: " << payment->getAmount() << '\n';

  payment->processPayment();
}

int main() {
  runApplication();
  return 0;
}