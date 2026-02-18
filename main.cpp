#include "include/npc.h"
#include "include/orc.h"
#include "include/outlaw.h"
#include "include/werewolf.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <memory>

// Text Observer для вывода на экран
class TextObserver : public IFightObserver {
  private:
    TextObserver() {}; // приватный конструктор → singleton

  public:
    // get возвращает один и тот де обьект
    static std::shared_ptr<IFightObserver> get() {
        static TextObserver instance;
        return std::shared_ptr<IFightObserver>(&instance,
                                               [](IFightObserver *) {});
    }
    // если кто то кого то убил то сообщение
    void on_fight(const std::shared_ptr<NPC> attacker,
                  const std::shared_ptr<NPC> defender, bool win) override {
        if (win) {
            std::cout << std::endl << "Murder --------" << std::endl;
            std::cout << "Killer: ";
            attacker->print();
            std::cout << "Victim: ";
            defender->print();
        }
    }
};

// File Observer для записи в файл
class FileObserver : public IFightObserver {
  private:
    std::ofstream log_file; // Файловый поток для записи логов

    FileObserver() : log_file("log.txt", std::ios::app) {
        if (!log_file.is_open()) {
            std::cerr << "Cannot open log.txt" << std::endl;
        }
    }

  public:
    static std::shared_ptr<IFightObserver> get() {
        static FileObserver instance;
        return std::shared_ptr<IFightObserver>(&instance,
                                               [](IFightObserver *) {});
    }
    // Определяем тип атакующего через dynamic_pointer_cast
    void on_fight(const std::shared_ptr<NPC> attacker,
                  const std::shared_ptr<NPC> defender, bool win) override {

        if (win && log_file.is_open()) {
            log_file << "Murder --------" << std::endl;
            log_file << "Killer: ";
            // Определяем тип атакующего и записываем его
            if (auto outlaw = std::dynamic_pointer_cast<Outlaw>(attacker))
                log_file << "outlaw ";
            else if (auto orc = std::dynamic_pointer_cast<Orc>(attacker))
                log_file << "orc ";
            else if (auto werewolf =
                         std::dynamic_pointer_cast<Werewolf>(attacker))
                log_file << "werewolf ";
            log_file << "{ x:" << attacker->x << ", y:" << attacker->y << "}"
                     << std::endl;

            log_file << "Victim: ";
            if (auto outlaw = std::dynamic_pointer_cast<Outlaw>(defender))
                log_file << "outlaw ";
            else if (auto orc = std::dynamic_pointer_cast<Orc>(defender))
                log_file << "orc ";
            else if (auto werewolf =
                         std::dynamic_pointer_cast<Werewolf>(defender))
                log_file << "werewolf ";
            log_file << "{ x:" << defender->x << ", y:" << defender->y << "}"
                     << std::endl;

            log_file << std::endl;
            log_file.flush(); // Сбрасываем буфер в файл
        }
    }

    ~FileObserver() {
        if (log_file.is_open())
            log_file.close();
    }
};

// Visitor для атакующего NPC
class AttackerVisitor : public IVisitor {
  private:
    std::shared_ptr<NPC> attacker; // Кто атакует
  public:
    // Конструктор принимает атакующего NPC
    AttackerVisitor(std::shared_ptr<NPC> attacker) : attacker(attacker) {}
    // Метод visit для случая, когда защищающийся - Разбойник
    bool visit(const std::shared_ptr<Outlaw> &other) override {
        // Создаем Visitor для конкретного типа атакующего
        if (auto orc = std::dynamic_pointer_cast<Orc>(attacker)) {
            OrcVisitor visitor(orc);
            return visitor.visit(other);
        } else if (auto werewolf =
                       std::dynamic_pointer_cast<Werewolf>(attacker)) {
            WerewolfVisitor visitor(werewolf);
            return visitor.visit(other);
        } else if (auto outlaw = std::dynamic_pointer_cast<Outlaw>(attacker)) {
            OutlawVisitor visitor(outlaw);
            return visitor.visit(other);
        }
        return false;
    }

    bool visit(const std::shared_ptr<Orc> &other) override {
        if (auto orc = std::dynamic_pointer_cast<Orc>(attacker)) {
            OrcVisitor visitor(orc);
            return visitor.visit(other);
        } else if (auto werewolf =
                       std::dynamic_pointer_cast<Werewolf>(attacker)) {
            WerewolfVisitor visitor(werewolf);
            return visitor.visit(other);
        } else if (auto outlaw = std::dynamic_pointer_cast<Outlaw>(attacker)) {
            OutlawVisitor visitor(outlaw);
            return visitor.visit(other);
        }
        return false;
    }

