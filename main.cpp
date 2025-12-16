#include <iostream>
#include <string>
#include "Authentication.h"

using namespace std;

int main() {
    try {
        // SIGN UP SI TE FILLON PROGRAMI
        handleSignUp();
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}