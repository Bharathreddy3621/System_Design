#include <bits/stdc++.h>
using namespace std;

enum VehicleType {
  TWO_WHEELER,
  FOUR_WHEELER,
  OTHER
};

class slot;
class level;

class Vehicle {
  private:
  string vehicle_number;
  VehicleType vehicle_type;
  int slots_required;
  vector<slot*> slots;
  public:
  Vehicle(string vehicle_number, VehicleType vehicle_type, int slots_required):
  vehicle_number(vehicle_number), vehicle_type(vehicle_type), slots_required(slots_required) {}

  virtual ~Vehicle() = default;

  virtual bool can_fit_in_slot(slot* s) = 0;

  void add_slot(slot* s){
    slots.push_back(s);
  }

  void clear_slots();

  VehicleType get_vehicle_type(){
    return vehicle_type;
  }
  void remove_slot(slot* s){
    slots.erase(find(slots.begin(), slots.end(), s));
  }
  vector<slot*> get_slots(){
    return slots;
  }
  int get_slots_required(){
    return slots_required;
  }
  string get_vehicle_number(){
    return vehicle_number;
  }
};

class bike : public Vehicle {
  public:
  bike(string vehicle_number): Vehicle(vehicle_number, TWO_WHEELER, 1) {}

  bool can_fit_in_slot(slot* s) override;
};

class car : public Vehicle {
  public:
  car(string vehicle_number): Vehicle(vehicle_number, FOUR_WHEELER, 2) {}

  bool can_fit_in_slot(slot* s) override;
};

class truck : public Vehicle {
  public:
  truck(string vehicle_number): Vehicle(vehicle_number, OTHER, 5) {}

  bool can_fit_in_slot(slot* s) override;
};

class slot{
  private:
  int slot_number;
  int row;
  Vehicle* vehicle;
  VehicleType slot_type;
  public:
  slot(int slot_number, int row, VehicleType slot_type):
  slot_number(slot_number), row(row), vehicle(nullptr), slot_type(slot_type) {}

  Vehicle* get_vehicle(){
    return vehicle;
  }
  VehicleType get_slot_type(){
    return slot_type;
  }
  int get_slot_number(){
    return slot_number;
  }
  bool isAvailable(){
    return vehicle == nullptr;
  }
  bool set_vehicle(Vehicle* v){
    if(!isAvailable() || !v->can_fit_in_slot(this)){
      return false;
    }
    vehicle = v;
    v->add_slot(this);
    return true;
  }
  void remove_vehicle(){
    if(vehicle == nullptr){
      return;
    }
    Vehicle* v = vehicle;
    vehicle = nullptr;
    v->remove_slot(this);
  }
};

bool bike::can_fit_in_slot(slot* s) {
  return true;
}

bool car::can_fit_in_slot(slot* s) {
  return s->get_slot_type() == FOUR_WHEELER || s->get_slot_type() == OTHER;
}

bool truck::can_fit_in_slot(slot* s) {
  return s->get_slot_type() == OTHER;
}

void Vehicle::clear_slots(){
  for(slot* s : slots){
    s->remove_vehicle();
  }
  slots.clear();
}

class level{
  private:
  int level_number;
  vector<slot*> slots;
  public:
  level(int level_number): level_number(level_number) {}

  void add_slot(slot* s){
    slots.push_back(s);
  }

  bool park_vehicle(Vehicle* v){
    for(auto s : slots){
      if(s->set_vehicle(v)){
        return true;
      }
    }
    return false;
  }
};

class parkinglot{
  private:
  vector<level*> levels;
  public:
  parkinglot(int num_levels){
    levels.reserve(num_levels);
  }

  void add_level(level* l){
    levels.push_back(l);
  }

  bool park_vehicle(Vehicle* v){
    for(auto l : levels){
      if(l->park_vehicle(v)){
        return true;
      }
    }
    return false;
  }
};

int main(){
  parkinglot p(3);

  level* level1 = new level(1);
  level* level2 = new level(2);
  level* level3 = new level(3);

  p.add_level(level1);
  p.add_level(level2);
  p.add_level(level3);

  level1->add_slot(new slot(1, 1, VehicleType::TWO_WHEELER));
  level1->add_slot(new slot(2, 1, VehicleType::FOUR_WHEELER));
  level1->add_slot(new slot(3, 1, VehicleType::OTHER));
  level2->add_slot(new slot(1, 2, VehicleType::TWO_WHEELER));
  level2->add_slot(new slot(2, 2, VehicleType::FOUR_WHEELER));
  level2->add_slot(new slot(3, 2, VehicleType::OTHER));
  level3->add_slot(new slot(1, 3, VehicleType::TWO_WHEELER));
  level3->add_slot(new slot(2, 3, VehicleType::FOUR_WHEELER));
  level3->add_slot(new slot(3, 3, VehicleType::OTHER));

  bike b1("1234");
  car c1("1235");
  truck t1("1236");

  if(p.park_vehicle(&b1)){
    cout << "Bike parked successfully" << endl;
  } else {
    cout << "Bike parking failed" << endl;
  }
  if(p.park_vehicle(&c1)){
    cout << "Car parked successfully" << endl;
  } else {
    cout << "Car parking failed" << endl;
  }
  if(p.park_vehicle(&t1)){
    cout << "Truck parked successfully" << endl;
  } else {
    cout << "Truck parking failed" << endl;
  }
  cout << "Bike parked in slot: " << b1.get_slots()[0]->get_slot_number() << endl;
  cout << "Car parked in slot: " << c1.get_slots()[0]->get_slot_number() << endl;
  cout << "Truck parked in slot: " << t1.get_slots()[0]->get_slot_number() << endl;
  return 0;
}
