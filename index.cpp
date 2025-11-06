#include "my_all.hpp"
using namespace std;

#define CURR_YEAR 2025

//file handling ke liye

const string USERS_FILE = "users.dat";
const string COURSES_FILE = "courses.dat";
const string DEPTS_FILE = "departments.dat";
const string HOSTELS_FILE = "hostels.dat";
const string LIBRARY_FILE = "library.dat";
const string FINANCE_FILE = "finance.dat";
const string COMPLAINTS_FILE = "complaints.dat";

//baar baar character pe for loop nhi lgana pdega

static inline std::string trim(const std::string &s) {
    size_t a = 0;
    while (a < s.size() && isspace((unsigned char)s[a])) ++a;
    size_t b = s.size();
    while (b > a && isspace((unsigned char)s[b-1])) --b;
    return s.substr(a, b-a);
}

static inline std::string toUpper(const std::string &s) {
    string out; out.reserve(s.size());
    for (char c : s) out.push_back((char)toupper((unsigned char)c));
    return out;
}

static inline std::string toLower(const std::string &s) {
    string out; out.reserve(s.size());
    for (char c : s) out.push_back((char)tolower((unsigned char)c));
    return out;
}

// dat files me delimiter is | ; to like agar koi naam Aditya|Mishra daal diya to crash..

static inline string sanitizeField(const string &s) {
    string out = s;
    for (char &c : out) if (c == '|') c = ' ';
    return out;
}

// splitting by pipe (delim)

