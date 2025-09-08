
#include <bits/stdc++.h>
#include "matplotlibcpp.h"
namespace plt = matplotlibcpp;

struct StockData {
    std::string date;
    double open, high, low, close, volume;
};

std::vector<StockData> loadCSV(const std::string &filename) {
    std::vector<StockData> data;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << "\n";
        return data;
    }
    std::string line;
    getline(file, line); // header
    while (getline(file, line)) {
        std::stringstream ss(line);
        StockData d;
        std::string token;
        getline(ss, d.date, ',');
        getline(ss, token, ','); d.open = stod(token);
        getline(ss, token, ','); d.high = stod(token);
        getline(ss, token, ','); d.low  = stod(token);
        getline(ss, token, ','); d.close = stod(token);
        getline(ss, token, ','); d.volume = stod(token);
        data.push_back(d);
    }
    return data;
}

std::vector<double> movingAverage(const std::vector<double>& prices, int window) {
    std::vector<double> ma(prices.size(), NAN);
    double sum = 0;
    for (size_t i = 0; i < prices.size(); i++) {
        sum += prices[i];
        if (i >= (size_t)window) sum -= prices[i - window];
        if (i >= (size_t)window - 1) ma[i] = sum / window;
    }
    return ma;
}

double computeVolatility(const std::vector<double>& closes) {
    if (closes.size() < 2) return NAN;
    std::vector<double> returns;
    for (size_t i = 1; i < closes.size(); i++) {
        double r = (closes[i] - closes[i-1]) / closes[i-1];
        returns.push_back(r);
    }
    double mean = std::accumulate(returns.begin(), returns.end(), 0.0) / returns.size();
    double variance = 0;
    for (auto r : returns) variance += (r - mean) * (r - mean);
    variance /= returns.size();
    return sqrt(variance) * sqrt(252.0);
}

int main() {
    std::vector<std::string> available = {"GME","MSFT","NVDA","SAP"};
    std::cout << "Available symbols:\n";
    for (auto &s: available) std::cout << " - " << s << "\n";
    std::string symbol;
    int months;
    std::cout << "Enter stock symbol: ";
    std::cin >> symbol;
    std::cout << "Enter number of past months: ";
    std::cin >> months;

    std::string filename = symbol + ".csv";
    auto stock = loadCSV(filename);
    if (stock.empty()) return 1;

    int days = months * 21;
    if (days > (int)stock.size()) days = stock.size();
    std::vector<std::string> dates;
    std::vector<double> closes;
    for (int i = stock.size()-days; i < (int)stock.size(); i++) {
        dates.push_back(stock[i].date);
        closes.push_back(stock[i].close);
    }
    auto ma20 = movingAverage(closes, 20);
    auto ma50 = movingAverage(closes, 50);
    double vol = computeVolatility(closes);

    std::cout << "\nAnalytics for " << symbol << " ("<<months<<" months)\n";
    std::cout << "Final Close: " << closes.back() << "\n";
    std::cout << "20-day MA: " << ma20.back() << "\n";
    std::cout << "50-day MA: " << ma50.back() << "\n";
    std::cout << "Annualized Volatility: " << vol*100 << "%\n";

    plt::figure_size(1200,600);
    plt::named_plot("Close Price", closes, "b-");
    plt::named_plot("MA20", ma20, "r-");
    plt::named_plot("MA50", ma50, "g-");
    plt::title(symbol + " Stock Tracker");
    plt::legend();
    plt::show();

    return 0;
}
