
class Portfilo{
private:
    double cash{};
    unsigned int shares{};
public:
    Portfilo(double x,unsigned int y)
        :cash{x},shares{y}    
    {

    }
void buy_shares(double money,unsigned int stocks){
    cash-=money;
    shares+=stocks;
}
void sell_shares(double price,unsigned int stocks){
    cash+=price;
    shares-=stocks;
}
double get_value(double current_price){
    return shares*current_price;
}

};