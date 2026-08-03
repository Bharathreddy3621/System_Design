#include <bits/stdc++.h>
using namespace std;

class user;
class restaurant;;
class menuItem;
class order;
class restaurantManager;
class orderManager;
class notificationService;
class cart;
class paymentStrategy;
class orderFactory;

class menuItem{
    private:
    string item_id;
    string item_name;
    double price;
    public:
    menuItem(string item_id, string item_name, double price): item_id(item_id), item_name(item_name), price(price) {}
    string get_item_id(){ return item_id; }
    string get_item_name(){ return item_name; }
    double get_price(){ return price; }
    void set_price(double price){ this->price = price; }
    void set_item_name(string item_name){ this->item_name = item_name; }
    void set_item_id(string item_id){ this->item_id = item_id; }
};

class restaurant{
    private:
    static int next_restaurant_id;
    int restaurant_id;
    string restaurant_name;
    string location;
    vector<menuItem*> menu_items;
    public:
    restaurant(string restaurant_name, string location = ""): restaurant_name(restaurant_name), location(location) {
        restaurant_id = next_restaurant_id++;
    }
    string get_restaurant_name(){ return restaurant_name; }
    int get_restaurant_id(){ return restaurant_id; }
    string get_location(){ return location; }
    void add_menu_item(menuItem* item){ menu_items.push_back(item); }
    void remove_menu_item(menuItem* item){ menu_items.erase(find(menu_items.begin(), menu_items.end(), item)); }
    vector<menuItem*> get_menu_items(){ return menu_items; }
};

int restaurant::next_restaurant_id = 0;

class cart{
    private:
    vector<menuItem*> items;
    restaurant* restaurant_ptr;
    double total_price;
    public:
    cart(){
        restaurant_ptr = nullptr;
        total_price = 0;
    }
    void add_item(menuItem* item){ items.push_back(item); calculate_total_price(); }
    void remove_item(menuItem* item){ items.erase(find(items.begin(), items.end(), item)); calculate_total_price(); }
    vector<menuItem*> get_items(){ return items; }
    void set_restaurant(restaurant* restaurant){ restaurant_ptr = restaurant; }
    restaurant* get_restaurant(){ return restaurant_ptr; }
    double get_total_price(){ return total_price; }
    void calculate_total_price(){
        total_price = 0;
        for(menuItem* item : items){
            total_price += item->get_price();
        }
    }
    void clear(){
        items.clear();
        total_price = 0;
    }
};

class user{
    private:
    string user_id;
    string user_name;
    string user_email;
    string address;
    cart* cart_ptr;
    public:
    user(string user_id, string user_name, string user_email, string address = ""): user_id(user_id), user_name(user_name), user_email(user_email), address(address) {
        cart_ptr = new cart();
    }
    string get_user_id(){ return user_id; }
    string get_user_name(){ return user_name; }
    string get_user_email(){ return user_email; }
    string get_address(){ return address; }
    cart* get_cart(){ return cart_ptr; }
    void set_cart(cart* cart){ cart_ptr = cart; }
    void add_item_to_cart(menuItem* item){ cart_ptr->add_item(item); }
    void remove_item_from_cart(menuItem* item){ cart_ptr->remove_item(item); }      
    void clear_cart(){ cart_ptr->clear(); }
};

class paymentStrategy{
    private:
    static int next_payment_id; 
    int payment_id;
    public:
    paymentStrategy(){
        payment_id = next_payment_id++;
    }
    int get_payment_id(){ return payment_id; }
    virtual bool pay(double amount) = 0;
    virtual ~paymentStrategy(){}
};

int paymentStrategy::next_payment_id = 0;

class upiPaymentStrategy : public paymentStrategy{
    private:
    string mobile_number;
    public:
    upiPaymentStrategy(string mobile_number): mobile_number(mobile_number) {}
    bool pay(double amount) override{
        cout << "Paying " << amount << " via UPI" << " with mobile number " << mobile_number << endl;
        return true;
    }
};

class creditCardPaymentStrategy : public paymentStrategy{
    private:
    string card_number;
    public:
    creditCardPaymentStrategy(string card_number): card_number(card_number) {}
    bool pay(double amount) override{
        cout << "Paying " << amount << " via Credit Card" << " with card number " << card_number << endl;
        return true;
    }
};

