#include <iostream>
#include <sstream>
#include "db.h"
#include "models.h"

void showAuthors(DB& db) {
    auto authors = db.getAllAuthors();
    for (auto& a : authors) {
        std::cout << a.id << " | " << a.name << " | " << a.birth_year << "\n";
    }
}

int main() {
    DB db("library.db");
    if (!db.isOpen()) {
        std::cerr << "DB not opened\n";
        return 1;
    }

    db.createTables();

    int id;
    db.addAuthor("Pushkin", 1799, id);
    db.addGenre("Classic", id);

    showAuthors(db);

    return 0;
}