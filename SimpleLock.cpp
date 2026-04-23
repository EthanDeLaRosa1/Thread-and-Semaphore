#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

int balance = 200;
mutex balanceLock;

void f1() {
    lock_guard<mutex> lock(balanceLock);
    balance += 10;
}

void f2() {
    lock_guard<mutex> lock(balanceLock);
    balance -= 5;
}

int main() {
    thread t1(f1);
    thread t2(f1);
    thread t3(f2);
    thread t4(f2);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    cout << "Final balance: " << balance << endl;

    return 0;
}