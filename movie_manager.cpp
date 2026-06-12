#include "movie_manager.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <numeric>
#include <stdexcept>

void MovieManager::addMovie(const Movie& movie) {
    movies.push_back(movie);
}

Movie* MovieManager::findMovieById(int id) {
    for (Movie& movie : movies) {
        if (movie.getId() == id) return &movie;
    }
    return nullptr;
}

const Movie* MovieManager::findMovieById(int id) const {
    for (const Movie& movie : movies) {
        if (movie.getId() == id) return &movie;
    }
    return nullptr;
}

std::vector<Movie> MovieManager::searchByTitle(const std::string& keyword) const {
    std::vector<Movie> result;
    for (const Movie& movie : movies) {
        if (movie.getTitle().find(keyword) != std::string::npos)
            result.push_back(movie);
    }
    return result;
}

void MovieManager::printAll() const {
    if (movies.empty()) {
        std::cout << "No movies.\n";
        return;
    }
    for (const Movie& movie : movies) std::cout << movie << std::endl;
}

void MovieManager::printSortedByRating() const {
    std::vector<Movie> sorted = movies;
    std::sort(sorted.begin(), sorted.end());
    for (const Movie& movie : sorted) std::cout << movie << std::endl;
}

bool MovieManager::addRatingToMovie(int movieId, double score) {
    Movie* movie = findMovieById(movieId);
    if (movie == nullptr) return false;
    movie->addRating(score);
    return true;
}

bool MovieManager::empty() const {
    return movies.empty();
}

// ── M4 Extensions ──────────────────────────────────────────────

std::vector<Movie> MovieManager::filterByGenre(const std::string& genre) const {
    std::vector<Movie> result;
    std::copy_if(movies.begin(), movies.end(),
                 std::back_inserter(result),
                 [&genre](const Movie& m) {
                     return m.getGenre() == genre;
                 });
    return result;
}

double MovieManager::getAverageRating() const {
    if (movies.empty())
        throw std::runtime_error("No movie data available.");
    double sum = std::accumulate(
        movies.begin(), movies.end(), 0.0,
        [](double acc, const Movie& m) {
            return acc + m.getAverageRating();
        });
    return sum / static_cast<double>(movies.size());
}

std::map<std::string, double> MovieManager::getAverageRatingByGenre() const {
    std::map<std::string, double> sumByGenre;
    std::map<std::string, int>    countByGenre;

    for (const auto& movie : movies) {
        sumByGenre[movie.getGenre()]   += movie.getAverageRating();
        countByGenre[movie.getGenre()]++;
    }

    std::map<std::string, double> avgByGenre;
    for (const auto& [genre, sum] : sumByGenre) {
        avgByGenre[genre] = sum / countByGenre[genre];
    }
    return avgByGenre;
}

std::vector<Movie> MovieManager::getTopN(int n) const {
    auto sorted = movies;
    std::sort(sorted.begin(), sorted.end(),
              [](const Movie& a, const Movie& b) {
                  return a.getAverageRating() > b.getAverageRating();
              });

    if (n > static_cast<int>(sorted.size()))
        n = static_cast<int>(sorted.size());

    return std::vector<Movie>(sorted.begin(), sorted.begin() + n);
}

void MovieManager::printStatistics() const {
    if (movies.empty()) {
        std::cout << "No movie data.\n";
        return;
    }

    // 1. Overall average
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n[Overall Average Rating]\n";
    try {
        std::cout << "  Average: " << getAverageRating() << " / 5.00\n";
    } catch (const std::exception& e) {
        std::cerr << "  Error: " << e.what() << "\n";
    }

    // 2. By genre
    std::cout << "\n[Average Rating by Genre]\n";
    auto avgByGenre = getAverageRatingByGenre();
    for (const auto& [genre, avg] : avgByGenre) {
        std::cout << "  " << std::setw(12) << std::left << genre
                  << " : " << avg << " / 5.00\n";
    }

    // 3. Top 5
    std::cout << "\n[Top 5 Movies by Rating]\n";
    auto top5 = getTopN(5);
    int rank = 1;
    for (const auto& m : top5) {
        std::cout << "  " << rank++ << ". " << m << "\n";
    }
}
std::vector<Movie> MovieManager::searchByYearRange(
    int startYear,
    int endYear) const {

    std::vector<Movie> result;

    std::copy_if(
        movies.begin(),
        movies.end(),
        std::back_inserter(result),
        [startYear, endYear](const Movie& movie) {
            return movie.getYear() >= startYear &&
                   movie.getYear() <= endYear;
        });

    return result;
}