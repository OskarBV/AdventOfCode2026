#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <array>
#include <utility>
#include <tuple>
#include <cstdlib>

using namespace std;
using gizmo_array = array<tuple<int,int>,3>;

void update_top_gizmos(gizmo_array& top_gizmos, tuple<int,int> new_gizmo);

int main(int argc, char *argv[])
{
    if (argc < 2 || !string_view(argv[1]).ends_with(".txt"))
    {
        cerr << "Usage: program.exe input.txt\n";
        return 1;
    }
    cout << "Turn on rare-gizmo mode? Y/n: ";
    char yes_no;
    cin >> yes_no;
    int rare_bit = (yes_no == 'y'|| yes_no == 'Y') ? -1 : 1;

    string filename = argv[1];
    ifstream file(argv[1]);
    int gizmo = 0;
    string junk;
    map<int, int> gizmo_count{};
    do {
        while (file >> gizmo) {
            gizmo_count[gizmo] = gizmo_count[gizmo] + rare_bit;
        }
        file.clear();
    } while (file >> junk);

    gizmo_array top_gizmos{};
    int filled = 0;
    for (const tuple<int,int> gizmo_item: gizmo_count) {
        if (filled < 3) top_gizmos[filled++] = gizmo_item;
        else update_top_gizmos(top_gizmos, gizmo_item);
    }
    cout << abs(get<0>(top_gizmos[0]) * get<0>(top_gizmos[1]) * get<0>(top_gizmos[2])) 
         << '\n';

    return 0;
}

void update_top_gizmos(gizmo_array& top_gizmos, tuple<int,int> new_gizmo){
    for(int i = 0; i < 3; ++i ){
        if( get<1>(top_gizmos[i]) < get<1>(new_gizmo)){
            swap(top_gizmos[i], new_gizmo);
        }
    }
}