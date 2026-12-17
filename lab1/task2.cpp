#include <iostream>
#include <ctime>

int main() {
    volatile int n = 10; // volatile, чтобы в release цикл не выкинулся
    long long f = 1;
    long long sum = 0;

    clock_t start = clock();

    for (int k = 0; k < 10000000; k++) {
        f = 1;
        int m = n;
        for (int i = 1; i <= m; i++) {
            f = f * i;
        }
        sum = sum + f;
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "10! = " << f << std::endl;
    std::cout << "sum = " << sum << std::endl;
    std::cout << "time: " << seconds << " s" << std::endl;

    system("pause");
}
