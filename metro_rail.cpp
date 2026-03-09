/*
    =========================================================
    Metro Rail Management System
    ITM Skills University - Case Study 48
    =========================================================
    This program simulates a basic Operations Management System
    (OMS) for a metro rail network. It allows:
      - Viewing, adding, and updating train schedules
      - Booking and cancelling passenger tickets
      - Viewing ticket details and generating summary reports
    =========================================================
*/

#include <iostream>
#include <string>
using namespace std;

// =========================================================
// --- Global Train Data ---
// Arrays to store details of up to 10 trains.
// Each index 'i' represents one train entry.
// =========================================================
string trainName[10];    // Name/ID of the train (e.g., "Metro-A1")
string trainRoute[10];   // Route description (e.g., "Central -> MG Road")
string trainDepart[10];  // Scheduled departure time
string trainStatus[10];  // Current status: "On-Time", "Delayed", or "Cancelled"
int    trainSeats[10];   // Total seat capacity per train
int    trainBooked[10];  // Number of seats currently booked
int    trainCount = 0;   // Tracks how many trains have been added so far

// =========================================================
// --- Global Ticket Data ---
// Arrays to store details of up to 50 booked tickets.
// Each index 'j' represents one ticket entry.
// =========================================================
string passengerName[50];   // Name of the passenger
string passengerPhone[50];  // Contact number of the passenger
string ticketClass[50];     // Travel class: "Standard" or "Premium"
float  ticketFare[50];      // Fare paid for the ticket
int    ticketTrain[50];     // Index of the train this ticket is booked on
bool   ticketCancelled[50]; // Whether this ticket has been cancelled
int    ticketCount = 0;     // Tracks total number of tickets issued so far

// =========================================================
// Utility: Prints a separator line for cleaner output
// =========================================================
void line() { cout << "-------------------------------" << endl; }

// =========================================================
// showTrains()
// Displays all currently registered trains with their
// route, departure time, status, and seat availability.
// =========================================================
void showTrains() {
    if (trainCount == 0) {
        cout << "No trains available." << endl;
        return;
    }
    cout << "\n--- Trains ---" << endl;
    for (int i = 0; i < trainCount; i++) {
        line();
        // Show train number (1-indexed for user), name, and route
        cout << "No: " << i+1 << " | " << trainName[i] << " | " << trainRoute[i] << endl;
        cout << "Departs: " << trainDepart[i] << " | Status: " << trainStatus[i] << endl;
        // Available seats = total capacity minus already booked seats
        cout << "Seats Free: " << trainSeats[i] - trainBooked[i] << " / " << trainSeats[i] << endl;
    }
    line();
}

// =========================================================
// addTrain()
// Lets the admin add a new train to the system.
// New trains are initialised with 0 bookings and "On-Time"
// status by default.
// =========================================================
void addTrain() {
    // Check if we've hit the maximum train limit (10 trains)
    if (trainCount >= 10) {
        cout << "Train limit reached." << endl;
        return;
    }

    int i = trainCount; // Next available slot in the arrays

    cout << "Train Name: ";   cin.ignore(); getline(cin, trainName[i]);
    cout << "Route: ";        getline(cin, trainRoute[i]);
    cout << "Departure: ";    getline(cin, trainDepart[i]);
    cout << "Total Seats: ";  cin >> trainSeats[i];

    // Initialise booking count and default status for the new train
    trainBooked[i] = 0;
    trainStatus[i] = "On-Time";
    trainCount++;

    cout << "Train added as No." << trainCount << endl;
}

// =========================================================
// updateStatus()
// Allows admin to change the operational status of a train
// to On-Time, Delayed, or Cancelled.
// =========================================================
void updateStatus() {
    showTrains(); // Show trains so the admin can pick one

    cout << "Train number: ";
    int n; cin >> n; cin.ignore();
    n--; // Convert from 1-indexed (user input) to 0-indexed (array)

    // Validate the entered train number
    if (n < 0 || n >= trainCount) {
        cout << "Invalid." << endl;
        return;
    }

    cout << "1.On-Time  2.Delayed  3.Cancelled : ";
    int c; cin >> c;

    // Update the status string based on the admin's choice
    if      (c == 1) trainStatus[n] = "On-Time";
    else if (c == 2) trainStatus[n] = "Delayed";
    else if (c == 3) trainStatus[n] = "Cancelled";

    cout << "Updated to: " << trainStatus[n] << endl;
}

