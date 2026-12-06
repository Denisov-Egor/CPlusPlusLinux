#include <iostream>
#include <limits>
#include <string>

class Notification {
private:
  std::string message_;

public:
  explicit Notification(const std::string &message) : message_(message) {}

  virtual ~Notification() = default;

  const std::string &getMessage() const { return message_; }

  virtual void send() const = 0;
  virtual std::string getType() const = 0;
};

class EmailNotification : public Notification {
public:
  explicit EmailNotification(const std::string &message)
      : Notification(message) {}

  void send() const override {
    std::cout << "Отправка электронной почты...\n"
              << "Сообщение: " << getMessage() << '\n'
              << "Статус: Уведомление отправлено\n";
  }

  std::string getType() const override { return "Электронная почта"; }
};

class SmsNotification : public Notification {
public:
  explicit SmsNotification(const std::string &message)
      : Notification(message) {}

  void send() const override {
    std::cout << "Отправка SMS...\n"
              << "Сообщение: " << getMessage() << '\n'
              << "Статус: Уведомление отправлено\n";
  }

  std::string getType() const override { return "SMS"; }
};

class PushNotification : public Notification {
public:
  explicit PushNotification(const std::string &message)
      : Notification(message) {}

  void send() const override {
    std::cout << "Отправка push-уведомления...\n"
              << "Сообщение: " << getMessage() << '\n'
              << "Статус: Уведомление отправлено\n";
  }

  std::string getType() const override { return "Push-уведомление"; }
};

void sendNotification(const Notification &notification) {
  std::cout << "\nТип уведомления: " << notification.getType() << '\n';

  notification.send();
}

void runApplication() {
  int choice = 0;
  std::string message;

  std::cout << "=== СИСТЕМА УВЕДОМЛЕНИЙ ===\n\n"
            << "1. Электронная почта\n"
            << "2. SMS\n"
            << "3. Push-уведомление\n"
            << "\nВыберите способ отправки: ";

  if (!(std::cin >> choice)) {
    std::cout << "Ошибка: некорректный ввод\n";
    return;
  }

  if (choice < 1 || choice > 3) {
    std::cout << "Ошибка: неизвестный способ отправки\n";
    return;
  }

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "Введите сообщение: ";

  if (!std::getline(std::cin, message) || message.empty()) {
    std::cout << "Ошибка: сообщение не может быть пустым\n";
    return;
  }

  switch (choice) {
    case 1: {
      EmailNotification notification(message);
      sendNotification(notification);
      break;
    }

    case 2: {
      SmsNotification notification(message);
      sendNotification(notification);
      break;
    }

    case 3: {
      PushNotification notification(message);
      sendNotification(notification);
      break;
    }
  }
}

int main() {
  runApplication();
  return 0;
}