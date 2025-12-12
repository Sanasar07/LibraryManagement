#pragma once
#include <string>
#include <vector>

struct Author {
    int id = 0;
    std::string name;
    int birth_year = 0;
};

struct Genre {
    int id = 0;
    std::string name;
};

struct Book {
    int id = 0;
    std::string title;
    int year = 0;
    int genre_id = 0;          // ← БЕЗ ОПЕЧАТОК
    std::string isbn;
    std::string notes;
    std::vector<int> author_ids;
};