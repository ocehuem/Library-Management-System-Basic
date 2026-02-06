#include <iostream>
#include <string>
#include<vector>
#include <stdexcept>
#include "User.h"
#include "Librarian.h"
#include"Customer.h"
#include"Book.h"
int main () {
	std::cout << "Select the user type (1/2)" << '\n';
	std::cout << "1. Login (already have account)" << '\n';
	std::cout << "2. Sign up" << '\n';
	int selection{ 0 };
	try {

		std::cin >> selection;
		if ((selection != 1) && (selection != 2)) {
			throw std::invalid_argument ("Invalid selection, Enter only 1 or 2 ");
		}
	}
	catch (...) {
		std::cout << "Enter only 1 or 2 " << std::endl;
	}

	bool userComplete{ false };

	std::string userEnteredUserId{};
	std::string userEnteredPassword{};
	std::cout << "Enter userid: " << '\n';
	std::cin >> userEnteredUserId;
	std::cout << std::endl;
	std::cout << "Enter user password: " << '\n';
	std::cin >> userEnteredPassword;
	std::cout << std::endl;
	User u{ userEnteredUserId, userEnteredPassword,-1 };


	if (selection == 1) {

		bool output = u.loginToAccount (userEnteredUserId, userEnteredPassword);
		if (output) {
			std::cout << "Login Successful" << '\n';
		}

	}
	else {
		std::cout << "Enter 0 for librarian and 1 for Customer : ";
		int  userEnteredType{};
		std::cin >> userEnteredType;
		std::cout << std::endl;
		bool output = u.signUp (userEnteredUserId, userEnteredPassword, userEnteredType);
		if (output) {
			std::cout << "Sign up Successful" << '\n' << '\n';
		}
	}
	//here after succesful sign up its exiting
	//retrieve u's data
	if (u.getUserType () == 0) {

		std::cout << "Hello Librarian " << u.getUserId () << '\n' << '\n';

		bool quit{ false };
		while (!quit) {
			std::cout << "Enter 1/2/3/4/5  (q to quit) : \n" << "	1. Book Statistics \n" << "	2. Add a book\n" <<
				"	3. remove book from the library\n " << "	4. Edit book details\n" << "	5. Customer Details\n";
			std::string s;
			int sel;
			std::cin >> s;
			if (s != "1" && s != "2" && s != "3" && s != "4" && s != "5") {
				quit = true;
				sel = 0;
				break;
			}
			sel = static_cast<int>(std::stoi (s));
			switch (sel) {

			case(1): {//view book statistics
					viewAllBooks ();
					break;
				}
			case(2): {//add a book
					std::string addingBookTitle{};
					std::cout << "Enter book details to add:\n";
					std::cout << "Enter book Title: ";
					std::cin.ignore ();
					std::getline (std::cin, addingBookTitle);
					if (FindBook (addingBookTitle)) {
						Book b{ 0,addingBookTitle,std::string (""),0,0 };
						b.addABook ();
					}
					else {
						int addingBookId;
						std::cout << "Enter book ID: ";
						std::cin >> addingBookId;

						std::string addingBookGenre;
						std::cout << "Enter book Genre: ";
						std::cin.ignore ();
						std::getline (std::cin, addingBookGenre);
						int addingBookCount;
						std::cout << "Enter book Count: ";
						std::cin >> addingBookCount;
						Book b{ addingBookId,addingBookTitle,addingBookGenre,addingBookCount,addingBookCount };
						b.addABook ();
					}
					break;
				}
			case(3): {
					//remove  book completely
					std::string removingBookTitle{};
					std::cout << "Enter book Title to remove: ";
					std::cin.ignore ();
					std::getline (std::cin, removingBookTitle);

					if (FindBook (removingBookTitle)) {
						removeBook (removingBookTitle);
					}
					else {
						std::cout << "Book not found\n";
					}

					break;
				}
			case(4): {
					//edit book details
					std::string editingBookTitle{};
					std::cout << "Enter book Title to edit: ";
					std::cin.ignore ();
					std::getline (std::cin, editingBookTitle);
					if (FindBook (editingBookTitle)) {
						std::cout << "Select details to edit:\n";
						std::cout << "1. Book ID\n";
						std::cout << "2. Book Genre\n";
						std::cout << "3. Book Total Count\n";
						std::cout << "4. Book Title\n";
						std::string e;

						std::cin >> e;
						if (e!="1" && e!="2" && e!="3" && e!="4") {
							std::cout << "Invalid selection. Please enter 1 or 2 or 3 or 4.\n";
							break;
						}
						int editSel = static_cast<int>(std::stoi (e));
						switch (editSel) {
						case(1): {
								int newBookId;
								std::cout << "Enter new Book ID: ";
								std::cin >> newBookId;
								editDetails (editingBookTitle, "bookId", newBookId);
								break;
							}
						case(2): {
								std::string newBookGenre;
								std::cout << "Enter new Book Genre: ";
								std::cin.ignore ();
								std::getline (std::cin, newBookGenre);
								editDetails (editingBookTitle, "bookGenre", newBookGenre);
								break;
							}
						
						case(3): {
								int newBookTotalCount;
								std::cout << "Enter new Book Total Count: ";
								std::cin >> newBookTotalCount;
								editDetails (editingBookTitle, "bookTotalCount", newBookTotalCount);
								break;
							}
						case(4): {
								std::string newBookTitle;
								std::cout << "Enter new Book Title: ";
								std::cin.ignore ();
								std::getline (std::cin, newBookTitle);
								editDetails (editingBookTitle, "bookTitle", newBookTitle);
								break;
							}
						}
					}
					else {
						std::cout << "Book not found\n";
					}
					break;
				}
			case(5): {
					viewCustomersdetails ();
					break;
				}
			default: 
				
				{
					std::cout << "Enter only 1 or 2 or 3 or 4 or 5 (q to quit):";
					break;
				}

			}
		}
	}
	else if (u.getUserType () == 1)
	{
		//show customer interface
		std::cout << "Hello Customer " << u.getUserId () << '\n' << '\n';
		bool quit{ false };
		while (!quit) {
			bool customerFound = FindCustomerInJson (u.getUserId ());
			std::vector <std::string> bookvec = {};
			if (customerFound)
				bookvec = getBookTitleVecFromJson (u.getUserId ());
			else {
				AddEmptyCustomer (u.getUserId ());
			}


			Customer c{ u.getUserId (),bookvec };
			std::cout << "Enter 1/2/3/4/5  (q to quit) : \n" << "	1. Smart Search \n" << "	2. View books borrowed\n" <<
				"	3. checkin\n " << "	4. checkout\n"<<"	5. View all books list\n";
			std::string s;
			int sel;
			std::cin >> s;
			if (s != "1" && s != "2" && s != "3" && s != "4" && s != "5")
			{
				quit = true;
				sel = 0;
				break;
			}
			sel = static_cast<int>(std::stoi (s));
			switch (sel) {
			case(1): {
				//search for books
					std::string searchOption{};
					std::cout << "Enter 1/2 to search by Title/Genre respectively: ";
					std::cin >> searchOption;
					if (searchOption=="1" ){
						std::string searchingBookTitle{};
						std::cout << "Enter book Title to search: ";
						std::cin.ignore ();
						std::getline (std::cin, searchingBookTitle);
						smartsearch (searchingBookTitle);
					}
					else if (searchOption=="2") {
						std::string searchingBookGenre{};
						std::cout << "Enter book Genre to search: ";
						std::cin.ignore ();
						std::getline (std::cin, searchingBookGenre);
						smartsearchbyGenre (searchingBookGenre);
					}
					else {
						std::cout << "Invalid selection. Please enter 1 or 2.\n";
			}


					break;
				}
			case(2): {
				//view books borrowed
					c.displayBorrowedbooks ();
					break;
				}

			case(3): {
				//checkin
					std::string checkinBookTitle{};
					std::cout << "Enter book Title to checkin: ";
					std::cin.ignore ();
					std::getline (std::cin, checkinBookTitle);
					c.checkin (checkinBookTitle);
					break;
				}
			case(4): {
				//checkout
					std::string checkoutBookTitle{};
					std::cout << "Enter book Title to checkout: ";
					std::cin.ignore ();
					std::getline (std::cin, checkoutBookTitle);
					if (c.getBookLimit () <= bookvec.size ()) {
						std::cout << "Book limit reached: " << c.getBookLimit() << ". Return some books to borrow new ones.\n";
						break;
					}
					c.checkout (checkoutBookTitle);
					break;

				}
			case(5): {
					//view all books
					viewAllBooks ();
					break;
				}
			default: {
					std::cout << "Enter only 1 or 2 or 3 or 4 or 5 (q to quit):";
					break;
				}
			}
		}



	}
	return 0;
}