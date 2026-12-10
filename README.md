# Food Waste Reduction and Donation Management System
A console program where donors add surplus food, organizations register what they need, and the program matches them. The most urgent recipient is served first, and the soonest-expiring food is used first.
## Team Members
| Name | Registration No. | GitHub Username |
|------|------------------|-----------------|
| Jannat Zaheer Warraich | 09-131262-034 | jannat-z |
| Mahnoor masood | 09-131262-040| mahnoormasood9090-hub |
| Hassan Mughal | 09-131262-060| hassanmughal78 |
## How to Compile
```
g++ -std=c++11 main.cpp -o donation_system
```
## How to Run
Linux or macOS: `./donation_system`
Windows: `donation_system.exe`
## C++ Concepts Used
- **Variables and data types:** int, string, bool
- **Conditionals:** `if`/`else` for status checks, matching rules, input validation
- **Loops:** `for` and `while` loops, including the main menu loop
- **Functions:** each task has its own function
- **Arrays:** donations, recipients, matches, categories
- **Structures:** `Donation`, `Recipient`, `Match`
- **Strings:** searching, lower-casing, and comparing text
- **Switch:** menu handling
- **Sorting:** bubble sort by expiry time
- **File handling:** save/load `data.txt` and write `report.txt`