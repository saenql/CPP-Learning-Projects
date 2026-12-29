#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <stdlib.h>

using namespace std;

struct menuItem {
    std::string name;
    double price;
};
using MenuType = map<string,vector<menuItem>>;



const MenuType Menu = {
        {"Main Dishes", {
            {"Chicken Alfredo", 15.99},
            {"Spaghetti", 12.99},
            {"Ratatouille", 24.99}
        }},
        {"Drinks", {
            {"Water", 0},
            {"Soda",1.99},
            {"Coffee",4.99}
        }},
        {"Desserts", {
            {"Ice Cream",2.49},
            {"Cake",6.99},
            {"Tiramisu", 5.99}
        }}

    };

void displayMenu(const MenuType& menu) {
    for (const auto& [category, items] : menu) {
        system("Color E4");
        cout << "\n"<<category << "\n";
        for (const auto& item:items) {
            system("Color 07");
            cout << item.name << item.price << "\n";
        }
    }
};

int main() {
    displayMenu(Menu);
}
