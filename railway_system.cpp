#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

template<class T, bool canDelete = true>
class LinkedList;

template<class T, bool canDelete = true>
struct Node;

template<class T, bool canDelete = true>
class HashTable;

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

template<class T, bool canDelete>
struct Node {
  T *data;
  Node *prev;
  Node *next;

  Node(T *value) {
    data = value;
    next = prev = nullptr;
  }

  ~Node() {
    if (canDelete)
      delete data;
  }
};

//
// MARK: LINKEDLIST
//

template<class T, bool canDelete>
class LinkedList {
  Node<T, canDelete> *head;
  size_t _length;

public:
  LinkedList() {
    head = nullptr;
    _length = 0;
  }

  size_t length() { return _length; }

  bool isEmpty() { return (!head || _length == 0); }

  void add(T *value) {
    Node<T, canDelete> *newNode = new Node<T, canDelete>(value);

    if (isEmpty()) {
      head = newNode;
    } else {
      newNode->next = head;
      head->prev = newNode;

      head = newNode;
    }

    _length++;
  }

  Node<T, canDelete> *find(const string &identifier) {
    if (isEmpty()) {
      return nullptr;
    }

    Node<T, canDelete> *current = head;

    while (current) {
      if (current->data->identifier() == identifier)
        return current;
      current = current->next;
    }

    return nullptr;
  }

  void deleteValue(Node<T, canDelete> *node) {
    if (isEmpty()) {
      cout << "Empty List!";
      // [1], 2, 3, 4, 5
      // [1]
    } else if (head == node) {
      head = head->next;
      if (head)
        head->prev = nullptr;

      delete node;
      // 1, 2, 3, 4, [5]
    } else if (!node->next) {
      node->prev->next = nullptr;

      delete node;
      // 1, 2, [3], 4, 5
    } else {
      node->prev->next = node->next;
      node->next->prev = node->prev;

      delete node;
    }

    _length--;
  }

  void print() {
    if (isEmpty()) {
      cout << "Can't Print an Empty List!";
    } else {
      Node<T, canDelete> *current = head;

      cout << string(40, '=') + "\n\n";

      while (current) {
        current->data->print();

        if (current->next)
          cout << "\n\n" + string(35, '-') + "\n\n";
        else
          cout << "\n\n" + string(40, '=');

        current = current->next;
      }
    }
  }

  ~LinkedList() {
    while (head) {
      deleteValue(head);
    }
  }
};

//
// MARK: HASHTABLE
//

template<class T, bool canDelete>
class HashTable {
  LinkedList<T, canDelete> **hashesArray;
  const size_t HT_SIZE = 100;

public:
  HashTable() {
    hashesArray = new LinkedList<T, canDelete> *[HT_SIZE]{};

    for (size_t i = 0; i < HT_SIZE; i++) {
      hashesArray[i] = new LinkedList<T, canDelete>;
    }
  }

  size_t hash(const string &identifier) {
    size_t sum = 0;

    for (char c: identifier) {
      sum += c;
    }

    return sum % HT_SIZE;
  }

  void add(T *item) {
    size_t index = hash(item->identifier());

    hashesArray[index]->add(item);
  }

  void deleteValue(Node<T, canDelete> *node) {
    size_t index = hash(node->data->identifier());

    hashesArray[index]->deleteValue(node);
  }

  Node<T, canDelete> *find(const string &identifier) {
    size_t index = hash(identifier);

    return hashesArray[index]->find(identifier);
  }

  void print() {
    for (size_t i = 0; i < HT_SIZE; i++) {
      if (hashesArray[i]->isEmpty())
        continue;

      hashesArray[i]->print();
      cout << '\n';
    }
  }

  ~HashTable() {
    for (size_t i = 0; i < HT_SIZE; i++) {
      delete hashesArray[i];
    }
  }
};

//
// MARK: FREESEATSSTACK
//

int *n = new int(5);

class FreeSeatsStack {
  Node<size_t> *_top;
  size_t _maxSize;
  size_t _size;

public:
  FreeSeatsStack() {
    _maxSize = 0;
    _size = 0;
    _top = nullptr;
  }