static vector<string> split(const string &s, char delim='|') {
    vector<string> out;
    string cur;
    for (char c : s) {
        if (c == delim) { out.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

// chatgpt

static inline bool try_parse_int(const string& s, int& out) {
    try { size_t i; int v = stoi(trim(s), &i); if (i != trim(s).size()) return false; out = v; return true; }
    catch(...) { return false; }
}
static inline bool try_parse_long(const string& s, long& out) {
    try { size_t i; long v = stol(trim(s), &i); if (i != trim(s).size()) return false; out = v; return true; }
    catch(...) { return false; }
}
static inline bool try_parse_double(const string& s, double& out) {
    try { size_t i; double v = stod(trim(s), &i); if (i != trim(s).size()) return false; out = v; return true; }
    catch(...) { return false; }
}
static inline int parse_int_or(const string& s, int def) { int v; return try_parse_int(s, v) ? v : def; }
static inline long parse_long_or(const string& s, long def) { long v; return try_parse_long(s, v) ? v : def; }
static inline double parse_double_or(const string& s, double def) { double v; return try_parse_double(s, v) ? v : def; }

//chatgpt done

long nextId() {
    static long counter = 1000;
    return ++counter;
}

enum class ComplaintStatus { OPEN, IN_PROGRESS, RESOLVED };

//MAIN CLASSES!!!

class User {
protected:
    long id;
    string name;
    string email;
    string password_obf;
    static string obfuscate(const string &pw) {
        string r(pw.rbegin(), pw.rend());
        for (char &c : r) c = (char)(c ^ 0x2A); //fixed val.. so not exactly encrypted but atleast hidden
        return r;
    }
public:
    User(): id(0) {}
    User(long id_, const string &name_, const string &email_, const string &pw_):
        id(id_), name(name_), email(email_), password_obf(obfuscate(pw_)) {}

    virtual ~User() = default;

    long getId() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    virtual string getType() const = 0;

    bool checkPassword(const string &pw) const {
        return password_obf == obfuscate(pw);
    }

    void setPassword(const string &pw) { password_obf = obfuscate(pw); }

    virtual string serialize() const {
        string s = to_string(id) + "|" + getType() + "|" + sanitizeField(name) + "|" + sanitizeField(email) + "|" + password_obf;
        return s;
    }

    virtual void deserializeFields(const vector<string> &parts) {
        if (parts.size() >= 5) {
            id = stol(parts[0]);
            name = parts[2];
            email = parts[3];
            password_obf = parts[4];
        }
    }

    virtual void displayProfile() const {
        cout << "PROFILE DATA : "<<endl<<endl;
        cout << "Type : " << getType() << endl;
        cout << "ID   : " << id << endl;
        cout << "Name : " << name << endl;
        cout << "Email: " << email << endl;
    }
};

class Student : public User {
    string studentId;
    string department;
    int year;
    bool inHostel;
    int roomNumber;
    vector<string> coursesEnrolled;
public:
    Student(): User(), studentId(""), department(""), year(0), inHostel(false), roomNumber(-1) {}
    Student(long id_, const string &name_, const string &email_, const string &pw_,
            const string &studentId_, const string &dept_, int year_, bool hostel_, int room_):
            User(id_, name_, email_, pw_), studentId(studentId_), department(dept_), year(year_), inHostel(hostel_), roomNumber(room_) {}

    string getType() const override { return "Student"; }

    void enrollCourse(const string &courseCode) {
        for (auto &c : coursesEnrolled) if (c == courseCode) { cout << "Already enrolled in " << courseCode << endl; return; }
        coursesEnrolled.push_back(courseCode);
        cout << "Enrolled in " << courseCode << endl;
    }
    void dropCourse(const string &courseCode) {
        auto it = find(coursesEnrolled.begin(), coursesEnrolled.end(), courseCode);
        if (it == coursesEnrolled.end()) { cout << "Not enrolled in " << courseCode << endl; return; }
        coursesEnrolled.erase(it);
        cout << "Dropped " << courseCode << endl;
    }
    const vector<string>& getEnrolledCourses() const { return coursesEnrolled; }

    void assignHostel(bool h, int room) { inHostel = h; roomNumber = room; }

    string serialize() const override {
        string base = User::serialize();
        string courses;
        for (size_t i=0;i<coursesEnrolled.size();++i) {
            if (i) courses += ",";
            courses += coursesEnrolled[i];
        }
        string s = base + "|" + studentId + "|" + department + "|" + to_string(year) + "|" + (inHostel ? "1" : "0") + "|" + to_string(roomNumber) + "|" + courses;
        return s;
    }

    void deserializeFields(const vector<string> &parts) override {
        User::deserializeFields(parts);
        if (parts.size() >= 11) {
            studentId = parts[5];
            department = parts[6];
            year = parse_int_or(parts[7], 0);
            inHostel = (parts[8] == "1");
            roomNumber = parse_int_or(parts[9], -1);

            coursesEnrolled.clear();
            string cs = parts[10];
            if (!cs.empty()) {
                string cur;
                for (char ch : cs) {
                    if (ch == ',') { coursesEnrolled.push_back(cur); cur.clear(); }
                    else cur.push_back(ch);
                }
                if (!cur.empty()) coursesEnrolled.push_back(cur);
            }
        }
    }

    void displayProfile() const override {
        User::displayProfile();
        cout << "StudentID: " << studentId << endl;
        cout << "Department: " << department << "  Year: " << year << endl;
        cout << "Hostel: " << (inHostel ? "Yes" : "No") << "  Room#: " << (roomNumber>=0?to_string(roomNumber):"N/A") << endl;
        cout << "Courses enrolled: ";
        if (coursesEnrolled.empty()) cout << "(none)";
        else {
            for (size_t i=0;i<coursesEnrolled.size();++i) {
                if (i) cout << ", ";
                cout << coursesEnrolled[i];
            }
        }
        cout << endl;
    }

    string getStudentId() const { return studentId; }
    string getDepartment() const { return department; }
    int getYear() const { return year; }
    bool isInHostel() const { return inHostel; }
    int getRoomNumber() const { return roomNumber; }
};

class Faculty : public User {
    string designation;
    string department;
    vector<string> coursesTaught;
public:
    Faculty(): User(), designation(""), department("") {}
    Faculty(long id_, const string &name_, const string &email_, const string &pw_, const string &desig_, const string &dept_):
        User(id_, name_, email_, pw_), designation(desig_), department(dept_) {}

    string getType() const override { return "Faculty"; }

    void assignCourse(const string &code) {
        for (auto &c : coursesTaught) if (c == code) return;
        coursesTaught.push_back(code);
    }

    string serialize() const override {
        string base = User::serialize();
        string ct;
        for (size_t i=0;i<coursesTaught.size();++i) {
            if (i) ct += ",";
            ct += coursesTaught[i];
        }
        string s = base + "|" + sanitizeField(designation) + "|" + sanitizeField(department) + "|" + ct;
        return s;
    }

    void deserializeFields(const vector<string> &parts) override {
        User::deserializeFields(parts);
        if (parts.size() >= 8) {
            designation = parts[5];
            department = parts[6];
            coursesTaught.clear();
            string cs = parts[7];
            if (!cs.empty()) {
                string cur;
                for (char ch : cs) {
                    if (ch==',') { coursesTaught.push_back(cur); cur.clear(); }
                    else cur.push_back(ch);
                }
                if (!cur.empty()) coursesTaught.push_back(cur);
            }
        }
    }

    void displayProfile() const override {
        User::displayProfile();
        cout << "Designation: " << designation << endl;
        cout << "Department: " << department << endl;
        cout << "Courses taught: ";
        if (coursesTaught.empty()) cout << "(none)";
        else {
            for (size_t i=0; i<coursesTaught.size(); ++i) {
                if (i) cout<<", ";
                cout << coursesTaught[i];
            }
        }
        cout << endl;
    }

    const vector<string>& getCoursesTaught() const { return coursesTaught; }
};

class Admin : public User {
    bool superAdmin;
public:
    Admin(): User(), superAdmin(false) {}
    Admin(long id_, const string &name_, const string &email_, const string &pw_, bool super_):
        User(id_, name_, email_, pw_), superAdmin(super_) {}

    string getType() const override { return "Admin"; }

    string serialize() const override {
        string base = User::serialize();
        return base + "|" + (superAdmin ? "1" : "0");
    }

    void deserializeFields(const vector<string> &parts) override {
        User::deserializeFields(parts);
        if (parts.size() >= 6) {
            superAdmin = (parts[5] == "1");
        }
    }

    void displayProfile() const override {
        User::displayProfile();
        cout << "Super Admin: " << (superAdmin ? "Yes" : "No") << endl;
    }
};

class Department {
    string name;
    string code;
    vector<long> facultyIds;
    vector<long> studentIds;
    vector<string> courseCodes;
public:
    Department(): name(""), code("") {}
    Department(const string &name_, const string &code_): name(name_), code(toUpper(code_)) {}

    string serialize() const {
        string facs;
        for (size_t i=0;i<facultyIds.size();++i) {
            if (i) facs += ",";
            facs += to_string(facultyIds[i]);
        }
        string studs;
        for (size_t i=0;i<studentIds.size();++i) {
            if (i) studs += ",";
            studs += to_string(studentIds[i]);
        }
        string cs;
        for (size_t i=0;i<courseCodes.size();++i) {
            if (i) cs += ",";
            cs += courseCodes[i];
        }
        string s = code + "|" + sanitizeField(name) + "|" + facs + "|" + studs + "|" + cs;
        return s;
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 5) {
            code = p[0];
            name = p[1];
            facultyIds.clear();
            studentIds.clear();
            courseCodes.clear();
            
if (!p[2].empty()) {
    string cur;
    for (char c : p[2]) {
        if (c==',') { long v; if (try_parse_long(cur, v)) facultyIds.push_back(v); cur.clear(); }
        else cur.push_back(c);
    }
    long v; if (try_parse_long(cur, v)) facultyIds.push_back(v);
}

            if (!p[3].empty()) {
                string cur; for (char c:p[3]) { if (c==',') { studentIds.push_back(stol(cur)); cur.clear(); } else cur.push_back(c); } if (!cur.empty()) studentIds.push_back(stol(cur));
            }
            if (!p[4].empty()) {
                string cur; for (char c:p[4]) { if (c==',') { courseCodes.push_back(cur); cur.clear(); } else cur.push_back(c); } if (!cur.empty()) courseCodes.push_back(cur);
            }
        }
    }

    string getCode() const { return code; }
    string getName() const { return name; }
    void addFaculty(long fid) { if (find(facultyIds.begin(), facultyIds.end(), fid) == facultyIds.end()) facultyIds.push_back(fid); }
    void addStudent(long sid) { if (find(studentIds.begin(), studentIds.end(), sid) == studentIds.end()) studentIds.push_back(sid); }
    void addCourse(const string &cc) { if (find(courseCodes.begin(), courseCodes.end(), cc) == courseCodes.end()) courseCodes.push_back(cc); }

    const vector<string>& getCourses() const { return courseCodes; }
    const vector<long>& getStudents() const { return studentIds; }
    const vector<long>& getFaculty() const { return facultyIds; }

    void display() const {
        cout << "Department: " << code << " - " << name << endl;
        cout << "Faculty IDs: ";
        if (facultyIds.empty()) cout << "(none)";
        else { for (size_t i=0;i<facultyIds.size();++i) { if (i) cout<<", "; cout<<facultyIds[i]; } }
        cout << "\nStudents: ";
        if (studentIds.empty()) cout << "(none)";
        else { for (size_t i=0;i<studentIds.size();++i) { if (i) cout<<", "; cout<<studentIds[i]; } }
        cout << "\nCourses: ";
        if (courseCodes.empty()) cout << "(none)";
        else { for (size_t i=0;i<courseCodes.size();++i) { if (i) cout<<", "; cout<<courseCodes[i]; } }
        cout << endl;
    }
};

class Course {
    string code;
    string title;
    long facultyInCharge;
    vector<long> enrolledStudents; 
    string schedule; 
public:
    Course(): code(""), title(""), facultyInCharge(0), schedule("") {}
    Course(const string &c, const string &t): code(c), title(t), facultyInCharge(0), schedule("") {}

    string getCode() const { return code; }
    string getTitle() const { return title; }
    void setFaculty(long fid) { facultyInCharge = fid; }
    long getFaculty() const { return facultyInCharge; }
    void setSchedule(const string &s) { schedule = s; }

    bool enroll(long studentId) {
        if (find(enrolledStudents.begin(), enrolledStudents.end(), studentId) != enrolledStudents.end()) return false;
        enrolledStudents.push_back(studentId);
        return true;
    }
    bool removeStudent(long studentId) {
        auto it = find(enrolledStudents.begin(), enrolledStudents.end(), studentId);
        if (it == enrolledStudents.end()) return false;
        enrolledStudents.erase(it);
        return true;
    }

    string serialize() const {
        string s = code + "|" + sanitizeField(title) + "|" + to_string(facultyInCharge) + "|" + schedule + "|";
        for (size_t i=0;i<enrolledStudents.size();++i) {
            if (i) s += ",";
            s += to_string(enrolledStudents[i]);
        }
        return s;
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 5) {
            code = p[0];
            title = p[1];
            facultyInCharge = parse_long_or(p[2], 0);
            schedule = p[3];
            enrolledStudents.clear();
            if (!p[4].empty()) {
                string cur;
                for (char ch : p[4]) {
                    if (ch == ',') { enrolledStudents.push_back(stol(cur)); cur.clear(); }
                    else cur.push_back(ch);
                }
                if (!cur.empty()) enrolledStudents.push_back(stol(cur));
            }
        }
    }

    void display() const {
        cout << "Course: " << code << " - " << title << endl;
        cout << "Faculty in charge ID: " << facultyInCharge << endl;
        cout << "Schedule: " << schedule << endl;
        cout << "Enrolled students: ";
        if (enrolledStudents.empty()) cout << "(none)";
        else { for (size_t i=0;i<enrolledStudents.size();++i) { if (i) cout << ", "; cout << enrolledStudents[i]; } }
        cout << endl;
    }
    const vector<long>& getEnrolled() const { return enrolledStudents; }
};

class Room {
    int number;
    int capacity;
    vector<long> occupants;
public:
    Room(): number(0), capacity(1) {}
    Room(int n, int c): number(n), capacity(c) {}

    int getNumber() const { return number; }
    int getCapacity() const { return capacity; }
    const vector<long>& getOccupants() const { return occupants; }

    bool addOccupant(long sid) {
        if ((int)occupants.size() >= capacity) return false;
        if (find(occupants.begin(), occupants.end(), sid) != occupants.end()) return false;
        occupants.push_back(sid);
        return true;
    }

    bool removeOccupant(long sid) {
        auto it = find(occupants.begin(), occupants.end(), sid);
        if (it == occupants.end()) return false;
        occupants.erase(it);
        return true;
    }

    string serialize() const {
        string s = to_string(number) + "," + to_string(capacity) + ",";
        for (size_t i=0;i<occupants.size();++i) {
            if (i) s += ",";
            s += to_string(occupants[i]);
        }
        return s;
    }

    void deserialize(const string &s) {
        vector<string> parts;
        string cur;
        for (char ch : s) {
            if (ch == ',') { parts.push_back(cur); cur.clear(); } else cur.push_back(ch);
        }
        parts.push_back(cur);
        if (parts.size() >= 2) {
            number = parse_int_or(parts[0], 0);
            capacity = parse_int_or(parts[1], 1);
            occupants.clear();
            for (size_t i=2;i<parts.size();++i) {
                long v; if (try_parse_long(parts[i], v)) occupants.push_back(v);
            }

        }
    }
};

class Hostel {
    string name;
    vector<Room> rooms;
public:
    Hostel() : name("") {}
    Hostel(const string &n): name(n) {}

    string getName() const { return name; }
    void addRoom(const Room &r) { rooms.push_back(r); }
    vector<Room>& getRooms() { return rooms; }

    bool allocateRoom(long studentId, int &allocatedRoom) {
        for (Room &r : rooms) {
            if (r.addOccupant(studentId)) { allocatedRoom = r.getNumber(); return true; }
        }
        return false;
    }

    bool vacateStudent(long studentId) {
        for (Room &r : rooms) {
            if (r.removeOccupant(studentId)) return true;
        }
        return false;
    }

    string serialize() const {
        string s = sanitizeField(name) + "|";
        for (size_t i=0;i<rooms.size();++i) {
            if (i) s += "#";
            s += rooms[i].serialize();
        }
        return s;
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 2) {
            name = p[0];
            rooms.clear();
            string roomsStr = p[1];
            string cur;
            for (char ch : roomsStr) {
                if (ch == '#') {
                    Room r; r.deserialize(cur); rooms.push_back(r); cur.clear();
                } else cur.push_back(ch);
            }
            if (!cur.empty()) { Room r; r.deserialize(cur); rooms.push_back(r); }
        }
    }

    void display() const {
        cout << "Hostel: " << name << endl;
        for (const Room &r : rooms) {
            cout << " Room " << r.getNumber() << " (cap " << r.getCapacity() << ") occupants: ";
            const auto &oc = r.getOccupants();
            if (oc.empty()) cout << "(empty)";
            else { for (size_t i=0;i<oc.size();++i) { if (i) cout<<", "; cout<<oc[i]; } }
            cout << endl;
        }
    }
};

