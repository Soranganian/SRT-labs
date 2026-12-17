#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <functional>

// кука уволили
//const int gluttony = 100;
//const int efficiency_factor = 1;

// кук остался не оплачен
//const int gluttony = 100;
//const int efficiency_factor = 100;

// кук сам уволился
const int gluttony = 1;
const int efficiency_factor = 1;

int dish1 = 3000;
int dish2 = 3000;
int dish3 = 3000;

int eaten1 = 0;
int eaten2 = 0;
int eaten3 = 0;

// true - толстяк может есть
bool turn1 = false;
bool turn2 = false;
bool turn3 = false;

bool stop = false;

class MyMutex {
private:
    std::atomic<bool> locked = false;

public:
    void lock() {
        bool expected = false;
        while (!locked.compare_exchange_weak(expected, true)) {
            expected = false;
            std::this_thread::yield();
        }
    }

    void unlock() {
        locked.store(false);
    }
};

MyMutex m;

void Fatso(int& dish, int& eaten, bool& turn) {
    while (true) {
        m.lock();

        if (stop || eaten > 10000) {
            m.unlock();
            break;
        }

        if (turn) {
            if (dish < gluttony) {
                std::cout << "Kuka uvolili" << std::endl;
                stop = true;
            } else {
                dish -= gluttony;
                eaten += gluttony;
                turn = false;
            }
        }

        m.unlock();
        std::this_thread::yield();
    }
}

void Cook() {
    auto start = std::chrono::steady_clock::now();

    while (true) {
        m.lock();

        if (stop) {
            m.unlock();
            break;
        }

        if (eaten1 > 10000 && eaten2 > 10000 && eaten3 > 10000) {
            std::cout << "Kuk ne poluchil zarplatu" << std::endl;
            stop = true;
        } else if (std::chrono::steady_clock::now() - start >= std::chrono::seconds(5)) {
            std::cout << "Kuk uvolilsya sam" << std::endl;
            stop = true;
        } else if (!turn1 && !turn2 && !turn3) {
            dish1 += efficiency_factor;
            dish2 += efficiency_factor;
            dish3 += efficiency_factor;

            // мертвые не едят
            turn1 = eaten1 <= 10000;
            turn2 = eaten2 <= 10000;
            turn3 = eaten3 <= 10000;
        }

        m.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

int main() {
    std::cout << "gluttony = " << gluttony << std::endl;
    std::cout << "efficiency_factor = " << efficiency_factor << std::endl;

    std::thread fatso1(Fatso, std::ref(dish1), std::ref(eaten1), std::ref(turn1));
    std::thread fatso2(Fatso, std::ref(dish2), std::ref(eaten2), std::ref(turn2));
    std::thread fatso3(Fatso, std::ref(dish3), std::ref(eaten3), std::ref(turn3));
    std::thread cook(Cook);

    fatso1.join();
    fatso2.join();
    fatso3.join();
    cook.join();

    std::cout << "Tolstyak 1: syel " << eaten1 << ", ostalos " << dish1 << std::endl;
    std::cout << "Tolstyak 2: syel " << eaten2 << ", ostalos " << dish2 << std::endl;
    std::cout << "Tolstyak 3: syel " << eaten3 << ", ostalos " << dish3 << std::endl;
}