  FreeSeatsStack(const size_t maxSize) {
    _maxSize = maxSize;
    _size = 0;
    _top = nullptr;

    for (size_t i = maxSize; i > 0; i--) {
      push(i);
    }
  }

  Node<size_t> *top() { return _top; }

  size_t size() { return _size; }

  size_t maxSize() { return _maxSize; }

  bool isEmpty() { return !_top || _size == 0; }

  void push(size_t sNum) {
    size_t *seatNum = new size_t(sNum);
    Node<size_t> *newNode = new Node<size_t>(seatNum);

    if (isEmpty()) {
      _top = newNode;
    } else {
      newNode->next = _top;
      _top = newNode;
    }

    _size++;
  }

  size_t pop() {
    if (isEmpty()) {
      cout << "Empty Stack";
      return 0;
    }

    Node<size_t> *temp = _top;
    size_t seatNum = *_top->data;

    _top = _top->next;

    delete temp;

    _size--;

    return seatNum;
  }

  ~FreeSeatsStack() {
    while (!isEmpty()) {
      pop();
    }
  }
};

//
// MARK: WAITINGLISTQUEUE
//

class WaitingListQueue {
  Node<Passenger, false> *_first;
  Node<Passenger, false> *_last;
  size_t _length;

public:
  WaitingListQueue() {
    _first = _last = nullptr;
    _length = 0;
  }

  size_t length() { return _length; }

  bool isEmpty() { return !_first || !_last || _length == 0; }

  void enqueue(Passenger *passenger) {
    Node<Passenger, false> *newNode = new Node<Passenger, false>(passenger);

    if (isEmpty()) {
      _first = _last = newNode;
    } else {
      _last->next = newNode;
      _last = newNode;
    }

    _length++;
  }

  Passenger *dequeue() {
    if (isEmpty()) {
      cout << "Empty Queue!";
      return nullptr;
    }

    Node<Passenger, false> *temp = _first;
    Passenger *passenger = _first->data;

    _first = _first->next;
    if (!_first)
      _last = nullptr;

    delete temp;

    _length--;

    return passenger;
  }

  ~WaitingListQueue() {
    while (!isEmpty()) {
      dequeue();
    }
  }
};

//
// MARK: TRAIN
//

class Train {
  FreeSeatsStack *_freeSeatsStack;
  WaitingListQueue _waitingListQueue;
  string _id;
  double _price;
  string _departureTime;
  string _destination;

public:
  Train(const string &destination, const size_t maxSize, const double price,
        const string &departureTime, const size_t index) {
    if (destination.length() < 3) {
      cout << "Destination MUST Be at Least 3 Characters Long!";
    } else {
      _freeSeatsStack = new FreeSeatsStack(maxSize);
      _price = price;
      _departureTime = departureTime;
      _destination = destination;

      for (size_t i = 0; i < 3; i++) {
        _id += toupper(destination[i]);
      }

      _id += "-" + to_string(index);
    }
  }

  string identifier() { return _id; }

  double price() { return _price; }

  FreeSeatsStack *freeSeatsStack() { return _freeSeatsStack; }

  WaitingListQueue *waitingListQueue() { return &_waitingListQueue; }

  size_t freeSeats() { return _freeSeatsStack->size(); }

  void print() {
    cout << fixed << setprecision(2) << "Train " << _id
        << "\nAvailable Seats: " << _freeSeatsStack->size() << " / "
        << _freeSeatsStack->maxSize()

        << "\n\nDestination: " + _destination
        << "\nDeparture Time: " + _departureTime << "\nTicket Price: EGP "
        << _price;
  }

  ~Train() { delete _freeSeatsStack; }
};

//
// MARK: USER
//

enum UserRole { PASSENGER, ADMIN };

