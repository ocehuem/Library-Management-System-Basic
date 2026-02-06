#pragma once
#include<vector>
#include "User.h"
#include "Book.h"
#include <string>
#include "json.hpp"
#include <fstream>
#include <iostream>
#include"Utils.h"
#include"Customer.h"


bool FindCustomerInJson (const std::string loginid1) {
	json data = readJson ("Customer.json");
	for (const auto& v : data["customers"]) {
		if (v["loginid"] == loginid1) {
			return true;
		}
	}
	return false;
}

std::vector <std::string> getBookTitleVecFromJson (std::string userId1) {
	json data = readJson ("Customer.json");
	std::vector<std::string> bookVec{};
	for (const auto& v : data["customers"]) {
		if (v["loginid"] == userId1) {
			bookVec = v["borrowedBooks"].get<std::vector<std::string>> ();
			break;
		}
	}
	return bookVec;
}
Customer::Customer (const std::string userId1, const std::vector<std::string>& bookVec1,const int booklimit)
	:loginid (userId1), BookTitleVec (bookVec1), BookLimit(booklimit) {
}

void AddEmptyCustomer (const std::string& userId1) {
	json data = readJson ("Customer.json");
	json newCustomer;
	newCustomer["loginid"] = userId1;
	newCustomer["borrowedBooks"] = std::vector<std::string>{};
	data["customers"].push_back (newCustomer);
	std::ofstream out ("Customer.json");
	out << data.dump (5);
}

void Customer::displayBorrowedbooks () {
	
	if (BookTitleVec.empty ()) {
		std::cout << "No books borrowed yet.\n";
		return;
	}
	std::cout << "Books borrowed by you:\n";
	for (const auto& book : BookTitleVec) {
		std::cout << "- " << book << '\n';
	}

}
bool Customer::checkin (const std::string& bookTitle) {
	if (FindBook (bookTitle) == false) {
		std::cout << "Book not found. Check again\n";
		return false;
	}
	auto it = std::find (BookTitleVec.begin (), BookTitleVec.end (), bookTitle);
	
	if (it != BookTitleVec.end ()) {
		//changes in book.json
		if (increaseBookbyOne (bookTitle)) {

			BookTitleVec.erase (it);

			json data = readJson ("Customer.json");
		/*editDetails (bookTitle, "bookCountAvail", 1);*/
			for (auto& v : data["customers"]) {
				if (v["loginid"] == loginid) {
					v["borrowedBooks"] = BookTitleVec;
					break;
				}
			}
			std::ofstream out ("Customer.json");
			out << data.dump (5);
			return true;
		}
		return false;
	}
	else {
		std::cout << "You have not borrowed this book.\n";
		return false;
	}
}


bool Customer::checkout (const std::string& bookTitle) {
	if (FindBook (bookTitle) == false) {
		std::cout << "Book not found in library.\n";
		return false;
	}
	auto it = std::find (BookTitleVec.begin (), BookTitleVec.end (), bookTitle);

	if (it != BookTitleVec.end ()) {
		std::cout << "You have already borrowed this book.\n";
		return false;
	}
	else {
		//changes in customer in mem class
		//changes in book.json
		if (decreaseBookbyOne (bookTitle)) {

			json data = readJson ("Customer.json");
			BookTitleVec.push_back (bookTitle);
			for (auto& v : data["customers"]) {
				auto a = v["loginid"].get<std::string> ();
				if (v["loginid"] == loginid) {
					v["borrowedBooks"] = BookTitleVec;
					break;
				}
			}
			std::ofstream out ("Customer.json");
			out << data.dump (5);
			return true;
		}
		else {
			return false;
		}

	}
}


void viewCustomersdetails () {
	json data = readJson ("Customer.json");
	std::cout << "Customer Details:\n";
	std::cout << "\n";
	std::cout << std::left
		<< std::setw (20) << "Login ID"
		<< std::setw (40) << "Borrowed Books"
		<< "\n";

	std::cout << std::string (60, '=') << "\n";



	for (const auto& v : data["customers"]) {
		std::cout << v["loginid"].get<std::string>() << "\n";
	
		for (const auto& book : v["borrowedBooks"]) {
			std::cout << std::setw (20) << std::right<<" "<< book.get<std::string> () << "\n";
		}
		std::cout << std::string (60, '-') << "\n";
	}
}