class Book {
    string title;
    string author;
    string ISBN;
    int totalCopies;
    int available;
public:
    Book(): title(""), author(""), ISBN(""), totalCopies(1), available(1) {}
    Book(const string &t, const string &a, const string &i, int copies): title(t), author(a), ISBN(i), totalCopies(copies), available(copies) {}

    string getISBN() const { return ISBN; }
    bool issue() { if (available <= 0) return false; --available; return true; }
    void ret() { if (available < totalCopies) ++available; }

    string serialize() const {
        return ISBN + "|" + sanitizeField(title) + "|" + sanitizeField(author) + "|" + to_string(totalCopies) + "|" + to_string(available);
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 5) {
            ISBN = p[0];
            title = p[1];
            author = p[2];
            totalCopies = parse_int_or(p[3], 1);
            available   = parse_int_or(p[4], totalCopies);
        }
    }

    void display() const {
        cout << "Book: " << title << " | Author: " << author << " | ISBN: " << ISBN << " | Available: " << available << "/" << totalCopies << endl;
    }
};

//Finance classes (book issue / fees)

struct BorrowRecord {
    long studentId;
    string isbn;
    string issueDate;
    string dueDate;
    bool returned;
    BorrowRecord(): studentId(0), isbn(""), issueDate(""), dueDate(""), returned(false) {}
    string serialize() const {
        return to_string(studentId) + "," + isbn + "," + issueDate + "," + dueDate + "," + (returned ? "1":"0");
    }
    void deserialize(const string &s) {
        vector<string> parts;
        string cur;
        for (char ch : s) {
            if (ch == ',') { parts.push_back(cur); cur.clear(); } else cur.push_back(ch);
        }
        parts.push_back(cur);
        if (parts.size() >= 5) {
            studentId = parse_long_or(parts[0], 0);
            returned = (trim(parts[4]) == "1");
            isbn = parts[1];
            issueDate = parts[2];
            dueDate = parts[3];
        }
    }
};

