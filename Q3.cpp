#include <iostream>
#include <thread>
#include <semaphore>

using namespace std;

binary_semaphore semSecond(0);
binary_semaphore semThird(0);

void runMeFirst() {
    cout << "Run me first" << endl;
    semSecond.release();
}

void runMeSecond() {
    semSecond.acquire();
    cout << "I run second" << endl;
    semThird.release();
}

void runMeThird() {
    semThird.acquire();
    cout << "I run third" << endl;
}

int main() {
    thread t1(runMeThird);
    thread t2(runMeSecond);
    thread t3(runMeFirst);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}