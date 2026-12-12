#include <iostream>
using namespace std;

struct Result
{
    int buy;    // buy day index
    int sell;   // sell day index
    int profit;
};

// Divide and Conquer: O(n log n)
Result maxProfit(int price[], int low, int high)
{
    if (low == high)
    {
        Result r = {low, low, 0};
        return r;
    }

    int mid = (low + high) / 2;
    Result left = maxProfit(price, low, mid);
    Result right = maxProfit(price, mid + 1, high);

    // buy in the left half, sell in the right half
    int minDay = low;
    for (int i = low + 1; i <= mid; i++)
        if (price[i] < price[minDay])
            minDay = i;

    int maxDay = mid + 1;
    for (int i = mid + 2; i <= high; i++)
        if (price[i] > price[maxDay])
            maxDay = i;

    Result cross = {minDay, maxDay, price[maxDay] - price[minDay]};

    Result best = left;
    if (right.profit > best.profit)
        best = right;
    if (cross.profit > best.profit)
        best = cross;
    return best;
}

// Linear scan: O(n)
Result linearScan(int price[], int n)
{
    Result best = {0, 0, 0};
    int minDay = 0;
    for (int i = 1; i < n; i++)
    {
        if (price[i] - price[minDay] > best.profit)
        {
            best.buy = minDay;
            best.sell = i;
            best.profit = price[i] - price[minDay];
        }
        if (price[i] < price[minDay])
            minDay = i;
    }
    return best;
}

void print(const char* name, Result r)
{
    cout << name << endl;
    if (r.profit == 0)
        cout << "No profit possible" << endl;
    else
        cout << "Buy on day " << r.buy + 1
             << ", sell on day " << r.sell + 1
             << ", profit = " << r.profit << endl;
    cout << endl;
}

int main()
{
    int price[] = {100, 180, 260, 310, 40, 535, 695};
    int n = sizeof(price) / sizeof(price[0]);

    print("Divide and Conquer:", maxProfit(price, 0, n - 1));
    print("Linear Scan:", linearScan(price, n));
    return 0;
}