struct Transaction {
    string txnId;
    long studentId;
    double amount;
    string date;
    string desc;
    Transaction(): txnId(""), studentId(0), amount(0.0), date(""), desc("") {}
    string serialize() const {
        return txnId + "|" + to_string(studentId) + "|" + to_string(amount) + "|" + date + "|" + sanitizeField(desc);
    }
    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 5) {
            txnId = p[0];
            studentId = parse_long_or(p[1], 0);
            amount    = parse_double_or(p[2], 0.0);
            date = p[3];
            desc = p[4];
        }
    }
};

class FeeAccount {
    long studentId;
    double balance; 
    vector<Transaction> txns;
public:
    FeeAccount(): studentId(0), balance(0.0) {}
    FeeAccount(long sid): studentId(sid), balance(0.0) {}
    long getStudentId() const { return studentId; }
    double getBalance() const { return balance; }

    void charge(double amt, const string &desc) {
        balance += amt;
        Transaction t;
        t.txnId = "TXN" + to_string(rand()%1000000);
        t.studentId = studentId;
        t.amount = amt;
        t.date = "2025-10-26";
        t.desc = desc;
        txns.push_back(t);
    }
    void pay(double amt, const string &method) {
        balance -= amt;
        Transaction t;
        t.txnId = "TXN" + to_string(rand()%1000000);
        t.studentId = studentId;
        t.amount = -amt;
        t.date = "2025-10-26";
        t.desc = "Payment via " + method;
        txns.push_back(t);
    }

    string serialize() const {
        string s = to_string(studentId) + "|" + to_string(balance) + "|";
        for (size_t i=0;i<txns.size();++i) { if (i) s += "#"; s += txns[i].serialize(); }
        return s;
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 3) {
            studentId = parse_long_or(p[0], 0);
            balance   = parse_double_or(p[1], 0.0);
            txns.clear();
            string all = p[2];
            string cur;
            for (char ch : all) {
                if (ch == '#') { Transaction t; t.deserialize(cur); txns.push_back(t); cur.clear(); }
                else cur.push_back(ch);
            }
            if (!cur.empty()) { Transaction t; t.deserialize(cur); txns.push_back(t); }
        }
    }

    void display() const {
        cout << "Fee Account for student " << studentId << " : Balance = " << balance << endl;
        cout << "Transactions:\n";
        for (const Transaction &t : txns) {
            cout << " " << t.txnId << " " << t.date << " " << t.amount << " " << t.desc << endl;
        }
    }
};

class Complaint {
    long id;
    string category;
    string description;
    ComplaintStatus status;
    long raisedById;
    long assignedToAdminId;
    string createdOn;
public:
    Complaint(): id(0), category(""), description(""), status(ComplaintStatus::OPEN), raisedById(0), assignedToAdminId(0), createdOn("") {}
    Complaint(long id_, const string &cat, const string &desc, long raisedBy, const string &date_):
        id(id_), category(cat), description(desc), status(ComplaintStatus::OPEN), raisedById(raisedBy), assignedToAdminId(0), createdOn(date_) {}

    long getId() const { return id; }
    void assignTo(long adminId) { assignedToAdminId = adminId; status = ComplaintStatus::IN_PROGRESS; }
    void resolve() { status = ComplaintStatus::RESOLVED; }

    string statusString() const {
        if (status == ComplaintStatus::OPEN) return "OPEN";
        if (status == ComplaintStatus::IN_PROGRESS) return "IN_PROGRESS";
        return "RESOLVED";
    }

    string serialize() const {
        return to_string(id) + "|" + sanitizeField(category) + "|" + sanitizeField(description) + "|" + statusString() + "|" + to_string(raisedById) + "|" + to_string(assignedToAdminId) + "|" + createdOn;
    }

