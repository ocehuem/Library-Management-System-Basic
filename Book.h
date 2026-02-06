#pragma once
#include <string>
#include <type_traits>
#include "json.hpp"
#include <fstream>
#include <iostream>
#include "Utils.h"
using json = nlohmann::json;

bool FindBook (const std::string bookTitle);
bool removeBook (const std::string bookTitle);
bool increaseBookbyOne (const std::string bookTitle);
bool decreaseBookbyOne (const std::string bookTitle);
void smartsearch (std::string searchingBookTitle);
void smartsearchbyGenre (std::string searchingBookGenre);
template<typename T>
bool editDetails (const std::string& bookTitle, const std::string& fieldName, T newValue)
{
	json data = readJson ("Book.json");

	for (auto it = data["books"].begin (); it != data["books"].end (); ++it) {
		if ((*it)["bookTitle"] == bookTitle) {
			if constexpr (std::is_arithmetic_v<T>) {
				if (fieldName == "bookTotalCount" && newValue < (*it)["bookCountAvail"].get<int> ()) {
					std::cout << "Total count cannot be less than available count\n";
					return false;
				}
			}
			(*it)[fieldName] = newValue;
			std::ofstream out ("Book.json");
			out << data.dump (5);
			return true;
		}
	}
	return false;
}

class Book {
private:
	int bookId;
	std::string bookTitle;
	std::string bookGenre;
	int bookCountAvail;
	int bookTotalCount;

	
public:
	Book ();
	Book (int bookId1, const std::string bookTitle1, const std::string bookGenre1, int bookCountAvail1, int bookTotalCount1);
	~Book ()=default;
	friend class Librarian;

	bool addABook ();	
};