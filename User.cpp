#include "User.h"
#include <fstream>
#include <iostream>
#include "json.hpp"
#include "Utils.h"
using json = nlohmann::json;


User::User (std::string id, std::string pass, int type)
	: loginid{ id }, password{ pass }, userType{ type } {
}

User::User ()
	:User{ "","",0 } {
}


bool foundUser (const std::string& userId) {
	json data = readJson ("User.json");
	for (const auto& v : data["users"]) {
		if (v["loginid"] == userId) {
			return true;
		}
	}
	return false;
}


bool  addNewUserCredentials (const std::string& userId, const std::string& password, const int userType) {
	if (!foundUser (userId)) {

		json data = readJson ("User.json");
		json newUser;

		newUser["loginid"] = userId;
		newUser["password"] = password;
		newUser["userType"] = userType;
		data["users"].push_back (newUser);

		std::ofstream outFile ("User.json");
		if (!outFile.is_open ()) {
			std::cout << "File open failed\n";
			return false;
		}
		outFile << data.dump (4);
		return true;
	}
	return false;
}

bool User::loginToAccount (const std::string& userId, const std::string& password) {

	json data = readJson ("User.json");
	if (!foundUser (userId)) {
		std::cout << "user not found\n";
		return false;
	}
	for (const auto& v : data["users"]) {
		if (v["loginid"] == userId && v["password"] == password) {
			this->loginid = v["loginid"];
			this->password = v["password"];
			this->userType = v["userType"];
			return true;
		}
	}

	return false;
}
bool User::signUp (const std::string& userId, const std::string& password, const int userType) {
	if (foundUser (userId)) {
		std::cout << "User already exists" << std::endl;
		return false;
	}
	else {
		addNewUserCredentials (userId, password, userType);

		this->loginid = userId;
		this->password = password;
		this->userType = userType;
		return true;

	}


	return true;
}