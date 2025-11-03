#include <bits/stdc++.h>
using namespace std;

struct Item
{
    string name;
    double weight;
    double value;
    bool divisible;
    int priority;

    Item(string n, double w, double v, bool d, int p)
        : name(n), weight(w), value(v), divisible(d), priority(p) {}

    double valuePerWeight() const
    {
        return value / weight;
    }
};

// Sorting: first by priority (lower = more important),
// then by value/weight ratio (higher first)
bool compare(const Item &a, const Item &b)
{
    if (a.priority == b.priority)
        return a.valuePerWeight() > b.valuePerWeight();
    return a.priority < b.priority;
}

void fractionalKnapsack(vector<Item> items, double capacity, double &totalWeightCarried, double &totalValue)
{
    sort(items.begin(), items.end(), compare);

    cout << "\nSorted Items (by Priority, then Value/Weight):\n";
    cout << left << setw(20) << "Item"
         << setw(15) << "Weight(kg)"
         << setw(15) << "Value"
         << setw(15) << "Priority"
         << setw(15) << "Value/Weight"
         << setw(15) << "Type" << "\n";

    for (auto &it : items)
    {
        cout << left << setw(20) << it.name
             << setw(15) << it.weight
             << setw(15) << it.value
             << setw(15) << it.priority
             << setw(15) << fixed << setprecision(2) << it.valuePerWeight()
             << setw(15) << (it.divisible ? "Divisible" : "Indivisible") << "\n";
    }

    cout << "\n--- Items Selected ---\n";
    int itemCnt = 1;
    for (auto &it : items)
    {
        if (capacity <= 0)
            break;

        if (it.divisible)
        {
            double takenWeight = min(capacity, it.weight);
            double takenValue = takenWeight * it.valuePerWeight();

            totalValue += takenValue;
            totalWeightCarried += takenWeight;
            capacity -= takenWeight;

            cout << itemCnt++ << ". " << it.name << " - " << takenWeight << " kg"
                 << " | Utility = " << takenValue
                 << " | Priority = " << it.priority
                 << " | Divisible\n";
        }
        else
        {
            if (it.weight <= capacity)
            {
                totalValue += it.value;
                totalWeightCarried += it.weight;
                capacity -= it.weight;

                cout << itemCnt++ << ". " << it.name << " - " << it.weight << " kg"
                     << " | Utility = " << it.value
                     << " | Priority = " << it.priority
                     << " | Indivisible\n";
            }
        }
    }
}

int main()
{
    vector<Item> items = {
        Item("medicines", 10, 100, false, 1),
        Item("water", 30, 90, true, 2),
        Item("food packets", 20, 70, true, 2),
        Item("blankets", 40, 50, false, 3),
        Item("infant injection", 5, 60, false, 1),
    };

    cout << "Enter total capacity of boat in kg : ";
    double capacity;
    cin >> capacity;

    double totalWeightCarried = 0.0, totalValue = 0.0;

    fractionalKnapsack(items, capacity, totalWeightCarried, totalValue);

    cout << "\n\n--------- FINAL REPORT -------------\n";
    cout << "Maximum Utility Value = " << totalValue
         << " | Total Weight Carried = " << totalWeightCarried << " kg\n";

    return 0;
}
