# Movie Recommendation System

## Project Overview

Movie Recommendation System is a C++ console application developed as the final project for CSE2150 C++ Programming.

The system allows users to manage movie information, search movies, filter movies by genre, generate statistics, and receive movie recommendations based on stored movie data.

This project demonstrates the use of Object-Oriented Programming (OOP), STL containers, algorithms, exception handling, file I/O, and modern C++ programming techniques.

---

## Team Members

- Nguyen Tien Anh

---

## Development Environment

- Language: C++17
- Compiler: g++
- Operating System: Windows / Linux
- IDE: Visual Studio Code

---

## Build Instructions

Compile all source files:

```bash
g++ *.cpp -o movie_system
```

Run the program:

```bash
./movie_system
```

For Windows:

```bash
movie_system.exe
```

---

## Main Features

### 1. Movie Management

- Add a new movie
- Remove a movie
- Display all movies
- Search movie by ID

### 2. User Management

- Add a new user
- Remove a user
- Display all users
- Search user by ID

### 3. Genre Filter

Users can filter movies by genre.

Implemented using:
- STL vector
- std::copy_if
- Lambda expressions

### 4. Statistics System

- Average Rating
- Average Rating by Genre
- Top N Movies

Implemented using:
- std::accumulate
- std::sort
- std::map
- Lambda expressions

### 5. Search by Year Range

Users can search for movies released within a specific period.

---

## Class Structure

### Movie
- movieId
- title
- genre
- releaseYear
- rating

### User
- userId
- userName

### MovieManager
- addMovie()
- removeMovie()
- findMovieById()
- filterByGenre()
- searchByYearRange()
- getAverageRating()
- getAverageRatingByGenre()
- getTopN()

### UserManager
- addUser()
- removeUser()
- findUserById()

---

## C++ Concepts Used

### Object-Oriented Programming
- Encapsulation
- Classes and Objects
- Constructors
- Getter Functions

### STL
- vector
- map
- algorithm
- numeric

### Modern C++
- Lambda Expressions
- Range-based for loops
- Structured Bindings
- const correctness

### Exception Handling
- try
- catch
- throw
- std::runtime_error

---

## Extension Features

1. Genre Filter
2. Statistics Menu
3. Average Rating by Genre
4. Top N Movies
5. Search by Year Range

---

## Future Improvements

- CSV file import/export
- Recommendation algorithm enhancement
- GUI support
- Database integration

---

## Conclusion

This project demonstrates practical application of C++ programming concepts including OOP, STL containers, algorithms, exception handling, and software design principles.
