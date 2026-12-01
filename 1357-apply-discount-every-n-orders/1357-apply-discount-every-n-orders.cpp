class Cashier {
private:
    int n, discount;
    int customerCount = 0;
    unordered_map<int, int> price;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;

        double total = 0;

        for (int i = 0; i < product.size(); i++) {
            total += price[product[i]] * amount[i];
        }

        if (customerCount % n == 0) {
            total = total * (100 - discount) / 100.0;
        }

        return total;
    }
};