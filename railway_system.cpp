#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

class Train;
class Ticket;
class User;
class Passenger;
class Admin;
class FreeSeatsStack;
class WaitingListQueue;
class AuthService;

//
// MARK: NODE
//

template <class T>
struct Node {
  T* data;
  Node* next;

  explicit Node(T* item) {
    data = item;
    next = nullptr;
  }

  ~Node() {
    delete data;
  }
};

//
// MARK: LINKEDLIST
//

template <class T>
class LinkedList {
  Node<T>* head;
  size_t _length;

 public:
  LinkedList() {
    head = nullptr;
    _length = 0;
  }

  size_t length() const {
    return _length;
  }

  bool isEmpty() const {
    return (!head || _length == 0);
  }

  void add(T* item) {
    auto* newNode = new Node<T>(item);

    if (isEmpty()) {
      head = newNode;
    } else {
      newNode->next = head;
      head = newNode;
    }

    _length++;
  }

  T* find(const string& identifier) {
    if (isEmpty()) {
      return nullptr;
    }

    Node<T>* current = head;
    Node<T>* foundNode = nullptr;

    while (!!current && !foundNode) {
      if (current->data->identifier() == identifier) foundNode = current;
      current = current->next;
    }

    if (foundNode) {
      return foundNode->data;
    }

    return nullptr;
  }

  void print() {
    if (isEmpty()) {
      cout << "Can't Print an Empty List!";
    } else {
      Node<T>* current = head;

      cout << string(40, '=') + "\n\n";

      while (!!current) {
        current->data->print();

        if (current->next)
          cout << "\n" + string(35, '-') + "\n\n";
        else
          cout << "\n" + string(40, '=');

        current = current->next;
      }
    }
  }

  ~LinkedList() {
    Node<T>* oldHead = head;

    while (head) {
      head = head->next;
      delete oldHead;
      oldHead = head;
    }
  }
};

//
// MARK: USER
//

enum UserRole {
  PASSENGER,
  ADMIN
};

class User {
  string _identifier;
  string _password;
  UserRole _role;
  string _name;
  string _id;

 protected:
  LinkedList<Train>* _trainsList;
  LinkedList<Ticket>* _ticketsList;

 public:
  User(const string& name, const string& identifier, const string& password, const UserRole role,
       LinkedList<Train>* trainsList,
       LinkedList<Ticket>* ticketsList) {
    _identifier = identifier;
    _password = password;
    _role = role;
    _name = name;
    _trainsList = trainsList;
    _ticketsList = ticketsList;
  }

  UserRole role() const {
    return _role;
  }

  string identifier() const {
    return _identifier;
  }

  string name() const {
    return _name;
  }

  bool isValidPassword(const string& password) const {
    return password == _password;
  }

  void displayTrains() const {
    _trainsList->print();
  }

  void displayProfile() const {
    cout << _name;
  }

  virtual ~User() {
  }
};

//
// MARK: PASSENGER
//

class Passenger : public User {
  LinkedList<Ticket>* _reservedTickets;

 public:
  Passenger(const string& name, const string& identifier, const string& password,
            LinkedList<Train>* trainsList,
            LinkedList<Ticket>* ticketsList)
      : User(name, identifier, password, PASSENGER, trainsList, ticketsList) {
    _reservedTickets = new LinkedList<Ticket>;
  }

  void reserveTicket(const string& trainId) {
    cout << trainId;
  }

  void testPassenger() {}

  // void cancelTicket() {
  // }

  // void displayTicket() {
  // }

  ~Passenger() override {
    delete _reservedTickets;
  }
};

//
// MARK: ADMIN
//

class Admin : public User {
  LinkedList<User>* _usersList;

 public:
  Admin(const string& name, const string& identifier, const string& password,
        LinkedList<User>* usersList,
        LinkedList<Train>* trainsList,
        LinkedList<Ticket>* ticketsList)
      : User(name, identifier, password, ADMIN, trainsList, ticketsList) {
    _usersList = usersList;
  }

  // void createTrain(const string &id, const size_t maxSize, const double price, const string &departureTime) {
  // }

  // void displayAllTickets() {
  // }

  // void displayAllUsers() {
  // }

  // string id() {}

  // void checkFreeSeats() {
  // }

  // void print() {
  // }
};

//
// MARK: FREESEATSSTACK
//

class FreeSeatsStack {
  Node<size_t>* _top;
  size_t _maxSize;
  size_t _size;

