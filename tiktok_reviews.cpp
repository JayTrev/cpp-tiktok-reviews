#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct Review {
	std::string title;
	int rating;
	std::string name;
};

int main() {
	std::ifstream in("tiktok_reviews.txt");
	if (!in) {
		std::cerr << "Failed to open tiktok_reviews.txt\n";
		return 1;
	}

	std::vector<Review> reviews;
	std::string line;
	while (std::getline(in, line)) {
		if (line.empty()) continue;
		std::istringstream iss(line);
		Review r;
		if (!(iss >> r.title >> r.rating >> r.name)) {
			continue;
		}
		for (char &c : r.title) if (c == '_') c = ' ';
		reviews.push_back(r);
	}

	std::cout << "Loaded " << reviews.size() << " reviews:\n";
	for (const auto &r : reviews) {
		std::cout << "- " << r.title << " (" << r.rating << ") by " << r.name << "\n";
	}

	return 0;
}

