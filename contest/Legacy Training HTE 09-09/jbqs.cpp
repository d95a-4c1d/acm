#include <vector>
#include <algorithm>
#include <iostream>
void quicksort(auto begin, auto end)
{
    if (begin != end)
    {
        auto pivot = *std::next(begin, std::distance(begin, end) / 2);

        const auto [lt, gt] = ::partition(begin, end, pivot, std::less<>());

        quicksort(begin, lt);

        quicksort(gt, end);
    }
}

int main()
{

    std::vector<int> Vec{5, 0, 1, 5, 3, 7, 4, 2};

    quicksort(Vec.begin(), Vec.end());

    std::for_each(Vec.begin(), Vec.end(), [](const int Elem){ std::cout << Elem << " "; });
}