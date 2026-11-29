class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        size_t n = items.size();
        std::vector<long long> gifts(n + 1, 0), factors(n + 1, 0), extras(n + 1, 0);
        std::sort(items.begin(), items.end(), std::greater<std::vector<int>>{});
        int cheapest = 1e9 + 1;
        for (size_t i = 0; i < n; ++i) {
            size_t j = i + 1;
            while (j < n && items[i][0] == items[j][0]) ++j;
            int dup = j - i;
            extras[items[i][0]] = dup;

            if (factors[items[i][0]]) gifts[items[i][0]] += factors[items[i][0]] * dup;
            gifts[items[i][0]] += (long long)dup * (dup - 1);
            int tmp = 1;
            while (tmp * tmp <= items[i][0]) {
                if (items[i][0] % tmp == 0) {
                    factors[tmp] += dup;
                    if (tmp != items[i][0] / tmp) factors[items[i][0] / tmp] += dup;
                }
                ++tmp;
            }
            if (items[i][1] < cheapest) cheapest = items[i][1];
            while (dup - 1) {
                if (items[++i][1] < cheapest) cheapest = items[i][1];
                --dup;
            }
        }
        std::sort(items.begin(), items.end(), [](const std::vector<int>& x, const std::vector<int>& y) {
            return x[1] < y[1];
        });
        int output = 0;
        for (size_t i = 0; i < n && budget; ++i) {
            if (!gifts[items[i][0]]) continue;
            if (items[i][1] <= budget && (cheapest << 1) > items[i][1]) {
                int canTake = (int)std::min((long long)budget / items[i][1], gifts[items[i][0]] / extras[items[i][0]]);
                gifts[items[i][0]] -= canTake;
                --extras[items[i][0]];
                budget -= canTake * items[i][1];
                output += canTake << 1;
            }
        }
        return output + budget / cheapest;
    }
};
// Let's look at the constraints
// We have 1 <= items.length <= 10^5, which is means
// that we have to <= O(NlogN) solution
// If we look at the problem statement carefully, we can observe
// that for "taking maximum number of items" we can just use
// greedy strategy for taking "the cheapest one". So dynamic programming
// is redunand here. Now here comes the case of "gift".
// But we can handle it simply by checking: is 2x > y? Where "x" is the
// cheapest item and "y" is the items with gift. If so, we will take that "y"
// else just take as much "x"es as we can. Also we cannot use simple simulation of process
// 'cause with given 1 <= budget <= 10^9 and 1 <= price <= 10^9 there can be budget=10^9
// and price=1 which is O(10^9) number of operations.
// So just check the cheapest one items with every item that have a gift(at most 10^5 choices)
// then just take all cheapest items
// Another problem "how to find that item have a gift?"
// Since items.length is up to 10^5 we cannot use N^2 algorithm here
// But let's observe that 1 <= items[i] <= 10^5. Then we can decompose each pair into divisors
// for sqrt(10^5) in worst case and by checking all his divisors, simply find a factor of it
// So let's fistly collect all gifts for a O(Nsqrt(N)) time then find a cheapest one and then
// compare with each item with gift and take as much as we can cheapest one
// The overall complexity is O(Nsqrt(N) + Nlog(N))
// The memory complexity is O(N)