class User {
  string _identifier;
  string _password;
  UserRole _role;

protected:
  LinkedList<Train> *_trainsList;
  LinkedList<Ticket> *_ticketsList;
  string _name;
  string _id;

public:
  User(const string &name, const string &identifier, const string &password,
       const UserRole role, LinkedList<Train> *trainsList,
       LinkedList<Ticket> *ticketsList) {
    static size_t postfix = 1;

    _identifier = identifier;
    _password = password;
    _role = role;
    _name = name;
    _trainsList = trainsList;
    _ticketsList = ticketsList;

    for (size_t i = 0; i < 3; i++) {
      _id += toupper(name[i]);
    }

    _id += '-' + to_string(postfix);

    postfix++;
  }

  UserRole role() { return _role; }

  string identifier() { return _identifier; }

  string name() { return _name; }

  bool isValidPassword(const string &password) { return password == _password; }

  void displayAllTrains() { _trainsList->print(); }

  void print() {
    cout << "Name: " << _name << (_role == ADMIN ? " (ADMIN)" : "")
        << "\nEmail: " << _identifier << "\nID: " << _id;
  }
};

//
// MARK: TICKET
//

class Ticket {
  string _id;
  Train *_train;
  size_t _seatNum;
  string _userName;

public:
  Ticket(Train *train, const size_t seatNum, const string &userId,
         const string &userName) {
    _train = train;
    _id = _train->identifier() + '-' + userId;
    _seatNum = seatNum;
    _userName = userName;
  }

  string userId() {
    bool isDashPassed = false;
    string id;

    for (size_t i = 0; i < _id.length(); i++) {
      if (isDashPassed)
        id += _id[i];
      if (_id[i] == '-')
        isDashPassed = true;
    }

    return id;
  }

  string trainId() { return _train->identifier(); }

  size_t seatNum() { return _seatNum; }

  string identifier() { return _id; }

  void print() {
    cout << "Name: " << _userName << "\n\nTrain: " << _train->identifier()
        << "\nPrice: EGP " << _train->price() << "\nTicket ID: " << _id
        << endl;
  }
};

//
// MARK: PASSENGER
//

class Passenger : public User {
  LinkedList<Ticket, false> _reservedTickets;

public:
  Passenger(const string &name, const string &identifier,
            const string &password, LinkedList<Train> *trainsList,
            LinkedList<Ticket> *ticketsList)
    : User(name, identifier, password, PASSENGER, trainsList, ticketsList) {
  }

  void reserveTicket(const string &trainId) {
    Node<Train> *foundTrainNode = _trainsList->find(trainId);
    Train *foundTrain = nullptr;

    if (foundTrainNode) {
      foundTrain = foundTrainNode->data;
    }

    cout << "\n";
    if (_reservedTickets.find(trainId + '-' + _id)) {
      cout << "You Already Have a Ticket for this Train!";
    } else if (!foundTrain) {
      cout << "Unknown Train ID!";
    } else if (foundTrain->freeSeatsStack()->isEmpty()) {
      foundTrain->waitingListQueue()->enqueue(this);

      cout << "Train is Full! You Were Added to the Waiting List!";
    } else {
      size_t seatNum = foundTrain->freeSeatsStack()->pop();

      Ticket *newTicket = new Ticket(foundTrain, seatNum, _id, _name);

      _reservedTickets.add(newTicket);
      _ticketsList->add(newTicket);

      cout << "Ticket Reserved Successfully!";
    }
  }

