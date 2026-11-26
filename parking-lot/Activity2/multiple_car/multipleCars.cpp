#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <vector>

// Entry variable
std::mutex entry_mtx;

bool entry_request = false; // Flag sættes af bil
bool entry_granted = false; // Flag sættes af entry
bool car_enter = false;     // Flag sættes af bil

struct
{
    std::condition_variable request;
    std::condition_variable granted;
    std::condition_variable entered;
} entry_cv;

// Exit variable
std::mutex exit_mtx;

bool exit_request = false;
bool exit_granted = false;
bool car_exit = false;

struct
{
    std::condition_variable request;
    std::condition_variable granted;
    std::condition_variable exit;
} exit_cv;

// Kun til at beskytte std::cout, så flere tråde ikke printer samtidig
std::mutex print_mtx;

// Car thread
void car(int id)
{

    while (1)
    {
        int parkTid = 1 + rand() % 10;
        {
            std::unique_lock<std::mutex> lock(entry_mtx);

            {
                std::lock_guard<std::mutex> plock(print_mtx);
                std::cout << "Bil: " << id << " Holder ved entry gate" << std::endl;
            }
            entry_request = true;
            entry_cv.request.notify_one();

            entry_cv.granted.wait(lock, []
                                  { return entry_granted; });

            {
                std::lock_guard<std::mutex> plock(print_mtx);
                std::cout << "Bil: koerer ind" << std::endl;
            }
            car_enter = true;
            entry_cv.entered.notify_one();
        }

        // Bil parkeret
        {
            std::lock_guard<std::mutex> plock(print_mtx);
            std::cout << "Bil: Parkerer i " << parkTid << " Sekunder" << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::seconds(parkTid));

        // Udkøresel
        {
            std::unique_lock<std::mutex> lock(exit_mtx);

            {
                std::lock_guard<std::mutex> plock(print_mtx);
                std::cout << "Bil: " << id << " Holder ved exit gate" << std::endl;
            }

            exit_request = true;
            exit_cv.request.notify_one();

            exit_cv.granted.wait(lock, []
                                 { return exit_granted; });

            {
                std::lock_guard<std::mutex> plock(print_mtx);
                std::cout << "Bil: " << id << " Koerer ud" << std::endl;
            }
            car_exit = true;
            exit_cv.exit.notify_one();

            {
                std::lock_guard<std::mutex> plock(print_mtx);
                std::cout << "Bil:" << id << " Er koert ud" << std::endl;
            }
        }
    }
}

// entry gate thread
void entryGate()
{
    while (1)
    {
        std::unique_lock<std::mutex> lock(entry_mtx); // lav et lås objekt der hedder lock
                                                      // og lav det en unique_lock da det er et krav hvis vi vil anvende wait

        entry_cv.request.wait(lock, []
                              { return entry_request; });
        {
            std::lock_guard<std::mutex> plock(print_mtx);
            std::cout << "Entry: Bil registreret og bom aabner" << std::endl;
        }
        entry_granted = true;

        entry_cv.granted.notify_one();

        entry_cv.entered.wait(lock, []
                              { return car_enter; });
        {
            std::lock_guard<std::mutex> plock(print_mtx);
            std::cout << "Entry: Bommen lukker" << std::endl;
        }

        entry_request = false; // Flag sættes af bilen
        entry_granted = false;
        car_enter = false;
    }
}

// Exit gate
void exitGate()
{
    while (1)
    {
        std::unique_lock<std::mutex> lock(exit_mtx);

        exit_cv.request.wait(lock, []
                             { return exit_request; });
        {
            std::lock_guard<std::mutex> plock(print_mtx);
            std::cout << "Exit: Bil registreret og bom aabner" << std::endl;
        }
        exit_granted = true;

        exit_cv.granted.notify_one();

        exit_cv.exit.wait(lock, []
                          { return car_exit; });
        {
            std::lock_guard<std::mutex> plock(print_mtx);
            std::cout << "Exit: Bommen lukker" << std::endl;
        }

        exit_request = false;
        exit_granted = false;
        car_exit = false;
    }
}

int main()
{
    std::thread entry(entryGate); // argumentet er entry_gate funktionen
    std::thread exit_t(exitGate);

    std::vector<std::thread> cars;
    for (int id = 1; id <= 10; id++)
    {
        cars.push_back(std::thread(car, id));
    }

    entry.join();
    exit_t.join();

    for (auto &c : cars)
    {
        c.join();
    }

    return 0;
}