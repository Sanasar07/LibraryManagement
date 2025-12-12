#include "db.h"
#include <iostream>

DB::DB(const std::string& filename) : db(nullptr) {
    if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK) {
        std::cerr << "DB open error\n";
        db = nullptr;
    }
}

DB::~DB() {
    if (db) sqlite3_close(db);
}

bool DB::isOpen() const {
    return db != nullptr;
}

bool DB::createTables() {
    const char* sql = R"sql(
        CREATE TABLE IF NOT EXISTS authors(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT UNIQUE,
            birth_year INTEGER
        );

        CREATE TABLE IF NOT EXISTS genres(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT UNIQUE
        );

        CREATE TABLE IF NOT EXISTS books(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT,
            year INTEGER,
            genre_id INTEGER,
            isbn TEXT,
            notes TEXT
        );
    )sql";

    return sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK;
}

bool DB::addAuthor(const std::string& name, int birth_year, int& out_id) {
    const char* sql = "INSERT INTO authors(name,birth_year) VALUES(?,?)";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, birth_year);

    if (sqlite3_step(stmt) != SQLITE_DONE) return false;
    out_id = (int)sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);
    return true;
}

std::vector<Author> DB::getAllAuthors() {
    std::vector<Author> res;
    const char* sql = "SELECT id,name,birth_year FROM authors";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return res;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Author a;
        a.id = sqlite3_column_int(stmt, 0);
        a.name = (const char*)sqlite3_column_text(stmt, 1);
        a.birth_year = sqlite3_column_int(stmt, 2);
        res.push_back(a);
    }
    sqlite3_finalize(stmt);
    return res;
}

bool DB::addGenre(const std::string& name, int& out_id) {
    const char* sql = "INSERT INTO genres(name) VALUES(?)";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) return false;

    out_id = (int)sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);
    return true;
}

std::vector<Genre> DB::getGenres() {
    std::vector<Genre> res;
    const char* sql = "SELECT id,name FROM genres";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return res;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Genre g;
        g.id = sqlite3_column_int(stmt, 0);
        g.name = (const char*)sqlite3_column_text(stmt, 1);
        res.push_back(g);
    }
    sqlite3_finalize(stmt);
    return res;
}

bool DB::addBook(const Book& book, int& out_id) {
    const char* sql = "INSERT INTO books(title,year,genre_id,isbn,notes) VALUES(?,?,?,?,?)";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, book.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, book.year);
    sqlite3_bind_int(stmt, 3, book.genre_id);
    sqlite3_bind_text(stmt, 4, book.isbn.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, book.notes.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) return false;
    out_id = (int)sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);
    return true;
}

std::vector<Book> DB::getBooks() {
    std::vector<Book> res;
    const char* sql = "SELECT id,title,year,genre_id,isbn,notes FROM books";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return res;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Book b;
        b.id = sqlite3_column_int(stmt, 0);
        b.title = (const char*)sqlite3_column_text(stmt, 1);
        b.year = sqlite3_column_int(stmt, 2);
        b.genre_id = sqlite3_column_int(stmt, 3);
        b.isbn = (const char*)sqlite3_column_text(stmt, 4);
        b.notes = (const char*)sqlite3_column_text(stmt, 5);
        res.push_back(b);
    }
    sqlite3_finalize(stmt);
    return res;
}

bool DB::deleteBook(int book_id) {
    const char* sql = "DELETE FROM books WHERE id=?";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, book_id);
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}