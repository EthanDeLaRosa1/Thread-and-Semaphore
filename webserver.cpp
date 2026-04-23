#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <chrono>
#include <random>
#include <vector>

using namespace std;

struct requestStructure {
    int request_id;
    string ip_address;
    string page_requested;
};

queue<requestStructure> msg_queue;

mutex queueMutex;
mutex coutMutex;
condition_variable cv;

int requestCounter = 0;
const int TOTAL_REQUESTS = 20;
bool doneListening = false;

string webPages[10] = {
    "google.com",
    "yahoo.com",
    "youtube.com",
    "amazon.com",
    "facebook.com",
    "wikipedia.org",
    "reddit.com",
    "netflix.com",
    "github.com",
    "openai.com"
};

void listen() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> sleepDist(1, 3);
    uniform_int_distribution<> pageDist(0, 9);

    for (int i = 0; i < TOTAL_REQUESTS; i++) {
        this_thread::sleep_for(chrono::seconds(sleepDist(gen)));

        requestStructure req;

        {
            lock_guard<mutex> lock(queueMutex);
            requestCounter++;
            req.request_id = requestCounter;
            req.ip_address = "";
            req.page_requested = webPages[pageDist(gen)];

            msg_queue.push(req);
        }

        cv.notify_one();
    }

    {
        lock_guard<mutex> lock(queueMutex);
        doneListening = true;
    }

    cv.notify_all();
}

void do_request(int thread_id) {
    while (true) {
        requestStructure req;

        {
            unique_lock<mutex> lock(queueMutex);

            cv.wait(lock, [] {
                return !msg_queue.empty() || doneListening;
            });

            if (msg_queue.empty() && doneListening) {
                break;
            }

            req = msg_queue.front();
            msg_queue.pop();
        }

        {
            lock_guard<mutex> lock(coutMutex);
            cout << "thread " << thread_id
                 << " completed request " << req.request_id
                 << " requesting webpage " << req.page_requested
                 << endl;
        }
    }
}

int main() {
    int n = 4;

    thread listener(listen);

    vector<thread> workers;
    for (int i = 0; i < n; i++) {
        workers.push_back(thread(do_request, i + 1));
    }

    listener.join();

    for (auto& worker : workers) {
        worker.join();
    }

    cout << "All requests completed." << endl;

    return 0;
}