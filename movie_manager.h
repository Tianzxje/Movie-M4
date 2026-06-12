#pragma once
#include "movie.h"
#include <map>
#include <string>
#include <vector>

class MovieManager {
private:
    std::vector<Movie> movies;

public:
    void addMovie(const Movie& movie);
    Movie* findMovieById(int id);
    const Movie* findMovieById(int id) const;
    std::vector<Movie> searchByTitle(const std::string& keyword) const;
    void printAll() const;
    void printSortedByRating() const;
    bool addRatingToMovie(int movieId, double score);
    bool empty() const;

    // M4 Extensions
    std::vector<Movie> filterByGenre(const std::string& genre) const;
    double getAverageRating() const;
    std::vector<Movie> searchByYearRange(
    int startYear,
    int endYear) const;
    std::map<std::string, double> getAverageRatingByGenre() const;
    std::vector<Movie> getTopN(int n) const;
    void printStatistics() const;
};