  void cancelTicket(const string &trainId) {
    string ticketId = trainId + '-' + _id;
    Node<Ticket, false> *foundReservedTicket = _reservedTickets.find(ticketId);

    if (!foundReservedTicket) {
      cout << "\nYou Have No Tickets on this Train!";
    } else {
      char userInput;

      cout << "\nAre You Sure You Want to Cancel Your Reservation on this "
          "Train?\nThis Action is Destructive! (Y/N) ";
      cin >> userInput;
      cin.ignore(numeric_limits<streamsize>::max(), '\n');

      cout << "\n";

      switch (userInput) {
        case 'Y':
        case 'y': {
          Train *train =
              _trainsList->find(foundReservedTicket->data->trainId())->data;
          Node<Ticket> *foundTicket = _ticketsList->find(ticketId);

          WaitingListQueue *waitingList = train->waitingListQueue();

          train->freeSeatsStack()->push(foundReservedTicket->data->seatNum());

          cout << "Checking Waiting List...\n";

          if (!waitingList->isEmpty()) {
            Passenger *nextPassenger = waitingList->dequeue();

            cout << "Passing the Seat to the Next Passenger...";
            nextPassenger->reserveTicket(trainId);
          } else {
            cout << "Waiting List is Empty!";
          }

          _reservedTickets.deleteValue(foundReservedTicket);
          _ticketsList->deleteValue(foundTicket);

          cout << "\n\nYour Ticket was Cancelled Successfully!";
          break;
        }

        case 'N':
        case 'n': {
          cout << "Action Aborted!";
          break;
        }

        default: {
          cout << "Invalid Input!";
        }
      }
    }
  }

  void displayTickets() { _reservedTickets.print(); }

  void print() {
    User::print();

    cout << "\n\nReserved Tickets: " << _reservedTickets.length();
  }
};

//
// MARK: ADMIN
//

class Admin : public User {
  HashTable<Passenger> *_passengersHT;
  LinkedList<Admin> *_adminsList;

public:
  Admin(const string &name, const string &identifier, const string &password,
        HashTable<Passenger> *passengersHT, LinkedList<Admin> *adminsList,
        LinkedList<Train> *trainsList, LinkedList<Ticket> *ticketsList)
    : User(name, identifier, password, ADMIN, trainsList, ticketsList) {
    _passengersHT = passengersHT;
    _adminsList = adminsList;
  }

  void createTrain(const string &destination, const size_t maxSize,
                   const double price, const string &departureTime,
                   size_t code) {
    Train *newTrain =
        new Train(destination, maxSize, price, departureTime, code);

    _trainsList->add(newTrain);

    cout << "\n\nTrain Created Successfully!";
  }

  void displayAllTickets() { _ticketsList->print(); }

  void displayAllUsers() {
    cout << "Admins:\n\n";
    _adminsList->print();

    cout << "\n\n\nPassengers:\n\n";
    _passengersHT->print();
  }
};

//
// MARK: AUTHSERVICE
//

class AuthService {
  HashTable<Passenger> _passengersHT;
  LinkedList<Admin> _adminsList;
  string _userId;

public:
  string userId() { return _userId; }

  HashTable<Passenger> *passengersHT() { return &_passengersHT; }

  LinkedList<Admin> *adminsList() { return &_adminsList; }

  void setLoggedInUser(const string &userId) { _userId = userId; }

  void findUser(Admin **admin, Passenger **passenger,
                const string &identifier) {
    *passenger = nullptr;
    *admin = nullptr;

    Node<Passenger> *passengerNode = _passengersHT.find(identifier);

    if (passengerNode)
      *passenger = passengerNode->data;

    if (!*passenger) {
      Node<Admin> *adminNode = _adminsList.find(identifier);
      if (adminNode)
        *admin = adminNode->data;
    }
  }

  bool isEmailTaken(const string &identifier) {
    Passenger *passenger = nullptr;
    Admin *admin = nullptr;

    Node<Passenger> *passengerNode = _passengersHT.find(identifier);

    if (passengerNode)
      passenger = passengerNode->data;

    if (!passenger) {
      Node<Admin> *adminNode = _adminsList.find(identifier);
      if (adminNode)
        admin = adminNode->data;
    }

    return (passenger || admin);
  }

  void login(const string &identifier, const string &password) {
    Passenger *passenger = nullptr;
    Admin *admin = nullptr;

    findUser(&admin, &passenger, identifier);

    if (passenger && passenger->isValidPassword(password)) {
      _userId = passenger->identifier();
      cout << "\n\nWelcome, " << passenger->name() << '!';
    } else if (admin && admin->isValidPassword(password)) {
      _userId = admin->identifier();
      cout << "\n\nWelcome, " << admin->name() << '!';
    } else {
      cout << "\n\nInvalid Credentials!";
    }
  }

