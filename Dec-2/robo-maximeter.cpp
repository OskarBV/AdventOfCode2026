#include<map>
#include<fstream>
#include<iostream>
#include<array>

using namespace std;

const map<char,int> stop_types = {
    {'r', 0}, // red
    {'o', 1}, // orange
    {'y', 2}, // yellow
    {'g', 3}, // green
    {'b', 4}, // blue
    {'v', 5}  // violet
};

int main(int argc, char *argv[])
{
    if (argc < 2){
        cerr << "Usage: program.exe input\n";
        return 1;
    }
    ifstream file{argv[1]};
    if (!file) {
        cerr << "Failed to open file\n";
        return 1;
    }
    char stop_color{};
    int distance{};

    array<int, 6> stop_counts{};

    while(file>>stop_color){
        stop_counts[stop_types.at(stop_color)]++;
    }
    int skips{};
    for (int stops: stop_counts) {
        if(stops != 0){
            distance += stops*6 -skips;
            skips = 0;
        }
        skips++;
    }
    cout << "Distance travelled: " << distance << " units\n";
    return 0;
}