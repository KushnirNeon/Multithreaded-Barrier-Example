// g++ compiler

#include <iostream>
#include <fstream>
#include <thread>
#include <barrier>
#include <syncstream>
#include <vector>
#include <string>

using namespace std;

ofstream outputFile("output.txt");

void f (char x, int i)
{
    osyncstream(outputFile) << "Action " << i << " was performed from set " << x << "\n";
}

int main()
{
    osyncstream(outputFile) << "Calculation started\n";

    const int nt = 7;
    barrier barrier(nt);
    jthread threads[nt];

    vector <vector <pair <char, int>>> steps =
            {
            {{'a', 1}, {'a', 2}, {'a', 3}, {'a', 4}, {'a', 5}, {'a', 6}, {'a', 7}},
            {{'b', 1}, {'b', 2}, {'b', 3}, {'b', 4}, {'b', 5}, {'b', 6}, {'d', 1}},
            {{'b', 7}, {'b', 8}, {'c', 1}, {'c', 2}, {'c', 3}, {'c', 4}, {'d', 2}},
            {{'c', 5}, {'c', 6}, {'c', 7}, {'c', 8}, {'e', 1}, {'e', 2}, {'d', 3}},
            {{'e', 3}, {'e', 4}, {'e', 5}, {'e', 6}, {'e', 7}, {'e', 8}, {'d', 4}},
            {{'f', 1}, {'f', 2}, {'f', 3}, {'f', 4}, {'f', 5}, {'f', 6}, {'d', 5}},
            {{'g', 1}, {'g', 2}, {'g', 3}, {'d', 7}, {'d', 8}, {'d', 9}, {'d', 6}},
            {{'g', 4}, {'g', 5}, {'h', 1}, {'h', 2}, {'h', 3}, {'h', 4}, {'i', 1}},
            {{'i', 2}, {'i', 3}, {'i', 4}, {'i', 5}, {'i', 6}, {'i', 7}, {'i', 8}},
            {{'j', 1}, {'j', 2}, {'j', 3}, {'j', 4}, {'j', 5}, {'j', 6}, {'j', 7}},
            {{'j', 8}, {'\0', 0}, {'\0', 0}, {'\0', 0}, {'\0', 0}, {'\0', 0}, {'\0', 0}}
            };

    for (int i = 0; i < nt; i++)
    {
        threads[i] = jthread([&, i](){
            for (auto & step : steps)
            {
                if (step[i].first != '\0' && step[i].second != 0)
                {
                    f(step[i].first, step[i].second);
                    barrier.arrive_and_wait();
                }
                else
                {
                    (void) barrier.arrive();
                }
            }
        });
    }

    for (auto & thread : threads)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }

    osyncstream(outputFile) << "Calculation complete\n";

    return 0;

}
