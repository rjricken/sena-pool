#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

struct AnalysisResult {
   int uniqueCount;
   double diversityPenalty;
   double overlapFactor;

   // maps frequency to list of numbers
   std::map<int, std::vector<int>, std::greater<int>> groupedFrequencies;
};

AnalysisResult analyzePool(const std::vector<std::vector<int>> &games) {
   if (games.empty()) {
      return {0, 0.0, 0.0, {}};
   }

   std::set<int> uniquePool;
   std::map<int, int> counts;

   // Count occurrences
   for (const auto &game : games) {
      for (int num : game) {
         uniquePool.insert(num);
         counts[num]++;
      }
   }

   // Group numbers by frequency (only for counts > 1)
   std::map<int, std::vector<int>, std::greater<int>> grouped;
   for (auto const &[num, count] : counts) {
      if (count > 1) {
         grouped[count].push_back(num);
      }
   }
   // Sort the numbers within each frequency group for readability
   for (auto &[count, nums] : grouped) {
      std::sort(nums.begin(), nums.end());
   }

   int totalUnique = uniquePool.size();
   double diversity = (totalUnique <= 15) ? 0.0 : (double)(totalUnique - 15) / (60 - 15);

   double totalOverlap = 0;
   int pairCount = 0;

   // Pairwise overlap logic
   for (size_t i = 0; i < games.size(); ++i) {
      for (size_t j = i + 1; j < games.size(); ++j) {
         std::vector<int> intersection;

         std::set_intersection(games[i].begin(), games[i].end(), games[j].begin(), games[j].end(),
                               std::back_inserter(intersection));

         double avgSize = (games[i].size() + games[j].size()) / 2.0;

         totalOverlap += (intersection.size() / avgSize);
         pairCount++;
      }
   }

   return {totalUnique, diversity, (pairCount > 0 ? totalOverlap / pairCount : 0.0), grouped};
}

int main(int argc, char *argv[]) {
   if (argc < 2) {
      std::cerr << "Usage: " << argv[0] << " <filename.txt>" << std::endl;
      return 1;
   }

   std::ifstream inputFile(argv[1]);
   if (!inputFile)
      return 1;

   std::vector<std::vector<int>> allGames;
   std::string line;
   while (std::getline(inputFile, line)) {
      std::stringstream ss(line);
      std::vector<int> game;
      int num;

      while (ss >> num) {
         game.push_back(num);
      }

      if (!game.empty()) {
         std::sort(game.begin(), game.end());
         allGames.push_back(game);
      }
   }

   const AnalysisResult res = analyzePool(allGames);
   const auto &[uniqueCount, diversityPenalty, overlapFactor, groupedFrequencies] = res;

   std::cout << "\n========================================" << std::endl;
   std::cout << "        LOTTERY ANALYSIS REPORT" << std::endl;
   std::cout << "========================================" << std::endl;
   std::cout << "Unique Numbers: " << uniqueCount << " / 60" << std::endl;
   std::cout << "Div. Penalty:   " << std::fixed << std::setprecision(3) << diversityPenalty
             << std::endl;
   std::cout << "Overlap Factor: " << (overlapFactor * 100) << "%" << std::endl;
   std::cout << "----------------------------------------\n" << std::endl;

   if (groupedFrequencies.empty()) {
      std::cout << "No numbers are repeated across games." << std::endl;
   }
   else {
      std::cout << std::setfill('0');

      for (auto const &[count, nums] : groupedFrequencies) {
         std::cout << std::setw(2) << count << " times:   ";
         for (size_t i = 0; i < nums.size(); ++i) {
            std::cout << std::setw(2) << nums[i] << (i == nums.size() - 1 ? "" : " ");
         }
         std::cout << std::endl;
      }
   }
   std::cout << "========================================" << std::endl;

   return 0;
}