#pragma once
#include <functional>
#include <vector>

template <typename... Args>
class Signal {
private:
    std::vector<std::function<void(Args...)>> slots;

public:
    // Подписка на событие
    void connect(std::function<void(Args...)> slot) {
        slots.push_back(slot);
    }

    // Вызов всех подписанных функций
    void emit(Args... args) const {
        for (const auto& slot : slots) {
            slot(args...);
        }
    }

    // Удобный оператор для вызова: mySignal(arg1, arg2);
    void operator()(Args... args) const {
        emit(args...);
    }
};