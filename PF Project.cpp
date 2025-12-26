#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Structure to hold user credentials
struct User {
    string username;
    string password;
};

// Structure to hold billing record
struct BillingRecord {
    string username;
    int previousReading;
    int currentReading;
    int unitsConsumed;
    double totalBill;
};

// Function prototypes
void registerUser();
void loginUser();
bool checkUserExists(string username);
bool validateLogin(string username, string password);
void mainMenu(string username);
void enterMeterReading(string username);
double calculateBill(int units);
void saveBillingRecord(BillingRecord record);
void displayBillingHistory(string username);
void displayStatistics(string username);
string encryptPassword(string password);
string decryptPassword(string encrypted);
int getLastMeterReading(string username);
int getValidInteger(string prompt);

int main() {
    int choice;
    
    while (true) {
        cout << "\n========================================\n";
        cout << "   ELECTRICITY BILLING SYSTEM\n";
        cout << "========================================\n\n";
        cout << "1. Register New User\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "\nEnter your choice: ";
        choice = getValidInteger("");
        
        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "\nThank you for using the system!\n";
                return 0;
            default:
                cout << "\nInvalid choice! Please enter 1, 2, or 3.\n";
        }
    }
    
    return 0;
}

// Function to get valid integer input
int getValidInteger(string prompt) {
    int value;
    
    while (true) {
        if (!prompt.empty()) {
            cout << prompt;
        }
        
        if (cin >> value) {
            return value;
        } else {
            cout << "\nInvalid input! Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!prompt.empty()) {
                cout << prompt;
            }
        }
    }
}

// Simple encryption - shifts each character by 3
string encryptPassword(string password) {
    string encrypted = "";
    for (int i = 0; i < password.length(); i++) {
        encrypted += char(password[i] + 3);
    }
    return encrypted;
}

// Simple decryption - shifts each character back by 3
string decryptPassword(string encrypted) {
    string decrypted = "";
    for (int i = 0; i < encrypted.length(); i++) {
        decrypted += char(encrypted[i] - 3);
    }
    return decrypted;
}

// Get last meter reading for a user
int getLastMeterReading(string username) {
    ifstream inFile("records.txt");
    BillingRecord record;
    int lastReading = 0;
    
    if (inFile.is_open()) {
        while (inFile >> record.username >> record.previousReading 
               >> record.currentReading >> record.unitsConsumed >> record.totalBill) {
            
            if (record.username == username) {
                lastReading = record.currentReading;
            }
        }
        inFile.close();
    }
    
    return lastReading;
}

void registerUser() {
    User newUser;
    
    cout << "\n========================================\n";
    cout << "         USER REGISTRATION\n";
    cout << "========================================\n\n";
    
    cout << "Enter Username: ";
    cin >> newUser.username;
    
    // Check if username already exists
    if (checkUserExists(newUser.username)) {
        cout << "\nUsername already exists! Please choose a different username.\n";
        return;
    }
    
    cout << "Enter Password: ";
    cin >> newUser.password;
    
    if (newUser.password.length() < 4) {
        cout << "\nPassword must be at least 4 characters long!\n";
        return;
    }
    
    // Encrypt password before saving
    string encryptedPassword = encryptPassword(newUser.password);
    
    // Save user to file
    ofstream outFile("users.txt", ios::app);
    if (outFile.is_open()) {
        outFile << newUser.username << " " << encryptedPassword << endl;
        outFile.close();
        cout << "\nRegistration successful! You can now login.\n";
        cout << "Your password is encrypted and stored securely.\n";
    } else {
        cout << "\nError: Unable to open file!\n";
    }
}

bool checkUserExists(string username) {
    ifstream inFile("users.txt");
    string storedUsername, storedPassword;
    
    if (inFile.is_open()) {
        while (inFile >> storedUsername >> storedPassword) {
            if (storedUsername == username) {
                inFile.close();
                return true;
            }
        }
        inFile.close();
    }
    return false;
}

