#include <iostream>
#include <string>

class Processor {
private:
  std::string brand;
  int cores;
  double frequency;

public:
  Processor(const std::string &brand, int cores, double frequency)
      : brand(brand), cores(cores), frequency(frequency) {}

  void displayInfo() const {
    std::cout << "Процессор: " << brand << '\n';
    std::cout << "Количество ядер: " << cores << '\n';
    std::cout << "Частота: " << frequency << " GHz\n";
  }

  void start() const { std::cout << "Процессор запущен\n"; }
};

class RAM {
private:
  std::string brand;
  int capacity;

public:
  RAM(const std::string &brand, int capacity)
      : brand(brand), capacity(capacity) {}

  void displayInfo() const {
    std::cout << "Оперативная память: " << brand << '\n';
    std::cout << "Объём: " << capacity << " GB\n";
  }
};

class Computer {
private:
  std::string name;
  Processor processor;
  RAM ram;

public:
  Computer(const std::string &name, const Processor &processor, const RAM &ram)
      : name(name), processor(processor), ram(ram) {}

  void displayInfo() const {
    std::cout << "\nКомпьютер: " << name << '\n';

    processor.displayInfo();
    ram.displayInfo();
  }

  void start() const {
    std::cout << "\nЗапуск компьютера: " << name << '\n';
    processor.start();
    std::cout << "Компьютер готов к работе\n";
  }
};

void runApplication() {
  Processor processor("Intel Core i7", 16, 2.4);
  RAM ram("Kingston", 32);
  Computer computer("Gaming PC", processor, ram);

  computer.displayInfo();
  computer.start();
}

int main() {
  runApplication();
  return 0;
}