    void deserialize(const string &line) {
        auto p = split(line, '|');
        if (p.size() >= 7) {
            id = parse_long_or(p[0], 0);
            category = p[1];
            description = p[2];
            string st = p[3];
            if (st == "OPEN") status = ComplaintStatus::OPEN;
            else if (st == "IN_PROGRESS") status = ComplaintStatus::IN_PROGRESS;
            else status = ComplaintStatus::RESOLVED;
            raisedById = parse_long_or(p[4], 0);
            assignedToAdminId = parse_long_or(p[5], 0);
            createdOn = p[6];
        }
    }

    void display() const {
        cout << "Complaint ID: " << id << " Category: " << category << " Status: " << statusString() << endl;
        cout << "Raised by: " << raisedById << " Assigned to admin: " << assignedToAdminId << " On: " << createdOn << endl;
        cout << "Description: " << description << endl;
    }
};

// UserMngment

class UserManager {
    vector<unique_ptr<User>> users; //using unique_ptr here
public:
    UserManager() {}

    ~UserManager() {}

    void addUser(unique_ptr<User> u) { users.push_back(std::move(u)); }

    User* findById(long id) {
        for (auto &p : users) if (p->getId() == id) return p.get();
        return nullptr;
    }

    User* findByEmail(const string &email) {
        for (auto &p : users) if (trim(toLower(p->getEmail())) == trim(toLower(email))) return p.get();
        return nullptr;
    }

    vector<User*> getAllUsers() {
        vector<User*> out;
        for (auto &p : users) out.push_back(p.get());
        return out;
    }

    void listUsersSummary() const {
        cout << "Users in system: " << users.size() << endl;
        for (auto &p : users) {
            cout << "[" << p->getType() << "] ID=" << p->getId() << " Name=" << p->getName() << " Email=" << p->getEmail() << endl;
        }
    }

    User* authenticateById(long id, const string &pw) {
        User* u = findById(id);
        if (!u) return nullptr;
        if (u->checkPassword(pw)) return u;
        return nullptr;
    }
    User* authenticateByEmail(const string &email, const string &pw) {
        User* u = findByEmail(email);
        if (!u) return nullptr;
        if (u->checkPassword(pw)) return u;
        return nullptr;
    }

    void saveAll() {
        ofstream ofs(USERS_FILE);
        if (!ofs) {
            cerr << "Failed to open " << USERS_FILE << " for writing\n";
            return;
        }
        for (auto &p : users) {
            ofs << p->serialize() << endl;
        }
        ofs.close();
    }

    void loadAll() {
        users.clear();
        ifstream ifs(USERS_FILE);
        if (!ifs) { return; }
        string line;
        while (getline(ifs, line)) {
            if (trim(line).empty()) continue;
            auto parts = split(line, '|');
            if (parts.size() < 2) continue;
            string type = parts[1];
            if (type == "Student") {
                auto s = make_unique<Student>();
                s->deserializeFields(parts);
                addUser(move(s));
            } else if (type == "Faculty") {
                auto f = make_unique<Faculty>();
                f->deserializeFields(parts);
                addUser(move(f));
            } else if (type == "Admin") {
                auto a = make_unique<Admin>();
                a->deserializeFields(parts);
                addUser(move(a));
            } else {
                // aise skip kr skte na btw..
            }
        }
    }

    bool removeUser(long id) {
        for (auto it = users.begin(); it != users.end(); ++it) {
            if ((*it)->getId() == id) {
                users.erase(it);
                return true;
            }
        }
        return false;
    }
};

class DepartmentManager {
    vector<Department> depts;
public:
    DepartmentManager() {}
    void addDepartment(const Department &d) { depts.push_back(d); }
    Department* findByCode(const string &code) {
        for (auto &d : depts) if (d.getCode() == code) return &d;
        return nullptr;
    }
    void listDepartments() const {
        cout << "Departments (" << depts.size() << "):\n";
        for (const auto &d : depts) d.display();
    }
    void saveAll() {
        ofstream ofs(DEPTS_FILE);
        if (!ofs) return;
        for (const auto &d : depts) ofs << d.serialize() << endl;
    }
    void loadAll() {
        depts.clear();
        ifstream ifs(DEPTS_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs,line)) {
            if (trim(line).empty()) continue;
            Department d;
            d.deserialize(line);
            depts.push_back(d);
        }
    }
};

class CourseManager {
    vector<Course> courses;
public:
    CourseManager() {}
    void addCourse(const Course &c) { courses.push_back(c); }
    Course* findByCode(const string &code) {
        for (auto &c : courses) if (c.getCode() == code) return &c;
        return nullptr;
    }
    void listCourses() const {
        cout << "Courses (" << courses.size() << "):\n";
        for (const auto &c : courses) c.display();
    }
    void saveAll() {
        ofstream ofs(COURSES_FILE);
        if (!ofs) return;
        for (const auto &c : courses) ofs << c.serialize() << endl;
    }
    void loadAll() {
        courses.clear();
        ifstream ifs(COURSES_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs,line)) {
            if (trim(line).empty()) continue;
            Course c;
            c.deserialize(line);
            courses.push_back(c);
        }
    }
};

class HostelManager {
    vector<Hostel> hostels;
public:
    HostelManager() {}
    void addHostel(const Hostel &h) { hostels.push_back(h); }
    Hostel* findByName(const string &name) {
        for (auto &h : hostels) if (h.getName() == name) return &h;
        return nullptr;
    }
    void listHostels() const {
        cout << "Hostels: \n";
        for (const auto &h : hostels) h.display();
    }
    void saveAll() {
        ofstream ofs(HOSTELS_FILE);
        if (!ofs) return;
        for (const auto &h : hostels) ofs << h.serialize() << endl;
    }
    void loadAll() {
        hostels.clear();
        ifstream ifs(HOSTELS_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs,line)) {
            if (trim(line).empty()) continue;
            Hostel h;
            h.deserialize(line);
            hostels.push_back(h);
        }
    }
    bool allocateStudentToHostel(long studentId, int &roomNumber) {
        for (auto &h : hostels) {
            int rnum = -1;
            if (h.allocateRoom(studentId, rnum)) { roomNumber = rnum; return true; }
        }
        return false;
    }
    bool vacateStudent(long studentId) {
        for (auto &h : hostels) {
            if (h.vacateStudent(studentId)) return true;
        }
        return false;
    }
};