 public:
  FreeSeatsStack() {
    _maxSize = 0;
    _size = 0;
    _top = nullptr;
  }

  explicit FreeSeatsStack(const size_t maxSize) {
    _maxSize = maxSize;
    _size = 0;
    _top = nullptr;
  }

  // bool isEmpty() {}

  // Node<size_t>& top() {}

  size_t size() const {
    return _size;
  }

  size_t maxSize() const {
    return _maxSize;
  }

  // void push(size_t seatNum) {
  // }

  // void pop() {
  // }
};

//
// MARK: WAITINGLISTQUEUE
//

class WaitingListQueue {
  Node<User>* _first;
  Node<User>* _last;
  size_t _length;

 public:
  WaitingListQueue() {
    _first = _last = nullptr;
    _length = 0;
  }

  size_t length() const {
    return _length;
  }

  // bool isEmpty() {}

  // void enqueue(User *user) {
  // }

  // void dequeue() {
  // }
};

//
// MARK: TRAIN
//

class Train {
  FreeSeatsStack _freeSeatsStack;
  string _id;
  double _price;
  string _departureTime;

 public:
  Train(const string& id, const size_t maxSize, const double price, const string& departureTime) {
    const FreeSeatsStack fss(maxSize);

    _freeSeatsStack = fss;
    _price = price;
    _id = id;
    _departureTime = departureTime;
  }

  string identifier() const {
    return _id;
  }

  // void checkFreeSeats() const {
  // }

  void print() const {
    cout
        << fixed << setprecision(2)
        << "Train " << _id

        << "\n\nDeparture Time: " + _departureTime
        << "\nTicket Price: " << _price
        << endl;
  }
};

//
// MARK: TICKET
//

class Ticket {
  string _id;
  const User* _user;
  const Train* _train;
  size_t _seatNum;

 public:
  Ticket(const Train* train, const size_t& seatNum, const User* user, const string& username) {
    _user = user;
    _train = train;
    _id = _train->identifier() + "-" + _user->identifier();
    _seatNum = seatNum;
  }

  // string userId() {}

  // string trainId() {}

  // size_t seatNum() {}

  string identifier() const {
    return _id;
  }

  // void print() {
  // }
};

//
// MARK: AUTHSERVICE
//

class AuthService {
  LinkedList<User> _usersList;
  User* _loggedInUser;

 public:
  AuthService() {
    _loggedInUser = nullptr;
  }

  User* loggedInUser() const {
    return _loggedInUser;
  }

  void setLoggedInUser(User* loggedInUser) {
    _loggedInUser = loggedInUser;
  }

  void login(const string& identifier, const string& password) {
    User* user = _usersList.find(identifier);

    if (!user || !user->isValidPassword(password)) {
      cout << "\n\nInvalid Credentials!";
    } else {
      _loggedInUser = user;
      cout << "\n\nWelcome, " << user->name();
    }
  }

  void signup(const string& name, const string& identifier, const string& password, LinkedList<Train>& trainsList,
              LinkedList<Ticket>& ticketsList) {
    auto* newUser = new Passenger(name, identifier, password, &trainsList, &ticketsList);

    _usersList.add(newUser);

    cout << "\n\nAccount Created Successfully!";
  }

  void logout() {
    _loggedInUser = nullptr;
    cout << "\n\nLogged Out Successfully!";
  }

  LinkedList<User>* usersList() {
    return &_usersList;
  }
};

//
// MARK: APP
//

class App {
  AuthService _authService;
  LinkedList<Ticket> _ticketsList;
  LinkedList<Train> _trainsList;
  LinkedList<User>* _usersList;

 public:
  App() {
    _usersList = _authService.usersList();
  }

  User* loggedInUser() const {
    return _authService.loggedInUser();
  }

  void printTitle(const string& title) {
    const string underline(title.length(), '=');

    cout << title + '\n' + underline + "\n\n";
  }

  void initiateAppData() {
    auto* admin = new Admin("Sebastian", "admin@local.io", "test1234", _usersList, &_trainsList, &_ticketsList);
    _usersList->add(admin);

    auto* passenger = new Passenger("Alex", "alex@test.io", "test1234", &_trainsList, &_ticketsList);
    _usersList->add(passenger);

    for (size_t i = 1; i <= 15; i++) {
      Train* newTrain = new Train(string("ISM-") + to_string(i), 20 * i, 100 * i, string("13/12/2025 08:00PM"));
      _trainsList.add(newTrain);
    }

    _authService.setLoggedInUser(passenger);
  }

