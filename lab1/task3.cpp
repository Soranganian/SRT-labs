#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <chrono>

std::mutex m;
volatile int n = 10;

void Func(std::string name) {
    long long f = 1;
    long long sum = 0;

    for (int k = 0; k < 10000000; k++) {
        f = 1;
        int x = n;
        for (int i = 1; i <= x; i++) {
            f = f * i;
        }
        sum = sum + f;
    }

    m.lock();
    std::cout << name << ": 10! = " << f << ", sum = " << sum << std::endl;
    m.unlock();
}

int main() {
    auto start = std::chrono::steady_clock::now();

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> parallel = end - start;
    std::cout << "parallel: " << parallel.count() << " s" << std::endl;

    start = std::chrono::steady_clock::now();

    Func("call1");
    Func("call2");

    end = std::chrono::steady_clock::now();
    std::chrono::duration<double> serial = end - start;
    std::cout << "serial: " << serial.count() << " s" << std::endl;

    system("pause");
}
