#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    // Expecting 4 density arguments: N, S, E, W
    if (argc != 5) {
        cerr << "Usage: ./optimizer <N> <S> <E> <W>" << endl;
        return 1;
    }

    int density[4];
    for (int i = 0; i < 4; ++i) {
        density[i] = stoi(argv[i+1]);
    }

    int total_budget = 80;    // Total green time available per cycle
    int min_time = 10;        // Minimum green time for safety
    int max_time = 40;        // Maximum green time to prevent starvation
    double service_rate = 0.5; // Vehicles cleared per second of green time

    // DP Table: dp[i][t] = min congestion for first 'i' lanes using exactly 't' seconds
    // choice[i][t] = green time allocated to lane 'i' for this state to trace back
    vector<vector<double>> dp(5, vector<double>(total_budget + 1, 1e9));
    vector<vector<int>> choice(5, vector<int>(total_budget + 1, 0));

    dp[0][0] = 0; // Base case

    for (int i = 1; i <= 4; ++i) {
        for (int t = 0; t <= total_budget; ++t) {
            for (int alloc = min_time; alloc <= max_time; ++alloc) {
                if (t >= alloc) {
                    // cost = max(0, density - (service_rate * allocated_time))
                    double cost = max(0.0, density[i-1] - service_rate * alloc);
                    
                    if (dp[i-1][t - alloc] + cost < dp[i][t]) {
                        dp[i][t] = dp[i-1][t - alloc] + cost;
                        choice[i][t] = alloc;
                    }
                }
            }
        }
    }

    // Reconstruct the optimal allocation
    int allocs[4];
    int curr_t = total_budget;
    for (int i = 4; i >= 1; --i) {
        allocs[i-1] = choice[i][curr_t];
        curr_t -= allocs[i-1];
    }

    // Output raw JSON to stdout so Flask can parse it
    cout << "{\"N\": " << allocs[0] << ", \"S\": " << allocs[1]
         << ", \"E\": " << allocs[2] << ", \"W\": " << allocs[3] << "}" << endl;

    return 0;
}