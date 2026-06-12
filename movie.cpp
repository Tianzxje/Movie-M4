#include "movie.h"
#include <iomanip>

Movie::Movie()
    : id(0), title(""), genre(""), releaseYear(0), totalRating(0.0), ratingCount(0) {}

Movie::Movie(int id, const std::string& title, const std::string& genre, int year)
    : id(id), title(title), genre(genre), releaseYear(year), totalRating(0.0), ratingCount(0) {}

int Movie::getId() const { return id; }
std::string Movie::getTitle() const { return title; }
std::string Movie::getGenre() const { return genre; }
int Movie::getYear() const { return releaseYear; }
int Movie::getRatingCount() const { return ratingCount; }

double Movie::getAverageRating() const {
    if (ratingCount == 0) return 0.0;
    return totalRating / ratingCount;
}

void Movie::addRating(double rating) {
    if (rating < 0.0 || rating > 5.0) {
        std::cout << "Invalid rating. Rating must be between 0.0 and 5.0.\n";
        return;
    }
    totalRating += rating;
    ratingCount++;
}

void Movie::display() const {
    std::cout << *this << std::endl;
}

bool Movie::operator==(const Movie& other) const {
    return title == other.title;
}

bool Movie::operator<(const Movie& other) const {
    return getAverageRating() > other.getAverageRating();
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    os << movie.id << ". " << movie.title << " (" << movie.releaseYear << ", "
       << movie.genre << ") rating: " << std::fixed << std::setprecision(2)
       << movie.getAverageRating() << " / 5.00, count: " << movie.ratingCount;
    return os;
}