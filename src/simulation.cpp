#include "statistics.hpp"
#include "brownian.hpp"
#include "csv_parser.hpp"
#include "csv_export.hpp"
#include "benchmark.hpp"
#include "previous_data.hpp"
#include<random>
#include<iostream>
int main(){
    std::random_device rd;
    std::mt19937 engine(rd());
    std::normal_distribution<double> dist(0.0,1.0);



    //For clearing old generated data
    std::ofstream clearinFile("../data/csv_export.csv");
    clearinFile.close();

    struct Timer exporting_timer;
    std::ifstream file("../data/sample.csv");
    struct returns_data historical_return_data;
    if (!file.is_open()){
            std::cerr<<"Could not open the historical data file";
    }
    std::vector<StockData> historical_data=parser(file);
    historical_return_data=returns_calculator(historical_data);
    std::cout<<historical_return_data.mean_returns;  





    //Used for simulating different path for stock
    for (size_t i=0;i<1;i++){
        std::vector<double>prices={};
        std::ofstream file("../data/csv_export.csv",std::ios::app);
        file<<"Stock "<<i+1<<"\n";
        file.close();
        for (size_t j=0;j<1000;j++){
            prices=simulator(engine,dist,historical_data[i].open,historical_return_data);
            csv_export(prices);
        }    
}

    /*double avg=mean(final_prices);
    double monteEstimation=empricalProbability(final_prices,110.0);
    double theorticalValue=theoriticalProbability(110.0,100.0,0.2,0.1,1.0);
    std::cout<<"Theoritical Value:"<<theorticalValue<<"\n";
    std::cout << "Mean : "<<avg<<"\n";
    std::cout << "Variance : "<<variance(final_prices,avg)<<"\n";
    std::cout << "Monte Carlo Estimation : "<<monteEstimation<<"\n";*/

    return 0;
}