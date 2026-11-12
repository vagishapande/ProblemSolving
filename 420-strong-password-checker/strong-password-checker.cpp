class Solution {
public:
    int strongPasswordChecker(string password) {
        int n = password.size();
        bool hasLower = false, hasUpper = false, hasDigit = false;
        
        for (char c : password) {
            if (islower(c)) hasLower = true;
            else if (isupper(c)) hasUpper = true;
            else if (isdigit(c)) hasDigit = true;
        }
        
        int missingTypes = (!hasLower) + (!hasUpper) + (!hasDigit);
        vector<int> runLengths;
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && password[j] == password[i]) j++;
            int len = j - i;
            if (len >= 3) runLengths.push_back(len);
            i = j;
        }
        
        if (n < 6) {
            return max(missingTypes, 6 - n);
        } 
        else if (n <= 20) {
            int replaces = 0;
            for (int len : runLengths) replaces += len / 3;
            return max(missingTypes, replaces);
        } 
        else {
            int deleteCount = n - 20;
            int totalDeleteNeeded = deleteCount;
            sort(runLengths.begin(), runLengths.end(), [](int a, int b) {
                return (a % 3) < (b % 3);
            });
            
            for (int &len : runLengths) {
                if (deleteCount <= 0) break;
                if (len < 3) continue;
                
                int mod = len % 3;
                if (mod == 0) {
                    int reduce = min(deleteCount, 1);
                    len -= reduce;
                    deleteCount -= reduce;
                } else if (mod == 1) {
                    int reduce = min(deleteCount, 2);
                    len -= reduce;
                    deleteCount -= reduce;
                } else { 
                    int reduce = min(deleteCount, 3);
                    len -= reduce;
                    deleteCount -= reduce;
                }
            }
            
            int replaces = 0;
            for (int len : runLengths) {
                if (len >= 3) replaces += len / 3;
            }
            
            if (deleteCount > 0) {
                replaces -= deleteCount / 3;
                deleteCount = 0;
            }
            
            replaces = max(replaces, 0);
            
            return totalDeleteNeeded + max(missingTypes, replaces);
        }
    }
};