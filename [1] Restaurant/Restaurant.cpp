#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <stdlib.h>


using namespace std;
bool HasWater = false;
int WaterAmount = 3;
double PurchasedMealsPrice;
double const TAX = 0.06;
vector<string> PurchasedItemsList;

struct menuItem {
    std::string name;
    double price;
};
using MenuType = map<string,vector<menuItem>>;

#include <iomanip>

void PrintReceipt(const MenuType& menu, const std::vector<std::string>& PurchasedItemsList) {
    // 1. Build a quick name -> price lookup from Menu
    std::map<std::string, double> priceLookup;
    for (const auto& [category, items] : menu) {
        for (const auto& item : items) {
            priceLookup[item.name] = item.price;
        }
    }

    // 2. Count how many times each item was ordered
    std::map<std::string, int> counts;
    for (const auto& name : PurchasedItemsList) {
        counts[name]++;
    }

    // 3. Print formatted receipt
    double grandTotal = 0.0;
    std::cout << "\n============ RECEIPT ============\n";
    std::cout << std::fixed << std::setprecision(2);

    for (const auto& [name, count] : counts) {
        double unitPrice = priceLookup.count(name) ? priceLookup[name] : 0.0;
        double lineTotal = unitPrice * count;
        grandTotal += lineTotal;

        std::string label = name + " x" + std::to_string(count);
        std::cout << std::left << std::setw(24) << label
                  << std::right << std::setw(7) << ("$" + std::to_string(lineTotal).substr(0, 5)) // or print lineTotal directly below
                  << "\n";
    }

    std::cout << "---------------------------------\n";
    std::cout << std::left << std::setw(24) << "Subtotal"
              << std::right << "$" << grandTotal-PurchasedMealsPrice*0.06 << "\n"
              << std::left << std::setw(24) << "Tax"
                  << std::right << PurchasedMealsPrice*0.06 << "\n"
                  << std::left << std::setw(24) << "Total"
                  <<std::right << grandTotal;
    std::cout << "\n=================================\n";
}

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

    while (true) {
        displayOptions();
        string ChoiceChosen = askInput("Choose an action");

        int ChoiceIndex = 0;
        try {
            ChoiceIndex = std::stoi(ChoiceChosen);
        } catch (...) {
            cout << "Please enter a number.\n\n";
            continue;
        }

        if (ChoiceIndex == 1) {
            displayMenu(Menu);
            string back = askInput("\nGo back and view actions (y)");
            if (back != "y") {
                break;
            }
        } else if (ChoiceIndex == 2) {
            string OrderedFood = askInput("What would you like to order");
            bool Found = false;

            for (const auto& [category, items] : Menu) {
                for (const auto& item : items) {
                    if (OrderedFood == item.name) {
                        PurchasedMealsPrice += item.price;
                        PurchasedItemsList.push_back(item.name);
                        cout << item.name << " has been purchased.\n\n";
                        Found = true;
                        if (OrderedFood == "Water") {
                            HasWater = true;
                        }
                    }
                }
            }

            if (!Found) {
                cout << OrderedFood << " is not on our menu. Sorry!\n\n";
            }
        } else if (ChoiceIndex == 3) {
            PrintReceipt(Menu, PurchasedItemsList);
            break;
        } else if (ChoiceIndex == 4 && HasWater) {
            if (WaterAmount == 0) {
                WaterAmount = 3;
                cout << "Water refilled.\n\n";
            } else {
                cout << "A refill would cause an overflow. Sorry.\n\n";
            }
        } else {
            cout << "Invalid choice.\n\n";
        }
    }
}
