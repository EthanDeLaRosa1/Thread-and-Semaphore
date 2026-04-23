#include <iostream>
#include <thread>
#include <semaphore>

using namespace std;

binary_semaphore sem(0);

void runMeFirst() {
    cout << "Run me first" << endl;
    sem.release();
}

void runMeSecond() {
    sem.acquire();
    cout << "I run second" << endl;
}

int main() {
    thread t1(runMeSecond);
    thread t2(runMeFirst);

    t1.join();
    t2.join();

    return 0;
}