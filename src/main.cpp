#include <iostream>
#include "DataLoader.h"

int main() {
    auto stories = loadStories("data/stories_random_100000.csv", 100000);
    std::cout << "Loaded " << stories.size() << " stories\n";
    if (!stories.empty())
        std::cout << "First story ID: " << stories[0].storyId
                  << ", user: " << stories[0].userId << "\n";
    return 0;
}