
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

// Maximum number of reviews
const int MAX_REVIEWS = 1000;

// Structure to store each review
struct Review {
    string trendName;
    int rating;
    string reviewer;
};

// Function prototypes
int loadReviews(Review reviews[], const string &filename);
void saveReviewToFile(const Review &r, const string &filename);
void viewAllReviews(const Review reviews[], int count);
void searchReview(const Review reviews[], int count);
void addReview(Review reviews[], int &count, const string &filename);
void calculateAverageRatings(const Review reviews[], int count);
string toLowerCase(const string &str);

int main() {
    Review reviews[MAX_REVIEWS];
    int reviewCount = 0;
    string filename = "tiktok_reviews.txt";

    // Load existing reviews from file
    reviewCount = loadReviews(reviews, filename);

    int choice;
    do {
        cout << "\nWelcome to the TikTok Review Database\n";
        cout << "1. View All Reviews\n";
        cout << "2. Search for a Trend/Influencer\n";
        cout << "3. Add a New Review\n";
        cout << "4. View Average Ratings\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear input buffer

        switch (choice) {
            case 1:
                viewAllReviews(reviews, reviewCount);
                break;
            case 2:
                searchReview(reviews, reviewCount);
                break;
            case 3:
                addReview(reviews, reviewCount, filename);
                break;
            case 4:
                calculateAverageRatings(reviews, reviewCount);
                break;
            case 5:
                cout << "Exiting... Have a great day!\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

int loadReviews(Review reviews[], const string &filename) {
    ifstream file(filename);
    int count = 0;

    if (!file) {
        cout << "(No existing reviews found, starting fresh.)\n";
        return 0;
    }

    while (file && count < MAX_REVIEWS) {
        Review r;
        file >> ws; 
        if (file.peek() == EOF) break;
        getline(file, r.trendName, ' '); 

        if (!(file >> r.rating)) break; 
        file >> r.reviewer;

        // Store review
        reviews[count++] = r;
    }

    file.close();
    return count;
}

void saveReviewToFile(const Review &r, const string &filename) {
    ofstream file(filename, ios::app);
    if (!file) {
        cout << "Error opening file for writing!\n";
        return;
    }
    file << r.trendName << " " << r.rating << " " << r.reviewer << "\n";
    file.close();
}

// Display all reviews
void viewAllReviews(const Review reviews[], int count) {
    if (count == 0) {
        cout << "No reviews available.\n";
        return;
    }

    cout << "\nTikTok Trend/Influencer Reviews\n";
    cout << left << setw(25) << "TikTok Trend" 
         << setw(10) << "Rating" 
         << setw(15) << "Reviewer" << "\n";
    cout << string(50, '-') << "\n";

    for (int i = 0; i < count; ++i) {
        cout << left << setw(25) << reviews[i].trendName
             << setw(10) << reviews[i].rating
             << setw(15) << reviews[i].reviewer << "\n";
    }
}

// Case-insensitive search for a trend/influencer
void searchReview(const Review reviews[], int count) {
    if (count == 0) {
        cout << "No reviews available to search.\n";
        return;
    }

    cout << "Enter trend/influencer name: ";
    string searchName;
    getline(cin, searchName);
    string searchLower = toLowerCase(searchName);
    bool found = false;

    for (int i = 0; i < count; ++i) {
        if (toLowerCase(reviews[i].trendName) == searchLower) {
            cout << "Trend: " << reviews[i].trendName 
                 << ", Rating: " << reviews[i].rating 
                 << ", Reviewed by: " << reviews[i].reviewer << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No reviews found for \"" << searchName << "\".\n";
    }
}

// Add a new review
void addReview(Review reviews[], int &count, const string &filename) {
    if (count >= MAX_REVIEWS) {
        cout << "Database full! Cannot add more reviews.\n";
        return;
    }

    Review newReview;
    cout << "Enter trend/influencer name: ";
    getline(cin, newReview.trendName);
    cout << "Enter rating (1-10): ";
    cin >> newReview.rating;
    cin.ignore();
    cout << "Enter reviewer name: ";
    getline(cin, newReview.reviewer);

    reviews[count++] = newReview;
    saveReviewToFile(newReview, filename);

    cout << "Review added successfully!\n";
}

// Compute and display average rating per trend
void calculateAverageRatings(const Review reviews[], int count) {
    if (count == 0) {
        cout << "No reviews available.\n";
        return;
    }

    cout << "\nAverage Ratings by Trend/Influencer:\n";
    cout << left << setw(25) << "Trend/Influencer" << setw(10) << "Avg Rating" << "\n";
    cout << string(40, '-') << "\n";

    bool counted[MAX_REVIEWS] = {false};

    for (int i = 0; i < count; ++i) {
        if (counted[i]) continue;
        string name = reviews[i].trendName;
        int total = reviews[i].rating;
        int num = 1;

        for (int j = i + 1; j < count; ++j) {
            if (toLowerCase(reviews[j].trendName) == toLowerCase(name)) {
                total += reviews[j].rating;
                num++;
                counted[j] = true;
            }
        }

        double avg = static_cast<double>(total) / num;
        cout << left << setw(25) << name << setw(10) << fixed << setprecision(2) << avg << "\n";
    }
}

// Helper ti make lowercase (for case-insensitive comparison)
string toLowerCase(const string &str) {
    string result = str;
    for (char &c : result) {
        c = tolower(c);
    }
    return result;
}