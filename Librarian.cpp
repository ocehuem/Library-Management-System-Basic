#include "Librarian.h"
#include"Book.h"
#include "User.h"
#include <iostream>
#include "json.hpp"
#include<fstream>
#include <iomanip>
#include "Utils.h"
using json = nlohmann::json;


bool foundBook (const std::string& bookTitle) {
    json data = readJson ("Book.json");
    for (const auto& v : data["books"]) {
        if (v["bookTitle"] == bookTitle) {
            return true;
        }
    }
    return false;
}


void viewAllBooks () {
    json data = readJson ("Book.json");
    int totDiffBC{ 0 };
    int totBC{ 0 };//total book count
    int totBR{ 0 };//total borrowed books 
    int totDiffBR{ 0 };
    std::cout << std::left
        << std::setw (4) << "No"
        << std::setw (8) << "ID"
        << std::setw (28) << "Title"
        << std::setw (18) << "Genre"
        << std::right
        << std::setw (8) << "Avail"
        << std::setw (8) << "Total"
        << "\n";

    std::cout << std::string (74, '=') << "\n";
    for (const auto& v : data["books"]) {
        totDiffBC += 1;


        std::cout << std::left
            << std::setw (4) << totDiffBC
            << std::setw (8) << v["bookId"].get<int> ()
            << std::setw (28) << v["bookTitle"].get<std::string> ()
            << std::setw (18) << v["bookGenre"].get<std::string> ()
            << std::right
            << std::setw (8) << v["bookCountAvail"].get<int> ()
            << std::setw (8) << v["bookTotalCount"].get<int> ()
            << "\n";


       
        totBC += static_cast<int>(v["bookTotalCount"]);
        totBR += (static_cast<int>(v["bookTotalCount"]) - static_cast<int>(v["bookCountAvail"]));
        if ((static_cast<int>(v["bookTotalCount"]) - static_cast<int>(v["bookCountAvail"])) != 0) {
            totDiffBR+=1;
        }
    }

    std::cout << "Total different book count " << totDiffBC<< '\n' << 
        "Total different books borrowed count " << totDiffBR<< '\n' <<
        "Total books count " << totBC << '\n'<<
        "Total books borrowed count " << totBR << '\n' << '\n';
}

Librarian::Librarian (std::string loginid1, std::string password1, int usertype1) :User (loginid1, password1, usertype1){

}
Librarian::Librarian () :User () {
};