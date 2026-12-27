#include "statistics.hpp"
#include "brownian.hpp"
#include "csv_parser.hpp"
#include "csv_export.hpp"
#include "benchmark.hpp"
#include "previous_data.hpp"
#include "back_tester.hpp"
#include<random>
#include<iostream>
int main(){
    //Generating seed value
    std::random_device rd;
    std::mt19937 engine(rd());
    std::normal_distribution<double> dist(0.0,1.0);



    //For clearing old generated data
    std::ofstream clearinFile("data/csv_export.csv");
    clearinFile.close();

    struct Timer exporting_timer;
    std::ifstream file("data/sample.csv");
    struct returns_data historical_return_data;
    if (!file.is_open()){
            std::cerr<<"Could not open the historical data file";
    }
    std::vector<StockData> historical_data=parser(file);
    historical_return_data=returns_calculator(historical_data);
    

    Portfolio my_portfolio(1000000,0,0.1);
    
    std::vector<double>prices={};
    std::vector<double>terminal_prices={};
    {
        struct Timer computing_time;    
    for (size_t j=0;j<1000;j++){
            prices=simulator(engine,dist,historical_data[0].open,historical_return_data);
            if (prices.empty()){
                throw std::runtime_error("prices is empty");
            }
            BackTester buy_hold(my_portfolio,prices);
            buy_hold.run();
            csv_export(prices);
            terminal_prices.push_back(prices[prices.size()-1]);
        }
    }

    double volatility = volatility_calculator(historical_return_data.log_returns,historical_return_data.mean_returns);
    double drift=drift_calculator(volatility,historical_return_data.mean_returns);
    double avg=mean(terminal_prices);
    double monteEstimation=empricalProbability(terminal_prices,177.25);
    double theorticalValue=theoriticalProbability(historical_data[0].open,177.25,volatility,drift,1.0);
    std::cout<<"Theoritical Value:"<<theorticalValue<<"\n";
    std::cout << "Mean : "<<avg<<"\n";
    std::cout << "Variance : "<<variance(terminal_prices,avg)<<"\n";
    std::cout << "Monte Carlo Estimation : "<<monteEstimation<<"\n";
    std::cout<<"volatility: "<<volatility<<"\n";
    std::cout<<"drift : "<<drift<<"\n";
    std::cout<<"Initial price : "<<historical_data[0].open<<"\n";
    return 0;
}