class LibraryManager {
    vector<Book> books;
    vector<BorrowRecord> borrows;
public:
    LibraryManager() {}
    void addBook(const Book &b) { books.push_back(b); }
    Book* findByISBN(const string &isbn) {
        for (auto &b : books) if (b.getISBN() == isbn) return &b;
        return nullptr;
    }
    void listBooks() const {
        cout << "Library books:\n";
        for (const auto &b : books) b.display();
    }
    bool issueBook(const string &isbn, long studentId) {
        Book* b = findByISBN(isbn);
        if (!b) return false;
        if (!b->issue()) return false;
        BorrowRecord br;
        br.studentId = studentId;
        br.isbn = isbn;
        br.issueDate = "2025-10-26";
        br.dueDate = "2025-11-09";
        br.returned = false;
        borrows.push_back(br);
        return true;
    }
    bool returnBook(const string &isbn, long studentId) {
        for (auto &br : borrows) {
            if (br.isbn == isbn && br.studentId == studentId && !br.returned) {
                br.returned = true;
                Book* b = findByISBN(isbn);
                if (b) b->ret();
                return true;
            }
        }
        return false;
    }
    void listBorrows() const {
        cout << "Borrow records: \n";
        for (const auto &br : borrows) {
            cout << "Student " << br.studentId << " ISBN " << br.isbn << " Issue " << br.issueDate << " Due " << br.dueDate << " Returned " << (br.returned?"Yes":"No") << endl;
        }
    }
    void saveAll() {
        ofstream ofs(LIBRARY_FILE);
        if (!ofs) return;
        ofs << "#BOOKS\n";
        for (const auto &b : books) ofs << b.serialize() << endl;
        ofs << "#BORROWS\n";
        for (const auto &br : borrows) ofs << br.serialize() << endl;
    }
    void loadAll() {
        books.clear();
        borrows.clear();
        ifstream ifs(LIBRARY_FILE);
        if (!ifs) return;
        string line;
        bool inBooks = false;
        bool inBorrows = false;
        while (getline(ifs,line)) {
            if (line == "#BOOKS") { inBooks = true; inBorrows=false; continue; }
            if (line == "#BORROWS") { inBooks=false; inBorrows=true; continue; }
            if (trim(line).empty()) continue;
            if (inBooks) {
                Book b; b.deserialize(line); books.push_back(b);
            } else if (inBorrows) {
                BorrowRecord br; br.deserialize(line); borrows.push_back(br);
            }
        }
    }
};

class FinanceManager {
    vector<FeeAccount> accounts;
public:
    FinanceManager() {}
    FeeAccount* findByStudent(long sid) {
        for (auto &fa : accounts) if (fa.getStudentId() == sid) return &fa;
        return nullptr;
    }
    void ensureAccount(long sid) {
        if (!findByStudent(sid)) accounts.emplace_back(FeeAccount(sid));
    }
    void saveAll() {
        ofstream ofs(FINANCE_FILE);
        if (!ofs) return;
        for (const auto &fa : accounts) ofs << fa.serialize() << endl;
    }
    void loadAll() {
        accounts.clear();
        ifstream ifs(FINANCE_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs,line)) {
            if (trim(line).empty()) continue;
            FeeAccount fa; fa.deserialize(line); accounts.push_back(fa);
        }
    }
    void listAccounts() const {
        cout << "Fee accounts:\n";
        for (const auto &fa : accounts) fa.display();
    }
};

class ComplaintManager {
    vector<Complaint> complaints;
public:
    ComplaintManager() {}
    long registerComplaint(const string &cat, const string &desc, long raisedBy) {
        long id = nextId();
        Complaint c(id, cat, desc, raisedBy, "2025-10-26");
        complaints.push_back(c);
        return id;
    }
    Complaint* findById(long id) {
        for (auto &c : complaints) if (c.getId() == id) return &c;
        return nullptr;
    }
    void listAll() const {
        cout << "Complaints (" << complaints.size() << ")\n";
        for (const auto &c : complaints) c.display();
    }
    void saveAll() {
        ofstream ofs(COMPLAINTS_FILE);
        if (!ofs) return;
        for (const auto &c : complaints) ofs << c.serialize() << endl;
    }
    void loadAll() {
        complaints.clear();
        ifstream ifs(COMPLAINTS_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs,line)) {
            if (trim(line).empty()) continue;
            Complaint c; c.deserialize(line);
            complaints.push_back(c);
        }
    }
};

// menus

void waitMainLoad() {
    cout << "\nPress enter to continue..";
    string tmp; getline(cin,tmp);
}

void registerStudentFlow(UserManager &um, DepartmentManager &dm, FinanceManager &fm) {
    cout << "\nRegister Student : "<<endl;
    string name, email, pw;
    cout << "Full name : ";
    getline(cin, name);
    cout << "Email : ";
    getline(cin, email);
    cout << "Password (min 4 chars) : ";
    getline(cin, pw);

    if (name.size() < 2 || email.find('@') == string::npos || pw.size() < 4) {
        cout << "invalid input.";
        waitMainLoad(); return;
    }

    string dep; int year;
    cout << "Department (CSE/ECE/CSH/CSA/CSD) : ";
    getline(cin, dep); dep = toUpper(trim(dep));
    cout << "Enrollment year (e.g., 2023): ";
    string yline; getline(cin,yline);

    try { year = stoi(yline); } catch(...) { year = CURR_YEAR; } //try-catch, req coz sometimes coversion fail ho rha tha.. unsure why

    bool hostel = false;
    cout << "Residing in hostel? (yes/no): ";
    string h; getline(cin,h); if (toLower(trim(h))=="yes") hostel=true;

    long uid = nextId();
    string studId = "BT" + to_string(year%100) + dep + to_string(uid%1000000);

    auto s = make_unique<Student>(uid, name, email, pw, studId, dep, year, hostel, -1); //part of unique_ptr > very cool, basically new format of "new" keyword lol

    um.addUser(move(s)); //move = cut/paste not copy; again part of unique_ptr;
    fm.ensureAccount(uid);

    Department *d = dm.findByCode(dep);
    if (d) d->addStudent(uid);
    cout << "Student registered with user id : " << uid << " & student id : " << studId << endl;
    waitMainLoad();
}

