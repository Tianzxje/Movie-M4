#include "rating_manager.h"
#include <iostream>

void RatingManager::addRating(const Rating& rating) {
    ratings.push_back(rating);
}

void RatingManager::printByMovieId(int movieId) const {
    bool found = false;
    for (const Rating& rating : ratings) {
        if (rating.getMovieId() == movieId) {
            std::cout << rating << std::endl;
            found = true;
        }
    }
    if (!found) std::cout << "No ratings for this movie.\n";
}

void RatingManager::printAll() const {
    if (ratings.empty()) {
        std::cout << "No ratings.\n";
        return;
    }
    for (const Rating& rating : ratings) std::cout << rating << std::endl;
}