# 1357. Apply Discount Every n Orders

## A. Problem Overview

- **Problem:** 1357. Apply Discount Every n Orders
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Hash Table, Design
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/apply-discount-every-n-orders/](https://leetcode.com/problems/apply-discount-every-n-orders/)
- **Solution File:** [1357-apply-discount-every-n-orders.cpp](./1357-apply-discount-every-n-orders.cpp)

## B. Understand the Problem

We need to design a supermarket `Cashier` class:
- At startup, we are given `products` and parallel `prices` arrays, a frequency `n`, and a percentage `discount`.
- Each time `getBill(product, amount)` is called for a customer, we compute their subtotal (`sum of price * amount`).
- Every `n`-th customer (`n`, `2n`, `3n`, ...) gets `discount`% off: `bill * ((100 - discount) / 100)`.
- Return the final `double` bill (accurate within `10^-5`).

## C. Examples

- **Example 1:** `Cashier(3, 50, [1..7], [100,200,300,400,300,200,100])`
  - Customer 1: `getBill([1,2],[1,2])` → `1*100 + 2*200 = 500.0` (no discount)
  - Customer 2: `getBill([3,7],[10,10])` → `10*300 + 10*100 = 4000.0` (no discount)
  - Customer 3: `getBill([1..7],[1..1])` → subtotal `1600`, 50% off → **`800.0`**
  - Customers 4, 5: `4000.0`, `4000.0`
  - Customer 6: `getBill([7,5,3,1,6,4,2],[10,10,10,9,9,9,7])` → subtotal `14700`, 50% off → **`7350.0`**
  - Customer 7: `getBill([2,3,5],[5,3,2])` → **`2500.0`**

Constraints: `1 <= n <= 10^4`, `0 <= discount <= 100`, `1 <= products.length <= 200`, `1 <= products[i] <= 200`, `1 <= prices[i] <= 1000`, `1 <= amount[j] <= 1000`.

## D. Brute Force Approach

Searching `products` linearly for every item inside `getBill` takes `O(k * p)` time per customer (`k` items bought, `p` catalog products). Pre-storing prices in a lookup table avoids repeated linear scans.

## E. Optimized Approach

- Store `productID -> price` in `unordered_map<int, int> priceMap` during the constructor so every price lookup is `O(1)` average time.
- Maintain a customer counter `count` initialized to `0`.
- Inside `getBill`, sum `priceMap[product[i]] * amount[i]`, increment `count`, and multiply by `(100.0 - discount) / 100.0` whenever `count % n == 0`.
- *(Note: since `products[i] <= 200`, a fixed `int price[201]` array gives strict worst-case `O(1)` lookup and lower memory than `unordered_map`.)*

## F. Step-by-Step Dry Run

With `n = 3, discount = 50` and `priceMap = {1:100, 2:200, 3:300, 4:400, 5:300, 6:200, 7:100}`:

| Call | `product` / `amount` | Subtotal | `count` | `count % 3 == 0`? | Returned Bill |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | `[1,2]` / `[1,2]` | `500` | `1` | No | `500.0` |
| 2 | `[3,7]` / `[10,10]` | `4000` | `2` | No | `4000.0` |
| 3 | `[1..7]` / `[1..1]` | `1600` | `3` | **Yes** (`* 0.5`) | `800.0` |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Constructor: store priceMap[products[i]] = prices[i]"] --> B["getBill(product, amount)"]
    B --> C["Sum priceMap[product[i]] * amount[i]"]
    C --> D["count++"]
    D --> E{"count % n == 0?"}
    E -- Yes --> F["bill *= (100.0 - discount) / 100.0"]
    E -- No --> G["Return bill"]
    F --> G
```

## H. C++ Solution

```cpp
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
```

- Using `100.0` (floating point) prevents integer division truncating `(100 - discount) / 100` to `0`.
- `product` and `amount` are passed by value (LeetCode's default generated C++ signature).

## I. Complexity Analysis

- **Time Complexity:** `O(p)` constructor (`p = products.size()`), `O(k)` average per `getBill` call (`k = product.size()`).
- **Space Complexity:** `O(p)` for `priceMap`.

## J. Key Learnings

- **Main Concept:** Design with `O(1)` lookup table + modular state counter.
- **Common Mistake:** Writing `(100 - discount) / 100` using integers (evaluates to `0` whenever `discount > 0`). Always use `100.0`.
- **Reuse:** Periodic events (every `n`-th request/order/retry), rate limiting, and catalog lookup classes.