void registerFacultyFlow(UserManager &um, DepartmentManager &dm) {
    cout << "\nRegister Faculty : "<<endl;
    string name, email, pw;
    cout << "Full name : ";
    getline(cin,name);
    cout << "Email : ";
    getline(cin,email);
    cout << "Password : ";
    getline(cin,pw);
    cout << "Department : "; 
    string dep;
    getline(cin,dep);
    dep = toUpper(trim(dep));
    cout << "Designation : ";
    string des;
    getline(cin,des);

    if (name.size()<2 || email.find('@')==string::npos) { cout<<"invalid"<<endl; waitMainLoad(); return; }
    
    long uid = nextId();

    auto f = make_unique<Faculty>(uid, name, email, pw, des, dep);
    
    um.addUser(move(f));

    Department *d = dm.findByCode(dep);
    if (d) d->addFaculty(uid);
    cout << "Faculty registered with user id: " << uid << endl;
    waitMainLoad();
}

void registerAdminFlow(UserManager &um) {
    cout << "\nRegister Admin : "<<endl;
    string name,email,pw;
    
    cout<<"Full name: ";
    getline(cin,name);
    cout<<"Email: ";
    getline(cin,email);
    cout<<"Password: ";
    getline(cin,pw);
    cout<<"Is super admin? (yes/no): ";
    string s;
    getline(cin,s);

    bool sup = (toLower(trim(s))=="yes");

    long uid = nextId();

    auto a = make_unique<Admin>(uid, name, email, pw, sup);

    um.addUser(move(a));

    cout << "Admin created with user id " << uid << endl;
    waitMainLoad();
}

