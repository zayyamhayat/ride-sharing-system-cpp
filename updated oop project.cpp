#include <iostream>
#include <fstream>  // For file handling
#include <string>
#include <cctype>    // For checking special characters
#include <cstdlib>   // For randomization
#include <ctime>     // For random seed
#include<conio.h>
using namespace std;
class IndriveApp 
{
protected:
    string name;
public:
	void showMenu()
	 {
    cout << "\n===== Indrive App Menu =====\n";
    cout << "1. Request a Ride\n";
    cout << "2. Cancel a Ride\n";
    cout << "3. Make Payment\n";
    cout << "4. Rate Driver\n";
    cout << "5. Exit\n";
    cout << "===========================\n";
    cout << "Enter your choice: ";
}
};

class User : public IndriveApp
 {
private:
    string email;
    string phoneNumber;
    string password;

public:
    void registerUser() {
        cout << "Enter your Full name: ";
        getline(cin, name);
        cin.ignore();
        cout << "Enter your email: ";
        getline(cin, email);

        cout << "Enter your phone number: ";
        cin >> phoneNumber;
        bool isValidPassword = false;
        while (!isValidPassword) 
		{
            cout << "Enter Password: ";
            cin >> password;

            bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
            for (int i = 0; i < password.length(); i++)
			 {
                char ch = password[i];
                if (isupper(ch)) hasUpper = true;
                else if (islower(ch)) hasLower = true;
                else if (isdigit(ch)) hasDigit = true;
                else if (!isalnum(ch)) hasSpecial = true;
            }

            if (!hasUpper)
                cout << "? Password must contain at least one uppercase letter.\n";
            if (!hasLower)
                cout << "? Password must contain at least one lowercase letter.\n";
            if (!hasDigit)
                cout << "? Password must contain at least one digit.\n";
            if (!hasSpecial)
                cout << "? Password must contain at least one special character.\n";
            if (password.length() < 8)
                cout << "? Password must be at least 8 characters long.\n";

            // If all conditions are met, mark password as valid
            if (hasUpper && hasLower && hasDigit && hasSpecial && password.length() >= 8)
			 {
                isValidPassword = true;
            } else {
                cout << "??  Password format is incorrect! Please try again.\n\n";
            }
        }

        // Only save to file if the password is valid
        ofstream file("users.txt", ios::app);
        file << name << "," << email << "," << phoneNumber << "," << password << endl;
        file.close();

        cout << "? Registration Successful! Welcome, " << name << "!\n";
        getche();
        system("cls");

    }



bool loginUser() {
    string enteredEmail, enteredPassword;
    cout << "Enter your email: ";
    getline(cin, enteredEmail);
    cout << "Enter your password: ";
    getline(cin, enteredPassword);

    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Could not open users.txt\n";
        return false;
    }

    string fileLine, savedName, savedEmail, savedPhone, savedPass;
    bool found = false;

    while (getline(file, fileLine)) {
        size_t pos1 = fileLine.find(",");
        if (pos1 == string::npos) continue;
        size_t pos2 = fileLine.find(",", pos1 + 1);
        if (pos2 == string::npos) continue;
        size_t pos3 = fileLine.find(",", pos2 + 1);
        if (pos3 == string::npos) continue;

        savedName = fileLine.substr(0, pos1);
        savedEmail = fileLine.substr(pos1 + 1, pos2 - pos1 - 1);
        savedPhone = fileLine.substr(pos2 + 1, pos3 - pos2 - 1);
        savedPass = fileLine.substr(pos3 + 1);

        savedPass.erase(savedPass.find_last_not_of(" \n\r\t") + 1);
        string lowerEnteredEmail = enteredEmail;
        string lowerSavedEmail = savedEmail;

        if (lowerEnteredEmail == lowerSavedEmail && enteredPassword == savedPass) {
            name = savedName;
            email = savedEmail;
            phoneNumber = savedPhone;
            password = savedPass;
            found = true;
            break;
        }
    }

    if (found) {
        cout << "Login successful! Welcome back, " << name << "!\n";
        return true;
    } else {
        cout << "Invalid email or password.\n";
        return false;
    }
    getche();
}
};

class Passenger : public IndriveApp {
private:
    string pickup;
    string dropoff;
    double fileFare;

public:
    void RequestRide() {
    	
        cout << "Enter pickup location: ";
        getline(cin, pickup);
        cin.ignore();
        cout << "Enter dropoff location: ";
        getline(cin, dropoff);
        generateFare();
        getche();
        system("cls");
    }

