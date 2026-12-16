class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int arraySize = static_cast<int>(nums.size());
        if (arraySize <= 2) {
            return arraySize;
        }

        int bestLength = 1;
        int prevSegmentLen = 0;
        int segmentStart = 0;

        while (segmentStart < arraySize) {
            int segmentEnd = segmentStart;
            while (segmentEnd + 1 < arraySize && nums[segmentEnd] <= nums[segmentEnd + 1]) {
                ++segmentEnd;
            }

            int currentSegmentLen = segmentEnd - segmentStart + 1;
            bestLength = max(bestLength, min(arraySize, currentSegmentLen + 1));

            if (segmentStart > 0 && prevSegmentLen > 0) {
                bool canReplacePrevEnd = (prevSegmentLen == 1) ||
                                         (segmentStart >= 2 && nums[segmentStart - 2] <= nums[segmentStart]);
                bool canReplaceCurrStart = (currentSegmentLen == 1) ||
                                           (nums[segmentStart - 1] <= nums[segmentStart + 1]);

                if (canReplacePrevEnd || canReplaceCurrStart) {
                    bestLength = max(bestLength, prevSegmentLen + currentSegmentLen);
                }
            }

            prevSegmentLen = currentSegmentLen;
            segmentStart = segmentEnd + 1;
        }

        return bestLength;
    }
};