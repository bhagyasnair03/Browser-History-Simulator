/*
 * main.cpp
 * --------
 * Entry point for the Browser History Simulator.
 * Presents a menu-driven console UI and delegates all logic to the
 * BrowserHistory class (see BrowserHistory.h / BrowserHistory.cpp).
 */

#include <iostream>
#include <limits>
#include "BrowserHistory.h"

using namespace std;

// Prints the main menu banner.
void printMenu() {
    cout << "\n";
    cout << "======================================\n";
    cout << "      Browser History Simulator\n";
    cout << "======================================\n";
    cout << " 1. Visit Website\n";
    cout << " 2. Back\n";
    cout << " 3. Forward\n";
    cout << " 4. Current Page\n";
    cout << " 5. Back History\n";
    cout << " 6. Forward History\n";
    cout << " 7. Search Website\n";
    cout << " 8. Display Full History\n";
    cout << " 9. Clear History\n";
    cout << "10. Show Statistics          (bonus)\n";
    cout << "11. Set / Go to Homepage     (bonus)\n";
    cout << "12. Add / Show Favourites    (bonus)\n";
    cout << "13. Export History to File   (bonus)\n";
    cout << "14. Import History from File (bonus)\n";
    cout << "15. Exit\n";
    cout << "--------------------------------------\n";
    cout << "Enter your choice: ";
}

// Reads an integer safely; returns -1 on invalid (non-numeric) input,
// which main() treats as an "invalid choice" instead of crashing.
int readMenuChoice() {
    int choice;
    if (!(cin >> choice)) {
        cin.clear(); // reset error flags
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard trailing newline
    return choice;
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    getline(cin, line);
    return line;
}

int main() {
    BrowserHistory browser;
    bool running = true;

    cout << "Welcome to the Browser History Simulator!\n";
    cout << "This program demonstrates Stacks (Back/Forward) and\n";
    cout << "Vectors/Hash Sets (Full History / Search) in action.\n";

    while (running) {
        printMenu();
        int choice = readMenuChoice();

        switch (choice) {
            case 1: {
                string url = readLine("Enter website URL to visit: ");
                browser.visitWebsite(url);
                break;
            }
            case 2:
                browser.goBack();
                break;
            case 3:
                browser.goForward();
                break;
            case 4:
                browser.showCurrentPage();
                break;
            case 5:
                browser.showBackHistory();
                break;
            case 6:
                browser.showForwardHistory();
                break;
            case 7: {
                string url = readLine("Enter website to search: ");
                browser.searchWebsite(url);
                break;
            }
            case 8:
                browser.displayFullHistory();
                break;
            case 9: {
                string confirm = readLine("Are you sure you want to clear Back/Forward history? (y/n): ");
                if (!confirm.empty() && (confirm[0] == 'y' || confirm[0] == 'Y')) {
                    browser.clearHistory();
                } else {
                    cout << "Clear history cancelled.\n";
                }
                break;
            }
            case 10:
                browser.showStatistics();
                break;
            case 11: {
                string sub = readLine("Type 'set' to set homepage or 'go' to visit it: ");
                if (sub == "set") {
                    string url = readLine("Enter homepage URL: ");
                    browser.setHomepage(url);
                } else if (sub == "go") {
                    browser.goHome();
                } else {
                    cout << "Invalid option.\n";
                }
                break;
            }
            case 12: {
                string sub = readLine("Type 'add' to add a favourite or 'show' to list favourites: ");
                if (sub == "add") {
                    string url = readLine("Enter URL to add to favourites: ");
                    browser.addFavourite(url);
                } else if (sub == "show") {
                    browser.showFavourites();
                } else {
                    cout << "Invalid option.\n";
                }
                break;
            }
            case 13: {
                string filename = readLine("Enter filename to export to (e.g. history.txt): ");
                if (filename.empty()) filename = "history.txt";
                browser.exportHistoryToFile(filename);
                break;
            }
            case 14: {
                string filename = readLine("Enter filename to import from (e.g. history.txt): ");
                if (filename.empty()) filename = "history.txt";
                browser.importHistoryFromFile(filename);
                break;
            }
            case 15:
                cout << "Thank you for using Browser History Simulator. Goodbye!\n";
                running = false;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 15.\n";
        }
    }

    return 0;
}
