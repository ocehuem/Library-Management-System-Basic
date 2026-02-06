#include "json.hpp"
#include <fstream>
#include <iostream>
#include "Book.h"
#include"Utils.h"
#include <sstream>
using json = nlohmann::json;


bool FindBook(const std::string bookTitle) {
    json data = readJson("Book.json");
    for (const auto& v : data["books"]) {
        if (v["bookTitle"] == bookTitle) {
            return true;
        }
    }
    return false;
}

bool Book::addABook () {
    json data = readJson ("Book.json");

    for (auto& v : data["books"]) {
        if (v["bookTitle"] == bookTitle) {
            std::cout << "Book already exists increasing count\n";
            v["bookCountAvail"] = v["bookCountAvail"].get<int> () + 1;
            v["bookTotalCount"] = v["bookTotalCount"].get<int> () + 1;
            
            std::ofstream out ("Book.json");
            out << data.dump (5);

            return true;
        }
    }
    json newBook;
    newBook["bookId"] = bookId;
    newBook["bookTitle"] = bookTitle;
    newBook["bookGenre"] = bookGenre;
    newBook["bookCountAvail"] = bookCountAvail;
    newBook["bookTotalCount"] = bookCountAvail;
    data["books"].push_back (newBook);

    std::ofstream out ("Book.json");
    out << data.dump (5);
    return true;


}

bool removeBook (const std::string bookTitle) {
    json data = readJson ("Book.json");
    for (auto it = data["books"].begin(); it != data["books"].end(); ++it) {
        if ((*it)["bookTitle"] == bookTitle) {
			if ((*it)["bookCountAvail"].get<int> () < (*it)["bookTotalCount"].get<int> ()) {
                std::cout << "Cannot remove book. Some copies are currently borrowed.\n";
                return false;
            }
            data["books"].erase(it);
            std::ofstream out ("Book.json");
            out << data.dump (5);
            return true;
        }
    }
	return false;
}


//bool editBookId (const std::string bookTitle, int newBookId) {
//    json data = readCredJson ("Book.json");
//    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
//        if ((*it)["bookTitle"] == bookTitle) {
//            (*it)["bookId"] = newBookId;
//            std::ofstream out ("Book.json");
//            out << data.dump (5);
//            return true;
//        }
//    }
//	return false;
//}
//bool editBookGenre (const std::string bookTitle, const std::string newBookGenre) {
//    json data = readCredJson ("Book.json");
//	for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
//        if ((*it)["bookTitle"] == bookTitle) {
//            (*it)["bookGenre"] = newBookGenre;
//            std::ofstream out ("Book.json");
//            out << data.dump (5);
//            return true;
//        }
//    }
//}
//bool editBookAvailCount (const std::string bookTitle, int newBookAvailCount) {
//
//    json data = readCredJson ("Book.json");
//    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
//        if ((*it)["bookTitle"] == bookTitle) {
//			if ((newBookAvailCount > (*it)["bookTotalCount"].get<int> ())) {
//                std::cout << "Available count cannot be more than total count\n";
//                return false;
//            }
//            (*it)["bookCountAvail"] = newBookAvailCount;
//            std::ofstream out ("Book.json");
//            out << data.dump (5);
//            return true;
//        }
//    }
//    return false;
//}
//bool editBookTotalCount (const std::string bookTitle, int newBookTotalCount){
//json data = readCredJson ("Book.json");
//    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
//        if ((*it)["bookTitle"] == bookTitle) {
//            (*it)["bookTotalCount"] = newBookTotalCount;
//            std::ofstream out ("Book.json");
//            out << data.dump (5);
//            return true;
//        }
//    }
//	return false;
//
//}
//bool editBookTitle (const std::string bookTitle, const std::string newBookTitle){
//    json data = readCredJson ("Book.json");
//    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
//        if ((*it)["bookTitle"] == bookTitle) {
//            (*it)["bookTitle"] = newBookTitle;
//            std::ofstream out ("Book.json");
//            out << data.dump (5);
//            return true;
//        }
//    }
//    return false;
//}



bool increaseBookbyOne (const std::string bookTitle) {
    json data = readJson ("Book.json");
    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
        if ((*it)["bookTitle"] == bookTitle) {
            (*it)["bookCountAvail"] = (*it)["bookCountAvail"].get<int> () + 1;
            std::ofstream out ("Book.json");
            out << data.dump (5);
            return true;
        }
    }
	return false;
}
bool decreaseBookbyOne (const std::string bookTitle) {
    json data = readJson ("Book.json");
    for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
        if ((*it)["bookTitle"] == bookTitle) { 
            (*it)["bookCountAvail"] = (*it)["bookCountAvail"].get<int> () - 1;
            if ((*it)["bookCountAvail"].get<int> () < 0) {
                std::cout << "No available copies to borrow\n";
                return false;
			}
            std::ofstream out ("Book.json");
            out << data.dump (5);
            return true;
        }
    }
    return false;
}

Book::Book (int bookId1, const std::string bookTitle1, const std::string bookGenre1, int bookCountAvail1, int bookTotalCount1) :
bookId(bookId1), bookTitle(bookTitle1), bookGenre(bookGenre1), bookCountAvail(bookCountAvail1), bookTotalCount(bookTotalCount1) {

}

void smartsearch (std::string searchingBookTitle)
{
	std::transform (searchingBookTitle.begin (), searchingBookTitle.end (), searchingBookTitle.begin (), ::tolower);
    json data = readJson ("Book.json");
    std::vector<std::string> matchingBooks;
    std::multimap<int ,std::string,std::greater<int>> bookToSimilarWordsCount;
    for (const auto& v : data["books"]) {
        int similarwordscount = 0;
        std::string currentTitle = v["bookTitle"].get<std::string> ();
        std::stringstream ss{ currentTitle };
        std::string word;

        while (ss >> word) {
			std::transform (word.begin (), word.end (), word.begin (), ::tolower);
            if (searchingBookTitle.find (word) != std::string::npos) {
                similarwordscount += 1;
            }
        }
        if (similarwordscount > 0) {
            bookToSimilarWordsCount.insert({similarwordscount, currentTitle});
        }
    }
    for (const auto& [score, title] : bookToSimilarWordsCount) {
        std::cout << " - " << title << "\n";
    }
}

void smartsearchbyGenre (std::string  searchingBookGenre) {
    std::transform (searchingBookGenre.begin (), searchingBookGenre.end (), searchingBookGenre.begin (), ::tolower);
    json data = readJson ("Book.json");
    std::vector<std::string> matchingBooks;
    for (const auto& v : data["books"]) {
        std::string currentGenre = v["bookGenre"].get<std::string> ();
        std::transform (currentGenre.begin (), currentGenre.end (), currentGenre.begin (), ::tolower);
        if (searchingBookGenre==currentGenre) {
            matchingBooks.push_back (v["bookTitle"].get<std::string> ());
        }
    }
    for (const auto& title : matchingBooks) {
        std::cout << " - " << title  << "\n";
    }
}