    void cancelRide() {
        cout << "Your ride from \"" << pickup << "\" to \"" << dropoff << "\" has been cancelled.\n";
    }

    void rateDriver() {
        int rating;
        cout << "Rate your driver for the ride from \"" << pickup << "\" to \"" << dropoff << "\" (1-5 stars): ";
        cin >> rating;

        if (rating >= 1 && rating <= 5) {
            cout << "Driver rated " << rating << " stars. Thank you for your feedback!\n";
        } else {
            cout << "Invalid rating! Please enter a number between 1 and 5.\n";
        }
        getche();
        system("cls");
    }

    double generateFare() {
        ifstream file("fares.txt");
        string fileLine, filePickup, fileDropoff;
        double defaultFare = 5.00; // Default fare if no match found

        if (!file) {
            cout << "Error: Fares file not found! Using default fare $" << defaultFare << "\n";
            return defaultFare;
        }

        while (getline(file, fileLine)) {
            size_t pos1 = fileLine.find(",");
            size_t pos2 = fileLine.find(",", pos1 + 1);

            filePickup = fileLine.substr(0, pos1);
            fileDropoff = fileLine.substr(pos1 + 1, pos2 - pos1 - 1);
            fileFare = stod(fileLine.substr(pos2 + 1));

            if (filePickup == pickup && fileDropoff == dropoff) {
                file.close();
                cout << "Fare from \"" << pickup << "\" to \"" << dropoff << "\" is Rs." << fileFare << "\n";
                return fileFare;
            }
        }

        file.close();
        cout << "No fare found for \"" << pickup << "\" to \"" << dropoff << "\". Using default fare Rs." << defaultFare << "\n";
        return defaultFare;
    }
    
    double getfileFare()
    {
    	return fileFare;
	}
};
class Payment : public IndriveApp {
private:
    double offeredFare;

public:
    Payment(double fare) {
        if (fare <= 0) {
            cout << "Invalid fare amount. Fare must be greater than 0.\n";
            offeredFare = 0;
        } else {
            offeredFare = fare;
        }
    }

    void processPayment(double paymentAmount) {
        if (paymentAmount == offeredFare) {
            cout << "Payment of $" << offeredFare << " processed successfully.\n";
        } else {
            cout << "Payment amount must be exactly $" << offeredFare << ". Transaction failed.\n";
        }
        getche();
        system("cls");
    }
};
class Driver:public IndriveApp{
	public:
		// Function to allocate a random driver from the file
string allocateRandomDriver() 
{
    ifstream file("drivers.txt");
    string drivers[15], driver;
    int count = 0;
    if (!file) 
	{
        return " Error: Driver file not found!";
    }
    while (getline(file, drivers[count]) && count < 15) {
      count++;
    }
    file.close();
    if (count == 0) {
        return " Error: No drivers available!";
    }
    srand(time(0));  // Seed for randomness
    int randomIndex = rand() % count;  // Select a random driver

    return drivers[randomIndex];  // Return randomly selected driver
}
};
int main() 
{ 

    system("color 0a");
    IndriveApp a1;
    getche();
    system("cls");
    User user;
    getche();
    system("cls");
	int choice;
    Passenger passenger;
    getche();
    system("cls");
    Driver driver;
    getche();
    system("cls");
	bool loggedIn = false;

    cout << "====== Welcome to Indrive App ======\n";

    do {
        cout << "Are you a new user or an existing user?\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Fix input buffer issue

        switch (choice) {
            case 1:
                user.registerUser();
                break;
            case 2:
                loggedIn = user.loginUser();
                break;
            case 3:
                cout << "Thank you for using Indrive App!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        system("cls");

    } while (!loggedIn);
    system("cls");
    
    do {
        a1.showMenu();
        cin >> choice;
        cin.ignore();  // Fix input buffer issue

        switch (choice) 
		{
            case 1:
            	{
          passenger.RequestRide();
          string assignedDriver = driver.allocateRandomDriver(); 
          cout << " Driver Assigned: " << assignedDriver << endl;
          cout << "Driver will be arriving soon. Thank you!\n";
           break;
       }
            case 2:
                passenger.cancelRide();
                break;
            case 3: 
            {
                double paymentAmount;
                cout << "Enter payment amount: ";
                cin >> paymentAmount;
                Payment payment(passenger.getfileFare());
                payment.processPayment(paymentAmount);
                break;
            }
            case 4:
                 passenger.rateDriver();
                break;
            case 5:
                cout << "Logging out... Thank you for using Indrive App!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (true);

    return 0;
}


