#include <bits/stdc++.h>
using namespace std;

enum class seat_type{
    REGULAR,
    PREMIUM,
    VIP,
};

enum class booking_status{
    CONFIRMED,
    PENDING,
    CANCELLED,
};

class movie;
class show;
class screen;
class theatre;
class city;
class user;

class movie{
    private:
    string movie_id;
    string movie_name;
    string duration;
    public:
    movie(string movie_id, string movie_name, string duration): movie_id(movie_id), movie_name(movie_name), duration(duration) {}
    string get_movie_id(){
        return movie_id;
    }
    string get_movie_name(){
        return movie_name;
    }
    string get_duration(){
        return duration;
    }
};

class seat{
    private:
    string seat_id;
    seat_type type;
    bool is_booked;
    public:
    seat(string seat_id, seat_type type, bool is_booked = false): seat_id(seat_id), type(type), is_booked(is_booked) {}
    string get_seat_id(){ return seat_id; }
    seat_type get_seat_type(){ return type; }
    bool is_available(){ return !is_booked; }
    void book_seat(){ is_booked = true; }
    void unbook_seat(){ is_booked = false; }
};

class show{
    private:
    string show_id;
    movie* movie_ptr;
    string start_time;
    string date;
    vector<seat*> seats;
    double ticket_price;
    public:
    show(string show_id, movie* m, string start_time, string date, double ticket_price) 
               :show_id(show_id), movie_ptr(m), start_time(start_time), date(date), ticket_price(ticket_price) {}

    string get_show_id(){
        return show_id;
    }
    movie* get_movie(){
        return movie_ptr;
    }
    string get_start_time(){
        return start_time;
    }
    string get_date(){
        return date;
    }
    void add_seat(seat* s){
        seats.push_back(s);
    }
    void add_seats(int rows, int cols, seat_type type){
        for(int row = 0; row < rows; row++){
            for(int col = 1; col <= cols; col++){
                char row_letter = 'A' + row;
                string seat_id = string(1, row_letter) + to_string(col);
                seats.push_back(new seat(seat_id, type));
            }
        }
    }
    vector<seat*> get_seats(){
        return seats;
    }
    seat* find_seat(const string& seat_id){
        for(seat* s : seats){
            if(s->get_seat_id() == seat_id){
                return s;
            }
        }
        return nullptr;
    }
    double get_ticket_price(){
        return ticket_price;
    }
};  

class screen{
    private:
    string screen_no;
    vector<show*> shows;
    public:
    screen(string screen_no): screen_no(screen_no) {}
    string get_screen_no(){
        return screen_no;
    }
    vector<show*> get_shows(){
        return shows;
    }
    void add_show(show* s){
        shows.push_back(s);
    } 
};


class theatre{
    private:
    string theatre_id;
    string theatre_name;
    vector<screen*> screens;
    public:
    theatre(string theatre_id,string theatre_name):theatre_id(theatre_id),theatre_name(theatre_name) {}
    string get_theatre_id(){
        return theatre_id;
    }
    string get_theatre_name(){
        return theatre_name;
    }
    vector<screen*> get_screens(){
        return screens;
    }
    void add_screen(screen* s){
        screens.push_back(s);
    }
};

class city{
    private:
    string city_name;
    vector<theatre*> theatres;
    public:
    city(string city_name): city_name(city_name) {}
    string get_city_name(){
        return city_name;
    }
    vector<theatre*> get_theatres(){
        return theatres;
    }
    void add_theatre(theatre* t){
        theatres.push_back(t);
    }
};
// hi 
class user{
    private:
    string user_id;
    string user_name;
    string email;
    public:
    user(string user_id, string user_name, string email): user_id(user_id), user_name(user_name), email(email) {}
    string get_user_id(){
        return user_id;
    }
    string get_user_name(){
        return user_name;
    }
    string get_email(){
        return email;
    }
};


class payment{
    private:
    string payment_id;
    public:
    payment(string payment_id): payment_id(payment_id) {}
    string get_payment_id(){
        return payment_id;
    }
    bool pay(double amount){
        cout << "Payment of " << amount << " made successfully" << endl;
        return true;
    }
    bool refund(double amount){
        cout << "Refund of " << amount << " made successfully" << endl;
        return true;
    }
};

class booking{
    private:
    string booking_id;
    user* user_ptr;
    show* show_ptr;
    vector<seat*> booked_seats;
    double total_price;
    booking_status status;
    public:
    booking(string booking_id, user* u, show* sh, vector<seat*> booked_seats, double total_price, booking_status status)
               : booking_id(booking_id), user_ptr(u), show_ptr(sh), booked_seats(booked_seats),
                 total_price(total_price), status(status) {}

    void add_seat(seat* s){
        total_price += s->get_seat_type() == seat_type::PREMIUM ? show_ptr->get_ticket_price() * 1.5 : show_ptr->get_ticket_price();
        booked_seats.push_back(s);
    }
    void remove_seat(seat* s){
        total_price -= s->get_seat_type() == seat_type::PREMIUM ? show_ptr->get_ticket_price() * 1.5 : show_ptr->get_ticket_price();
        booked_seats.erase(find(booked_seats.begin(), booked_seats.end(), s));
    }
    double get_total_price(){
        return total_price;
    }
    string get_booking_id(){
        return booking_id;
    }

