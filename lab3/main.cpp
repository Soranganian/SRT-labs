#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <functional>

int coins = 101;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    while (true) {
        m.lock();

        // монеты кончились или осталась одна лишняя
        if (coins == 0 || (coins == 1 && thief_coins == companion_coins)) {
            m.unlock();
            break;
        }

        if (thief_coins <= companion_coins) {
            coins--;
            thief_coins++;
            std::cout << name << " :" << thief_coins << " " << companion_coins
                      << " ostalos " << coins << std::endl;
        }

        m.unlock();
        std::this_thread::yield();
    }
}

int main() {
    int tests[] = { 0, 1, 2, 5, 100, 101 };

    for (int i = 0; i < 6; i++) {
        coins = tests[i];
        int Bob_coins = 0;
        int Tom_coins = 0;

        std::cout << "Vsego monet: " << coins << std::endl;

        std::thread t1(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
        std::thread t2(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));
        t1.join();
        t2.join();

        std::cout << "Bob: " << Bob_coins << ", Tom: " << Tom_coins
                  << ", pokoynik: " << coins << std::endl << std::endl;
    }
}
