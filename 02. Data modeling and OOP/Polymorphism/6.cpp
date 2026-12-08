#include <iostream>
#include <memory>
#include <string>

class Plugin {
private:
  std::string name_;

public:
  explicit Plugin(const std::string &name) : name_(name) {}

  virtual ~Plugin() = default;

  const std::string &getName() const { return name_; }

  virtual void execute() const = 0;
};

class AudioPlugin : public Plugin {
public:
  AudioPlugin() : Plugin("Audio Plugin") {}

  void execute() const override { std::cout << "Обработка аудио...\n"; }
};

class VideoPlugin : public Plugin {
public:
  VideoPlugin() : Plugin("Video Plugin") {}

  void execute() const override { std::cout << "Обработка видео...\n"; }
};

class ImagePlugin : public Plugin {
public:
  ImagePlugin() : Plugin("Image Plugin") {}

  void execute() const override { std::cout << "Обработка изображений...\n"; }
};

std::unique_ptr<Plugin> createPlugin(int choice) {
  switch (choice) {
  case 1:
    return std::make_unique<AudioPlugin>();

  case 2:
    return std::make_unique<VideoPlugin>();

  case 3:
    return std::make_unique<ImagePlugin>();

  default:
    return nullptr;
  }
}

void executePlugin(const Plugin &plugin) {
  std::cout << "Плагин: " << plugin.getName() << '\n';

  plugin.execute();

  std::cout << "Плагин успешно выполнен.\n";
}

void runApplication() {
  int choice = 0;

  std::cout << "=== PLUGIN MANAGER ===\n\n"
            << "1. Аудиоплагин\n"
            << "2. Видеоплагин\n"
            << "3. Плагин изображений\n"
            << "\nВыберите плагин: ";

  if (!(std::cin >> choice)) {
    std::cout << "Ошибка: некорректный ввод\n";
    return;
  }

  std::unique_ptr<Plugin> plugin = createPlugin(choice);

  if (plugin == nullptr) {
    std::cout << "Ошибка: неизвестный плагин\n";
    return;
  }

  executePlugin(*plugin);
}

int main() {
  runApplication();
  return 0;
}