  void signup(const string &name, const string &identifier,
              const string &password, LinkedList<Train> *trainsList,
              LinkedList<Ticket> *ticketsList) {
    Passenger *newPassenger =
        new Passenger(name, identifier, password, trainsList, ticketsList);

    _passengersHT.add(newPassenger);

    cout << "\n\nAccount Created Successfully!";
  }

  void logout(Admin **admin, Passenger **passenger) {
    *admin = nullptr;
    *passenger = nullptr;
    _userId = "";
    cout << "Logged Out Successfully!";
  }
};

//
// MARK: APP
//

class App {
  AuthService _authService;
  LinkedList<Ticket> _ticketsList;
  LinkedList<Train> _trainsList;
  HashTable<Passenger> *_passengersHT;
  LinkedList<Admin> *_adminsList;

public:
  App() {
    _passengersHT = _authService.passengersHT();
    _adminsList = _authService.adminsList();
  }

  string userId() { return _authService.userId(); }

  void printTitle(const string &title) {
    const string underline(title.length(), '=');

    cout << title + '\n' + underline + "\n\n";
  }

  void renderLoggedInStatus(Admin *admin, Passenger *passenger) {
    if (admin && !passenger) {
      cout << admin->name() + " ( ADMIN )";
    } else if (passenger && !admin) {
      cout << passenger->name();
    } else {
      cout << "NOT Logged In!";
    }

    cout << "\n\n"
        << "Choose One of the Following Options:\n";
  }

  void validateUserChoice(char &userChoice) {
    string rawUserChoice;

    cin >> rawUserChoice;
    userChoice =
        rawUserChoice.length() != 1 ? 'z' : tolower(rawUserChoice.at(0));
  }

  void initiateAppData() {
    Admin *admin =
        new Admin("Sebastian", "admin@local.io", "test1234", _passengersHT,
                  _adminsList, &_trainsList, &_ticketsList);
    _adminsList->add(admin);

    Passenger *passenger = new Passenger("Alex", "alex@test.io", "test1234",
                                         &_trainsList, &_ticketsList);
    _passengersHT->add(passenger);

    for (size_t i = 1; i <= 15; i++) {
      Train *newTrain =
          new Train("Ismailia", 20 * i, 125.25 * i, "21/10/2025 09:00AM", i);
      _trainsList.add(newTrain);
    }

    // _trainsList.add(new Train("Ras Sudr", 1, 230, "21/10/2025 09:00AM",
    // 500)); passenger->reserveTicket("RAS-500");

    // Passenger *test2 =
    //     new Passenger("Ryan", "123", "123", &_trainsList, &_ticketsList);
    // _passengersHT->add(test2);
    // test2->reserveTicket("RAS-500");

    // _authService.setLoggedInUser(passenger->identifier());
  }

