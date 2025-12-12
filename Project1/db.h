#pragma once
#include <string>
#include <vector>
#include <sqlite3.h>
#include "models.h"

class DB {
    sqlite3* db;

public:
    DB(const std::string& filename);
    ~DB();

    bool isOpen() const;
    bool createTables();

    bool addAuthor(const std::string& name, int birth_year, int& out_id);
    std::vector<Author> getAllAuthors();

    bool addGenre(const std::string& name, int& out_id);
    std::vector<Genre> getGenres();

    bool addBook(const Book& book, int& out_id);
    std::vector<Book> getBooks();

    bool deleteBook(int book_id);
};