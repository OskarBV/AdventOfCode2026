#include<map>
#include<fstream>
#include<iostream>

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
    if (argc < 2) {
        cerr << "Usage: program.exe input\n";
        return 1;
    }
    ifstream file{argv[1]};
    if (!file) {
        cerr << "Failed to open file\n";
        return 1;
    }
    char stop_color{};
    int next_stop{};
    int last_stop{};
    int distance{};

    while(file>>stop_color){
        next_stop = stop_types.at(stop_color);
        if(last_stop >= next_stop) {
            distance+= 6;
        }
        last_stop = next_stop;
    }
    distance += next_stop;
    cout << "Distance travelled: " << distance << " units\n";
    return 0;
}