// =========================================================
// bookTicket()
// Books a ticket for a passenger on a selected train.
// Checks are done to prevent booking on cancelled trains
// or fully occupied trains.
// =========================================================
void bookTicket() {
    // Check if the ticket storage is full
    if (ticketCount >= 50) {
        cout << "Ticket limit reached." << endl;
        return;
    }

    showTrains(); // Display available trains for selection

    cout << "Train number: ";
    int n; cin >> n; cin.ignore();
    n--; // Convert to 0-indexed

    // Validate train selection
    if (n < 0 || n >= trainCount) {
        cout << "Invalid." << endl;
        return;
    }
    // Block booking if the train is cancelled
    if (trainStatus[n] == "Cancelled") {
        cout << "Train is cancelled." << endl;
        return;
    }
    // Block booking if no seats remain
    if (trainBooked[n] >= trainSeats[n]) {
        cout << "No seats available." << endl;
        return;
    }

    int j = ticketCount; // Index for the new ticket

    ticketTrain[j] = n; // Link ticket to the selected train

    cout << "Passenger Name: "; getline(cin, passengerName[j]);
    cout << "Phone: ";          getline(cin, passengerPhone[j]);

    // Let the passenger choose their travel class
    cout << "1.Standard(Rs.50)  2.Premium(Rs.90): ";
    int c; cin >> c;

    // Assign class label and fare based on selection
    ticketClass[j] = (c == 2) ? "Premium" : "Standard";
    ticketFare[j]  = (c == 2) ? 90.0f : 50.0f;

    ticketCancelled[j] = false; // Ticket is active by default

    // Increment booked seat count for the chosen train and total ticket count
    trainBooked[n]++;
    ticketCount++;

    // Confirmation message with ticket summary
    cout << "\nBooked! Ticket No." << ticketCount << " | " << passengerName[j]
         << " | " << trainName[n] << " | Rs." << ticketFare[j] << endl;
}

// =========================================================
// cancelTicket()
// Cancels an existing ticket and frees up the seat.
// A partial refund (80%) is issued on cancellation.
// =========================================================
void cancelTicket() {
    cout << "Ticket number: ";
    int n; cin >> n; cin.ignore();
    n--; // Convert to 0-indexed

    // Validate ticket number
    if (n < 0 || n >= ticketCount) {
        cout << "Invalid." << endl;
        return;
    }
    // Prevent double-cancellation
    if (ticketCancelled[n]) {
        cout << "Already cancelled." << endl;
        return;
    }

    // Ask for confirmation before proceeding
    cout << "Cancel ticket of " << passengerName[n] << "? (1=Yes 0=No): ";
    int c; cin >> c;

    if (c == 1) {
        ticketCancelled[n] = true;           // Mark ticket as cancelled
        trainBooked[ticketTrain[n]]--;        // Free up the seat on the train

        // Refund is 80% of the original fare (20% cancellation charge)
        cout << "Cancelled. Refund: Rs." << ticketFare[n] * 0.8f << endl;
    }
}

// =========================================================
// viewTicket()
// Displays full details of a specific ticket by its number,
// including status (active or cancelled).
// =========================================================
void viewTicket() {
    cout << "Ticket number: ";
    int n; cin >> n; cin.ignore();
    n--; // Convert to 0-indexed

    // Validate ticket number
    if (n < 0 || n >= ticketCount) {
        cout << "Invalid." << endl;
        return;
    }

    line();
    // Show cancelled tag if applicable
    cout << "Ticket No  : " << n+1 << (ticketCancelled[n] ? " [CANCELLED]" : "") << endl;
    cout << "Passenger  : " << passengerName[n] << " | Phone: " << passengerPhone[n] << endl;
    cout << "Train      : " << trainName[ticketTrain[n]] << endl;
    cout << "Class      : " << ticketClass[n] << " | Fare: Rs." << ticketFare[n] << endl;
    line();
}