  void bootstrap() {
    bool isRunning = true;
    const string SEPARATOR = "\n\n---------------------------------------------"
        "-------------------------\n\n\n";
    char userChoice;

    initiateAppData();

    cout << endl << endl;
    printTitle("Welcome to the Railway Reservation System!");
    cout << endl;

    while (isRunning) {
      Passenger *passenger = nullptr;
      Admin *admin = nullptr;

      if (!userId().empty()) {
        _authService.findUser(&admin, &passenger, userId());
      }

      renderLoggedInStatus(admin, passenger);

      //
      // MARK: NO USER UI
      //
      if (userId().empty()) {
        cout << "1: Log In"
            << "\n2: Sign Up"
            << "\nq: Quit"

            << "\n\nYour Choice: ";

        validateUserChoice(userChoice);

        switch (userChoice) {
          case '1': {
            string email, password;

            cout << endl << endl;

            printTitle("Log In Form");

            cout << "Email: ";
            cin >> email;

            cout << "Password: ";
            cin >> password;

            _authService.login(email, password);

            break;
          }

          case '2': {
            string name, email, password, confirmPassword;
            bool firstTry = true;
            bool isEmailTaken = false;

            cout << endl << endl;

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

              isEmailTaken = _authService.isEmailTaken(email);
            } while (isEmailTaken);

            do {
              if (!firstTry)
                cout << "\nPasswords Do NOT Match! Try Again!" << endl << endl;

              cout << "\nPassword:              ";
              cin >> password;

              cout << "Confirm your Password: ";
              cin >> confirmPassword;

              firstTry = false;
            } while (password != confirmPassword);

            _authService.signup(name, email, password, &_trainsList,
                                &_ticketsList);

            break;
          }

          case 'q': {
            isRunning = false;

            break;
          }

          default: {
            cout << "\nInvalid Option! Try Again!";
          }
        }

        //
        // MARK: PASSENGER UI
        //
      } else if (passenger && !admin) {
        cout << "1: View All Trains"
            << "\n2: Reserve a Ticket"
            << "\n3: Cancel a Ticket"
            << "\n4: View Your Tickets"
            << "\n5: View Your Personal Information"
            << "\n6: Log Out"
            << "\nq: Quit"

            << "\n\nYour Choice: ";

        validateUserChoice(userChoice);

        cout << endl;

        switch (userChoice) {
          case '1': {
            passenger->displayAllTrains();

            break;
          }

          case '2': {
            string trainId;

            cout << "Enter Train ID: ";
            cin >> trainId;

            passenger->reserveTicket(trainId);

            break;
          }

          case '3': {
            string trainId;

            cout << "Enter Train ID: ";
            cin >> trainId;

            passenger->cancelTicket(trainId);

            break;
          }

          case '4': {
            passenger->displayTickets();

            break;
          }

          case '5': {
            cout << string(40, '=') + "\n\n";

            passenger->print();

            cout << "\n\n" + string(40, '=');

            break;
          }

          case '6': {
            _authService.logout(&admin, &passenger);

            break;
          }

          case 'q': {
            isRunning = false;

            cout << "Goodbye, " << passenger->name() << '!';

            break;
          }

          default: {
            cout << "Invalid Option! Try Again!";
          }
        }

        //
        // ADMIN UI
        //
      } else {
        cout << "1: View All Trains"
            << "\n2: Create a New Train"
            << "\n3: View All Tickets"
            << "\n4: View All Users"
            << "\n5: Check Your Personal Information"
            << "\n6: Log Out"
            << "\nq: Quit"
            << "\n\nYour Choice: ";

        validateUserChoice(userChoice);

        cout << endl;

        switch (userChoice) {
          case '1': {
            admin->displayAllTrains();

            break;
          }

          case '2': {
            string destination, departureTime;
            double price = 0.0;
            size_t maxSize = 0, index = 0;

            printTitle("Train Creation Form");

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter the Train's Destination: ";
            getline(cin, destination);

            cout << "\nEnter the Train's Unique Digit Code: ";
            cin >> index;

            cout << "\nEnter the Train's Passenger Capacity: ";
            cin >> maxSize;

            cout << "\nEnter the Train's Departure Time in the Format "
                "[DD/MM/YYYY HH:MM(AM/PM)]: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, departureTime);

            cout << "\nEnter the Ticket's Price: ";
            cin >> price;

            admin->createTrain(destination, maxSize, price, departureTime, index);
            break;
          }

          case '3': {
            admin->displayAllTickets();

            break;
          }

          case '4': {
            admin->displayAllUsers();

            break;
          }

          case '5': {
            cout << string(40, '=') + "\n\n";

            admin->print();

            cout << "\n\n" + string(40, '=');

            break;
          }

          case '6': {
            _authService.logout(&admin, &passenger);

            break;
          }

          case 'q': {
            isRunning = false;

            cout << "Goodbye, " << admin->name() << '!';

            break;
          }

          default: {
            cout << "\nInvalid Option! Try Again!";
          }
        }
      }

      cout << endl << SEPARATOR;
    }

    cout << "Thank You For Using Our Application!" << endl << endl;
  }
};

int main() {
  App app;

  app.bootstrap();

  return 0;
}
