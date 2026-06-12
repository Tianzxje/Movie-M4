#pragma once
#include "rating.h"
#include <vector>

class RatingManager {
private:
    std::vector<Rating> ratings;

public:
    void addRating(const Rating& rating);
    void printByMovieId(int movieId) const;
    void printAll() const;
};