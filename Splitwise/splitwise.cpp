#include <bits/stdc++.h>
using namespace std;

class user;
class group;
class expense;

enum class split_type{
    EQUAL,
    EXACT,
    PERCENT,
};

class observer{
    public:
    virtual void update(string message) = 0;
    virtual ~observer() = default;
};

class split{
    private:
    string user_id;
    double amount;

    public:
    split(string user_id, double amount): user_id(user_id), amount(amount) {}

    string getUserId(){
        return user_id;
    }
    double getAmount(){
        return amount;
    }
};

class splitStrategy{
    public:
    virtual vector<split*> calculate_amount(double total_amount, vector<string> user_ids, vector<double> values = {}) = 0;
    virtual ~splitStrategy() = default;
};

class equalsplit : public splitStrategy{
    public:
    vector<split*> calculate_amount(double total_amount, vector<string> user_ids, vector<double> values = {}) override {
        vector<split*> splits;
        double equal_amount = total_amount / user_ids.size();

        for(size_t i = 0; i < user_ids.size(); i++){
            splits.push_back(new split(user_ids[i], equal_amount));
        }
        return splits;
    }
};

class exactsplit : public splitStrategy{
    public:
    vector<split*> calculate_amount(double total_amount, vector<string> user_ids, vector<double> values = {}) override {
        vector<split*> splits;

        for(size_t i = 0; i < user_ids.size(); i++){
            splits.push_back(new split(user_ids[i], values[i]));
        }
        return splits;
    }
};

class percentagesplit : public splitStrategy{
    public:
    vector<split*> calculate_amount(double total_amount, vector<string> user_ids, vector<double> values = {}) override {
        vector<split*> splits;

        for(size_t i = 0; i < user_ids.size(); i++){
            double percentAmount = (total_amount * values[i]) / 100.0;
            splits.push_back(new split(user_ids[i], percentAmount));
        }
        return splits;
    }
};

class splitFactory{
    public:
    static splitStrategy* getSplitStrategy(split_type type){
        switch(type){
            case split_type::EQUAL:
                return new equalsplit();
            case split_type::EXACT:
                return new exactsplit();
            case split_type::PERCENT:
                return new percentagesplit();
            default:
                return new equalsplit();
        }
    }
};

class user : public observer{
    private:
    static int nextuserId;
    string user_id;
    string name;
    string email;
    map<string,double> balances;

    public:
    user(string name, string email, string password = ""): user_id(to_string(++nextuserId)), name(name), email(email) {}

    void update(string message) override {
        cout << message;
    }

    string getUserid(){
        return user_id;
    }
    void updateBalance(string user_id, double amount){
        balances[user_id] += amount;

        if(abs(balances[user_id]) < 0.01){
            balances.erase(user_id);
        }
    }

    double getowned(){
        double owned = 0;
        for(auto &balance : balances){
            if(balance.second > 0){
                owned += balance.second;
            }
        }
        return owned;
    }

    double getOwed(){
        double owed = 0;
        for(auto &balance : balances){
            if(balance.second < 0){
                owed += abs(balance.second);
            }
        }
        return owed;
    }

    map<string,double> getBalances(){
        return balances;
    }
};

int user::nextuserId = 0;

class expense{
    private:
    static int nextexpenseId;
    string expense_id;
    string description;
    double amount;
    string paid_by;
    vector<split*> splits;
    group* expense_group;

    public:
    expense(string description, double amount, string paid_by, vector<split*> splits, group* grp = nullptr):
        expense_id(to_string(++nextexpenseId)), description(description), amount(amount), paid_by(paid_by),
        splits(splits), expense_group(grp) {}

    string getExpenseId(){
        return expense_id;
    }
};

int expense::nextexpenseId = 0;

class group{
    private:
    user* getUser(string user_id){
        for(auto &member : members){
            if(member->getUserid() == user_id){
                return member;
            }
        }
        return nullptr;
    }

    public:
    static int nextgroupId;
    string group_id;
    string name;
    vector<user*> members;
    map<string,expense*> expenses;
    map<string,map<string,double>> balances;

    group(string name): group_id(to_string(++nextgroupId)), name(name){}

    ~group() {
        for (auto& pair : expenses) {
            delete pair.second;
        }
    }

    string getGroupId(){
        return group_id;
    }

    void addMember(user* user){
        members.push_back(user);
        balances[user->getUserid()] = map<string,double>();
    }
    bool isMember(const string& userId) {
        return balances.find(userId) != balances.end();
    }

    bool canLeave(const string& userId) {
        if(!isMember(userId)){
            return false;
        }

        map<string,double> userBalances = balances[userId];
        for(auto &balance : userBalances){
            if(abs(balance.second) > 0.01){
                return false;
            }
        }
        return true;
    }

    void updateBalances(const string& fromId, const string& toId, double amount){
        balances[fromId][toId] += amount;
        balances[toId][fromId] -= amount;

        if(abs(balances[fromId][toId]) < 0.01){
            balances[fromId].erase(toId);
        }
        if(abs(balances[toId][fromId]) < 0.01){
            balances[toId].erase(fromId);
        }
    }

    bool removeMember(const string& userId) {
        if(!canLeave(userId)){
            return false;
        }

        balances.erase(userId);
        members.erase(find(members.begin(), members.end(), getUser(userId)));

        for(auto &balance : balances){
            balance.second.erase(userId);
        }
        return true;
    }

