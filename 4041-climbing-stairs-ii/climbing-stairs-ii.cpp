class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        for (int i = 0; i < n; i++) {
            // General Case: We have at least 3 previous steps to jump from
            if (i >= 3) {
                costs[i] += min({
                    costs[i - 3] + 9, // Jump 3 steps
                    costs[i - 2] + 4, // Jump 2 steps
                    costs[i - 1] + 1  // Jump 1 step
                });
            } 
            // Base Cases: Handling jumps from the "ground"
            else {
                if (i == 0) {
                    // Only option is 1 step from the ground
                    costs[i] += 1; 
                } 
                else if (i == 1) {
                    // 1 step from idx 0, OR 2 steps from the ground
                    costs[i] += min(costs[i - 1] + 1, 4); 
                } 
                else { // i == 2
                    // 1 step from idx 1, 2 steps from idx 0, OR 3 steps from the ground
                    costs[i] += min({costs[i - 2] + 4, costs[i - 1] + 1, 9}); 
                }
            }
        }
        
        // Return the accumulated minimum cost to reach the final step
        return costs[n - 1];
    }
};