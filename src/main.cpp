#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include "ScopedTimer.hpp"
#include <locale>
#include <iostream>

// emoji
#ifdef _WIN32
    #include <windows.h>
#endif

// utilitaires

bool is_sorted(std::vector<int> const &vec)
{
    return std::is_sorted(vec.begin(), vec.end());
}

std::vector<int> generate_random_vector(size_t const size, int const max = 100)
{
    std::vector<int> vec(size);
    std::generate(vec.begin(), vec.end(), [&max]()
                  { return std::rand() % max; });
    return vec;
}

void print_vector(std::vector<int> const &vec)
{
    std::cout << "[";
    for (size_t i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i];
        if (i + 1 < vec.size())
            std::cout << ", ";
    }
    std::cout << "]" << std::endl;
}

// ex1 – tri iteratif

// remonte le plus grand element a chaque passe
void bubble_sort(std::vector<int> &vec)
{
    size_t n = vec.size();
    for (size_t i = 0; i < n - 1; ++i)
        for (size_t j = 0; j < n - 1 - i; ++j)
            if (vec[j] > vec[j + 1])
                std::swap(vec[j], vec[j + 1]);
}

// place le minimum en tete a chaque iteration
void selection_sort(std::vector<int> &vec)
{
    size_t n = vec.size();
    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j)
            if (vec[j] < vec[min_idx])
                min_idx = j;
        if (min_idx != i)
            std::swap(vec[i], vec[min_idx]);
    }
}

// ex2 – tri recursif

// partition de lomuto : place le pivot a sa position finale
size_t quick_sort_partition(std::vector<int> &vec, size_t left, size_t right)
{
    int pivot = vec[right];
    size_t i = left;
    for (size_t j = left; j < right; ++j)
        if (vec[j] <= pivot)
            std::swap(vec[i++], vec[j]);
    std::swap(vec[i], vec[right]);
    return i;
}

void quick_sort(std::vector<int> &vec, size_t const left, size_t const right)
{
    if (left >= right)
        return;
    size_t p = quick_sort_partition(vec, left, right);
    if (p > 0)
        quick_sort(vec, left, p - 1);
    quick_sort(vec, p + 1, right);
}

void quick_sort(std::vector<int> &vec)
{
    if (vec.empty())
        return;
    quick_sort(vec, 0, vec.size() - 1);
}

// fusionne deux sous-tableaux tries via des vecteurs temporaires
void merge_sort_merge(std::vector<int> &vec, size_t const left, size_t const middle, size_t const right)
{
    std::vector<int> l(vec.begin() + left, vec.begin() + middle + 1);
    std::vector<int> r(vec.begin() + middle + 1, vec.begin() + right + 1);
    size_t i = 0, j = 0, k = left;
    while (i < l.size() && j < r.size())
        vec[k++] = (l[i] <= r[j]) ? l[i++] : r[j++];
    while (i < l.size())
        vec[k++] = l[i++];
    while (j < r.size())
        vec[k++] = r[j++];
}

void merge_sort(std::vector<int> &vec, size_t const left, size_t const right)
{
    if (left >= right)
        return;
    size_t mid = (left + right) / 2;
    merge_sort(vec, left, mid);
    merge_sort(vec, mid + 1, right);
    merge_sort_merge(vec, left, mid, right);
}

void merge_sort(std::vector<int> &vec)
{
    if (vec.empty())
        return;
    merge_sort(vec, 0, vec.size() - 1);
}

// ex4 – recherche dichotomique

int search(std::vector<int> const &vec, int value)
{
    if (vec.empty())
        return -1;
    size_t left = 0, right = vec.size() - 1;
    while (left <= right)
    {
        size_t mid = (left + right) / 2;
        if (vec[mid] == value)
            return static_cast<int>(mid);
        else if (vec[mid] < value)
            left = mid + 1;
        else
        {
            if (mid == 0)
                break;
            right = mid - 1;
        }
    }
    return -1;
}