class order{
   private:
   static int next_order_id;
   int order_id;
   user* user_ptr;
   restaurant* restaurant_ptr;
   paymentStrategy* payment_strategy_ptr;
   vector<menuItem*> items;
   string scheduled_time;
   string order_type;
   double total_price;
   public:
   order(){
    order_id = next_order_id++;
    user_ptr = nullptr;
    restaurant_ptr = nullptr;
    payment_strategy_ptr = nullptr;
    items = vector<menuItem*>();
    scheduled_time = "";
    order_type = "";
    total_price = 0;
   }
   int get_order_id(){ return order_id; }
   user* get_user(){ return user_ptr; }
   restaurant* get_restaurant(){ return restaurant_ptr; }
   paymentStrategy* get_payment_strategy(){ return payment_strategy_ptr; }
   vector<menuItem*> get_items(){ return items; }
   double get_total_price(){ return total_price; }
   string get_order_type(){ return order_type; }
   string get_scheduled_time(){ return scheduled_time; }
   void set_user(user* user){ user_ptr = user; }
   void set_restaurant(restaurant* restaurant){ restaurant_ptr = restaurant; }
   void set_payment_strategy(paymentStrategy* payment_strategy){ payment_strategy_ptr = payment_strategy; }
   void set_items(vector<menuItem*> items){ this->items = items; }
   void set_total_price(double total_price){ this->total_price = total_price; }
   void set_order_type(string order_type){ this->order_type = order_type; }
   void set_scheduled_time(string scheduled_time){ this->scheduled_time = scheduled_time; }
   void add_item(menuItem* item){ items.push_back(item); }
   void remove_item(menuItem* item){ items.erase(find(items.begin(), items.end(), item)); }
   void clear_items(){ items.clear(); }
};

int order::next_order_id = 1;

class notificationService{
    public:
    static void notify(order* order){
        cout << "Notifying user " << order->get_user()->get_user_name() << " about order " << order->get_order_id() << endl;
    }
};

class restaurantManager{
    private:
    static restaurantManager* instance;
    vector<restaurant*> restaurants;
    restaurantManager(){
        restaurants = vector<restaurant*>();
    }
    public:
    static restaurantManager* get_instance(){
        if(instance == nullptr){
            instance = new restaurantManager();
        }
        return instance;
    }
    void add_restaurant(restaurant* restaurant){ restaurants.push_back(restaurant); }
    void remove_restaurant(restaurant* restaurant){ restaurants.erase(find(restaurants.begin(), restaurants.end(), restaurant)); }
    vector<restaurant*> get_restaurants(){ return restaurants; }    
    restaurant* search_restaurant(string restaurant_name){
        for(restaurant* restaurant : restaurants){
            if(restaurant->get_restaurant_name() == restaurant_name){
                return restaurant;
            }
        }
        return nullptr; 
    }
};

restaurantManager* restaurantManager::instance = nullptr;

class orderManager{
    private:
    static orderManager* instance;
    vector<order*> orders;
    orderManager(){
        orders = vector<order*>();
    }
    public:
    static orderManager* get_instance(){
        if(instance == nullptr){
            instance = new orderManager();
        }
        return instance;
    }
    void add_order(order* order){ orders.push_back(order); }
    void remove_order(order* order){ orders.erase(find(orders.begin(), orders.end(), order)); }
    vector<order*> get_orders(){ return orders; }
};

orderManager* orderManager::instance = nullptr;

class pickupOrder : public order{
    private:
    string pickup_location;
    public:
    pickupOrder(string pickup_location): pickup_location(pickup_location) {}
    string get_pickup_location(){ return pickup_location; }
    void set_pickup_location(string pickup_location){ this->pickup_location = pickup_location; }
};

class deliveryOrder : public order{
    private:
    string delivery_location;
    public:
    deliveryOrder(string delivery_location): delivery_location(delivery_location) {}
    string get_delivery_location(){ return delivery_location; }
    void set_delivery_location(string delivery_location){ this->delivery_location = delivery_location; }
};

class orderFactory{
    public:
    virtual order* create_order(user* user, restaurant* restaurant, paymentStrategy* payment_strategy, vector<menuItem*> items,double total_price,string order_type) = 0;  
};

class nowOrderFactory : public orderFactory{
    public:

    order* create_order(user* user, restaurant* restaurant, paymentStrategy* payment_strategy, vector<menuItem*> items,double total_price,string order_type) override{
        order* order = nullptr;
        if(order_type == "delivery"){
            order = new deliveryOrder(user->get_address());
        }else if(order_type == "pickup"){
            order = new pickupOrder(restaurant->get_location());
        }
        order->set_user(user);
        order->set_restaurant(restaurant);
        order->set_payment_strategy(payment_strategy);
        order->set_items(items);
        order->set_order_type(order_type);
        order->set_scheduled_time(to_string(chrono::system_clock::now().time_since_epoch().count()));
        order->set_total_price(total_price);   
        return order; 
    }
};

class scheduledOrderFactory : public orderFactory{
    private:
    string scheduled_time; 
    public:
    scheduledOrderFactory(string scheduled_time): scheduled_time(scheduled_time) {}
        order* create_order(user* user, restaurant* restaurant, paymentStrategy* payment_strategy, vector<menuItem*> items,double total_price,string order_type) override{
        order* order = nullptr;
        if(order_type == "delivery"){
            order = new deliveryOrder(user->get_address());
        }else if(order_type == "pickup"){
            order = new pickupOrder(restaurant->get_location());
        }
        order->set_user(user);
        order->set_restaurant(restaurant);
        order->set_payment_strategy(payment_strategy);
        order->set_items(items);
        order->set_order_type(order_type);
        order->set_scheduled_time(scheduled_time);
        order->set_total_price(total_price);   
        return order;
    }
};

