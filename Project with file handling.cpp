#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// ---------------- GLOBAL DATA ----------------
string flights[20] = { "001", "002", "003" };
int availableSeats[20] = { 50, 30, 20 };
float ticketPrices[20] = { 150, 200, 250 };

string passengers[100];
string passengerFlights[100];
int passengerCount = 0;
int MAX_FLIGHTS = 3;

// ---------------- FUNCTION DEFINITIONS ----------------

void bookTicket()
{
    string flightNumber;
    string passengerName;

    cout << "Enter Flight Number: ";
    cin >> flightNumber;

    bool found = false;

    for (int i = 0; i < MAX_FLIGHTS; i++)
    {
        if (flights[i] == flightNumber)
        {
            found = true;

            if (availableSeats[i] > 0)
            {
                cout << "Enter Passenger Name: ";
                cin.ignore();
                getline(cin, passengerName);

                // Store in arrays
                passengers[passengerCount] = passengerName;
                passengerFlights[passengerCount] = flightNumber;
                passengerCount++;
                availableSeats[i]--;

                // -------- FILE HANDLING --------
                string fileName = "Flight_" + flightNumber + ".txt";
                ofstream file(fileName, ios::app);

                if (file.is_open())
                {
                    file << passengerName << endl;
                    file.close();
                }
                else
                {
                    cout << "Error opening file!" << endl;
                }
                // --------------------------------

                cout << "Ticket booked successfully!" << endl;
            }
            else
            {
                cout << "No seats available." << endl;
            }
            break;
        }
    }

    if (!found)
    {
        cout << "Flight not found!" << endl;
    }
}

void viewFlights()
{
    for (int i = 0; i < MAX_FLIGHTS; i++)
    {
        cout << "Flight: " << flights[i] << endl;
        cout << "Seats: " << availableSeats[i] << endl;
        cout << "Price: $" << ticketPrices[i] << endl;
        cout << endl;
    }
}

void viewPassengerDetails()
{
    string flight;
    cout << "Enter Flight Number: ";
    cin >> flight;

    bool found = false;

    for (int i = 0; i < passengerCount; i++)
    {
        if (passengerFlights[i] == flight)
        {
            cout << passengers[i] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No passengers found for this flight." << endl;
    }
}

void viewPassengersFromFile()
{
    string flight;
    cout << "Enter Flight Number: ";
    cin >> flight;

    string fileName = "Flight_" + flight + ".txt";
    ifstream file(fileName);

    if (!file.is_open())
    {
        cout << "No records found for this flight." << endl;
        return;
    }

    cout << "\nPassengers in Flight " << flight << ":\n";
    string name;
    bool empty = true;

    while (getline(file, name))
    {
        cout << "- " << name << endl;
        empty = false;
    }

    if (empty)
        cout << "No passengers booked yet." << endl;

    file.close();
}

void generateBill()
{
    string flight;
    int num;

    cout << "Enter Flight Number: ";
    cin >> flight;
    cout << "Enter Number of Passengers: ";
    cin >> num;

    bool found = false;

    for (int i = 0; i < MAX_FLIGHTS; i++)
    {
        if (flights[i] == flight)
        {
            float total = ticketPrices[i] * num;
            cout << "Total Bill: $" << total << endl;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Flight not found!" << endl;
    }
}

void addFlight()
{
    cout << "Enter New Flight Number: ";
    cin >> flights[MAX_FLIGHTS];

    cout << "Enter Seats: ";
    cin >> availableSeats[MAX_FLIGHTS];

    cout << "Enter Ticket Price: ";
    cin >> ticketPrices[MAX_FLIGHTS];

    MAX_FLIGHTS++;
    cout << "Flight added successfully!" << endl;
}

void showAllPassengers()
{
    if (passengerCount == 0)
    {
        cout << "No passengers found." << endl;
        return;
    }

    for (int i = 0; i < passengerCount; i++)
    {
        cout << i + 1 << ". " << passengers[i]
            << " (Flight: " << passengerFlights[i] << ")" << endl;
    }
}

void resetSystem()
{
    passengerCount = 0;
    MAX_FLIGHTS = 3;

    flights[0] = "001";
    flights[1] = "002";
    flights[2] = "003";

    availableSeats[0] = 50;
    availableSeats[1] = 30;
    availableSeats[2] = 20;

    ticketPrices[0] = 150;
    ticketPrices[1] = 200;
    ticketPrices[2] = 250;

    cout << "System reset completed." << endl;
}

void searchFlight()
{
    string search;
    cout << "Enter Flight Number: ";
    cin >> search;

    bool found = false;

    for (int i = 0; i < MAX_FLIGHTS; i++)
    {
        if (flights[i] == search)
        {
            cout << "Flight Found!" << endl;
            cout << "Seats: " << availableSeats[i] << endl;
            cout << "Price: $" << ticketPrices[i] << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Flight not found." << endl;
}

// ---------------- MAIN PROGRAM ----------------

int main()
{
    int choice;

    cout << "========== FLIGHT MANAGEMENT SYSTEM ==========" << endl;

    do
    {
        cout << "\n1. Book Ticket";
        cout << "\n2. View Available Flights";
        cout << "\n3. View Passenger Details (Memory)";
        cout << "\n4. Generate Bill";
        cout << "\n5. Add New Flight";
        cout << "\n6. Display All Passengers";
        cout << "\n7. Reset System";
        cout << "\n8. Search Flight";
        cout << "\n9. View Passengers From File";
        cout << "\n10. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) bookTicket();
        else if (choice == 2) viewFlights();
        else if (choice == 3) viewPassengerDetails();
        else if (choice == 4) generateBill();
        else if (choice == 5) addFlight();
        else if (choice == 6) showAllPassengers();
        else if (choice == 7) resetSystem();
        else if (choice == 8) searchFlight();
        else if (choice == 9) viewPassengersFromFile();
        else if (choice == 10)
            cout << "Program exited successfully." << endl;
        else
            cout << "Invalid choice." << endl;

    } while (choice != 10);

    return 0;
}
