// ============================================================
// Food Waste Reduction and Donation Management System
// SIMPLE VERSION (console, one file)
//
// Donors add surplus food, organizations add what they need,
// and the program matches them (most urgent recipient first,
// soonest-expiring food first).
//
// Concepts used: variables, if/else, loops, functions,
// arrays, structs, strings, switch, file read/write.
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;
const int MAX = 100; // maximum number of records of each type
// ---------------- Data (structs) ----------------
struct Donation {
 int id;
 string donor, food, category;
 int quantity; // kg registered
 int remaining; // kg not yet donated
 int expiryHours; // hours left before the food expires
};
struct Recipient {
 int id;
 string organization, category;
 int required; // kg needed
 int received; // kg already received
 int urgency; // 1 = Low, 2 = Medium, 3 = High, 4 = Critical
};
struct Match {
 int donationId, recipientId, quantity;
};
// ---------------- Global arrays ----------------
Donation donations[MAX]; int donationCount = 0;
Recipient recipients[MAX]; int recipientCount = 0;
Match matches[MAX * 10]; int matchCount = 0;
string categories[8] = {"Vegetables", "Fruits", "Dairy", "Bakery",
 "Proteins", "Cooked Meals", "Packaged", "Beverages"};
string urgencyNames[5] = {"", "LOW", "MEDIUM", "HIGH", "CRITICAL"};
// ---------------- Small helper functions ----------------
// Ask for a whole number between low and high (keeps asking until valid)
int readNumber(string message, int low, int high) {
 int n;
 cout << message;
 cin >> n;
 while (cin.fail() || n < low || n > high) {
 cin.clear(); // clear the error
 cin.ignore(1000, '\n'); // throw away the bad input
 cout << "Please enter a number from " << low << " to " << high << ": ";
 cin >> n;
 }
 cin.ignore(1000, '\n');
 return n;
}
// Ask for text (can contain spaces); must not be empty
string readText(string message) {
 string s;
 cout << message;
 getline(cin, s);
 while (s == "") {
 cout << "Cannot be empty. Try again: ";
 getline(cin, s);
 }
 return s;
}
// Show the category list and let the user pick one
string chooseCategory() {
 for (int i = 0; i < 8; i++)
 cout << " " << i + 1 << ". " << categories[i] << endl;
 int choice = readNumber("Choose category (1-8): ", 1, 8);
 return categories[choice - 1];
}
// Turn a text into lower case (used for searching)
string toLower(string s) {
 for (int i = 0; i < (int)s.size(); i++)
 s[i] = tolower(s[i]);
 return s;
}
// Work out the status of a donation
string donationStatus(Donation d) {
 if (d.remaining == 0) return "DONATED";
 if (d.expiryHours <= 0) return "EXPIRED";
 if (d.remaining < d.quantity) return "PARTIAL";
 return "AVAILABLE";
}
string recipientStatus(Recipient r) {
 if (r.received >= r.required) return "FULFILLED";
 return "ACTIVE";
}
// ---------------- Adding records ----------------
void addDonation(string donor, string food, string category, int qty, int hours) {
 if (donationCount >= MAX) {
 cout << "Donation list is full!" << endl;
 return;
 }
 Donation d;
 d.id = donationCount + 1;
 d.donor = donor;
 d.food = food;
 d.category = category;
 d.quantity = qty;
 d.remaining = qty;
 d.expiryHours = hours;
 donations[donationCount] = d;
 donationCount++;
}
void addRecipient(string org, string category, int required, int urgency) {
 if (recipientCount >= MAX) {
 cout << "Recipient list is full!" << endl;
 return;
 }
 Recipient r;
 r.id = recipientCount + 1;
 r.organization = org;
 r.category = category;
 r.required = required;
 r.received = 0;
 r.urgency = urgency;
 recipients[recipientCount] = r;
 recipientCount++;
}
void addDonationFromUser() {
 cout << "\n--- Add Donation ---" << endl;
 string donor = readText("Donor name: ");
 string food = readText("Food name: ");
 string category = chooseCategory();
 int qty = readNumber("Quantity (kg): ", 1, 100000);
 int hours = readNumber("Expires in (hours): ", 1, 10000);
 addDonation(donor, food, category, qty, hours);
 cout << "Donation added." << endl;
}
void addRecipientFromUser() {
 cout << "\n--- Register Recipient ---" << endl;
 string org = readText("Organization name: ");
 string category = chooseCategory();
 int required = readNumber("Required quantity (kg): ", 1, 100000);
 int urgency = readNumber("Urgency (1=Low 2=Medium 3=High 4=Critical): ", 1, 4);
 addRecipient(org, category, required, urgency);
 cout << "Recipient registered." << endl;
}
void loadSampleData() {
 addDonation("Fresh Mart", "Fresh Tomatoes", "Vegetables", 50, 24);
 addDonation("Golden Bakery", "Fresh Bread", "Bakery", 20, 6);
 addDonation("Hotel Serena", "Rice and Curry", "Cooked Meals", 60, 3);
 addDonation("Dairy Farm", "Milk", "Dairy", 30, 12);
 addRecipient("City Food Bank", "Vegetables", 40, 3);
 addRecipient("Soup Kitchen", "Cooked Meals", 45, 4);
 addRecipient("Community Pantry", "Dairy", 80, 2);
 addRecipient("Shelter Home", "Bakery", 15, 1);
 cout << "Sample data loaded." << endl;
}
// ---------------- Showing records ---------------
void showDonation(Donation d) {
    cout << d.id << ") " << d.food << " [" << d.category << "] by " << d.donor
         << " | " << d.remaining << "/" << d.quantity << " kg left"
         << " | expires in " << d.expiryHours << "h"
         << " | " << donationStatus(d) << endl;
}
void showDonations() {
    cout << "\n--- Donations ---" << endl;
    if (donationCount == 0) cout << "(none)" << endl;
      for (int i = 0; i < donationCount; i++)
        showDonation(donations[i]);
}
void showRecipients() {
    cout << "\n--- Recipients ---" << endl;
    if (recipientCount == 0) cout << "(none)" << endl;
    for (int i = 0; i < recipientCount; i++) {
        Recipient r = recipients[i];
        cout << r.id << ") " << r.organization << " needs " << r.category
             << " | got " << r.received << "/" << r.required << " kg"
             << " | " << urgencyNames[r.urgency]
             << " | " << recipientStatus(r) << endl;
    }
}
// Find the position of a donation / recipient in its array using its id
// (needed because sorting changes the order of the donations)
int findDonation(int id) {
    for (int i = 0; i < donationCount; i++)
        if (donations[i].id == id) return i;
    return -1;
}
int findRecipient(int id) {
    for (int i = 0; i < recipientCount; i++)
        if (recipients[i].id == id) return i;
    return -1;
}
void showMatches() {
    cout << "\n--- Successful Donations ---" << endl;
    if (matchCount == 0) cout << "(none)" << endl;
    for (int i = 0; i < matchCount; i++) {
        Match m = matches[i];
        cout << m.quantity << " kg of " << donations[findDonation(m.donationId)].food
             << " -> " << recipients[findRecipient(m.recipientId)].organization << endl;
    }
}
// ---------------- Sorting (bubble sort) ---------------
// Soonest-expiring food goes first
void sortByExpiry() {
    for (int i = 0; i < donationCount - 1; i++) {
        for (int j = 0; j < donationCount - 1 - i; j++) {
            if (donations[j].expiryHours > donations[j + 1].expiryHours) {
                Donation temp = donations[j];
                donations[j] = donations[j + 1];
                donations[j + 1] = temp;
            }
        }
    }
}
// ---------------- Search ---------------
void searchDonations() {
    string word = toLower(readText("Search word (food, donor or category): "));
    int found = 0;
    for (int i = 0; i < donationCount; i++) {
        Donation d = donations[i];
        if (toLower(d.food).find(word) != string::npos ||
            toLower(d.donor).find(word) != string::npos ||
            toLower(d.category).find(word) != string::npos) {
            showDonation(d);
            found++;
        }
    }
    if (found == 0) cout << "Nothing found." << endl;
}
// ---------------- Matching ----------------
void matchDonations() {
    // For every recipient (most urgent first) we repeatedly pick the
    // available food with the smallest expiry time.
    int newMatches = 0;
    for (int urgency = 4; urgency >= 1; urgency--) {          // most urgent first
        for (int r = 0; r < recipientCount; r++) {
            if (recipients[r].urgency != urgency) continue;
            while (recipients[r].received < recipients[r].required) {
                // find the soonest-expiring food of the same category
                int best = -1;
                for (int d = 0; d < donationCount; d++) {
                    if (donations[d].category == recipients[r].category &&
                        donations[d].remaining > 0 &&
                        donations[d].expiryHours > 0) {
                        if (best == -1 || donations[d].expiryHours < donations[best].expiryHours)
                            best = d;
                    }
                }
                if (best == -1) break;                         // no suitable food left
                // give as much as possible
                int need = recipients[r].required - recipients[r].received;
                int give = donations[best].remaining;
                if (need < give) give = need;
                donations[best].remaining -= give;
                recipients[r].received += give;
                matches[matchCount].donationId = donations[best].id;
                matches[matchCount].recipientId = recipients[r].id;
                matches[matchCount].quantity = give;
                matchCount++;
                newMatches++;
                cout << "  -> " << give << " kg of " << donations[best].food
                     << " to " << recipients[r].organization << endl;
            }
        }
    }
    if (newMatches == 0) cout << "No new matches found." << endl;
}

