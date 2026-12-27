/*
 * Problem: 1357. Apply Discount Every n Orders
 * Difficulty: Medium
 * Primary Topic: Hash Table / Design
 * Approach: Hash map price lookup with order counter and periodic percentage discount
 * Time Complexity: O(1) init per product, O(k) getBill
 * Space Complexity: O(p)
 * Link: https://leetcode.com/problems/apply-discount-every-n-orders/
 */

class Cashier {
public:
    unordered_map<int, int> priceMap;
    int n, discount, count = 0;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;

        for (int i = 0; i < product.size(); i++) {
            bill += priceMap[product[i]] * amount[i];
        }

        count++;

        if (count % n == 0) {
            bill *= (100.0 - discount) / 100.0;
        }

        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