    bool visit(const std::shared_ptr<Werewolf> &other) override {
        if (auto orc = std::dynamic_pointer_cast<Orc>(attacker)) {
            OrcVisitor visitor(orc);
            return visitor.visit(other);
        } else if (auto werewolf =
                       std::dynamic_pointer_cast<Werewolf>(attacker)) {
            WerewolfVisitor visitor(werewolf);
            return visitor.visit(other);
        } else if (auto outlaw = std::dynamic_pointer_cast<Outlaw>(attacker)) {
            OutlawVisitor visitor(outlaw);
            return visitor.visit(other);
        }
        return false;
    }
};

// Фабрика для создания NPC из потока
std::shared_ptr<NPC> factory(std::istream &is) {
    std::shared_ptr<NPC> result;
    int type{0};
    if (is >> type) {
        switch (type) {
        case OutlawType:
            result = std::make_shared<Outlaw>(is);
            break;
        case OrcType:
            result = std::make_shared<Orc>(is);
            break;
        case WerewolfType:
            result = std::make_shared<Werewolf>(is);
            break;
        default:
            std::cerr << "unexpected NPC type: " << type << std::endl;
        }
    } else {
        std::cerr << "Error reading NPC type from stream" << std::endl;
    }

    if (result) {
        result->subscribe(TextObserver::get());
        result->subscribe(FileObserver::get());
    }

    return result;
}

std::shared_ptr<NPC> factory(NpcType type, int x, int y) {
    std::shared_ptr<NPC> result;
    switch (type) {
    case OutlawType:
        result = std::make_shared<Outlaw>(x, y);
        break;
    case OrcType:
        result = std::make_shared<Orc>(x, y);
        break;
    case WerewolfType:
        result = std::make_shared<Werewolf>(x, y);
        break;
    default:
        std::cerr << "Unknown NPC type: " << (int)type << std::endl;
        break;
    }

    if (result) {
        result->subscribe(TextObserver::get());
        result->subscribe(FileObserver::get());
    }

    return result;
}

// Функция сохранения множества NPC в файл
void save(const set_t &array, const std::string &filename) {
    std::ofstream fs(filename);
    fs << array.size() << std::endl;
    // Для каждого NPC вызываем метод save
    for (auto &n : array)
        n->save(fs);
    fs.flush();
    fs.close();
}

// Функция загрузки множества NPC из файла
set_t load(const std::string &filename) {
    set_t result;
    std::ifstream is(filename);

    if (is.good() && is.is_open()) {
        int count;
        is >> count;

        // Создаем каждого NPC с помощью фабрики
        for (int i = 0; i < count; ++i)
            result.insert(factory(is));
        is.close();
    } else
        std::cerr << "Error: " << std::strerror(errno) << std::endl;
    return result;
}

// Вывод на экран
std::ostream &operator<<(std::ostream &os, const set_t &array) {
    for (auto &n : array)
        n->print();
    return os;
}

// Функция боя с использованием паттерна Visitor
set_t fight(const set_t &array, size_t distance) {
    set_t dead_list; // Список убитых NPC
    // Каждый с каждим дерется
    for (const auto &attacker : array) {     // Атакующие
        for (const auto &defender : array) { // Защищающиеся
            if ((attacker != defender) &&
                (attacker->is_close(defender, distance))) {

                // Используем паттерн Visitor для определения исхода боя
                // Создаем посетителя, который знает, кто атакует
                auto visitor = std::make_shared<AttackerVisitor>(attacker);

                // Вызываем accept у защищающегося, передавая посетителя
                // accept вызывает visit у посетителя, передавая себя
                bool success = defender->accept(visitor);

                if (success)
                    dead_list.insert(defender);
            }
        }
    }

    return dead_list;
}

int main() {
    std::srand(std::time(nullptr));
    set_t array; // NPC

    // Генерируем начальное распределение NPC
    std::cout << "Generating NPCs..." << std::endl;
    for (size_t i = 0; i < 100; ++i) {
        array.insert(factory(NpcType(std::rand() % 3 + 1), std::rand() % 501,
                             std::rand() % 501));
    }

    std::cout << "Saving to file..." << std::endl;
    save(array, "npc.txt");

    std::cout << "Loading from file..." << std::endl;
    array = load("npc.txt");

    std::cout << "Начало сражений..." << std::endl
              << "Инициализация NPS" << std::endl
              << array;
    // distance начинается с 20 и увеличивается до 100 с шагом 10
    for (size_t distance = 20; (distance <= 100) && !array.empty();
         distance += 10) {

        auto dead_list = fight(array, distance);
        for (auto &d : dead_list)
            array.erase(d);

        std::cout << "\nСтатистика боя ----------" << std::endl
                  << "Дистанция: " << distance << std::endl
                  << "Убитые: " << dead_list.size() << std::endl
                  << "Выжившие: " << array.size() << std::endl
                  << std::endl;
    }

    std::cout << "Выжившие:" << std::endl << array;

    return 0;
}