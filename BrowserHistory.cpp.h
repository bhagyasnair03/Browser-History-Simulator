/*
 * BrowserHistory.h
 * -----------------
 * Declares the BrowserHistory class, which is the core engine of the
 * Browser History Simulator project.
 *
 * DATA STRUCTURES USED:
 *   1. std::stack<string>   -> backStack     (pages you can go BACK to)
 *   2. std::stack<string>   -> forwardStack  (pages you can go FORWARD to)
 *   3. std::vector<HistoryEntry> -> fullHistory (chronological log of every visit)
 *   4. std::unordered_set<string> -> visitedSet (O(1) average lookup for search)
 *
 * Why a struct for history entries?
 *   Each entry stores both the URL and the timestamp it was visited,
 *   which supports the "Display Complete Browsing History" and
 *   "Export History" features.
 */

#ifndef BROWSER_HISTORY_H
#define BROWSER_HISTORY_H

#include <string>
#include <stack>
#include <vector>
#include <unordered_set>
#include <unordered_map>

// Represents a single entry in the full chronological history log.
struct HistoryEntry {
    std::string url;
    std::string timestamp;

    HistoryEntry(const std::string& u, const std::string& t)
        : url(u), timestamp(t) {}
};

class BrowserHistory {
private:
    // --- Core stacks (mandatory DSA requirement) ---
    std::stack<std::string> backStack;
    std::stack<std::string> forwardStack;

    // --- Current page being viewed ---
    std::string currentPage;
    bool hasCurrentPage;   // false only before the very first visit

    // --- Auxiliary structures ---
    std::vector<HistoryEntry> fullHistory;        // chronological record of ALL visits
    std::unordered_set<std::string> visitedSet;   // fast existence check for search()
    std::unordered_map<std::string, int> visitCount; // for statistics (bonus feature)

    // Homepage support (bonus feature)
    std::string homepage;
    bool homepageSet;

    // Favourites list (bonus feature)
    std::vector<std::string> favourites;

    // --- Helper functions ---
    static std::string getCurrentTimestamp();      // returns "YYYY-MM-DD HH:MM:SS"
    void recordVisit(const std::string& url);      // logs into fullHistory + visitedSet
    static std::string trim(const std::string& s);  // strips leading/trailing spaces
    void printSeparator(char ch = '-', int len = 50) const;

public:
    // Constructor
    BrowserHistory();

    // ---- Mandatory menu operations ----
    void visitWebsite(const std::string& url);
    void goBack();
    void goForward();
    void showCurrentPage() const;
    void showBackHistory() const;
    void showForwardHistory() const;
    void clearHistory();
    void searchWebsite(const std::string& url) const;
    void displayFullHistory() const;

    // ---- Bonus features ----
    void setHomepage(const std::string& url);
    void goHome();
    void addFavourite(const std::string& url);
    void showFavourites() const;
    void showStatistics() const;
    void exportHistoryToFile(const std::string& filename) const;
    void importHistoryFromFile(const std::string& filename);

    // Utility used by main.cpp for input validation
    static bool isValidUrl(const std::string& url);
};

#endif // BROWSER_HISTORY_H
