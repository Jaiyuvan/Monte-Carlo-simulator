#pragma once

#include<vector>
#include<iostream>
#include"csv_parser.hpp"
#include"statistics.hpp"

struct returns_data{
    std::vector<double> log_returns;
    double mean_returns;
};
returns_data returns_calculator(const std::vector<StockData>& historical_data);