#include "rating.h"
#include <iomanip>

Rating::Rating() : userId(0), movieId(0), score(0.0) {}

Rating::Rating(int userId, int movieId, double score)
    : userId(userId), movieId(movieId), score(0.0) {
    if (score < 0.0 || score > 5.0) {
        std::cout << "Invalid score. Score is set to 0.0.\n";
    } else {
        this->score = score;
    }
}

int Rating::getUserId() const { return userId; }
int Rating::getMovieId() const { return movieId; }
double Rating::getScore() const { return score; }

void Rating::display() const {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const Rating& rating) {
    os << "userId: " << rating.userId << ", movieId: " << rating.movieId
       << ", score: " << std::fixed << std::setprecision(1) << rating.score;
    return os;
}