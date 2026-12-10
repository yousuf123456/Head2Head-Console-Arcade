// tests/test_admin.cpp  -  all Admin tests (ADM-1 to ADM-8)
#include "../admin.h"
#include "check.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <cstdio>


// ===== test functions: paste each piece's test function below this line =====


// ADM-1 admin password file and recursive login
void testADM1() {
    cout << "\n=== ADM-1 ===\n";
    remove(ADMIN_FILE.c_str());                 // pretend this is the first run
    check("first run gives the default password", loadAdminPassword() == "admin123");
    check("...and still gives it the second time", loadAdminPassword() == "admin123");

    saveAdminPassword("letmein");
    check("a saved password is loaded back", loadAdminPassword() == "letmein");
    saveAdminPassword("admin123");              // put the default back

    // Type: wrong   then   admin123
    check("right password on the 2nd try", adminLogin(3) == true);
    // Type: a   b   c     (three wrong)
    check("3 wrong tries -> false", adminLogin(3) == false);
}



int main() {
    srand(time(0));
    int n;
    cout << "Test which piece? (1-8, or 0 for all added so far): ";
    cin >> n;
    // ===== paste each piece's line below this one =====

    if (n == 1 || n == 0) testADM1();
    
    return 0;
}