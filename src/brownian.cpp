#include"brownian.hpp"
#include"statistics.hpp"
#include"csv_parser.hpp"

#include<iostream>

//Generating numbers in normal distribution
void random_number(std::vector<double>& data, int size,std::mt19937& engine,std::normal_distribution<double>& dist) {
    for (size_t i = 0; i < size; i++) {
        data.push_back(dist(engine));
    }
}
//Uses log(close/open)
double volatility_calculator(std::vector<double>& log_returns,double mean_returns){
    double variance_returns=variance(log_returns,mean_returns);
    double volatility=std::sqrt(variance_returns)*std::sqrt(252);
    return volatility;   

}

double drift_calculator(double volatility,double mean_returns){
    //drift=252r̄ + (volatility)^2/2
    double drift=(252.0*mean_returns)+((volatility*volatility)/2);
    return drift;

}
// Uses drift and volatility to simulate future prices
double brownian_model(double z,double volatility,double growth_rate,double time,double current_price){
    //random shock ie the browinain motion=√time * z *volatility
    double brownian_factor=sqrt(time)*z*volatility;
    //overall drift that the asset follows over the time
    double drift_factor=(growth_rate-(volatility*volatility)/2)*time;
    double future_price=current_price*(std::exp(drift_factor+brownian_factor));
    return future_price;
}

// Used to generate different future price with current price
std::vector<double> future_price(const std::vector<double>& data,double initial_price,returns_data& historical_data){
    std::vector<double> future_prices{initial_price};
    double volatility=volatility_calculator(historical_data.log_returns,historical_data.mean_returns);
    double drift_factor=drift_calculator(volatility,historical_data.mean_returns);
    for (size_t i=0;i<data.size();i++){
        double current_price=future_prices.back();
        double k=brownian_model(data[i],volatility,drift_factor,1.0/252.0,current_price);
        future_prices.push_back(k);
    }
    return future_prices;
}

//used to generate 252 ie a year worth of random numbers from normal distribution
//Also calls the future_price 
std::vector<double> simulator(std::mt19937& engine,std::normal_distribution<double>& dist,double initial_price,returns_data& historical_return_data){
        std::vector<double>data;
        random_number(data,252,engine,dist);
        return future_price(data,initial_price,historical_return_data);        
}
