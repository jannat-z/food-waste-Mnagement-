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
