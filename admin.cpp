#include "admin.h"
#include "utils.h"
#include <iostream>
#include <fstream>

using namespace std;

// Purpose: Saves the new admin password inside a txt file.
// In: The new Password.
// Out: Nothing (void function)
void saveAdminPassword(const string& password){

    ofstream file(ADMIN_FILE);
    file << password;
}

// Purpose: returns the saved admin password by reading it through the ADMIN_FILE txt file.
// Also sets the default password if the txt file for password doesn't exist.
// In: nothing
// Out: the stored password.
string loadAdminPassword(){

    ifstream file(ADMIN_FILE);
    string password;

    if (!file){
        saveAdminPassword("admin123");
        return "admin123";
    }
    else{
        file >> password;
        return password;
    }   
}

// Purpose: prompt the user to enter password. recursively calls the function if incorrect password is entered
// for a certain amount of tries. After that, the recursive call stops and the function returns false.
// In: number of tries left
// Out: true if password is correct, false if tries left become zero
bool adminLogin(int triesLeft) {
    if (triesLeft == 0){
        cout << "Too many wrong tries" << endl;
        return false;
    }
    string password = readWord("Admin password: ");
    if ( password == loadAdminPassword())
        return true;
    else{
        cout << "Wrong password, " << triesLeft - 1 << " tries left." << endl;
        return adminLogin(triesLeft - 1);
    }

}

