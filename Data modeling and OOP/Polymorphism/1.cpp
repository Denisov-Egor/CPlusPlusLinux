#include <iostream>
#include <string>

class Device {
public:
  explicit Device(const std::string &name) : name_(name) {}

  virtual ~Device() = default;

  virtual void start() const {
    std::cout << name_ << ": устройство запущено\n";
  }

  virtual void stop() const {
    std::cout << name_ << ": устройство остановлено\n";
  }

protected:
  std::string name_;
};

class Computer : public Device {
public:
  explicit Computer(const std::string &name) : Device(name) {}

  void start() const override {
    std::cout << name_ << ": компьютер загружается\n";
  }

  void stop() const override {
    std::cout << name_ << ": компьютер завершает работу\n";
  }
};

class Printer : public Device {
public:
  explicit Printer(const std::string &name) : Device(name) {}

  void start() const override {
    std::cout << name_ << ": принтер готов к печати\n";
  }

  void stop() const override {
     std::cout << name_ << ": принтер выключается\n";
  }
};

class Router : public Device {
 public:
  explicit Router(const std::string& name) : Device(name) {}

  void start() const override {
    std::cout << name_ << ": маршрутизатор подключается к сети\n";
  }

  void stop() const override {
    std::cout << name_ << ": маршрутизатор отключается от сети\n";
  }
};

void runApplication() {
  Computer computer("Компютер");
  Printer printer("Принтер");
  Router router("Маршрутизатор");

  Device* devices[] = {&computer, &printer, &router};

  std::cout << "=== Запуск устройств ===\n";

  for (Device* device : devices) {
    device->start();
  }

  std::cout << "\n=== Остановка устройств ===\n";

  for (Device* device : devices) {
    device->stop();
  }
}

int main() {
  runApplication();
  return 0;
}