// ---------------- Time passing ----------------
void passTime() {
    int hours = readNumber("How many hours pass? ", 1, 1000);
    int expired = 0;
    for (int i = 0; i < donationCount; i++) {
        if (donations[i].remaining > 0 && donations[i].expiryHours > 0) {
            donations[i].expiryHours -= hours;
            if (donations[i].expiryHours <= 0) {
                donations[i].expiryHours = 0;
                expired++;
            }
        }
    }
    cout << expired << " item(s) expired." << endl;
}

// ---------------- Report ----------------
void showReport() {
    int registered = 0, donated = 0, available = 0, wasted = 0, fulfilled = 0;
    for (int i = 0; i < donationCount; i++) {
        registered += donations[i].quantity;
        donated += donations[i].quantity - donations[i].remaining;
        if (donations[i].expiryHours > 0) available += donations[i].remaining;
        else wasted += donations[i].remaining;
    }
    for (int i = 0; i < recipientCount; i++)
        if (recipients[i].received >= recipients[i].required) fulfilled++;

    // print on screen and save in report.txt at the same time
    ofstream file("report.txt");
    for (int k = 0; k < 2; k++) {
        ostream& out = (k == 0) ? cout : file;
        out << "\n========== DONATION REPORT ==========" << endl;
        out << "Donations registered  : " << donationCount << endl;
        out << "Total food registered : " << registered << " kg" << endl;
        out << "Successful donations  : " << matchCount << endl;
        out << "Total food donated    : " << donated << " kg" << endl;
        out << "Still available       : " << available << " kg" << endl;
        out << "Wasted (expired)      : " << wasted << " kg" << endl;
        out << "Recipients registered : " << recipientCount << endl;
        out << "Recipients fulfilled  : " << fulfilled << endl;
        out << "=====================================" << endl;
    }
    file.close();
    cout << "(Report also saved in report.txt)" << endl;
}
// ---------------- Saving and loading (text files) ---------------
// Every value is written on its own line, so loading is just reading line by line.
void saveData() {
    ofstream f("data.txt");
    f << donationCount << endl;
    for (int i = 0; i < donationCount; i++) {
        f << donations[i].id << endl << donations[i].donor << endl
          << donations[i].food << endl << donations[i].category << endl
          << donations[i].quantity << endl << donations[i].remaining << endl
          << donations[i].expiryHours << endl;
    }
 f << recipientCount << endl;
    for (int i = 0; i < recipientCount; i++) {
        f << recipients[i].id << endl << recipients[i].organization << endl
          << recipients[i].category << endl << recipients[i].required << endl
          << recipients[i].received << endl << recipients[i].urgency << endl;
    }
    f << matchCount << endl;
    for (int i = 0; i < matchCount; i++) {
        f << matches[i].donationId << endl << matches[i].recipientId << endl
          << matches[i].quantity << endl;
    }
    f.close();
}
int readInt(ifstream& f) {      // read one line and turn it into a number
    string line;
    getline(f, line);
    return atoi(line.c_str());
}
void loadData() {
    ifstream f("data.txt");
    if (!f) return;             // first run: no file yet
    donationCount = readInt(f);
    for (int i = 0; i < donationCount; i++) {
        donations[i].id = readInt(f);
        getline(f, donations[i].donor);
        getline(f, donations[i].food);
        getline(f, donations[i].category);
        donations[i].quantity = readInt(f);
        donations[i].remaining = readInt(f);
        donations[i].expiryHours = readInt(f);
    }
    recipientCount = readInt(f);
    for (int i = 0; i < recipientCount; i++) {
        recipients[i].id = readInt(f);
        getline(f, recipients[i].organization);
        getline(f, recipients[i].category);
        recipients[i].required = readInt(f);
        recipients[i].received = readInt(f);
        recipients[i].urgency = readInt(f);
    }
    matchCount = readInt(f);
    for (int i = 0; i < matchCount; i++) {
        matches[i].donationId = readInt(f);
        matches[i].recipientId = readInt(f);
        matches[i].quantity = readInt(f);
    }
    f.close();
    cout << "Loaded " << donationCount << " donation(s) and "
         << recipientCount << " recipient(s) from data.txt" << endl;
}
// ---------------- Main program ----------------
int main() {
 cout << "=== Food Waste Reduction and Donation Management System ===" << endl;
 loadData();
 int choice = -1;
 while (choice != 0) {
 cout << "\n----------- MENU -----------" << endl;
 cout << " 1. Add donation" << endl;
 cout << " 2. Register recipient" << endl;
 cout << " 3. Show donations" << endl;
 cout << " 4. Show recipients" << endl;
 cout << " 5. Sort donations by expiry" << endl;
 cout << " 6. Match donations" << endl;
 cout << " 7. Show successful donations" << endl;
 cout << " 8. Pass time (food expires)" << endl;
 cout << " 9. Search donations" << endl;
 cout << "10. Generate report" << endl;
 cout << "11. Load sample data" << endl;
 cout << " 0. Save and exit" << endl;
 choice = readNumber("Your choice: ", 0, 11);
 switch (choice) {
 case 1: addDonationFromUser(); break;
 case 2: addRecipientFromUser(); break;
 case 3: showDonations(); break;
 case 4: showRecipients(); break;
 case 5: sortByExpiry(); showDonations(); break;
 case 6: cout << "\n--- Matching ---" << endl; matchDonations(); break;
 case 7: showMatches(); break;
 case 8: passTime(); break;
 case 9: searchDonations(); break;
 case 10: showReport(); break;
 case 11: loadSampleData(); break;
 }
 }
 saveData();
 cout << "Data saved. Goodbye!" << endl;
 return 0;
}