    bool confirm_booking(){
        for(auto s : booked_seats){
            if(!s->is_available()){
                return false;
            }  
            s->book_seat();
        }
        payment p(booking_id);
        p.pay(total_price);
        status = booking_status::CONFIRMED;
        return true;
    }

    bool cancel_booking(){
        for(auto s : booked_seats){
            s->unbook_seat();
            remove_seat(s);
        }
        payment p(booking_id);
        p.refund(total_price);
        status = booking_status::CANCELLED;
        return true;
    }

    booking_status get_status(){
        return status;
    }
};

class bookMyShow{
    private:
    vector<movie*> movies;
    vector<city*> cities;
    public:
    void add_movie(movie* m){
        movies.push_back(m);
    }
    void add_city(city* c){
        cities.push_back(c);
    }
    void get_movies(){
        for(auto m : movies){
            cout << m->get_movie_name() << endl;
        }
    }
    bool search_movie(string movie_name){
        for(auto m : movies){
            if(m->get_movie_name() == movie_name){
                return true;
            }
        }
        return false;
    }
    bool search_show(string movie_name, string city_name,string date){
        for(auto c : cities){
            if(c->get_city_name() != city_name) continue;
            for(auto t :c->get_theatres()){
                for(auto s : t->get_screens()){
                    for(auto sh : s->get_shows()){
                        if(sh->get_movie()->get_movie_name() == movie_name && sh->get_date() == date){
                            cout << sh->get_show_id() << " " << sh->get_movie()->get_movie_name() << " " << sh->get_start_time() << " " << sh->get_date() << " " << sh->get_date() << " " << sh->get_ticket_price() << endl;
                            return true;
                        }
                    }
                }   
            }
        }
        return false;
    }
};

int main(){
    bookMyShow bms;
    movie* m1 = new movie("m1", "Movie 1", "120");
    movie* m2 = new movie("m2", "Movie 2", "120");
    movie* m3 = new movie("m3", "Movie 3", "120");
    city* c1 = new city("City 1");
    city* c2 = new city("City 2");
    city* c3 = new city("City 3");
    theatre* t1 = new theatre("t1", "Theatre 1");
    theatre* t2 = new theatre("t2", "Theatre 2");
    theatre* t3 = new theatre("t3", "Theatre 3");
    
    screen* s1 = new screen("s1");
    screen* s2 = new screen("s2");
    screen* s3 = new screen("s3");

    show* sh1 = new show("sh1", m1, "12:00", "2026-01-01", 100);
    show* sh2 = new show("sh2", m2, "14:00", "2026-01-01", 150);
    show* sh3 = new show("sh3", m3, "16:00", "2026-01-01", 200);

    sh1->add_seats(5, 10, seat_type::REGULAR);
    sh2->add_seats(5, 10, seat_type::PREMIUM);
    sh3->add_seats(3, 8, seat_type::VIP);

    t1->add_screen(s1);
    t2->add_screen(s2);
    t3->add_screen(s3);


    s1->add_show(sh1);
    s2->add_show(sh2);
    s3->add_show(sh3);

    c1->add_theatre(t1);
    c2->add_theatre(t2);
    c3->add_theatre(t3);

    bms.add_movie(m1);
    bms.add_movie(m2);
    bms.add_movie(m3);
    bms.add_city(c1);
    bms.add_city(c2);
    bms.add_city(c3);

    cout << "--- Search ---" << endl;
    if(bms.search_movie("Movie 1")){
        cout << "Movie 1 found" << endl;
    }
    cout << "Shows for Movie 1 in City 1:" << endl;
    bms.search_show("Movie 1", "City 1", "2026-01-01");

    cout << "\n--- Booking Flow ---" << endl;
    user* u1 = new user("u1", "Bharath", "bharath@example.com");
    booking* b1 = new booking("b1", u1, sh1, {}, 0, booking_status::PENDING);

    vector<string> selected_seats = {"A1", "A2", "A3"};
    for(const string& seat_id : selected_seats){
        seat* s = sh1->find_seat(seat_id);
        if(s == nullptr){
            cout << "Seat " << seat_id << " not found" << endl;
            continue;
        }
        if(!s->is_available()){
            cout << "Seat " << seat_id << " is already booked" << endl;
            continue;
        }
        b1->add_seat(s);
        cout << "Selected seat " << seat_id << endl;
    }

    cout << "Total price: " << b1->get_total_price() << endl;

    if(b1->confirm_booking()){
        cout << "Booking " << b1->get_booking_id() << " confirmed for "
             << u1->get_user_name() << " (" << u1->get_email() << ")" << endl;
    } else {
        cout << "Booking failed - one or more seats are no longer available" << endl;
    }

    cout << "\n--- Double booking attempt ---" << endl;
    booking* b2 = new booking("b2", u1, sh1, {}, 0, booking_status::PENDING);
    seat* taken_seat = sh1->find_seat("A1");
    if(taken_seat){
        b2->add_seat(taken_seat);
        if(!b2->confirm_booking()){
            cout << "Correctly rejected booking for already booked seat A1" << endl;
        }
    }

    return 0;
}
