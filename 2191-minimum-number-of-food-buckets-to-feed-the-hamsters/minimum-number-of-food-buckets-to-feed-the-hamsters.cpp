class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // 1. Try placing a bucket to the right (greedily helps i + 2)
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    buckets++;
                    i += 2; // Skip i + 1 (bucket) and i + 2 (already fed if 'H')
                } 
                // 2. Otherwise, try placing a bucket to the left
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    buckets++;
                } 
                // 3. Trapped hamster with no adjacent empty space
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};