// bonus – counting sort (o(n+k), entiers positifs uniquement)
void counting_sort(std::vector<int> &vec, int const max)
{
    std::vector<int> count(max + 1, 0);
    for (int x : vec)
        if (x >= 0 && x <= max)
            ++count[x];
    size_t idx = 0;
    for (int v = 0; v <= max; ++v)
        while (count[v]-- > 0)
            vec[idx++] = v;
}

// main

int main()
{
// #ifdef _WIN32
//     std::setlocale(LC_ALL, ".65001" /*utf-8*/);
// #endif
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif


    // ex1
    std::cout << "⭐ ex1 : tri iteratif" << std::endl;

    std::vector<int> v1 = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::cout << "avant : ";
    print_vector(v1);
    bubble_sort(v1);
    std::cout << "bubble_sort : ";
    print_vector(v1);
    std::cout << "trie ? " << (is_sorted(v1) ? "oui" : "non") << "\n\n";

    std::vector<int> v2 = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::cout << "avant : ";
    print_vector(v2);
    selection_sort(v2);
    std::cout << "selection_sort : ";
    print_vector(v2);
    std::cout << "trie ? " << (is_sorted(v2) ? "oui" : "non") << "\n\n";

    // ex2
    std::cout << "⭐ ex2 : tri recursif" << std::endl;

    std::vector<int> v3 = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::cout << "avant : ";
    print_vector(v3);
    quick_sort(v3);
    std::cout << "quick_sort : ";
    print_vector(v3);
    std::cout << "trie ? " << (is_sorted(v3) ? "oui" : "non") << "\n\n";

    std::vector<int> v4 = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    std::cout << "avant : ";
    print_vector(v4);
    merge_sort(v4);
    std::cout << "merge_sort : ";
    print_vector(v4);
    std::cout << "trie ? " << (is_sorted(v4) ? "oui" : "non") << "\n\n";

    // ex3 – comparaison sur 10 000 elements
    std::cout << "⭐ ex3 : comparaison" << std::endl;
    const size_t SIZE = 10000;
    std::vector<int> base = generate_random_vector(SIZE, 10000);

    {
        std::vector<int> t = base;
        ScopedTimer timer("bubble_sort   ");
        bubble_sort(t);
    }
    {
        std::vector<int> t = base;
        ScopedTimer timer("selection_sort");
        selection_sort(t);
    }
    {
        std::vector<int> t = base;
        ScopedTimer timer("quick_sort    ");
        quick_sort(t);
    }
    {
        std::vector<int> t = base;
        ScopedTimer timer("merge_sort    ");
        merge_sort(t);
    }
    {
        std::vector<int> t = base;
        ScopedTimer timer("std::sort     ");
        std::sort(t.begin(), t.end());
    }
    {
        std::vector<int> t = base;
        ScopedTimer timer("counting_sort ");
        counting_sort(t, 10000);
    }

    std::cout << std::endl;

    // ex4 – dichotomie
    std::cout << "⭐ ex4 : recherche dichotomique" << std::endl;

    auto test_search = [](std::vector<int> vec, int value)
    {
        std::cout << "recherche " << value << " dans ";
        print_vector(vec);
        int idx = search(vec, value);
        if (idx == -1)
            std::cout << "  -> non trouve\n\n";
        else
            std::cout << "  -> indice " << idx << "\n\n";
    };

    test_search({1, 2, 2, 3, 4, 8, 12}, 8);
    test_search({1, 2, 3, 3, 6, 14, 12, 15}, 15);
    test_search({2, 2, 3, 4, 5, 8, 12, 15, 16}, 16);
    test_search({5, 6, 7, 8, 9, 10, 11, 12, 13}, 6);
    test_search({1, 2, 3, 4, 5, 6, 7, 8, 9}, 10);

    // bonus – counting sort
    std::cout << "🌟 bonus : counting sort" << std::endl;
    std::vector<int> v5 = {4, 2, 7, 1, 5, 3, 6, 0, 8, 9, 3, 2};
    std::cout << "avant : ";
    print_vector(v5);
    counting_sort(v5, 9);
    std::cout << "apres : ";
    print_vector(v5);
    std::cout << "trie ? " << (is_sorted(v5) ? "oui" : "non") << std::endl;

    return 0;
}
