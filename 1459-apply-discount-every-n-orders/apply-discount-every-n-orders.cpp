class Cashier {
private:
    int n, discount;
    unordered_map<int, int> priceMap;
    int customerCount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++customerCount;

        double subtotal = 0.0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += (double)priceMap[product[i]] * amount[i];
        }

        if (customerCount % n == 0) {
            subtotal = subtotal * (100 - discount) / 100.0;
        }

        return subtotal;
    }
};