#include <iostream>
using namespace std;

const int N = 10;

class Sorter
{
    int arr[N];
    int size;

    void QuickSortRange(int left, int right, size_t& comparisons)
    {
        int i = left;
        int j = right;
        int pivot = arr[left + (right - left) / 2];

        while (i <= j)
        {
            while (arr[i] < pivot)
            {
                ++comparisons;
                ++i;
            }
            ++comparisons;

            while (arr[j] > pivot)
            {
                ++comparisons;
                --j;
            }
            ++comparisons;

            if (i <= j)
            {
                swap(arr[i], arr[j]);
                ++i;
                --j;
            }
        }

        if (left < j)
            QuickSortRange(left, j, comparisons);

        if (i < right)
            QuickSortRange(i, right, comparisons);
    }

public:
    Sorter(const int source[], int n)
    {
        size = n;
        for (int i = 0; i < size; ++i)
            arr[i] = source[i];
    }

    size_t BubbleSort()
    {
        size_t iterations = 0;

        for (int n = size; n > 1; )
        {
            int last_swap = 0;

            for (int j = 1; j < n; ++j)
            {
                ++iterations;

                if (arr[j - 1] > arr[j])
                {
                    swap(arr[j - 1], arr[j]);
                    last_swap = j;
                }
            }

            if (last_swap == 0)
                break;

            n = last_swap;
        }

        return iterations;
    }

    size_t SelectionSort()
    {
        size_t iterations = 0;

        for (int i = 0; i < size - 1; ++i)
        {
            int min_index = i;

            for (int j = i + 1; j < size; ++j)
            {
                ++iterations;

                if (arr[j] < arr[min_index])
                    min_index = j;
            }

            if (min_index != i)
                swap(arr[i], arr[min_index]);
        }

        return iterations;
    }

    size_t InsertionSort()
    {
        size_t iterations = 0;

        for (int i = 1; i < size; ++i)
        {
            int key = arr[i];
            int j = i;

            while (j > 0)
            {
                ++iterations;

                if (arr[j - 1] <= key)
                    break;

                arr[j] = arr[j - 1];
                --j;
            }

            arr[j] = key;
        }

        return iterations;
    }

    size_t QuickSort()
    {
        size_t comparisons = 0;

        if (size > 1)
            QuickSortRange(0, size - 1, comparisons);

        return comparisons;
    }

    bool IsSorted() const
    {
        for (int i = 1; i < size; ++i)
        {
            if (arr[i - 1] > arr[i])
                return false;
        }

        return true;
    }
};

void PlainBubbleDemo()
{
    int n[] = {8, 3, 10, 1, 6, 4, 9, 2, 7, 5};
    int size = 10;

    cout << "Before: ";
    for (int i = 0; i < size; ++i)
        cout << n[i] << " ";

    for (int i = 0; i < size - 1; ++i)
    {
        for (int j = 0; j < size - 1 - i; ++j)
        {
            if (n[j] > n[j + 1])
            {
                int temp = n[j];
                n[j] = n[j + 1];
                n[j + 1] = temp;
            }
        }
    }

    cout << "\nAfter: ";
    for (int i = 0; i < size; ++i)
        cout << n[i] << " ";

    cout << endl << endl;
}

int main()
{
    PlainBubbleDemo();

    int original[N] = {9, 3, 7, 1, 8, 2, 6, 4, 10, 5};

    Sorter bubble(original, N);
    Sorter selection(original, N);
    Sorter insertion(original, N);
    Sorter quick(original, N);

    size_t bubble_count = bubble.BubbleSort();
    size_t selection_count = selection.SelectionSort();
    size_t insertion_count = insertion.InsertionSort();
    size_t quick_count = quick.QuickSort();

    cout << "Bubble sort:    " << bubble_count << " comparisons"
         << (bubble.IsSorted() ? "" : " (NOT sorted!)") << endl;

    cout << "Selection sort: " << selection_count << " comparisons"
         << (selection.IsSorted() ? "" : " (NOT sorted!)") << endl;

    cout << "Insertion sort: " << insertion_count << " comparisons"
         << (insertion.IsSorted() ? "" : " (NOT sorted!)") << endl;

    cout << "Quick sort:     " << quick_count << " comparisons"
         << (quick.IsSorted() ? "" : " (NOT sorted!)") << endl;

    cout << endl;
    cout << "Selection vs Bubble:    "
         << selection_count << " vs " << bubble_count << endl;

    cout << "Selection vs Insertion: "
         << selection_count << " vs " << insertion_count << endl;

    cout << "Quick vs Bubble:        "
         << quick_count << " vs " << bubble_count << endl;

    const char* best = "Bubble sort";
    size_t best_count = bubble_count;

    if (selection_count < best_count)
    {
        best = "Selection sort";
        best_count = selection_count;
    }

    if (insertion_count < best_count)
    {
        best = "Insertion sort";
        best_count = insertion_count;
    }

    if (quick_count < best_count)
    {
        best = "Quick sort";
        best_count = quick_count;
    }

    cout << "Fewest comparisons: " << best
         << " (" << best_count << ")" << endl;

    return 0;
}