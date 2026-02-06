#pragma once
#include<string>

class User {
protected:
	std::string loginid;
	std::string password;
	int userType;//0 for librarian, 1 for customer
public:
	User (std::string id, std::string pass, int type);
	User ();
	
	bool loginToAccount (const std::string& userId, const std::string& password);
	bool signUp (const std::string& userId, const std::string& password, const int userType);
	int getUserType() const { return userType; }
	std::string getUserId () const {
		return loginid;
	}
	std::string getPassword () const {
		return password;
	}
	
	~User () = default;
};