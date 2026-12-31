#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <stdlib.h>


using namespace std;
bool HasWater = false;
int WaterAmount = 3;
double PurchasedMeals;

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
        cout << "\n---"<<category << "---\n";
        for (const auto& item:items) {
            system("Color 07");
            cout << item.name << "\t$" <<item.price << "\n";
        }
    }
};

#include <limits>
#include <string>
#include <iostream>

string askInput(const string& Question) {
    cout << Question << ": ";
    string Answer;

    // Clear any leftover '\n' if a previous `cin >>` ran before this call.
    if (cin.peek() == '\n') {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (!getline(cin, Answer)) {
        cin.clear();
        return "";
    }
    return Answer;
}

void displayOptions() {
    std::vector<string> Choices {
        {"View menu"},
        {"Order"},
        {"Check out"},
    };
    if (HasWater == true) {
        Choices.push_back("Refill Water");
    } else {
        HasWater = false;
    }
    int index = 1;
    for (const auto& Option : Choices ) {
        cout << "["<<index<<"] "<<Option<<"\n";
        index++;
    }
}


int main() {
    cout << "Welcome to The Restaurant!\n";
    string ChoiceChosen; 
    displayOptions();
    ChoiceChosen = askInput("Choose an action");
    int ChoiceIndex = std::stoi(ChoiceChosen);
    cout << ChoiceIndex;
    if (ChoiceIndex == 1) {
        displayMenu(Menu);
        ChoiceChosen = askInput("Choose an action");
        int ChoiceIndex = std::stoi(ChoiceChosen);
    } 
    else if (ChoiceIndex ==2) {
        string OrderedFood;
        OrderedFood = askInput("What would you like to order");
        bool Found = false;
        for (const auto& [category, items] : Menu) { 
            for (const auto& item : items) {
                if (OrderedFood == item.name) {
                    PurchasedMeals += item.price;
                    cout << item.name << " has been purchased.";
                    Found = true;
                }
                }
            }

        if (Found == false) {
          cout << OrderedFood << " is not on our menu. Sorry!";
        }
    
    }
    else if (ChoiceIndex ==3) {
        //Pay 
    }
    else if (ChoiceIndex ==4) {

    }
    
}