class zomato{
    public:
    zomato(){
        initialize();
    }
    void initialize(){
        restaurant* restaurant1 = new restaurant("Bikaner");
        restaurant1->add_menu_item(new menuItem("P1", "Chole Bhature", 120));
        restaurant1->add_menu_item(new menuItem("P2", "Samosa", 15));
        restaurantManager::get_instance()->add_restaurant(restaurant1);
        restaurant* restaurant2 = new restaurant("Haldiram");
        restaurant2->add_menu_item(new menuItem("P1", "Raj Kachori", 80));
        restaurant2->add_menu_item(new menuItem("P2", "Pav Bhaji", 100));
        restaurant2->add_menu_item(new menuItem("P3", "Dhokla", 50));
        restaurantManager::get_instance()->add_restaurant(restaurant2);
        restaurant* restaurant3 = new restaurant("Dominos");
        restaurant3->add_menu_item(new menuItem("P1", "Margherita Pizza", 150));
        restaurant3->add_menu_item(new menuItem("P2", "Pepperoni Pizza", 180));
        restaurant3->add_menu_item(new menuItem("P3", "Cheese Pizza", 120));
        restaurantManager::get_instance()->add_restaurant(restaurant3);
        restaurant* restaurant4 = new restaurant("KFC");
        restaurant4->add_menu_item(new menuItem("P1", "Chicken Burger", 100));
        restaurant4->add_menu_item(new menuItem("P2", "Chicken Wings", 120));
        restaurant4->add_menu_item(new menuItem("P3", "Chicken Nuggets", 80));
        restaurantManager::get_instance()->add_restaurant(restaurant4);
    }

    restaurant* search_restaurant(string restaurant_name){
        return restaurantManager::get_instance()->search_restaurant(restaurant_name);
    }
    void add_restaurant(restaurant* restaurant){
        restaurantManager::get_instance()->add_restaurant(restaurant);
    }
    void remove_restaurant(restaurant* restaurant){
        restaurantManager::get_instance()->remove_restaurant(restaurant);
    }

    void addToCart(user* user, string item_id){
        restaurant* restaurant = user->get_cart()->get_restaurant();
        if(restaurant == nullptr){
            cout << "Please select a restaurant first." << endl;
            return;
        }
        for(menuItem* item : restaurant->get_menu_items()){
            if(item->get_item_id() == item_id){
                user->get_cart()->add_item(item);
                cout << "Item added to cart successfully." << endl;
                return;
            }
        }
        cout << "Item not found in restaurant." << endl;
    }
    order* checkoutNow(user* user, string order_type, paymentStrategy* payment_strategy){
        return checkout(user, order_type, payment_strategy, new nowOrderFactory());
    }
    order* checkoutScheduled(user* user, string order_type, paymentStrategy* payment_strategy, string scheduled_time){
        return checkout(user, order_type, payment_strategy, new scheduledOrderFactory(scheduled_time));
    }
    order* checkout(user* user, string order_type, paymentStrategy* payment_strategy, orderFactory* order_factory){
        return order_factory->create_order(user, user->get_cart()->get_restaurant(), payment_strategy, user->get_cart()->get_items(), user->get_cart()->get_total_price(), order_type);
    }
    bool pay(user* user, order* order){
        bool success = order->get_payment_strategy()->pay(order->get_total_price());
        if(success){
            orderManager::get_instance()->add_order(order);
            cout << "Payment successful." << endl;
            return true;
        }
        return false;
    }
};

int main(){
    zomato app;

    user* alice = new user("u1", "Alice", "alice@example.com", "12 MG Road");

    restaurant* restaurant = app.search_restaurant("Dominos");
    if(restaurant == nullptr){
        cerr << "Restaurant not found" << endl;
        return 1;
    }

    alice->get_cart()->set_restaurant(restaurant);

    cout << "Browsing " << restaurant->get_restaurant_name() << " menu:" << endl;
    for(menuItem* item : restaurant->get_menu_items()){
        cout << "- " << item->get_item_id() << ": " << item->get_item_name()
             << " -> " << item->get_price() << endl;
    }

    app.addToCart(alice, "P1");
    app.addToCart(alice, "P3");

    cout << "Cart total: " << alice->get_cart()->get_total_price() << endl;

    paymentStrategy* payment = new upiPaymentStrategy("9876543210");
    order* order = app.checkoutNow(alice, "delivery", payment);
    if(order == nullptr){
        cerr << "Checkout failed" << endl;
        return 1;
    }

    cout << "Created order " << order->get_order_id()
         << " for " << order->get_user()->get_user_name()
         << " with total " << order->get_total_price() << endl;

    if(app.pay(alice, order)){
        notificationService::notify(order);
    }

    return 0;
}