void loginFlow(UserManager &um, CourseManager &cm, DepartmentManager &dm, HostelManager &hm, LibraryManager &lm, FinanceManager &fm, ComplaintManager &cmgr) {
    cout << "\nLogin : "<<endl;
    cout << "Enter ID or Email : ";
    string idline;
    getline(cin, idline); 
    idline = trim(idline);
    cout << "Enter Password : ";
    string pw;
    getline(cin, pw);

    User *u = nullptr;

    bool parsed = false;
    long idnum = 0;

    try { idnum = stol(idline); parsed = true; }
    catch(...) { parsed = false; }

    if (parsed) u = um.authenticateById(idnum, pw);
    if (!u) u = um.authenticateByEmail(idline, pw);
    if (!u) {
        cout << "Login failed\n";
        waitMainLoad();
        return;
    }

    cout << "Welcome " << u->getName() << " (" << u->getType() << ")"<<endl;

    if (u->getType() == "Student") {
        Student *s = dynamic_cast<Student*>(u);
        if (!s) return;
        while (true) {
            cout << "\nStudent Menu"<<endl;
            cout << "1) View Profile\n2) Enroll course\n3) Drop course\n4) Issue library book\n5) Return library book\n6) File complaint\n7) Pay fees\n8) Logout\nChoose : ";

            string ch; getline(cin,ch);
            if (ch=="1") s->displayProfile();
            else if (ch=="2") {
                cout << "Enter course code : ";
                string cc;
                getline(cin,cc);
                Course *c = cm.findByCode(cc);
                if (!c) {
                    cout << "Course not found"<<endl;
                }
                else {
                    if (c->enroll(s->getId())) {
                        s->enrollCourse(cc);
                        cout << "Enrolled successfully"<<endl;
                    }
                    else cout << "Failed to enroll"<<endl;
                }
            }
            else if (ch=="3") {
                cout << "Enter course code to drop : ";
                string cc;
                getline(cin,cc);
                Course *c = cm.findByCode(cc);
                if (!c) cout << "Course not found"<<endl;
                else {
                    if (c->removeStudent(s->getId())) {
                        s->dropCourse(cc);
                        cout << "Dropped"<<endl;
                    }
                    else cout<<"Not enrolled"<<endl;
                }
            }
            else if (ch=="4") {
                cout << "Enter ISBN to issue : ";
                string isbn;
                getline(cin,isbn);
                if (lm.issueBook(isbn, s->getId())) cout<<"Book issued"<<endl;
                else cout<<"Issue failed"<<endl;
            }
            else if (ch=="5") {
                cout << "Enter ISBN to return: "; string isbn; getline(cin,isbn);
                if (lm.returnBook(isbn, s->getId())) cout<<"Returned\n"; else cout<<"Return failed\n";
            }
            else if (ch=="6") {
                cout << "Complaint category (hostel/library/finance/other): ";
                string cat;
                getline(cin,cat);
                cout << "Describe complaint: "; string desc; getline(cin,desc);
                long cid = cmgr.registerComplaint(cat, desc, s->getId());
                cout << "Registered complaint id " << cid << endl;
            }
            else if (ch=="7") {
                fm.ensureAccount(s->getId());
                FeeAccount *fa = fm.findByStudent(s->getId());
                if (!fa) cout << "No account"<<endl;
                else {
                    fa->display();
                    cout << "Enter amount to pay now : ";
                    string al;
                    getline(cin,al);
                    double amt = 0.0; try { amt = stod(al);} catch(...) { amt=0.0; } //idhar bhi try catch.. string to number conversions me hi dikkt hai
                    if (amt>0) {
                        fa->pay(amt,"Cash");
                        cout<<"Payment successful"<<endl;
                    }
                }
            }
            else if (ch=="8") break;
            else cout << "Invalid"<<endl;
            waitMainLoad();
        }
    }
    else if (u->getType() == "Faculty") {
        Faculty *f = dynamic_cast<Faculty*>(u);
        if (!f) return;
        while (true) {
            cout << "\nFaculty Menu : "<<endl;
            cout<<"1) View Profile\n2) List my courses\n3) Mark attendance\n4) Logout\nChoose : "; //attedance marking not done yet
            string ch;
            getline(cin,ch);
            if (ch=="1") f->displayProfile();
            else if (ch=="2") {
                auto &ct = f->getCoursesTaught();
                cout << "Your courses : ";
                if (ct.empty()) cout<<"none!";
                else{
                    for (size_t i=0;i<ct.size();++i) {
                        if (i) cout<<", ";
                        cout<<ct[i]; 
                    }
                }
                cout << endl;
            }
            else if (ch=="3") {
                cout << "feature soon to be added :)"<<endl;
            }
            else if (ch=="4") break;
            else cout << "invalid"<<endl;
            waitMainLoad();
        }
    }
    else if (u->getType() == "Admin") {
        Admin *a = dynamic_cast<Admin*>(u);
        if (!a) return;
        while (true) {
            cout << "\nAdmin Menu : "<<endl;
            cout << "1) View Profile\n2) List users\n3) Create Department\n4) Create Course\n5) Assign faculty to course\n6) Create hostel and rooms <  pls do :(  >\n7) Allocate student to hostel\n8) Add Book to library\n9) View complaints\n10) Resolve complaint\n11) Logout\nChoose : ";
            string ch;
            getline(cin,ch);
            if (ch=="1") a->displayProfile();
            else if (ch=="2") um.listUsersSummary();
            else if (ch=="3") {
                cout << "Dept name: ";
                string dname;
                getline(cin,dname);
                cout << "Dept code : ";
                string dcode;
                getline(cin,dcode);

                Department d(dname, dcode);
                dm.addDepartment(d);

                cout <<"Department created"<<endl;
            }
            else if (ch=="4") {
                cout << "Course code : ";
                string cc;
                getline(cin,cc);
                cout << "Course title : ";
                string ct;
                getline(cin,ct);

                Course c(cc, ct);
                cm.addCourse(c);

                cout << "Course created"<<endl;
            }
            else if (ch=="5") {
                cout << "Course code : ";
                string cc;
                getline(cin,cc);
                Course *c = cm.findByCode(cc);
                cout << "Faculty ID : "; 
                string fidline;
                getline(cin,fidline);
                long fid = parse_long_or(fidline, 0);
                // try { fid=stol(fidline);}
                // catch(...) { fid=0; }
                if (!c) cout<<"Course not found"<<endl;
                else {
                    c->setFaculty(fid);
                    cout<<"Assigned"<<endl;
                }
            }
            else if (ch=="6") {
                cout << "Hostel building name : ";
                string hn;
                getline(cin,hn);
                Hostel h(hn);
                cout << "How many rooms ? "; //aram se thoda.. loop hai aage (har room ka data)
                string rn;
                getline(cin,rn);
                int rcount = parse_int_or(rn, 0);
                // try { rcount=stoi(rn);}
                // catch(...) { rcount=0; }

                for (int i=0;i<rcount;++i) {
                    cout << "Room number : ";
                    string num;
                    getline(cin,num);
                    int numi = parse_int_or(num, 0);
                    cout << "Capacity : ";
                    string cap; 
                    getline(cin,cap);
                    int capi = parse_int_or(cap, 1);
                    Room r(numi, capi);
                    h.addRoom(r);
                }
                hm.addHostel(h);

                cout << "Hostel created"<<endl;
            }
            else if (ch=="7") {
                cout << "Student ID : ";
                string sidline;
                getline(cin,sidline);
                long sid = parse_long_or(sidline, 0);
                // try { sid=stol(sidline);}
                // catch(...) { sid=0; }
                int rnum=-1;
                if (hm.allocateStudentToHostel(sid, rnum)) {
                    User* u = um.findById(sid);
                    Student* s = dynamic_cast<Student*>(u);
                    if (s) s->assignHostel(true, rnum);
                    cout << "Allocated to room " << rnum << endl;
                }
                else cout << "Allocation failed. abhi Dia lol"<<endl;
            }
            else if (ch=="8") {
                cout << "Book title : ";
                string bt;
                getline(cin,bt);
                cout << "Author: ";
                string ba;
                getline(cin,ba);
                cout << "ISBN: ";
                string isbn;
                getline(cin,isbn);
                cout << "Copies : ";
                string cp;
                getline(cin,cp);
                int copies = parse_int_or(cp, 1);
                Book b(bt, ba, isbn, copies);
                lm.addBook(b);

                cout << "Book added"<<endl;
            }
            else if (ch=="9") {
                cmgr.listAll();
            }
            else if (ch=="10") {
                cout << "Complaint ID : ";
                string cid;
                getline(cin,cid);
                long id = parse_long_or(cid, 0);
                Complaint* c = cmgr.findById(id);
                if(c) {
                    c->resolve();
                    cout<<"Resolved"<<endl;
                }
                else cout<<"Not found"<<endl;
            }
            else if (ch=="11") break;
            else cout << "invalid"<<endl;

            waitMainLoad();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); // not exactly sure why this is needed but kuch to slow down krne ke liye

    //Manager objects

    UserManager userMgr;
    DepartmentManager deptMgr;
    CourseManager courseMgr;
    HostelManager hostelMgr;
    LibraryManager libMgr;
    FinanceManager finMgr;
    ComplaintManager compMgr;

    // file handling

    userMgr.loadAll();
    deptMgr.loadAll();
    courseMgr.loadAll();
    hostelMgr.loadAll();
    libMgr.loadAll();
    finMgr.loadAll();
    compMgr.loadAll();

    cout << "CRMS demo lessgo" << endl;

    while (1>0) {
        cout << "\nCRMS MAIN MENU" << endl;
        cout << "-----------------------" << endl;
        cout << "1) Register Student\n2) Register Faculty\n3) Register Admin\n4) Login\n5) Save all data to files\n6) Exit\nChoose : ";
        string choice;
        getline(cin, choice);
        if (choice == "1") {
            registerStudentFlow(userMgr, deptMgr, finMgr);
        } else if (choice == "2") {
            registerFacultyFlow(userMgr, deptMgr);
        } else if (choice == "3") {
            registerAdminFlow(userMgr);
        } else if (choice == "4") {
            loginFlow(userMgr, courseMgr, deptMgr, hostelMgr, libMgr, finMgr, compMgr);
        } else if (choice == "5") {
            userMgr.saveAll();
            deptMgr.saveAll();
            courseMgr.saveAll();
            hostelMgr.saveAll();
            libMgr.saveAll();
            finMgr.saveAll();
            compMgr.saveAll();
            cout << "Saved all data to permanent files." << endl;
        } else if (choice == "6") {
            userMgr.saveAll();
            deptMgr.saveAll();
            courseMgr.saveAll();
            hostelMgr.saveAll();
            libMgr.saveAll();
            finMgr.saveAll();
            compMgr.saveAll();
            cout << "see ya" << endl;
            break;
        } else {
            cout << "invalid" << endl;
        }
    }

    return 0;
}
