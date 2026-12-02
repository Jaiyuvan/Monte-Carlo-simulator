
#include"previous_data.hpp"


returns_data returns_calculator(const std::vector<StockData>& historical_data){
    std::vector<double> log_returns;
    for (size_t j=1;j<historical_data.size();j++){
        double daily_returns=std::log((historical_data[j].close)/(historical_data[j-1].close));
        std::cout<<historical_data[j].close<<"\n";
        log_returns.push_back(daily_returns);
    }
    double mean_log=mean(log_returns);
    struct returns_data return_info;
    return_info.log_returns=log_returns;
    return_info.mean_returns=mean_log;
    return return_info;
}
