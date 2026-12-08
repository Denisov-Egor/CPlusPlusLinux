#include <iostream>
#include <string>
#include <typeinfo>

class Device {
public:
  virtual ~Device() = default;

  virtual std::string getName() const = 0;
  virtual std::string getType() const = 0;
};

class Computer : public Device {
public:
  std::string getName() const override { return "Рабочий компьютер"; }

  std::string getType() const override { return "Computer"; }

  void runPrograms() const { std::cout << "Запуск программ...\n"; }
};

class Smartphone : public Device {
public:
  std::string getName() const override { return "Мобильный телефон"; }

  std::string getType() const override { return "Smartphone"; }

  void makeCall() const { std::cout << "Выполнение звонка...\n"; }
};

class Printer : public Device {
public:
  std::string getName() const override { return "Офисный принтер"; }

  std::string getType() const override { return "Printer"; }

  void printDocument() const { std::cout << "Печать документа...\n"; }
};

void inspectDevice(const Device &device) {
  std::cout << "Название: " << device.getName() << '\n'
            << "Тип: " << device.getType() << '\n';

  std::cout << "Фактический тип: " << typeid(device).name() << '\n';

  if (const auto *computer = dynamic_cast<const Computer *>(&device)) {
    std::cout << "Компьютер обноружен.\n";
    computer->runPrograms();
  } else if (const auto *smartphone =
                 dynamic_cast<const Smartphone *>(&device)) {
    std::cout << "Смарфтон обноружен.\n";
    smartphone->makeCall();
  } else if (const auto *printer = dynamic_cast<const Printer *>(&device)) {
    std::cout << "Принетер обноружен.\n";
    printer->printDocument();
  }
}

void runApplication() {
  int choice = 0;

  std::cout << "=== DEVICE INSPECTOR ===\n\n"
            << "1. Компьютер\n"
            << "2. Смартфон\n"
            << "3. Принтер\n"
            << "\nВыберите устройство: ";

  if (!(std::cin >> choice)) {
    std::cout << "Ошибка: не коректный ввод.\n";
    return;
  }

  switch (choice) {
  case 1: {
    Computer computer;
    inspectDevice(computer);
    break;
  }
  case 2: {
    Smartphone smartphone;
    inspectDevice(smartphone);
    break;
  }

  case 3: {
    Printer printer;
    inspectDevice(printer);
    break;
  }

  default:
    std::cout << "Ошибка: неизвестное устройство\n";
    break;
  }
}

int main() {
  runApplication();
  return 0;
}