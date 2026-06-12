#include "movie_manager.h"
#include "rating_manager.h"
#include "user_manager.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void seed(MovieManager& movieManager, UserManager& userManager) {
    movieManager.addMovie(Movie(1, "Inception",      "Sci-Fi",   2010));
    movieManager.addMovie(Movie(2, "Parasite",       "Thriller", 2019));
    movieManager.addMovie(Movie(3, "Interstellar",   "Sci-Fi",   2014));
    movieManager.addMovie(Movie(4, "The Dark Knight","Action",   2008));
    movieManager.addMovie(Movie(5, "Oldboy",         "Thriller", 2003));
    userManager.addUser(User(1, "Kim", "kim@example.com"));
    userManager.addUser(User(2, "Lee", "lee@example.com"));
}

void printMenu() {
    std::cout << "\n=== Movie Recommender (M4) ===\n";
    std::cout << "[ Movie ]\n";
    std::cout << "1. Add movie\n";
    std::cout << "2. Search by title\n";
    std::cout << "3. Print all movies\n";
    std::cout << "4. Print movies sorted by rating\n";
    std::cout << "[ User ]\n";
    std::cout << "5. Add user\n";
    std::cout << "6. Print all users\n";
    std::cout << "[ Rating ]\n";
    std::cout << "7. Add rating\n";
    std::cout << "8. Print ratings by movie\n";
    std::cout << "[ M4 Extensions ]\n";
    std::cout << "9. Filter movies by genre\n";
    std::cout << "10. Statistics\n";
    std::cout << "11. Search Movie By Year Range\n";
    std::cout << "0. Exit\n";
    std::cout << "Select > ";
}

void handleFilterByGenre(MovieManager& movieManager) {
    std::string genre;
    std::cout << "Genre (e.g. Sci-Fi, Thriller, Action): ";
    std::getline(std::cin, genre);
    auto result = movieManager.filterByGenre(genre);
    if (result.empty()) {
        std::cout << "No movies found for genre \"" << genre << "\".\n";
    } else {
        std::cout << "Movies in genre \"" << genre << "\":\n";
        for (const Movie& m : result) std::cout << m << "\n";
    }
}

void handleStatisticsMenu(MovieManager& movieManager) {
    while (true) {
        std::cout << "\n=== Statistics Menu ===\n";
        std::cout << "1. Overall average rating\n";
        std::cout << "2. Average rating by genre\n";
        std::cout << "3. Top 10 movies\n";
        std::cout << "4. Show all statistics\n";
        std::cout << "0. Back\n";
        std::cout << "Select > ";

        int choice;
        if (!(std::cin >> choice)) { clearInput(); continue; }
        clearInput();

        try {
            if (choice == 0) return;
            else if (choice == 1) {
                std::cout << "Overall average rating: "
                          << std::fixed << std::setprecision(2)
                          << movieManager.getAverageRating() << " / 5.00\n";
            } else if (choice == 2) {
                auto avgByGenre = movieManager.getAverageRatingByGenre();
                std::cout << "Average rating by genre:\n";
                for (const auto& [genre, avg] : avgByGenre)
                    std::cout << "  " << genre << " : " << avg << "\n";
            } else if (choice == 3) {
                auto top10 = movieManager.getTopN(10);
                std::cout << "Top 10 movies:\n";
                int rank = 1;
                for (const auto& m : top10)
                    std::cout << "  " << rank++ << ". " << m << "\n";
            } else if (choice == 4) {
                movieManager.printStatistics();
            } else {
                std::cout << "Unknown menu.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}

void handleSearchByYearRange(
    MovieManager& movieManager) {

    int startYear;
    int endYear;

    std::cout << "Start year: ";
    std::cin >> startYear;

    std::cout << "End year: ";
    std::cin >> endYear;

    clearInput();

    auto result =
        movieManager.searchByYearRange(
            startYear,
            endYear);

    if (result.empty()) {
        std::cout << "No movies found.\n";
        return;
    }

    std::cout << "\nMovies released between "
              << startYear
              << " and "
              << endYear
              << ":\n";

    for (const auto& movie : result) {
        std::cout << movie << "\n";
    }
}

int main() {
    MovieManager movieManager;
    UserManager  userManager;
    RatingManager ratingManager;
    seed(movieManager, userManager);

    int choice;
    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input.\n";
            continue;
        }
        clearInput();

        if (choice == 0) break;

        if (choice == 1) {
            int id, year;
            std::string title, genre;
            std::cout << "Movie id: ";  std::cin >> id;  clearInput();
            std::cout << "Title: ";     std::getline(std::cin, title);
            std::cout << "Genre: ";     std::getline(std::cin, genre);
            std::cout << "Year: ";      std::cin >> year; clearInput();
            movieManager.addMovie(Movie(id, title, genre, year));
            std::cout << "Movie added.\n";
        } else if (choice == 2) {
            std::string keyword;
            std::cout << "Keyword: "; std::getline(std::cin, keyword);
            auto result = movieManager.searchByTitle(keyword);
            if (result.empty()) std::cout << "No result.\n";
            for (const Movie& m : result) std::cout << m << "\n";
        } else if (choice == 3) {
            movieManager.printAll();
        } else if (choice == 4) {
            movieManager.printSortedByRating();
        } else if (choice == 5) {
            int id;
            std::string name, email;
            std::cout << "User id: "; std::cin >> id; clearInput();
            std::cout << "Name: ";    std::getline(std::cin, name);
            std::cout << "Email: ";   std::getline(std::cin, email);
            userManager.addUser(User(id, name, email));
            std::cout << "User added.\n";
        } else if (choice == 6) {
            userManager.printAll();
        } else if (choice == 7) {
            int userId, movieId;
            double score;
            std::cout << "User id: ";  std::cin >> userId;
            std::cout << "Movie id: "; std::cin >> movieId;
            std::cout << "Score (0-5): "; std::cin >> score;
            clearInput();
            if (userManager.findUserById(userId) == nullptr) {
                std::cout << "User not found.\n"; continue;
            }
            if (movieManager.findMovieById(movieId) == nullptr) {
                std::cout << "Movie not found.\n"; continue;
            }
            Rating rating(userId, movieId, score);
            ratingManager.addRating(rating);
            movieManager.addRatingToMovie(movieId, rating.getScore());
            std::cout << "Rating added.\n";
        } else if (choice == 8) {
            int movieId;
            std::cout << "Movie id: "; std::cin >> movieId; clearInput();
            ratingManager.printByMovieId(movieId);
        } else if (choice == 9) {
            handleFilterByGenre(movieManager);
        } else if (choice == 10) {
            handleStatisticsMenu(movieManager);
        } else if (choice == 11) {
            handleSearchByYearRange(movieManager);
        } else {
            std::cout << "Unknown menu.\n";
        }
    }

    std::cout << "Bye.\n";
    return 0;
}