  void bootstrap() {
    bool isRunning = true;
    const string SEPARATOR = "\n\n----------------------------------------------------------------------\n\n\n";
    int userChoice;

    initiateAppData();

    cout << boolalpha;

    cout << endl
         << endl;
    printTitle("Welcome to the Railway Reservation System!");
    cout << endl;

    while (isRunning) {
      cout << (!!loggedInUser()
                   ? loggedInUser()->name() + (loggedInUser()->role() == ADMIN ? " (Admin)" : "")
                   : "NOT Logged In!")
           << "\n\n"
           << "Choose One of the Following Options:\n";

      if (!loggedInUser()) {
        cout
            << " 1: Log In\n"
            << " 2: Sign Up\n"
            << "-1: Quit"

            << "\n\nYour Choice: ";

        cin >> userChoice;

        if (cin.fail()) {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (userChoice) {
          case 1: {
            string email, password;

            cout << endl
                 << endl;

            printTitle("Log In Form");

            cout << "Email: ";
            cin >> email;

            cout << "Password: ";
            cin >> password;

            _authService.login(email, password);

            break;
          }

          case 2: {
            string name, email, password, confirmPassword;
            bool firstTry = true;
            bool isEmailTaken = false;

            cout << endl
                 << endl;

            printTitle("Sign Up Form");

            cout << "Name: ";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, name);

            do {
              if (isEmailTaken) {
                cout << "\nThat Email Address is Already Taken!" << endl;
              }

              cout << "\nEmail: ";
              cin >> email;

              isEmailTaken = !!_usersList->find(email);
            } while (isEmailTaken);

            do {
              if (!firstTry)
                cout << "\nPasswords Do NOT Match! Try Again!"
                     << endl
                     << endl;

              cout << "\nPassword:              ";
              cin >> password;

              cout << "Confirm your Password: ";
              cin >> confirmPassword;

              firstTry = false;
            } while (password != confirmPassword);

            _authService.signup(name, email, password, _trainsList, _ticketsList);

            break;
          }

          case -1: {
            isRunning = false;

            break;
          }

          default: {
            cout << "\nInvalid Option! Try Again!";
          }
        }
      } else if (loggedInUser()->role() == PASSENGER) {
        cout << " 1: View All Trains"
             << endl
             << " 2: Reserve a Ticket"
             << endl
             << " 3: Cancel Your Ticket"
             << endl
             << " 4: View Your Ticket"
             << endl
             << " 5: View Your Personal Information"
             << endl
             << " 6: Log Out"
             << endl
             << "-1: Quit"
             << endl
             << endl
             << "Your Choice: ";

        cin >> userChoice;

        if (cin.fail()) {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (userChoice) {
          case 1: {
            cout << '\n';
            loggedInUser()->displayTrains();
            break;
          }

          case 2: {
            // CAN'T RUN CHILD FUNCTIONS
            break;
          }

          case 3: {
            break;
          }

          case 4: {
            break;
          }

          case 5: {
            break;
          }

          case 6: {
            _authService.logout();

            break;
          }

          case -1: {
            isRunning = false;
            break;
          }

          default: {
            cout << "\nInvalid Option! Try Again!";
          }
        }
      } else {
        cout << " 1: View All Trains"
             << endl
             << " 2: Create a New Train"
             << endl
             << " 3: View All Tickets"
             << endl
             << " 4: View All Users"
             << endl
             << " 5: Check Your Personal Information"
             << endl
             << " 6: Log Out"
             << endl
             << "-1: Quit"
             << endl
             << endl
             << "Your Choice: ";

        cin >> userChoice;

        switch (userChoice) {
          case 1: {
            break;
          }

          case 2: {
            break;
          }

          case 3: {
            break;
          }

          case 4: {
            break;
          }

          case 5: {
            break;
          }

          case 6: {
            _authService.logout();

            break;
          }

          case -1: {
            isRunning = false;
            break;
          }

          default: {
            cout << "\nInvalid Option! Try Again!";
          }
        }
      }

      cout << endl
           << SEPARATOR;
    }

    cout << "\nThank You For Using Our Application!"
         << endl
         << endl;
  }
};

int main() {
  App app;

  app.bootstrap();

  return 0;
}
