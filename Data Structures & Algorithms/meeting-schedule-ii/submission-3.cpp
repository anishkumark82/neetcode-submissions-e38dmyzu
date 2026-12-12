/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

struct sortIntervals{
    bool operator()(const Interval &i1, const Interval &i2) const
    {
        if(i1.start == i2.start) return i1.end < i2.end;
        return i1.start < i2.start;
    }
};
class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        // Create a min heap of meeting end times and maintain it as we go to determine max number of rooms
        int rooms = 0;
        sort(intervals.begin(), intervals.end(), sortIntervals());
        priority_queue<int, vector<int>, greater<int>> minHeap;
        for(auto &i : intervals)
        {
            while(!minHeap.empty() && i.start >= minHeap.top())
                minHeap.pop();

            minHeap.push(i.end);
            rooms = max(rooms, static_cast<int>(minHeap.size()));
        }
        return rooms;
    }
};