// =========================================================
// showReports()
// Generates a summary report showing:
//   - Total trains, tickets, active vs cancelled
//   - Total revenue collected (from non-cancelled tickets)
//   - Per-train seat occupancy percentage
// =========================================================
void showReports() {
    int active = 0, cancelled = 0;
    float revenue = 0;

    // Loop through all tickets to calculate stats
    for (int i = 0; i < ticketCount; i++) {
        if (!ticketCancelled[i]) {
            active++;
            revenue += ticketFare[i]; // Only count revenue from active tickets
        } else {
            cancelled++;
        }
    }

    cout << "\n--- Summary ---" << endl;
    cout << "Trains: " << trainCount << " | Tickets: " << ticketCount << endl;
    cout << "Active: " << active << " | Cancelled: " << cancelled << endl;
    cout << "Total Revenue: Rs." << revenue << endl;

    // Per-train occupancy breakdown
    cout << "\n--- Occupancy ---" << endl;
    for (int i = 0; i < trainCount; i++) {
        // Calculate percentage; avoid division by zero for trains with 0 seats
        float pct = trainSeats[i] > 0
                    ? (float)trainBooked[i] / trainSeats[i] * 100
                    : 0;
        cout << trainName[i] << ": " << trainBooked[i] << "/" << trainSeats[i]
             << " booked (" << pct << "%)" << endl;
    }
}

// =========================================================
// loadSample()
// Pre-loads 3 sample trains to make testing easier
// without having to manually enter data each time.
// =========================================================
void loadSample() {
    // Train 0: Metro-A1
    trainName[0]   = "Metro-A1";
    trainRoute[0]  = "Central->MG Road->Ecity";
    trainDepart[0] = "06:00AM";
    trainSeats[0]  = 300;
    trainBooked[0] = 0;
    trainStatus[0] = "On-Time";

    // Train 1: Metro-B2
    trainName[1]   = "Metro-B2";
    trainRoute[1]  = "ParkSt->MG Road->Whitefield";
    trainDepart[1] = "07:30AM";
    trainSeats[1]  = 250;
    trainBooked[1] = 0;
    trainStatus[1] = "On-Time";

    // Train 2: Metro-C3
    trainName[2]   = "Metro-C3";
    trainRoute[2]  = "Central->MG Road->Airport";
    trainDepart[2] = "09:00AM";
    trainSeats[2]  = 180;
    trainBooked[2] = 0;
    trainStatus[2] = "On-Time";

    trainCount = 3; // 3 trains pre-loaded
}

// =========================================================
// main()
// Entry point of the program. Displays the main menu in a
// loop until the user chooses to exit (option 0).
// =========================================================
int main() {
    loadSample(); // Load sample train data at startup

    cout << "Welcome to Metro Rail OMS!" << endl;

    int ch;
    do {
        // Main menu with three categories
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1.Train Schedule  2.Ticketing  3.Reports  0.Exit" << endl;
        cout << "Choice: "; cin >> ch;

        if (ch == 1) {
            // --- Train Schedule Sub-menu ---
            int c;
            cout << "1.View  2.Add  3.Update Status  0.Back : "; cin >> c;
            if      (c == 1) showTrains();
            else if (c == 2) addTrain();
            else if (c == 3) updateStatus();
        }
        else if (ch == 2) {
            // --- Ticketing Sub-menu ---
            int c;
            cout << "1.Book  2.Cancel  3.View Ticket  0.Back : "; cin >> c;
            if      (c == 1) bookTicket();
            else if (c == 2) cancelTicket();
            else if (c == 3) viewTicket();
        }
        else if (ch == 3) {
            // --- Reports ---
            showReports();
        }
        else if (ch == 0) {
            cout << "Goodbye!" << endl;
        }

    } while (ch != 0); // Keep running until user exits

    return 0;
}