void loginUser() {
    User loginUser;
    
    cout << "\n========================================\n";
    cout << "            USER LOGIN\n";
    cout << "========================================\n\n";
    
    cout << "Enter Username: ";
    cin >> loginUser.username;
    cout << "Enter Password: ";
    cin >> loginUser.password;
    
    if (validateLogin(loginUser.username, loginUser.password)) {
        cout << "\nLogin successful! Welcome, " << loginUser.username << "!\n";
        mainMenu(loginUser.username);
    } else {
        cout << "\nInvalid username or password!\n";
    }
}

bool validateLogin(string username, string password) {
    ifstream inFile("users.txt");
    string storedUsername, storedEncryptedPassword;
    
    if (inFile.is_open()) {
        while (inFile >> storedUsername >> storedEncryptedPassword) {
            if (storedUsername == username) {
                // Decrypt stored password and compare
                string storedPassword = decryptPassword(storedEncryptedPassword);
                if (storedPassword == password) {
                    inFile.close();
                    return true;
                }
            }
        }
        inFile.close();
    }
    return false;
}

void mainMenu(string username) {
    int choice;
    
    while (true) {
        cout << "\n========================================\n";
        cout << "         MAIN MENU - " << username << "\n";
        cout << "========================================\n\n";
        cout << "1. Enter Meter Reading\n";
        cout << "2. View Billing History\n";
        cout << "3. View Usage Statistics\n";
        cout << "4. Logout\n";
        cout << "\nEnter your choice: ";
        choice = getValidInteger("");
        
        switch (choice) {
            case 1:
                enterMeterReading(username);
                break;
            case 2:
                displayBillingHistory(username);
                break;
            case 3:
                displayStatistics(username);
                break;
            case 4:
                cout << "\nLogging out...\n";
                return;
            default:
                cout << "\nInvalid choice! Please enter 1, 2, 3, or 4.\n";
        }
    }
}

void enterMeterReading(string username) {
    BillingRecord record;
    record.username = username;
    
    cout << "\n========================================\n";
    cout << "       MONTHLY METER READING\n";
    cout << "========================================\n\n";
    
    // Auto-fetch previous reading
    int lastReading = getLastMeterReading(username);
    
    if (lastReading > 0) {
        cout << "Previous Meter Reading (Auto-Fetched): " << lastReading << " units\n";
        record.previousReading = lastReading;
    } else {
        cout << "No previous record found. Please enter starting reading.\n";
        record.previousReading = getValidInteger("Enter Previous Meter Reading: ");
    }
    
    // Get current reading with validation
    while (true) {
        record.currentReading = getValidInteger("Enter Current Meter Reading: ");
        
        if (record.currentReading < record.previousReading) {
            cout << "\nError: Current reading (" << record.currentReading 
                 << ") cannot be less than previous reading (" 
                 << record.previousReading << ")!\n";
            cout << "Please enter current reading again.\n\n";
        } else {
            break;
        }
    }
    
    // Calculate units consumed
    record.unitsConsumed = record.currentReading - record.previousReading;
    
    // Calculate bill
    record.totalBill = calculateBill(record.unitsConsumed);
    
    // Display bill details
    cout << "\n========================================\n";
    cout << "         BILL SUMMARY\n";
    cout << "========================================\n";
    cout << fixed << setprecision(2);
    cout << "Previous Reading    : " << record.previousReading << " units\n";
    cout << "Current Reading     : " << record.currentReading << " units\n";
    cout << "Units Consumed      : " << record.unitsConsumed << " units\n";
    cout << "Total Bill Amount   : Rs. " << record.totalBill << "\n";
    cout << "========================================\n";
    
    // Save record to file
    saveBillingRecord(record);
    
    cout << "\nBilling record saved successfully!\n";
}