    bool addExpense(double amount, string& description, string& paid_by, vector<user*> participants, split_type type, vector<double> values = {}){
        if(!isMember(paid_by)){
            throw runtime_error("Paid by user is not a member of the group");
        }
        for(auto &participant : participants){
            if(!isMember(participant->getUserid())){
                throw runtime_error("Participant is not a member of the group");
            }
        }

        vector<string> user_ids;
        for(auto* participant : participants){
            user_ids.push_back(participant->getUserid());
        }

        splitStrategy* strategy = splitFactory::getSplitStrategy(type);
        vector<split*> splits = strategy->calculate_amount(amount, user_ids, values);
        delete strategy;

        expense* newExpense = new expense(description, amount, paid_by, splits, this);

        expenses[newExpense->getExpenseId()] = newExpense;

        for(auto &s : splits){
            if(s->getUserId() == paid_by){
                continue;
            }
            updateBalances(paid_by, s->getUserId(), s->getAmount());
        }
        return true;
    }

    bool settlepayment(const string& fromId, const string& toId, double amount){
        if(!isMember(fromId) || !isMember(toId) || abs(amount) < 0.01){
            return false;
        }
        updateBalances(fromId, toId, amount);
        return true;
    }

    void getBalance(const string& userId){
        map<string,double> userBalances = balances[userId];
        for(auto &balance : userBalances){
            cout << balance.first << " : " << balance.second << endl;
        }
    }
};

int group::nextgroupId = 0;

class splitwise{
    private:
    map<string,user*> users;
    map<string,group*> groups;
    map<string,expense*> expenses;

    static splitwise* instance;
    splitwise() {}

    public:

    static splitwise* getInstance(){
        if(instance == nullptr){
            instance = new splitwise();
        }
        return instance;
    }

    user* addUser(string name, string email){
        user* newUser = new user(name, email);
        users[newUser->getUserid()] = newUser;
        return newUser;
    }

    user* getUser(string user_id){
        auto it = users.find(user_id);
        return it != users.end() ? it->second : nullptr;
    }

    group* createGroup(string name){
        group* newGroup = new group(name);
        groups[newGroup->getGroupId()] = newGroup;
        return newGroup;
    }

    group* getGroup(string group_id){
        auto it = groups.find(group_id);
        return it != groups.end() ? it->second : nullptr;
    }

    bool addExpense(string group_id, double amount, string& description, string& paid_by, vector<user*> participants, split_type type, vector<double> values = {}){
        group* grp = getGroup(group_id);
        if(grp == nullptr){
            return false;
        }
        return grp->addExpense(amount, description, paid_by, participants, type, values);
    }

    bool settlepayment(string group_id, const string& fromId, const string& toId, double amount){
        group* grp = getGroup(group_id);
        if(grp == nullptr){
            return false;
        }
        return grp->settlepayment(fromId, toId, amount);
    }

    void getBalance(string group_id, const string& userId){
        group* grp = getGroup(group_id);
        if(grp == nullptr){
            return;
        }
        grp->getBalance(userId);
    }

    bool settleinduvidual(string from_id, double amount, string& toId){
        user* fromUser = getUser(from_id);
        user* toUser = getUser(toId);

        if(fromUser == nullptr || toUser == nullptr){
            return false;
        }
        fromUser->updateBalance(toId, amount);
        toUser->updateBalance(from_id, -amount);
        return true;
    }

    bool addindividualExpense(string& paid_by, double amount, string& description, string& toId, split_type type, vector<double> values = {}){
        user* paidByUser = getUser(paid_by);
        user* toUser = getUser(toId);
        if(paidByUser == nullptr || toUser == nullptr){
            cout << "User not found" << endl;
            return false;
        }
        splitStrategy* strategy = splitFactory::getSplitStrategy(type);
        vector<split*> splits = strategy->calculate_amount(amount, {paid_by, toId}, values);
        delete strategy;

        expense* newExpense = new expense(description, amount, paid_by, splits, nullptr);
        expenses[newExpense->getExpenseId()] = newExpense;

        paidByUser->updateBalance(toId, amount);
        toUser->updateBalance(paid_by, -amount);
        cout << "Expense added successfully" << endl;
        return true;
    }

    double getTotalOwedofUser(string& user_id){
        user* u = getUser(user_id);
        if(u == nullptr){
            throw runtime_error("user not found");
        }
        return u->getOwed();
    }

    double getTotalOwnedofUser(string& user_id){
        user* u = getUser(user_id);
        if(u == nullptr){
            throw runtime_error("user not found");
        }
        return u->getowned();
    }
};

splitwise* splitwise::instance = nullptr;

int main() {
    splitwise* app = splitwise::getInstance();

    user* alice = app->addUser("Alice", "alice@example.com");
    user* bob = app->addUser("Bob", "bob@example.com");
    user* charlie = app->addUser("Charlie", "charlie@example.com");

    group* trip = app->createGroup("Weekend Trip");
    trip->addMember(alice);
    trip->addMember(bob);
    trip->addMember(charlie);

    string description = "Dinner";
    string paidBy = alice->getUserid();
    vector<user*> participants = {alice, bob, charlie};

    try {
        trip->addExpense(300.0, description, paidBy, participants, split_type::EQUAL);
        cout << "Added expense: " << description << " (300.0) paid by Alice, split equally\n\n";
    } catch (const exception& e) {
        cerr << "Error adding expense: " << e.what() << endl;
        return 1;
    }

    cout << "Alice's balances in group:" << endl;
    trip->getBalance(alice->getUserid());

    cout << "\nBob's balances in group:" << endl;
    trip->getBalance(bob->getUserid());

    cout << "\nCharlie's balances in group:" << endl;
    trip->getBalance(charlie->getUserid());

    cout << "\nBob settles 50 with Alice:" << endl;
    trip->settlepayment(bob->getUserid(), alice->getUserid(), 50.0);

    cout << "\nBalances after settlement:" << endl;
    cout << "Alice:" << endl;
    trip->getBalance(alice->getUserid());
    cout << "Bob:" << endl;
    trip->getBalance(bob->getUserid());

    return 0;
}
