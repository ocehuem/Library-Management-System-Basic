#pragma once
#include "User.h"
void viewAllBooks ();
class Librarian : public User {
public:
	friend class Book;
	Librarian (std::string loginid1, std::string password1, int usertype1);
	Librarian ();
	~Librarian();
};