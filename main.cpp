#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
// Maps category -> list of indices of records belonging to that category
unordered_map<string, vector<int>> categoryIndex;
// Prefix sum array built on record values (after sorting by ID)
vector<int> prefixSum;

struct Record
{
    int id;          // Unique identifier for the record
    int value;       // Numeric value used for analytics
    string category; // Category label
};

// Stores all records
vector<Record> records;

// Adds a new record to the records array
void addRecord(int id, int value, string category)
{
    Record r;
    r.id = id;
    r.value = value;
    r.category = category;

    records.push_back(r);
}

// Builds an index mapping categories to record indices
// This enables fast category-based queries
void buildCategoryIndex()
{
    categoryIndex.clear(); // Clear old index data
    for (int i = 0; i < records.size(); i++)
    {
        categoryIndex[records[i].category].push_back(i);
    }
}

// Prints all records belonging to a given category
void printByCategory(string category)
{
    if (categoryIndex.find(category) == categoryIndex.end())
    {
        cout << "No records found\n";
        return;
    }

    for (int idx : categoryIndex[category])
    {
        cout << records[idx].id << " "
             << records[idx].value << " "
             << records[idx].category << endl;
    }
}

// Comparator to sort records by ID (ascending)
bool compareById(const Record &a, const Record &b)
{
    return a.id < b.id;
}

// Binary search for a record by ID (records must be sorted by ID)
int binarySearchById(int targetId)
{
    int left = 0;
    int right = records.size() - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (records[mid].id == targetId)
            return mid;
        else if (records[mid].id < targetId)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1; // Record not found
}

// Builds prefix sum array on record values
// Assumes records are sorted by ID
void buildPrefixSum()
{
    prefixSum.clear();
    prefixSum.resize(records.size());

    if (records.empty())
        return;

    prefixSum[0] = records[0].value;

    for (int i = 1; i < records.size(); i++)
    {
        prefixSum[i] = prefixSum[i - 1] + records[i].value;
        // Prefix sum is built on sorted records (by ID)
    }
}

// Returns sum of values in range [left, right] using prefix sum
int rangeSum(int left, int right)
{
    if (left < 0 || right >= records.size() || left > right)
        return 0;

    if (left == 0)
        return prefixSum[right];

    return prefixSum[right] - prefixSum[left - 1];
}

// Computes sum, count, and average for a given category
void categoryAnalytics(const string &category)
{
    if (categoryIndex.find(category) == categoryIndex.end())
    {
        cout << "No records found for category: " << category << endl;
        return;
    }

    int sum = 0;
    int count = categoryIndex[category].size();

    for (int idx : categoryIndex[category])
    {
        sum += records[idx].value;
    }

    double average = (double)sum / count;

    cout << "\nCategory Analytics:\n";
    cout << "Category    : " << category << endl;
    cout << "Count       : " << count << endl;
    cout << "Total Value : " << sum << endl;
    cout << "Average     : " << average << endl;
}

// Forward declaration
vector<Record> topKByValue(int k);

// Comparator to sort records by value (descending)
bool compareByValue(const Record &a, const Record &b)
{
    return a.value > b.value;
}

// Returns top K records based on highest value
// Uses partial_sort for efficiency
vector<Record> topKByValue(int k)
{
    vector<Record> temp = records; // Copy to avoid modifying original data

    if (k > temp.size())
        k = temp.size();

    partial_sort(
        temp.begin(),
        temp.begin() + k,
        temp.end(),
        compareByValue);

    temp.resize(k);
    return temp;
}

// Finds a category that appears more than n/2 times
string majorityCategory()
{
    int n = records.size();

    for (auto &entry : categoryIndex)
    {
        if (entry.second.size() > n / 2)
        {
            return entry.first;
        }
    }
    return "None";
}

int main()
{
    int choice;

    cout << "===== ARRAY ANALYTICS ENGINE =====\n";

    while (true)
    {
        cout << "\nChoose an operation:\n";
        cout << "1. Add Record\n";
        cout << "2. Print Records by Category\n";
        cout << "3. Search Record by ID\n";
        cout << "4. Build Prefix Sum\n";
        cout << "5. Range Sum Query\n";
        cout << "6. Category Analytics\n";
        cout << "7. Top-K Records by Value\n";
        cout << "8. Majority Category\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int id, value;
            string category;

            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Value: ";
            cin >> value;
            cout << "Enter Category: ";
            cin >> category;

            addRecord(id, value, category);

            // Keep data consistent for queries
            sort(records.begin(), records.end(), compareById);
            buildCategoryIndex();
            buildPrefixSum();

            cout << "Record added successfully.\n";
        }
        else if (choice == 2)
        {
            string category;
            cout << "Enter category: ";
            cin >> category;
            printByCategory(category);
        }
        else if (choice == 3)
        {
            int id;
            cout << "Enter ID to search: ";
            cin >> id;

            int idx = binarySearchById(id);
            if (idx != -1)
            {
                cout << "Record Found: ";
                cout << records[idx].id << " "
                     << records[idx].value << " "
                     << records[idx].category << endl;
            }
            else
            {
                cout << "Record not found.\n";
            }
        }
        else if (choice == 4)
        {
            buildPrefixSum();
            cout << "Prefix sum built successfully.\n";
        }
        else if (choice == 5)
        {
            int l, r;
            cout << "Enter left and right indices: ";
            cin >> l >> r;
            cout << "Range Sum: " << rangeSum(l, r) << endl;
        }
        else if (choice == 6)
        {
            string category;
            cout << "Enter category: ";
            cin >> category;
            categoryAnalytics(category);
        }
        else if (choice == 7)
        {
            int k;
            cout << "Enter K: ";
            cin >> k;

            vector<Record> top = topKByValue(k);
            cout << "\nTop " << k << " Records:\n";
            for (auto &r : top)
            {
                cout << r.id << " "
                     << r.value << " "
                     << r.category << endl;
            }
        }
        else if (choice == 8)
        {
            cout << "Majority Category: "
                 << majorityCategory() << endl;
        }
        else if (choice == 9)
        {
            cout << "Exiting program.\n";
            break;
        }
        else
        {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
