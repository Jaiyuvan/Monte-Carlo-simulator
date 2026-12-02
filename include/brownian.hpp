
#pragma once

#include <vector>
#include <random>
#include <cmath>
#include"previous_data.hpp"

void random_number(std::vector<double>& data, int size,std::mt19937& engine,std::normal_distribution<double>& dist);

double brownian_model(
    double z,
    double volatility,
    double growth_rate,
    double time,
    double current_price
);
double volatility_calculator(std::vector<double>& log_returns,double mean_returns);
double drift_calculator(double volatility,double mean_returns);
std::vector<double> simulator(std::mt19937& engine,std::normal_distribution<double>& dist,double initial_price,returns_data& historical_return_data);

