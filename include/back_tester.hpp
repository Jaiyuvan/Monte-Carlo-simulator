#pragma once
#include<utility>
#include<vector>
#include<iostream>
#include<stdexcept>
class Portfolio{
private:
    double cash{};
    double transaction_fee_percentage{};
    size_t shares{};

public:
    Portfolio(){
        cash=0;
        shares=0;
    }
    Portfolio(double x,double y,size_t z)
        :cash{x},transaction_fee_percentage{y},shares{z}    
    {

    }
void buy_shares(size_t stocks,double market_price,double transaction_fee_percentage){
    if (cash<((stocks*market_price)*(1+(transaction_fee_percentage)*0.01))){
        throw std::runtime_error ("Insufficent money\n");         
    }
    cash-=(stocks*market_price)*(1+(transaction_fee_percentage)*0.01);
    shares+=stocks;
}
void sell_shares(size_t stocks,double price,double transaction_fee_percentage){
    if (shares<stocks){
        throw std::runtime_error("Insufficent Shares\n");
    }
    cash+=price*stocks;
    shares-=stocks;
    cash-=transaction_fee_percentage*0.01*(price*stocks);
}
double get_value(double current_price) const{
    return cash+(shares*current_price);
}
void cash_amount(){
    double cash_amount_present=cash;
    std::cout<<"Cash present: "<<cash_amount_present<<"\n";
}
size_t max_buyable_number(double current_price,double transaction_fee_percentage) const{
    return std::floor(cash/(current_price*(1+transaction_fee_percentage*0.01)));
}

};

class BackTester{
private:
    Portfolio portfolio;
    std::vector<double> prices;
    
public:
    BackTester(Portfolio x,std::vector<double> y)
        :portfolio{std::move(x)}, prices{std::move(y)}
    {


    }
void run(){
    size_t max_stocks=portfolio.max_buyable_number(prices.front(),0.1);
    portfolio.buy_shares(max_stocks,prices.front(),0.1);
    portfolio.sell_shares(max_stocks,prices.back(),0.1);
    portfolio.cash_amount();
}
};