class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int sum=0,least = gas.size();
        for(int i=0;i<gas.size();i++)
        {
            sum=sum+gas[i];
            if(sum>=cost[i])
            {
                sum=sum-cost[i];
                if(least>i) least=i;
            }
            else
            {
                sum=0;
                least=gas.size();
            }
        }
        if(least==gas.size()) return -1;
        for(int i=0;i<=least;i++)
        {
            sum=sum+gas[i];
            if(sum>=cost[i])
            {
                sum=sum-cost[i];
            }
            else return -1;
        }
        return least;
    }
};