double calculateBill(int units) {
    double bill = 0.0;
    
    if (units <= 100) {
        // 0-100 units: Rs. 5/unit
        bill = units * 5.0;
    } else if (units <= 300) {
        // 101-300 units: First 100 at Rs. 5, remaining at Rs. 8
        bill = (100 * 5.0) + ((units - 100) * 8.0);
    } else {
        // 301+ units: First 100 at Rs. 5, next 200 at Rs. 8, remaining at Rs. 10
        bill = (100 * 5.0) + (200 * 8.0) + ((units - 300) * 10.0);
    }
    
    return bill;
}

void saveBillingRecord(BillingRecord record) {
    ofstream outFile("records.txt", ios::app);
    
    if (outFile.is_open()) {
        outFile << record.username << " "
                << record.previousReading << " "
                << record.currentReading << " "
                << record.unitsConsumed << " "
                << fixed << setprecision(2) << record.totalBill << endl;
        outFile.close();
    }
}

void displayBillingHistory(string username) {
    cout << "\n========================================\n";
    cout << "       BILLING HISTORY - " << username << "\n";
    cout << "========================================\n\n";
    
    ifstream inFile("records.txt");
    BillingRecord record;
    bool recordFound = false;
    int recordNumber = 1;
    
    if (inFile.is_open()) {
        cout << fixed << setprecision(2);
        
        while (inFile >> record.username >> record.previousReading 
               >> record.currentReading >> record.unitsConsumed >> record.totalBill) {
            
            if (record.username == username) {
                recordFound = true;
                
                cout << "Record #" << recordNumber++ << "\n";
                cout << "----------------------------------------\n";
                cout << "Previous Reading : " << record.previousReading << " units\n";
                cout << "Current Reading  : " << record.currentReading << " units\n";
                cout << "Units Consumed   : " << record.unitsConsumed << " units\n";
                cout << "Total Bill       : Rs. " << record.totalBill << "\n";
                cout << "----------------------------------------\n\n";
            }
        }
        inFile.close();
        
        if (!recordFound) {
            cout << "No billing records found for this user.\n";
        }
    } else {
        cout << "Unable to open records file!\n";
    }
}

void displayStatistics(string username) {
    cout << "\n========================================\n";
    cout << "   USAGE STATISTICS - " << username << "\n";
    cout << "========================================\n\n";
    
    ifstream inFile("records.txt");
    BillingRecord record;
    int totalRecords = 0;
    int totalUnits = 0;
    double totalAmount = 0.0;
    int maxUnits = 0;
    int minUnits = 999999;
    
    if (inFile.is_open()) {
        while (inFile >> record.username >> record.previousReading 
               >> record.currentReading >> record.unitsConsumed >> record.totalBill) {
            
            if (record.username == username) {
                totalRecords++;
                totalUnits += record.unitsConsumed;
                totalAmount += record.totalBill;
                
                if (record.unitsConsumed > maxUnits) {
                    maxUnits = record.unitsConsumed;
                }
                if (record.unitsConsumed < minUnits) {
                    minUnits = record.unitsConsumed;
                }
            }
        }
        inFile.close();
        
        if (totalRecords > 0) {
            cout << fixed << setprecision(2);
            cout << "Total Bills Generated : " << totalRecords << "\n";
            cout << "Total Units Consumed  : " << totalUnits << " units\n";
            cout << "Total Amount Paid     : Rs. " << totalAmount << "\n";
            cout << "Average Units/Month   : " << (totalUnits / totalRecords) << " units\n";
            cout << "Average Bill/Month    : Rs. " << (totalAmount / totalRecords) << "\n";
            cout << "Highest Consumption   : " << maxUnits << " units\n";
            cout << "Lowest Consumption    : " << minUnits << " units\n";
            cout << "========================================\n";
        } else {
            cout << "No statistics available yet.\n";
        }
    } else {
        cout << "Unable to open records file!\n";
    }
}