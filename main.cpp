#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

// Базовый класс наблюдателя
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onWarning(const std::string& message) {}
    virtual void onError(const std::string& message) {}
    virtual void onFatalError(const std::string& message) {}
};

// Наблюдаемый класс
class Observable {
public:
    void addObserver(Observer* observer) {
        observers_.push_back(observer);
    }

    void removeObserver(Observer* observer) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), observer),
            observers_.end()
        );
    }

    void warning(const std::string& message) const {
        for (auto observer : observers_) {
            if (observer) {
                observer->onWarning(message);
            }
        }
    }

    void error(const std::string& message) const {
        for (auto observer : observers_) {
            if (observer) {
                observer->onError(message);
            }
        }
    }

    void fatalError(const std::string& message) const {
        for (auto observer : observers_) {
            if (observer) {
                observer->onFatalError(message);
            }
        }
    }

private:
    std::vector<Observer*> observers_; // Не владеющие указатели
};

// Конкретные классы наблюдателей

// Обработчик предупреждений (вывод в консоль)
class WarningObserver : public Observer {
public:
    void onWarning(const std::string& message) override {
        std::cout << "Warning: " << message << std::endl;
    }
};

// Обработчик ошибок (вывод в файл)
class ErrorObserver : public Observer {
public:
    explicit ErrorObserver(const std::string& filePath) : filePath_(filePath) {}

    void onError(const std::string& message) override {
        std::ofstream file(filePath_, std::ios::app);
        if (file.is_open()) {
            file << "Error: " << message << std::endl;
            file.close();
        }
        else {
            std::cerr << "Unable to open error log file: " << filePath_ << std::endl;
        }
    }

private:
    std::string filePath_;
};

// Обработчик фатальных ошибок (вывод в консоль и файл)
class FatalErrorObserver : public Observer {
public:
    explicit FatalErrorObserver(const std::string& filePath) : filePath_(filePath) {}

    void onFatalError(const std::string& message) override {
        // Вывод в консоль
        std::cerr << "Fatal Error: " << message << std::endl;

        // Вывод в файл
        std::ofstream file(filePath_, std::ios::app);
        if (file.is_open()) {
            file << "Fatal Error: " << message << std::endl;
            file.close();
        }
        else {
            std::cerr << "Unable to open fatal error log file: " << filePath_ << std::endl;
        }
    }

private:
    std::string filePath_;
};

int main() {
    // Создаем наблюдаемый объект
    Observable logger;

    // Создаем наблюдателей
    WarningObserver warningObserver;
    ErrorObserver errorObserver("errors.log");
    FatalErrorObserver fatalErrorObserver("fatal_errors.log");

    // Подписываем наблюдателей
    logger.addObserver(&warningObserver);
    logger.addObserver(&errorObserver);
    logger.addObserver(&fatalErrorObserver);

    // Генерируем события
    logger.warning("This is a warning message");
    logger.error("This is an error message");
    logger.fatalError("This is a fatal error message");

    // Отписываем одного наблюдателя
    logger.removeObserver(&errorObserver);

    // Генерируем события снова
    logger.warning("Another warning");
    logger.error("This error won't be logged to file");
    logger.fatalError("Critical failure");

    return 0;
}