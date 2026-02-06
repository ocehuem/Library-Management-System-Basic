
#pragma once
#include<vector>
#include "User.h"
#include <string>
#include "json.hpp"
#include <fstream>
#include <iostream>
#include"Utils.h"
bool FindCustomerInJson (const std::string loginid1);
void AddEmptyCustomer (const std::string& userId1);
void viewCustomersdetails ();
std::vector <std::string> getBookTitleVecFromJson (std::string userId1);
class Customer : public User {
private:
    const std::string  loginid;
    const int BookLimit{ 3 };
    std::vector<std::string> BookTitleVec{}; // retrieve from json on initialisation
public:
    void displayBorrowedbooks ();
	bool checkin (const std::string& bookTitle);
    bool checkout (const std::string& bookTitle);
	int getBookLimit () const {
        return BookLimit;
    }
    Customer (const std::string userId1, const std::vector<std::string>& bookVec1,const int booklimit=3);
	~Customer () = default;
   
};