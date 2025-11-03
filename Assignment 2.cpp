#include <bits/stdc++.h>
using namespace std;

struct Movie
{
    string title;
    float rating;
    int releaseYear;
    int popularity;

    void display() const
    {
        cout << title << " | " << rating << " | " << releaseYear << " - " << popularity;
    }
};

void generate_movies(vector<Movie> movies, int n)
{
    for (int i = 0; i < n; i++)
    {
        movies[i].title = "MOVIE" + to_string(i + 1);
        movies[i].rating = static_cast<float>(rand() % 90 + 10) / 10.0f;
        movies[i].releaseYear = rand() % 45 + 1980;
        movies[i].popularity = rand() % 100000 + 1000;
    }
}

bool compareByRating(const Movie &a, const Movie &b)
{
    return a.rating < b.rating;
}
bool compareByYear(const Movie &a, const Movie &b)
{
    return a.releaseYear < b.releaseYear;
}
bool compareByPopularity(const Movie &a, const Movie &b)
{
    return a.popularity < b.popularity;
}

void quick_sort(vector<Movie> movies, int low, int high, bool (*compare)(const Movie &, const Movie &))
{
    if (low < high)
    {
        int pivotIndex = low;
        Movie pivot = movies[high];
        for (int i = low; i < high; i++)
        {
            if (compare(movies[i], pivot))
            {
                swap(movies[i], movies[pivotIndex]);
                pivotIndex++;
            }
        }
        swap(movies[high], movies[pivotIndex]);
        quick_sort(movies, low, pivotIndex - 1, compare);
        quick_sort(movies, pivotIndex + 1, high, compare);
    }
}

int main()
{
    int num_movies = 1000000;

    vector<Movie> movies(num_movies);

    generate_movies(movies, num_movies);

    cout << "How to sort (rating/year/popularity)";
    string sort_by;
    cin >> sort_by;

    bool (*compare)(const Movie &, const Movie &);

    if (sort_by == "rating")
        compare = compareByRating;
    else if (sort_by == "rating")
        compare = compareByYear;
    else if (sort_by == "rating")
        compare = compareByPopularity;
    else
        compare = compareByRating;

    clock_t start = clock();
    quick_sort(movies, 0, num_movies - 1, compare);
    clock_t end = clock();

    double time_taken = (end - start) / CLOCKS_PER_SEC;

    for (int i = num_movies - 1; i >= 10; i--)
    {
        movies[i].display();
    }

    cout << "\nSorted in " << time_taken << "seconds";

    return 0;
}