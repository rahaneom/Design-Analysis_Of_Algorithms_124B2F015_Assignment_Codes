#include <bits/stdc++.h>
using namespace std;

// #define NUM_ORDERS 1000000

struct Order
{
    string order_id;
    time_t timestamp;
};

void merge(vector<Order> &orders, int low, int mid, int high)
{
    int left = low, right = mid + 1;
    vector<Order> temp;

    while (left <= mid && right <= high)
    {
        if (orders[left].timestamp <= orders[right].timestamp)
        {
            temp.push_back(orders[left]);
            left++;
        }
        else
        {
            temp.push_back(orders[right]);
            right++;
        }
    }

    while (left <= mid)
    {
        temp.push_back(orders[left]);
        left++;
    }
    while (right <= high)
    {
        temp.push_back(orders[right]);
        right++;
    }

    int j = 0;

    for (int i = low; i <= high; i++)
    {
        orders[i] = temp[j];
        j++;
    }
}

void merge_sort(vector<Order> &orders, int low, int high)
{
    if (low >= high)
        return;

    int mid = (low + high) / 2;

    merge_sort(orders, low, mid);
    merge_sort(orders, mid + 1, high);
    merge(orders, low, mid, high);
}

void generate_orders(vector<Order> &orders, int n)
{
    struct tm base_time = {0};

    base_time.tm_year = 2025 - 1900;
    base_time.tm_mon = 7;
    base_time.tm_mday = 2;
    base_time.tm_hour = 3;

    time_t base = mktime(&base_time);

    for (int i = 0; i < n; i++)
    {
        int random_minutes = rand() % 100000;
        orders[i].timestamp = base + (random_minutes * 60);
        orders[i].order_id = "ORD" + to_string(i + 1);
    }
}

void print_n_orders(vector<Order> &orders, int n)
{
    char time_str[30];

    for (int i = 0; i < n; i++)
    {
        struct tm *tm_info = gmtime(&orders[i].timestamp);
        strftime(time_str, sizeof(time_str), "%Y-%m-%dT%H:%M:%SZ", tm_info);
        cout << "\nOrder ID : " << orders[i].order_id << "Timestamp: " << time_str;
    }
}

int main()
{
    srand(time(NULL));
	int n = 1000000;
	vector<Order> orders(n);

	cout << "\nGenerating the orders...";
	generate_orders(orders,n);

	clock_t start = clock();
	merge_sort(orders,0, n-1);
	clock_t end = clock();

	double time_taken = (double)(end-start)/CLOCKS_PER_SEC;
	cout << "\nSorted in " << time_taken << " seconds" ;

	print_n_orders(orders, 10);

	return 0;
}