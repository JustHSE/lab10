#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <stdexcept>

template <typename T>
class MyPipeline {
private:
    struct Step {
        std::string name;
        std::function<T(T)> func;
    };
    std::vector<Step> steps;

public:
    MyPipeline() = default;

    size_t size() const {
        return steps.size();
    }

    bool empty() const {
        return steps.empty();
    }

    void clear() {
        steps.clear();
    }

    template <typename F>
    void addStep(const std::string& name, F func) {
        if (name.empty()) {
            throw std::invalid_argument("Имя шага не может быть пустым");
        }
        steps.push_back({name, std::function<T(T)>(func)});
    }

    void removeStep(size_t index) {
        if (index >= steps.size()) {
            throw std::out_of_range("Выход за пределы");
        }
        steps.erase(steps.begin() + index);
    }

    T run(T value) const {
        T result = value;
        for (const auto& step : steps) {
            result = step.func(result);
        }
        return result;
    }

    std::vector<T> trace(T value) const {
        std::vector<T> history;
        T current = value;
        for (const auto& step : steps) {
            current = step.func(current);
            history.push_back(current);
        }
        return history;
    }

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const MyPipeline<U>& pipeline);
};

template <typename U>
std::ostream& operator<<(std::ostream& os, const MyPipeline<U>& pipeline) {
    os << "Шаги: " << pipeline.size() << "\n";
    for (size_t i = 0; i < pipeline.steps.size(); ++i) {
        os << i << ") " << pipeline.steps[i].name << "\n";
    }
    return os;
}

int main() {
    system("chcp 65001");
    system("cls");
    MyPipeline<int> intPipe;
    intPipe.addStep("Добавить 10", [](int x) { return x + 10; });
    intPipe.addStep("Умножить на 2", [](int x) { return x * 2; });
    intPipe.addStep("Вычесть 5", [](int x) { return x - 5; });

    std::cout << "--- Числовой пайплайн ---\n";
    std::cout << intPipe;

    int intVal = 5;
    std::cout << "Run (" << intVal << "): " << intPipe.run(intVal) << "\n";

    std::cout << "Trace (" << intVal << "): ";
    std::vector<int> intTrace = intPipe.trace(intVal);
    for (int v : intTrace) {
        std::cout << v << " ";
    }
    std::cout << "\n\n";

    MyPipeline<std::string> strPipe;
    strPipe.addStep("Prefix", [](std::string s) { return "Data: " + s; });
    strPipe.addStep("Suffix", [](std::string s) { return s + " [pro_cess_ed_0_0]"; });
    strPipe.addStep("Upper", [](std::string s) {
        for (char& c : s) c = std::toupper(static_cast<unsigned char>(c));
        return s;
    });

    std::cout << "--- Строковый Пайплайн ---\n";
    std::string strVal = "Hello from Lab10!";
    std::cout << "Run (\"" << strVal << "\"): " << strPipe.run(strVal) << "\n\n";

    std::cout << "--- Исключения ---\n";
    try {
        intPipe.removeStep(100);
    } catch (const std::out_of_range& e) {
        std::cout << "Исключение: " << e.what() << "\n";
    }

    try {
        strPipe.addStep("", [](std::string s) { return s; });
    } catch (const std::invalid_argument& e) {
        std::cout << "Исключение: " << e.what() << "\n";
    }

    return 0;
}
