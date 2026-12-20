// ============================================================
// COLD CHAIN - Vaccine Depot Management System
// FCP (C++) Lab, Semester Project, Fall 2026
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

// ==================== RULE VALUES (CONSTANTS) ====================
// Login and users (Module 1)
const int ENCODE_SHIFT = 3, LETTERS = 26, DIGITS = 10;
const int MAX_USER_ATTEMPTS = 3, MAX_RUN_FAILURES = 5, MAX_USERS = 50;
const int PASS_MIN_LEN = 8, PASS_MAX_LEN = 14;
const string PASS_SYMBOLS = "@#$%";
const int NAME_MIN_LEN = 3, NAME_MAX_LEN = 12;
const int MONTH_LENGTH = 4, YEAR_MIN = 25, YEAR_MAX = 30, MONTHS_IN_YEAR = 12;
const int CLOSE_PROGRAM = -1;
// Batch codes and stock (Modules 2 and 3)
const int CODE_LENGTH = 17, HYPHEN_COUNT = 4, SUPPLIER_LENGTH = 3;
const int HYPHEN_POS[HYPHEN_COUNT] = {3, 7, 12, 15};
const int VACCINE_POS = 4, EXPIRY_POS = 8, FRIDGE_POS = 13, CHECK_POS = 16;
const int CHECK_DIVISOR = 26, VACCINE_COUNT = 5, FRIDGE_COUNT = 6;
const string VACCINE_NAMES[VACCINE_COUNT] = {"BCG", "OPV", "Pentavalent", "Measles", "Tetanus Toxoid (TT)"};
const int DOSES_PER_VIAL[VACCINE_COUNT] = {20, 20, 10, 10, 10};
const string MONTH_NAMES[MONTHS_IN_YEAR] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
const int CODE_OK = 0, BAD_FORMAT = 1, BAD_SUPPLIER = 2, BAD_VACCINE = 3;
const int BAD_MONTH = 4, BAD_FRIDGE = 5, BAD_CHECK = 6;
const string ERROR_NAMES[] = {"OK", "FORMAT", "SUPPLIER", "VACCINE", "MONTH", "FRIDGE", "CHECK"};
const int DAY_MIN = 1, DAY_MAX = 31, MAX_BATCHES = 100, MAX_VIALS = 100000;
// Fridges and expiry (Modules 5 and 6)
const int READINGS = 12, HOURS_PER_READING = 2, SENSOR_FAIL_COUNT = 4, UNSAFE_IN_A_ROW = 3;
const double SENSOR_FAILED = -99, SAFE_MIN = 2.0, SAFE_MAX = 8.0, DANGER_TEMP = 12.0;
const int EXPIRED_MAX_MONTHS = 0, NEAR_EXPIRY_MAX_MONTHS = 2;
// BHUs and allocation (Modules 7 and 8)
const int BHU_COUNT = 5, POPULATION_DIVISOR = 1000, DAYS_WEIGHT = 2;
const int RESERVE_PERCENT = 10, PERCENT = 100, DEFER_DIVISOR = 5;
// Boxes and trips (Modules 9 and 10)
const int LARGE_BOX = 50, MEDIUM_BOX = 30, SMALL_BOX = 5, BOX_TYPES = 3;
const int BOX_SIZE[BOX_TYPES] = {LARGE_BOX, MEDIUM_BOX, SMALL_BOX};
const string BOX_NAMES[BOX_TYPES] = {"Large", "Medium", "Small"};
const int OPV = 1;                          // position of OPV in VACCINE_NAMES
const int PLACES = BHU_COUNT + 1;           // the depot and the BHUs
const int VAN_CAPACITY = 90;
const double VAN_SPEED = 50.0, HOURS_PER_STOP = 0.25, MAX_TRIP_HOURS = 8.0;
// Log and undo (Module 11)
const int UNDO_LIMIT = 5, LOG_LINES_SHOWN = 15, SERIAL_DIGITS = 4;
const int UNDO_VIALS = 0, UNDO_DAY = 1, UNDO_POS = 2, UNDO_FIELDS = 3;
// File names
const string USERS_FILE = "users.txt", STOCK_FILE = "inventory.txt", TEMP_FILE = "temp_log.txt";
const string BHU_FILE = "bhus.txt", REQUEST_FILE = "requests.txt", DISTANCE_FILE = "distances.txt";
const string REJECT_FILE = "rejected.txt", LOG_FILE = "audit_log.txt";
const string PLAN_MARK = "PLAN-DATA";       // the program reads the plan back after this line
// Menu numbers
const int M_LOGOUT = 0, M_SHOW = 1, M_SEARCH = 2, M_ADD = 3, M_CHANGE = 4, M_DELETE = 5;
const int M_UNDO = 6, M_FRIDGES = 7, M_HEALTH = 8, M_BHUS = 9, M_ALLOCATE = 10, M_PACK = 11;
const int M_TRIPS = 12, M_REPORT = 13, M_BOXES = 14, M_DECODE = 15, M_RELOAD = 16;
const int M_ADD_USER = 17, M_UNLOCK = 18, M_LIST_USERS = 19, M_LOG = 20;
const string MENU_TEXT[] = {"Log out", "Show stock", "Search stock", "Add a batch",
    "Change vials of a batch", "Delete a batch", "Undo last stock change", "Fridge report",
    "Batch health (expiry)", "BHU order and demand", "Run monthly allocation", "Cold box plan",
    "Trips and dispatch", "Monthly report", "Box calculator", "Check a batch code",
    "Reload data files", "Add a user", "Unlock a user", "List users", "Show audit log"};

// ==================== PROTOTYPES ====================
// Helpers: text, input and files
int textLength(string);
string toCapitals(string);
string cleanText(string);
bool containsText(string, string);
string numberToText(int);
string decimalText(double);
int textToNumber(string);
string getWord(string, int);
int findText(string *, int, string);
string readText(string);
int readNumber(string, int, int);
bool fileExists(string);
void showFile(string);
string monthFile(string, int);
// Module 1: login and users
string encode(string);
int loadUsers(string *, string *, char *, int *);
void saveUsers(string *, string *, char *, int *, int);
string passwordProblem(string, string);
string readNewPassword(string);
int login(string *, string *, char *, int *, int, int *);
bool passwordAccepted(string *, string *, char *, int *, int, int, string);
int readMonth();
void addUser(string *, string *, char *, int *, int *, string);
void unlockUser(string *, string *, char *, int *, int, string);
void listUsers(string *, char *, int *, int);
// Module 2: batch codes
int codeNumber(string, int, int);
char checkLetter(string);
int decodeBatch(string, string *, int *, int *, int *, char *);
string codeError(string);
void checkCodeOption();
int vaccineOf(string);
int expiryOf(string);
int fridgeOf(string);
// Module 3: inventory
bool loadStock(string **, int **, int **, int *);
void saveStock(string *, int *, int *, int);
void showStock(string *, int *, int *, int, bool *);
void insertBatch(string **, int **, int **, int *, int, string, int, int);
void removeBatch(string *, int *, int *, int *, int);
void addBatch(string **, int **, int **, int *, string, string *, string *, int[][UNDO_FIELDS], int *);
void changeBatch(int, string *, int *, int *, int *, string, string *, string *, int[][UNDO_FIELDS], int *);
// Module 4: search
bool matchPattern(string, string, int, int);
bool matchStatus(string, string, int, int, double[][READINGS], bool[][READINGS]);
void searchStock(string *, int *, int *, int, int, double[][READINGS], bool[][READINGS]);
// Module 5: fridges
bool loadTemps(double[][READINGS], bool[][READINGS]);
void repairRow(double *, bool *);
string fridgeStatus(double[][READINGS], bool[][READINGS], int);
void fridgeNumbers(double *, bool *, double *, double *, double *, int *);
string dayLine(double *, bool *);
void showFridges(double[][READINGS], bool[][READINGS]);
// Module 6: expiry and health
int monthsLeft(string, int);
string expiryClass(int);
string vialText(int, int);
string quarantineReason(string, int, int, double[][READINGS], bool[][READINGS]);
void countVials(string *, int *, int, int, double[][READINGS], bool[][READINGS], int, int *, int *);
void showHealth(string *, int *, int, int, double[][READINGS], bool[][READINGS]);
// Module 7: BHUs and demand
bool loadBhus(string *, int *, int *);
bool loadDemand(int[][VACCINE_COUNT]);
int vialsNeeded(int, int);
void showDemandTable(string *, int[][VACCINE_COUNT]);
void showBhus(string *, int *, int *, int[][VACCINE_COUNT]);
// Module 8: allocation
int pickBatch(string *, int *, int *, int, int, int, double[][READINGS], bool[][READINGS]);
string requestStatus(int, int);
void makePlan(string *, int *, int *, int, int, double[][READINGS], bool[][READINGS], int *, int[][VACCINE_COUNT], int *,
        int[][VACCINE_COUNT], int[][VACCINE_COUNT], int[][MAX_BATCHES], string[][VACCINE_COUNT]);
void writePlan(string, string *, int, string *, int *, int[][VACCINE_COUNT], int *, int[][VACCINE_COUNT],
        int[][VACCINE_COUNT], int[][MAX_BATCHES], string[][VACCINE_COUNT]);
bool loadPlan(int, string *, int, int *, int[][VACCINE_COUNT], int[][VACCINE_COUNT], int[][MAX_BATCHES]);
// Module 9: cold boxes
void packBoxes(int, int, int, int *, int *, int *, int *);
string boxText(int);
int bhuVials(int *);
string packingText(string *, int *, int[][VACCINE_COUNT]);
// Module 10: trips
bool loadDistances(int[][PLACES]);
void findRoute(int[][PLACES], int *, int, int, int, int *, bool *, int *, int *);
int planTrips(int[][PLACES], int *, int[][VACCINE_COUNT], int[][BHU_COUNT], int *, int *);
double tripHours(int, int);
string tripText(string *, int[][VACCINE_COUNT], int[][BHU_COUNT], int *, int *, int);
bool planFitsStock(int *, int, int[][VACCINE_COUNT], int[][MAX_BATCHES]);
bool dispatch(string *, int *, int *, int, int, string, string *, int *, int[][PLACES], int[][VACCINE_COUNT],
        int[][MAX_BATCHES]);
// Module 11: audit log and undo
int nextSerial();
void logAction(string, string, string);
void showLog();
void rememberChange(string *, string *, int[][UNDO_FIELDS], int *, string, string, int, int, int);
void undoChange(string **, int **, int **, int *, string, string *, string *, int[][UNDO_FIELDS], int *);
// Module 12: report
void sortPointers(double **, int);
void reportStock(ofstream *, string *, int *, int, int, double[][READINGS], bool[][READINGS], bool, int *);
void reportBhus(ofstream *, string *, int *, int[][VACCINE_COUNT], int[][VACCINE_COUNT]);
void reportBatches(ofstream *, string *, int *, int);
void makeReport(string *, int *, int, int, double[][READINGS], bool[][READINGS], string *, int *, int[][PLACES], string);
// Main menu
bool roleAllows(char, int);
int readChoice(char);
bool loadAll(string **, int **, int **, int *, double[][READINGS], bool[][READINGS], string *, int *, int *,
        int[][VACCINE_COUNT], int[][PLACES]);
bool planOption(int, string *, int *, int *, int, int, double[][READINGS], bool[][READINGS], string *, int *,
        int[][VACCINE_COUNT], int[][PLACES], string);
void runSession(string *, string *, char *, int *, int *, int);

// Starts the login and menu loop. No parameters. Returns 0.
int main() {
    string names[MAX_USERS], passes[MAX_USERS];
    char roles[MAX_USERS];
    int tries[MAX_USERS], runFails = 0;
    int userCount = loadUsers(names, passes, roles, tries);
    if (userCount == 0) {
        cout << "Cannot read " << USERS_FILE << ". Put it in the program's folder and run again.\n";
        return 0;
    }
    int user = login(names, passes, roles, tries, userCount, &runFails);
    while (user != CLOSE_PROGRAM) {
        runSession(names, passes, roles, tries, &userCount, user);
        user = login(names, passes, roles, tries, userCount, &runFails);
    }
    return 0;
}

// ==================== HELPERS ====================
// Counts the characters of a text. Parameter: text. Returns the length.
int textLength(string text) {
    int length = 0;
    while (text[length] != '\0') length++;
    return length;
}

// Changes small letters to capitals. Parameter: text. Returns the new text.
string toCapitals(string text) {
    for (int i = 0; text[i] != '\0'; i++) text[i] = toupper(text[i]);
    return text;
}
// Removes spaces before and after a text and makes it capital (R2.4). Parameter: text. Returns the clean text.
string cleanText(string text) {
    int start = 0, end = textLength(text) - 1;
    while (text[start] != '\0' && isspace(text[start])) start++;
    while (end >= start && isspace(text[end])) end--;
    string clean = "";
    for (int i = start; i <= end; i++) clean += text[i];
    return toCapitals(clean);
}

// Looks for a part anywhere in a text, ignoring capitals. Parameters: text, part. Returns true if found.
bool containsText(string text, string part) {
    text = toCapitals(text);
    part = toCapitals(part);
    int textSize = textLength(text), partSize = textLength(part);
    for (int start = 0; start + partSize <= textSize; start++) {
        int same = 0;
        while (same < partSize && text[start + same] == part[same]) same++;
        if (same == partSize) return true;
    }
    return false;
}

// Changes a number (0 or more) to text. Parameter: number. Returns the text.
string numberToText(int number) {
    string text = "";
    do {
        text = char('0' + number % DIGITS) + text;
        number = number / DIGITS;
    } while (number > 0);
    return text;
}

// Changes a decimal number to text with 2 decimals. Parameter: number. Returns the text.
string decimalText(double number) {
    const double ROUND_UP = 0.5001;         // the 0.0001 makes 3.425 give 3.43, not 3.42
    if (number < 0) return "-" + decimalText(-number);
    int whole = number * PERCENT + ROUND_UP;
    string text = numberToText(whole / PERCENT) + ".";
    return text + char('0' + whole % PERCENT / DIGITS) + char('0' + whole % DIGITS);
}

// Changes text to a number. Parameter: text. Returns the number, or -1 if it is not a number.
int textToNumber(string text) {
    const int MAX_DIGITS = 9;               // longer numbers do not fit in an int
    int number = 0, length = textLength(text);
    if (length == 0 || length > MAX_DIGITS) return -1;
    for (int i = 0; i < length; i++) {
        if (!isdigit(text[i])) return -1;
        number = number * DIGITS + (text[i] - '0');
    }
    return number;
}

// Takes one word out of a line. Parameters: line, word number from 1. Returns the word, or "" if there is none.
string getWord(string line, int wordNumber) {
    int i = 0;
    string word = "";
    for (int w = 1; w <= wordNumber; w++) {
        word = "";
        while (line[i] != '\0' && isspace(line[i])) i++;
        while (line[i] != '\0' && !isspace(line[i])) { word += line[i]; i++; }
    }
    return word;
}

// Finds a text in an array (a username or a batch code). Parameters: array, count, text. Returns the position, or -1.
int findText(string *list, int count, string text) {
    for (int i = 0; i < count; i++) if (list[i] == text) return i;
    return -1;
}
// Asks for one line of text. Parameter: prompt. Returns what the user typed.
string readText(string prompt) {
    string line = "";
    cout << prompt;
    if (!getline(cin, line))
        cin.clear();                        // input was closed (Ctrl+Z), so reset it
    return line;
}

// Asks until a whole number in the range is typed (I.3). Parameters: prompt, lowest, highest. Returns the number.
int readNumber(string prompt, int low, int high) {
    while (true) {
        int number = textToNumber(cleanText(readText(prompt)));
        if (number >= low && number <= high) return number;
        cout << "Please type a whole number from " << low << " to " << high << ".\n";
    }
}

// Checks if a file exists. Parameter: file name. Returns true or false.
bool fileExists(string fileName) {
    ifstream fin(fileName);
    return fin.is_open();
}
// Shows a text file on screen, up to the plan data. Parameter: file name. Returns nothing.
void showFile(string fileName) {
    ifstream fin(fileName);
    string line;
    while (getline(fin, line) && line != PLAN_MARK) cout << line << endl;
}
// Makes a monthly file name. Parameters: name, month as YYMM. Returns for example report_2612.txt.
string monthFile(string name, int month) { return name + "_" + numberToText(month) + ".txt"; }

// ==================== MODULE 1: LOGIN AND USERS ====================
// Moves letters and digits 3 forward with wrap-around (R1.2). Parameter: password. Returns the encoded password.
string encode(string password) {
    for (int i = 0; password[i] != '\0'; i++) {
        char c = password[i];
        if (isupper(c)) password[i] = 'A' + (c - 'A' + ENCODE_SHIFT) % LETTERS;
        else if (islower(c)) password[i] = 'a' + (c - 'a' + ENCODE_SHIFT) % LETTERS;
        else if (isdigit(c)) password[i] = '0' + (c - '0' + ENCODE_SHIFT) % DIGITS;
    }
    return password;
}

// Reads users.txt into parallel arrays (R1.1). Parameters: user arrays. Returns the number of users.
int loadUsers(string *names, string *passes, char *roles, int *tries) {
    ifstream fin(USERS_FILE);
    int count = 0;
    while (count < MAX_USERS && fin >> names[count] >> passes[count] >> roles[count] >> tries[count]) count++;
    return count;
}

// Writes all users back to users.txt. Parameters: user arrays and their count. Returns nothing.
void saveUsers(string *names, string *passes, char *roles, int *tries, int userCount) {
    ofstream fout(USERS_FILE);
    for (int i = 0; i < userCount; i++)
        fout << names[i] << " " << passes[i] << " " << roles[i] << " " << tries[i] << endl;
}
// Checks the password policy (R1.5). Parameters: password, username. Returns the first problem, or "" if good.
string passwordProblem(string password, string username) {
    int length = textLength(password);
    bool capital = false, small = false, digit = false, symbol = false;
    if (length < PASS_MIN_LEN || length > PASS_MAX_LEN)
        return "it must have " + numberToText(PASS_MIN_LEN) + " to " + numberToText(PASS_MAX_LEN) + " characters";
    for (int i = 0; i < length; i++) {
        if (isspace(password[i])) return "it must not have spaces";
        if (isupper(password[i])) capital = true;
        if (islower(password[i])) small = true;
        if (isdigit(password[i])) digit = true;
        for (int s = 0; PASS_SYMBOLS[s] != '\0'; s++)
            if (password[i] == PASS_SYMBOLS[s]) symbol = true;
    }
    if (!capital) return "it needs a capital letter";
    if (!small) return "it needs a small letter";
    if (!digit) return "it needs a digit";
    if (!symbol) return "it needs one of " + PASS_SYMBOLS;
    if (containsText(password, username)) return "it contains the username";
    return "";
}

// Asks until a valid new password is typed. Parameter: username. Returns the encoded password.
string readNewPassword(string username) {
    while (true) {
        string password = readText("New password: "), problem = passwordProblem(password, username);
        if (problem == "") return encode(password);
        cout << "Refused: " << problem << ".\n";
    }
}

// Login screen (R1.4). Parameters: user arrays, count, failed tries of this run. Returns the user index or CLOSE_PROGRAM.
int login(string *names, string *passes, char *roles, int *tries, int userCount, int *runFails) {
    while (*runFails < MAX_RUN_FAILURES) {
        cout << "\n========== COLD CHAIN LOGIN ==========\n";
        string name = readText("Username (0 to close the program): ");
        if (name == "0") { cout << "Goodbye.\n"; return CLOSE_PROGRAM; }
        string typed = readText("Password: ");
        int user = findText(names, userCount, name);
        if (user == -1) {
            cout << "Login failed: unknown username.\n";
            logAction(name, "LOGIN-FAIL", "unknown username");
        } else if (passwordAccepted(names, passes, roles, tries, userCount, user, typed)) {
            if (passwordProblem(typed, name) != "") {       // old weak password (R1.6)
                cout << "Your password breaks the policy. You must set a new one.\n";
                passes[user] = readNewPassword(name);
                saveUsers(names, passes, roles, tries, userCount);
                logAction(name, "PASSWORD-CHANGE", "old password broke the policy");
            }
            return user;
        }
        (*runFails)++;
    }
    cout << "Too many failed tries. The program will close.\n";
    return CLOSE_PROGRAM;
}

// Checks a password and locks the account (R1.3). Parameters: user arrays, count, user, password. Returns true if correct.
bool passwordAccepted(string *names, string *passes, char *roles, int *tries, int userCount, int user, string typed) {
    if (tries[user] >= MAX_USER_ATTEMPTS) {
        cout << "Refused: this account is locked. Ask the Admin to unlock it.\n";
        logAction(names[user], "LOGIN-FAIL", "account is locked");
        return false;
    }
    if (encode(typed) == passes[user]) {
        tries[user] = 0;
        saveUsers(names, passes, roles, tries, userCount);
        logAction(names[user], "LOGIN", string("role ") + roles[user]);
        cout << "Login successful. Welcome, " << names[user] << ".\n";
        return true;
    }
    tries[user]++;
    saveUsers(names, passes, roles, tries, userCount);
    logAction(names[user], "LOGIN-FAIL", "wrong password");
    cout << "Wrong password. ";
    if (tries[user] >= MAX_USER_ATTEMPTS) {
        cout << "The account is now locked.\n";
        logAction(names[user], "LOCKED", "too many wrong passwords");
    } else
        cout << "Attempts left: " << MAX_USER_ATTEMPTS - tries[user] << endl;
    return false;
}

// Asks for the current month until it is valid (R1.8). No parameters. Returns the month as YYMM.
int readMonth() {
    while (true) {
        string text = cleanText(readText("Current month as YYMM (for example 2612): "));
        int number = textToNumber(text);
        int year = number / PERCENT, month = number % PERCENT;
        if (textLength(text) == MONTH_LENGTH && year >= YEAR_MIN && year <= YEAR_MAX && month >= 1
                && month <= MONTHS_IN_YEAR)
            return number;
        cout << "Refused: year must be " << YEAR_MIN << " to " << YEAR_MAX << " and month 01 to 12.\n";
    }
}

// Admin adds a user (R1.7). Parameters: user arrays, pointer to count, admin name. Returns nothing.
void addUser(string *names, string *passes, char *roles, int *tries, int *userCount, string admin) {
    if (*userCount == MAX_USERS) { cout << "The user list is full.\n"; return; }
    string name = readText("New username: ");
    int length = textLength(name);
    if (length < NAME_MIN_LEN || length > NAME_MAX_LEN) {
        cout << "Refused: username is too " << (length < NAME_MIN_LEN ? "short" : "long") << " (" << NAME_MIN_LEN
                << " to " << NAME_MAX_LEN << " characters).\n";
        return;
    }
    for (int i = 0; i < length; i++)
        if (isspace(name[i])) { cout << "Refused: username must not have spaces.\n"; return; }
    if (findText(names, *userCount, name) != -1) { cout << "Refused: this username already exists.\n"; return; }
    string role = cleanText(readText("Role (A, S or V): "));
    if (role != "A" && role != "S" && role != "V") { cout << "Refused: the role must be A, S or V.\n"; return; }
    names[*userCount] = name;
    passes[*userCount] = readNewPassword(name);
    roles[*userCount] = role[0]; tries[*userCount] = 0;
    (*userCount)++;
    saveUsers(names, passes, roles, tries, *userCount);
    logAction(admin, "USER-ADD", name + " role " + role);
    cout << "User " << name << " added.\n";
}

// Admin unlocks a user. Parameters: user arrays, count, admin name. Returns nothing.
void unlockUser(string *names, string *passes, char *roles, int *tries, int userCount, string admin) {
    string name = readText("Username to unlock: ");
    int user = findText(names, userCount, name);
    if (user == -1) cout << "No such user.\n";
    else if (tries[user] < MAX_USER_ATTEMPTS) cout << "This account is not locked.\n";
    else {
        tries[user] = 0;
        saveUsers(names, passes, roles, tries, userCount);
        logAction(admin, "UNLOCK", name);
        cout << name << " is unlocked.\n";
    }
}

// Shows all users without passwords. Parameters: names, roles, attempts, count. Returns nothing.
void listUsers(string *names, char *roles, int *tries, int userCount) {
    cout << left << setw(15) << "Username" << setw(7) << "Role" << "Failed attempts\n";
    for (int i = 0; i < userCount; i++)
        cout << setw(15) << names[i] << setw(7) << roles[i] << tries[i]
                << (tries[i] >= MAX_USER_ATTEMPTS ? " (locked)" : "") << endl;
}

// ==================== MODULE 2: BATCH CODES ====================
// Reads digits inside a code. Parameters: code, start, number of digits. Returns the number, or -1 if not digits.
int codeNumber(string code, int start, int digits) {
    string part = "";
    for (int i = start; i < start + digits; i++) part += code[i];
    return textToNumber(part);
}

// Works out the correct check letter (R2.3). Parameter: code. Returns the letter.
char checkLetter(string code) {
    int sum = 0;
    for (int i = 0; i < CHECK_POS; i++) if (isdigit(code[i])) sum += code[i] - '0';
    return 'A' + sum % CHECK_DIVISOR;
}
// Splits and checks a clean code (R2.5, R2.6). Parameters: code, pointers for the 5 parts. Returns CODE_OK or an error.
int decodeBatch(string code, string *supplier, int *vaccine, int *expiry, int *fridge, char *check) {
    if (textLength(code) != CODE_LENGTH) return BAD_FORMAT;
    for (int i = 0; i < HYPHEN_COUNT; i++) if (code[HYPHEN_POS[i]] != '-') return BAD_FORMAT;
    *supplier = "";
    for (int i = 0; i < SUPPLIER_LENGTH; i++) {
        if (!isalpha(code[i])) return BAD_SUPPLIER;
        *supplier += code[i];
    }
    *vaccine = codeNumber(code, VACCINE_POS + 1, 2);
    if (code[VACCINE_POS] != 'V' || *vaccine < 1 || *vaccine > VACCINE_COUNT) return BAD_VACCINE;
    *expiry = codeNumber(code, EXPIRY_POS, MONTH_LENGTH);
    if (*expiry < 0 || *expiry % PERCENT < 1 || *expiry % PERCENT > MONTHS_IN_YEAR) return BAD_MONTH;
    *fridge = codeNumber(code, FRIDGE_POS + 1, 1);
    if (code[FRIDGE_POS] != 'F' || *fridge < 1 || *fridge > FRIDGE_COUNT) return BAD_FRIDGE;
    *check = code[CHECK_POS];
    if (*check != checkLetter(code)) return BAD_CHECK;
    return CODE_OK;
}

// Describes the error of a clean code. Parameter: code. Returns the error text, or "" if valid.
string codeError(string code) {
    string supplier;
    int vaccine, expiry, fridge;
    char check;
    int error = decodeBatch(code, &supplier, &vaccine, &expiry, &fridge, &check);
    if (error == CODE_OK) return "";
    string text = ERROR_NAMES[error] + " error";
    if (error == BAD_CHECK) text = text + ", check letter should be " + checkLetter(code);
    return text;
}

// Menu option: explains a typed code in plain words. No parameters. Returns nothing.
void checkCodeOption() {
    string supplier, code = cleanText(readText("Batch code: "));
    int vaccine, expiry, fridge;
    char check;
    if (decodeBatch(code, &supplier, &vaccine, &expiry, &fridge, &check) != CODE_OK)
        cout << "Invalid: " << codeError(code) << endl;
    else
        cout << "Valid " << code << ": Supplier " << supplier << ", " << VACCINE_NAMES[vaccine - 1] << ", expires "
                << MONTH_NAMES[expiry % PERCENT - 1] << " 20" << expiry / PERCENT << ", Fridge " << fridge << endl;
}

// Gives the vaccine of a valid code. Parameter: code. Returns its array position (0 to 4).
int vaccineOf(string code) { return codeNumber(code, VACCINE_POS + 1, 2) - 1; }
// Gives the expiry of a valid code. Parameter: code. Returns it as YYMM.
int expiryOf(string code) { return codeNumber(code, EXPIRY_POS, MONTH_LENGTH); }
// Gives the fridge of a valid code. Parameter: code. Returns the fridge number (1 to 6).
int fridgeOf(string code) { return codeNumber(code, FRIDGE_POS + 1, 1); }

// ==================== MODULE 3: INVENTORY ====================
// Loads inventory.txt (R3.1 to R3.4). Parameters: stock arrays (old ones are freed), count. Returns false if it is missing.
bool loadStock(string **codes, int **vials, int **days, int *count) {
    ifstream fin(STOCK_FILE);
    string line, error;
    int rejected = 0, lines = 0;
    if (!fin) return false;
    getline(fin, line);
    int total = textToNumber(getWord(line, 1));
    if (total < 0) total = 0;
    delete[] *codes; delete[] *vials; delete[] *days;
    *codes = new string[total]; *vials = new int[total]; *days = new int[total]; *count = 0;
    ofstream fout(REJECT_FILE);
    while (lines < total && getline(fin, line)) {
        if (getWord(line, 1) == "")
            continue;                       // skip an empty line
        lines++;
        string code = toCapitals(getWord(line, 1));
        int newVials = textToNumber(getWord(line, 2)), day = textToNumber(getWord(line, 3));
        error = codeError(code);
        if (error == "" && (newVials < 0 || day < DAY_MIN || day > DAY_MAX))
            error = "DATA error, vials or day is wrong";
        int same = findText(*codes, *count, code);
        if (error == "" && same == -1 && *count == MAX_BATCHES) error = "the stock list is full";
        if (error != "") {
            fout << line << "  ->  " << error << endl;
            rejected++;
        } else if (same != -1) {            // same code again: one batch (R3.4)
            (*vials)[same] += newVials;
            if (day < (*days)[same]) (*days)[same] = day;
        } else {
            (*codes)[*count] = code; (*vials)[*count] = newVials; (*days)[*count] = day;
            (*count)++;
        }
    }
    cout << *count << " batches loaded, " << rejected << " line(s) rejected (see " << REJECT_FILE << ").\n";
    return true;
}

// Rewrites the whole of inventory.txt (R3.7). Parameters: stock arrays and count. Returns nothing.
void saveStock(string *codes, int *vials, int *days, int count) {
    ofstream fout(STOCK_FILE);
    fout << count << endl;
    for (int i = 0; i < count; i++) fout << codes[i] << " " << vials[i] << " " << days[i] << endl;
}
// Shows batches as a table (R3.5). Parameters: stock, count, marks of batches to show (0 = all). Returns nothing.
void showStock(string *codes, int *vials, int *days, int count, bool *show) {
    int shown = 0;
    cout << left << setw(20) << "\nCode" << setw(22) << " Vaccine" << right << setw(6) << "Vials" << setw(8) << "Doses"
            << setw(6) << "Day" << setw(8) << "Fridge" << endl;
    for (int i = 0; i < count; i++) {
        if (show != 0 && !show[i]) continue;
        int v = vaccineOf(codes[i]);
        cout << left << setw(20) << codes[i] << setw(21) << VACCINE_NAMES[v] << right << setw(6) << vials[i] << setw(8)
                << vials[i] * DOSES_PER_VIAL[v] << setw(6) << days[i] << setw(8) << fridgeOf(codes[i])
                << (vials[i] == 0 ? "  EMPTY" : "") << endl;
        shown++;
    }
    cout << shown << " batch(es).\n";
}

// Adds a batch by making arrays one larger (R3.6). Parameters: stock, count, position, new values. Returns nothing.
void insertBatch(string **codes, int **vials, int **days, int *count, int pos, string code, int newVials, int day) {
    string *newCodes = new string[*count + 1];
    int *newVialList = new int[*count + 1];
    int *newDays = new int[*count + 1];
    for (int i = 0; i < *count; i++) {
        int to = i;
        if (i >= pos)
            to = i + 1;                     // leave a gap at pos
        newCodes[to] = (*codes)[i]; newVialList[to] = (*vials)[i]; newDays[to] = (*days)[i];
    }
    newCodes[pos] = code; newVialList[pos] = newVials; newDays[pos] = day;
    delete[] *codes; delete[] *vials; delete[] *days;
    *codes = newCodes; *vials = newVialList; *days = newDays;
    (*count)++;
}

// Removes a batch by moving the later ones up. Parameters: stock arrays, pointer to count, position. Returns nothing.
void removeBatch(string *codes, int *vials, int *days, int *count, int pos) {
    for (int i = pos; i < *count - 1; i++) {
        codes[i] = codes[i + 1]; vials[i] = vials[i + 1]; days[i] = days[i + 1];
    }
    (*count)--;
}

// Menu option: adds a new batch. Parameters: stock, count, user, undo arrays and their count. Returns nothing.
void addBatch(string **codes, int **vials, int **days, int *count, string user, string *undoActs, string *undoCodes,
        int undoNums[][UNDO_FIELDS], int *undoCount) {
    if (*count == MAX_BATCHES) { cout << "The stock list is full.\n"; return; }
    string code = cleanText(readText("New batch code: "));
    string error = codeError(code);
    if (error != "") { cout << "Refused: " << error << endl; return; }
    if (findText(*codes, *count, code) != -1) {
        cout << "Refused: this batch already exists. Change its vials instead.\n";
        return;
    }
    int newVials = readNumber("Vials: ", 0, MAX_VIALS);
    int day = readNumber("Day received: ", DAY_MIN, DAY_MAX);
    insertBatch(codes, vials, days, count, *count, code, newVials, day);
    rememberChange(undoActs, undoCodes, undoNums, undoCount, "ADD", code, newVials, day, *count - 1);
    saveStock(*codes, *vials, *days, *count);
    logAction(user, "ADD", code + " vials " + numberToText(newVials));
    cout << "Batch " << code << " added.\n";
}

// Menu option: edits or deletes a batch. Parameters: choice, stock, count, user, undo arrays, their count. Returns nothing.
void changeBatch(int choice, string *codes, int *vials, int *days, int *count, string user, string *undoActs,
        string *undoCodes, int undoNums[][UNDO_FIELDS], int *undoCount) {
    string code = cleanText(readText("Batch code: "));
    int pos = findText(codes, *count, code);
    if (pos == -1) { cout << "No batch has this code.\n"; return; }
    string action = "EDIT", details = code + " deleted, vials " + numberToText(vials[pos]);
    int newVials = 0;
    if (choice == M_DELETE) action = "DELETE";
    else {
        cout << "Vials now: " << vials[pos] << endl;
        newVials = readNumber("New number of vials: ", 0, MAX_VIALS);
        details = code + " from " + numberToText(vials[pos]) + " to " + numberToText(newVials);
    }
    rememberChange(undoActs, undoCodes, undoNums, undoCount, action, code, vials[pos], days[pos], pos);
    if (choice == M_DELETE) removeBatch(codes, vials, days, count, pos);
    else vials[pos] = newVials;
    saveStock(codes, vials, days, *count);
    logAction(user, action, details);
    cout << "Done: " << details << endl;
}

// ==================== MODULE 4: SEARCH ====================
// Recursive match, ? and * (R4.2, R4.3). Parameters: pattern, text, position in each. Returns true if the rest matches.
bool matchPattern(string pattern, string text, int p, int t) {
    if (pattern[p] == '\0')                 // pattern finished: text must be finished too
        return text[t] == '\0';
    if (pattern[p] == '*') {
        if (matchPattern(pattern, text, p + 1, t))          // * matches nothing
            return true;
        return text[t] != '\0' && matchPattern(pattern, text, p, t + 1);    // * takes one
    }
    if (text[t] != '\0' && (pattern[p] == '?' || pattern[p] == text[t]))
        return matchPattern(pattern, text, p + 1, t + 1);
    return false;
}

// Checks a status (R4.5); OK needs expiry and fridge OK. Parameters: status, batch, month, fridge arrays. Returns true/false.
bool matchStatus(string status, string code, int vials, int month, double temps[][READINGS], bool failed[][READINGS]) {
    string expiry = expiryClass(monthsLeft(code, month));
    string fridge = fridgeStatus(temps, failed, fridgeOf(code));
    if (fridge == "SENSOR-FAIL")            // treated exactly like COMPROMISED (R5.3)
        fridge = "COMPROMISED";
    if (status == "EMPTY") return vials == 0;
    if (status == "OK") return expiry == "OK" && fridge == "OK" && vials > 0;
    return expiry == status || fridge == status;
}

// Menu option: the four kinds of search. Parameters: stock arrays, count, month, fridge arrays. Returns nothing.
void searchStock(string *codes, int *vials, int *days, int count, int month, double temps[][READINGS],
        bool failed[][READINGS]) {
    bool show[MAX_BATCHES];
    int matches = 0;
    cout << "1. Part of a code\n2. Pattern (? and *)\n3. Vaccine name\n"
            << "4. Status (EXPIRED, NEAR-EXPIRY, OK, WARNING, COMPROMISED, EMPTY)\n";
    int kind = readNumber("Search by: ", 1, 4);
    string text = cleanText(readText("Search for: "));
    if (text == "") { cout << "Nothing was typed.\n"; return; }
    for (int i = 0; i < count; i++) {
        if (kind == 1) show[i] = containsText(codes[i], text);
        else if (kind == 2) show[i] = matchPattern(text, codes[i], 0, 0);
        else if (kind == 3) show[i] = containsText(VACCINE_NAMES[vaccineOf(codes[i])], text);
        else show[i] = matchStatus(text, codes[i], vials[i], month, temps, failed);
        if (show[i]) matches++;
    }
    if (matches == 0) cout << "No batch matches. 0 matches.\n";
    else {
        showStock(codes, vials, days, count, show);
        cout << "Matches: " << matches << endl;
    }
}

// ==================== MODULE 5: FRIDGES ====================
// Reads temp_log.txt and repairs it (R5.1, R5.2). Parameters: fridge arrays. Returns false if the file is missing.
bool loadTemps(double temps[][READINGS], bool failed[][READINGS]) {
    ifstream fin(TEMP_FILE);
    if (!fin) return false;
    for (int f = 0; f < FRIDGE_COUNT; f++) {
        for (int r = 0; r < READINGS; r++) {
            if (!(fin >> temps[f][r]))
                temps[f][r] = SENSOR_FAILED;        // a missing reading counts as failed
            failed[f][r] = (temps[f][r] == SENSOR_FAILED);
        }
        repairRow(temps[f], failed[f]);
    }
    return true;
}

// Repairs failed readings of one fridge (R5.2). Parameters: readings, failed marks. Returns nothing.
void repairRow(double *row, bool *failed) {
    for (int r = 0; r < READINGS; r++) {
        if (!failed[r]) continue;
        int before = r, after = r;
        while (before >= 0 && failed[before]) before--;
        while (after < READINGS && failed[after]) after++;
        if (before >= 0 && after < READINGS) row[r] = (row[before] + row[after]) / 2;
        else if (before >= 0) row[r] = row[before];
        else if (after < READINGS) row[r] = row[after];
    }
}

// Gives the status of a fridge (R5.3, R5.4, R5.8). Parameters: fridge arrays, fridge number 1 to 6. Returns the status.
string fridgeStatus(double temps[][READINGS], bool failed[][READINGS], int fridge) {
    int fails = 0, inARow = 0, f = fridge - 1;
    string status = "OK";
    for (int r = 0; r < READINGS; r++) if (failed[f][r]) fails++;
    if (fails >= SENSOR_FAIL_COUNT) return "SENSOR-FAIL";
    for (int r = 0; r < READINGS; r++) {
        if (temps[f][r] > DANGER_TEMP) return "COMPROMISED";
        if (temps[f][r] < SAFE_MIN || temps[f][r] > SAFE_MAX) {
            inARow++;
            status = "WARNING";
            if (inARow >= UNSAFE_IN_A_ROW) return "COMPROMISED";
        } else
            inARow = 0;
    }
    return status;
}

// Works out R5.5 for one fridge. Parameters: readings, failed marks, pointers for the four results. Returns nothing.
void fridgeNumbers(double *row, bool *failed, double *low, double *high, double *average, int *fails) {
    double sum = 0; *low = row[0]; *high = row[0]; *fails = 0;
    for (int r = 0; r < READINGS; r++) {
        if (row[r] < *low) *low = row[r];
        if (row[r] > *high) *high = row[r];
        if (failed[r]) (*fails)++;
        sum += row[r];
    }
    *average = sum / READINGS;
}

// Makes the 12-character day line (R5.6). Parameters: readings, failed marks. Returns the line.
string dayLine(double *row, bool *failed) {
    string line = "";
    for (int r = 0; r < READINGS; r++) {
        if (failed[r]) line += 'r';
        else if (row[r] > DANGER_TEMP) line += '!';
        else if (row[r] > SAFE_MAX) line += '+';
        else if (row[r] < SAFE_MIN) line += '-';
        else line += '.';
    }
    return line;
}

// Shows all fridges and the hottest time of day (R5.5 to R5.7). Parameters: fridge arrays. Returns nothing.
void showFridges(double temps[][READINGS], bool failed[][READINGS]) {
    double low, high, average, hottest = SENSOR_FAILED;
    int fails, hotSlot = 0;
    cout << left << setw(8) << "\nFridge" << right << setw(7) << "Min" << setw(8) << "Max" << setw(8) << "Avg" << setw(8)
            << "Failed" << left << "  " << setw(13) << "Status" << "Day line\n";
    for (int f = 0; f < FRIDGE_COUNT; f++) {
        fridgeNumbers(temps[f], failed[f], &low, &high, &average, &fails);
        cout << left << setw(7) << f + 1 << right << setw(7) << decimalText(low) << setw(8) << decimalText(high)
                << setw(8) << decimalText(average) << setw(8) << fails << left << "  " << setw(13) << fridgeStatus(temps,
                failed, f + 1) << dayLine(temps[f], failed[f]) << endl;
    }
    for (int r = 0; r < READINGS; r++) {
        double sum = 0;
        int real = 0;
        for (int f = 0; f < FRIDGE_COUNT; f++)
            if (temps[f][r] != SENSOR_FAILED) {     // skip a fridge with no real reading all day
                sum += temps[f][r]; real++;
            }
        if (real > 0 && sum / real > hottest) { hottest = sum / real; hotSlot = r; }
    }
    int hour = hotSlot * HOURS_PER_READING;
    cout << "Hottest time: " << (hour < DIGITS ? "0" : "") << hour << ":00, average " << decimalText(hottest) << endl;
}

// ==================== MODULE 6: EXPIRY AND HEALTH ====================
// Counts the months left (R6.1). Parameters: code, current month YYMM. Returns the months.
int monthsLeft(string code, int month) {
    int expiry = expiryOf(code);
    return (expiry / PERCENT * MONTHS_IN_YEAR + expiry % PERCENT) - (month / PERCENT * MONTHS_IN_YEAR + month % PERCENT);
}
// Gives the expiry class (R6.2). Parameter: months left. Returns EXPIRED, NEAR-EXPIRY or OK.
string expiryClass(int months) {
    if (months <= EXPIRED_MAX_MONTHS) return "EXPIRED";
    if (months <= NEAR_EXPIRY_MAX_MONTHS) return "NEAR-EXPIRY";
    return "OK";
}
// Writes vials with their doses, for example 15 (300). Parameters: vials, vaccine position. Returns the text.
string vialText(int vials, int vaccine) {
    return numberToText(vials) + " (" + numberToText(vials * DOSES_PER_VIAL[vaccine]) + ")";
}
// Finds why a batch is not usable (R6.3, R6.4). Parameters: code, vials, month, fridge arrays. Returns the reason or "".
string quarantineReason(string code, int vials, int month, double temps[][READINGS], bool failed[][READINGS]) {
    string fridge = fridgeStatus(temps, failed, fridgeOf(code));
    if (expiryClass(monthsLeft(code, month)) == "EXPIRED") return "EXPIRED";
    if (fridge == "COMPROMISED") return "COMPROMISED FRIDGE";
    if (fridge == "SENSOR-FAIL") return "SENSOR-FAIL";
    if (vials < 1) return "EMPTY";
    return "";
}

// Adds up the vials of one vaccine (R6.5). Parameters: codes, vials, count, month, fridge arrays, vaccine position, and
// pointers for usable and quarantined vials. Returns nothing.
void countVials(string *codes, int *vials, int count, int month, double temps[][READINGS], bool failed[][READINGS],
        int vaccine, int *usable, int *quarantined) {
    *usable = 0; *quarantined = 0;
    for (int i = 0; i < count; i++) {
        if (vaccineOf(codes[i]) != vaccine) continue;
        if (quarantineReason(codes[i], vials[i], month, temps, failed) == "") *usable += vials[i];
        else *quarantined += vials[i];
    }
}

// Shows batch health and the vaccine summary (R6.4, R6.5). Parameters: stock, count, month, fridge arrays. Returns nothing.
void showHealth(string *codes, int *vials, int count, int month, double temps[][READINGS], bool failed[][READINGS]) {
    int usable, quarantined;
    cout << left << setw(20) << "\nCode" << setw(8) << " Months" << setw(13) << "Expiry" << setw(13) << "Fridge"
            << "Result\n";
    for (int i = 0; i < count; i++) {
        int months = monthsLeft(codes[i], month);
        string reason = quarantineReason(codes[i], vials[i], month, temps, failed);
        cout << setw(20) << codes[i] << setw(7) << months << setw(13) << expiryClass(months) << setw(13)
                << fridgeStatus(temps, failed, fridgeOf(codes[i])) << (reason == "" ? "USABLE" : "QUARANTINED: " + reason)
                << endl;
    }
    cout << setw(21) << "\nVaccine" << setw(23) << "Usable vials (doses)" << "Quarantined vials (doses)\n";
    for (int v = 0; v < VACCINE_COUNT; v++) {
        countVials(codes, vials, count, month, temps, failed, v, &usable, &quarantined);
        cout << setw(20) << VACCINE_NAMES[v] << setw(23) << vialText(usable, v) << vialText(quarantined, v) << endl;
    }
}

// ==================== MODULE 7: BHUS AND DEMAND ====================
// Reads bhus.txt and sorts by score (R7.1, R7.2). Parameters: names, scores, order. Returns false if the file is missing.
bool loadBhus(string *names, int *scores, int *order) {
    ifstream fin(BHU_FILE);
    string name;
    int index, population, days;
    if (!fin) return false;
    for (int b = 0; b < BHU_COUNT; b++) {
        names[b] = "BHU-" + numberToText(b + 1); scores[b] = 0; order[b] = b;
    }
    while (fin >> index >> name >> population >> days)
        if (index >= 1 && index <= BHU_COUNT) {
            names[index - 1] = name;
            scores[index - 1] = population / POPULATION_DIVISOR + DAYS_WEIGHT * days;
        }
    for (int pass = 0; pass < BHU_COUNT - 1; pass++)        // bubble sort, equal scores do not move
        for (int k = 0; k < BHU_COUNT - 1; k++)
            if (scores[order[k]] < scores[order[k + 1]]) {
                int temp = order[k]; order[k] = order[k + 1]; order[k + 1] = temp;
            }
    return true;
}

// Reads requests.txt and adds the doses (R7.3, R7.4). Parameter: demand array. Returns false if the file is missing.
bool loadDemand(int demand[][VACCINE_COUNT]) {
    ifstream fin(REQUEST_FILE);
    int bhu, vaccine, doses;
    if (!fin) return false;
    for (int b = 0; b < BHU_COUNT; b++)
        for (int v = 0; v < VACCINE_COUNT; v++) demand[b][v] = 0;
    while (fin >> bhu >> vaccine >> doses) {
        if (bhu >= 1 && bhu <= BHU_COUNT && vaccine >= 1 && vaccine <= VACCINE_COUNT && doses > 0)
            demand[bhu - 1][vaccine - 1] += doses;
        else cout << "Request ignored: " << bhu << " " << vaccine << " " << doses << endl;
    }
    return true;
}

// Changes doses to vials, rounded up (R7.5). Parameters: doses, vaccine position. Returns the vials.
int vialsNeeded(int doses, int vaccine) { return (doses + DOSES_PER_VIAL[vaccine] - 1) / DOSES_PER_VIAL[vaccine]; }
// Shows a demand table with totals (R7.6). Parameters: BHU names, 2D table. Returns nothing.
void showDemandTable(string *names, int table[][VACCINE_COUNT]) {
    const int GAP = 3;                      // spaces between two columns
    int columnTotal[VACCINE_COUNT] = {0}, total = 0;
    cout << left << setw(12) << "BHU" << right;
    for (int v = 0; v < VACCINE_COUNT; v++) cout << setw(textLength(VACCINE_NAMES[v]) + GAP) << VACCINE_NAMES[v];
    cout << setw(8) << "Total" << endl;
    for (int b = 0; b < BHU_COUNT; b++) {
        int rowTotal = 0;
        cout << left << setw(12) << names[b] << right;
        for (int v = 0; v < VACCINE_COUNT; v++) {
            cout << setw(textLength(VACCINE_NAMES[v]) + GAP) << table[b][v];
            rowTotal += table[b][v]; columnTotal[v] += table[b][v];
        }
        cout << setw(8) << rowTotal << endl;
        total += rowTotal;
    }
    cout << left << setw(12) << "Total" << right;
    for (int v = 0; v < VACCINE_COUNT; v++) cout << setw(textLength(VACCINE_NAMES[v]) + GAP) << columnTotal[v];
    cout << setw(8) << total << endl;
}

// Shows the serving order and demand tables (R7.6). Parameters: names, scores, order, demand. Returns nothing.
void showBhus(string *names, int *scores, int *order, int demand[][VACCINE_COUNT]) {
    int need[BHU_COUNT][VACCINE_COUNT];
    cout << "\nServing order:\n";
    for (int k = 0; k < BHU_COUNT; k++)
        cout << k + 1 << ". " << names[order[k]] << " (score " << scores[order[k]] << ")\n";
    for (int b = 0; b < BHU_COUNT; b++)
        for (int v = 0; v < VACCINE_COUNT; v++) need[b][v] = vialsNeeded(demand[b][v], v);
    cout << "\nDemand in doses:\n";
    showDemandTable(names, demand);
    cout << "\nDemand in vials:\n";
    showDemandTable(names, need);
}

// ==================== MODULE 8: ALLOCATION ====================
// Picks the batch that gives next (R8.5). Parameters: stock, vials left, vaccine, month, fridges. Returns position or -1.
int pickBatch(string *codes, int *days, int *left, int count, int vaccine, int month, double temps[][READINGS],
        bool failed[][READINGS]) {
    int best = -1; bool bestWarning = false;
    for (int i = 0; i < count; i++) {
        if (vaccineOf(codes[i]) != vaccine || quarantineReason(codes[i], left[i], month, temps, failed) != "") continue;
        bool warning = (fridgeStatus(temps, failed, fridgeOf(codes[i])) == "WARNING");
        bool better;
        if (best == -1) better = true;
        else if (warning != bestWarning)
            better = warning;               // WARNING fridges give first
        else if (expiryOf(codes[i]) != expiryOf(codes[best])) better = expiryOf(codes[i]) < expiryOf(codes[best]);
        else better = days[i] < days[best];
        if (better) { best = i; bestWarning = warning; }
    }
    return best;
}

// Decides the status of a request (R8.4). Parameters: vials needed, vials available. Returns the status.
string requestStatus(int needed, int available) {
    if (available >= needed) return "FULL";
    if (available == 0) return "STOCK-OUT";
    if (available < needed / DEFER_DIVISOR) return "DEFERRED";
    return "PARTIAL";
}

// Makes the allocation plan without changing the stock (R8.2 to R8.6). Parameters: stock arrays, count, month, fridge
// arrays, serving order, demand; the results go to reserve, need, given, used (vials per BHU and batch) and status.
// Returns nothing.
void makePlan(string *codes, int *vials, int *days, int count, int month, double temps[][READINGS],
        bool failed[][READINGS], int *order, int demand[][VACCINE_COUNT], int *reserve, int need[][VACCINE_COUNT],
        int given[][VACCINE_COUNT], int used[][MAX_BATCHES], string status[][VACCINE_COUNT]) {
    int left[MAX_BATCHES], available[VACCINE_COUNT], quarantined;
    for (int v = 0; v < VACCINE_COUNT; v++) {
        countVials(codes, vials, count, month, temps, failed, v, &available[v], &quarantined);
        reserve[v] = available[v] * RESERVE_PERCENT / PERCENT;
        available[v] -= reserve[v];
    }
    for (int i = 0; i < count; i++) {
        left[i] = vials[i];
        for (int b = 0; b < BHU_COUNT; b++) used[b][i] = 0;
    }
    for (int k = 0; k < BHU_COUNT; k++) {
        int b = order[k];
        for (int v = 0; v < VACCINE_COUNT; v++) {
            need[b][v] = vialsNeeded(demand[b][v], v);
            given[b][v] = 0;
            status[b][v] = requestStatus(need[b][v], available[v]);
            if (status[b][v] == "FULL") given[b][v] = need[b][v];
            else if (status[b][v] == "PARTIAL") given[b][v] = available[v];
            available[v] -= given[b][v];
            int toGive = given[b][v];
            while (toGive > 0) {            // one request may use more than one batch
                int i = pickBatch(codes, days, left, count, v, month, temps, failed);
                int take = toGive;
                if (left[i] < take) take = left[i];
                used[b][i] += take; left[i] -= take; toGive -= take;
            }
        }
    }
}

// Writes the allocation file: a table for people, then the plan numbers for the program (R8.7). Parameters: file name,
// codes, count, BHU names, order and all plan arrays. Returns nothing.
void writePlan(string fileName, string *codes, int count, string *names, int *order, int demand[][VACCINE_COUNT],
        int *reserve, int need[][VACCINE_COUNT], int given[][VACCINE_COUNT], int used[][MAX_BATCHES],
        string status[][VACCINE_COUNT]) {
    ofstream fout(fileName);
    fout << "MONTHLY ALLOCATION\nReserve (vials kept back):\n";
    for (int v = 0; v < VACCINE_COUNT; v++) fout << "  " << VACCINE_NAMES[v] << ": " << reserve[v] << endl;
    fout << left << endl << setw(10) << "BHU" << setw(21) << "Vaccine" << setw(7) << "Doses" << setw(8) << "Needed"
            << setw(7) << "Given" << setw(11) << "Status" << "Batches used\n";
    for (int k = 0; k < BHU_COUNT; k++) {
        int b = order[k];
        for (int v = 0; v < VACCINE_COUNT; v++) {
            if (demand[b][v] == 0) continue;
            fout << setw(10) << names[b] << setw(21) << VACCINE_NAMES[v] << setw(7) << demand[b][v] << setw(8)
                    << need[b][v] << setw(7) << given[b][v] << setw(11) << status[b][v];
            for (int i = 0; i < count; i++)
                if (used[b][i] > 0 && vaccineOf(codes[i]) == v) fout << codes[i] << " (" << used[b][i] << ") ";
            fout << endl;
        }
    }
    fout << PLAN_MARK << endl;
    for (int v = 0; v < VACCINE_COUNT; v++) fout << reserve[v] << " ";
    fout << endl;
    for (int b = 0; b < BHU_COUNT; b++) {
        for (int v = 0; v < VACCINE_COUNT; v++) fout << need[b][v] << " " << given[b][v] << " ";
        fout << endl;
    }
    for (int b = 0; b < BHU_COUNT; b++)
        for (int i = 0; i < count; i++)
            if (used[b][i] > 0) fout << b << " " << codes[i] << " " << used[b][i] << endl;
}

// Reads the plan of a month back from its file, so it also works after a restart. Parameters: month, codes, count; the
// results go to reserve, need, given and used. Returns false if there is no complete plan.
bool loadPlan(int month, string *codes, int count, int *reserve, int need[][VACCINE_COUNT], int given[][VACCINE_COUNT],
        int used[][MAX_BATCHES]) {
    ifstream fin(monthFile("allocation", month));
    string line = "", code;
    int bhu, amount;
    while (line != PLAN_MARK)
        if (!getline(fin, line)) return false;
    for (int v = 0; v < VACCINE_COUNT; v++) fin >> reserve[v];
    for (int b = 0; b < BHU_COUNT; b++) {
        for (int v = 0; v < VACCINE_COUNT; v++) fin >> need[b][v] >> given[b][v];
        for (int i = 0; i < MAX_BATCHES; i++) used[b][i] = 0;
    }
    if (!fin) return false;
    while (fin >> bhu >> code >> amount) {
        int i = findText(codes, count, code);
        if (i != -1 && bhu >= 0 && bhu < BHU_COUNT) used[bhu][i] = amount;
    }
    return true;
}

// ==================== MODULE 9: COLD BOXES ====================
// Recursive search for the fewest boxes, then the fewest empty places (R9.3, R9.4). Parameters: vials still to pack, box
// type to try, boxes so far, current combination, best combination, pointers to the best number of boxes and empty
// places. Returns nothing.
void packBoxes(int left, int type, int boxes, int *current, int *best, int *bestBoxes, int *bestEmpty) {
    if (left <= 0) {                        // everything is packed: is this better?
        if (boxes < *bestBoxes || (boxes == *bestBoxes && -left < *bestEmpty)) {
            *bestBoxes = boxes; *bestEmpty = -left;
            for (int i = 0; i < BOX_TYPES; i++) best[i] = current[i];
        }
        return;
    }
    if (type == BOX_TYPES) return;
    int biggest = BOX_SIZE[type];
    for (int i = type; i < BOX_TYPES; i++) if (BOX_SIZE[i] > biggest) biggest = BOX_SIZE[i];
    if (boxes + (left + biggest - 1) / biggest > *bestBoxes)
        return;                             // this path can never be better
    current[type]++;                        // choice 1: use one more box of this type
    packBoxes(left - BOX_SIZE[type], type, boxes + 1, current, best, bestBoxes, bestEmpty);
    current[type]--;                        // choice 2: go on to the next type
    packBoxes(left, type + 1, boxes, current, best, bestBoxes, bestEmpty);
}

// Describes the best boxes for a number of vials. Parameter: vials. Returns the text.
string boxText(int vials) {
    int current[BOX_TYPES] = {0}, best[BOX_TYPES] = {0}, bestBoxes = vials + 1, bestEmpty = 0;
    string text = "";
    if (vials == 0) return "no boxes";
    packBoxes(vials, 0, 0, current, best, &bestBoxes, &bestEmpty);
    for (int i = 0; i < BOX_TYPES; i++)
        if (best[i] > 0) text += numberToText(best[i]) + " " + BOX_NAMES[i] + ", ";
    return text + numberToText(bestEmpty) + " empty places";
}

// Adds up the vials one BHU receives. Parameter: its row of given vials. Returns the total.
int bhuVials(int *given) {
    int total = 0;
    for (int v = 0; v < VACCINE_COUNT; v++) total += given[v];
    return total;
}
// Describes the boxes of every BHU (R9.2, R9.5). Parameters: BHU names, order, given vials. Returns the text.
string packingText(string *names, int *order, int given[][VACCINE_COUNT]) {
    string text = "COLD BOXES\n";
    for (int k = 0; k < BHU_COUNT; k++) {
        int b = order[k], opvVials = given[b][OPV], others = bhuVials(given[b]) - opvVials;
        if (opvVials + others == 0) continue;
        text += names[b] + ":\n";
        text += "  OPV, " + numberToText(opvVials) + " vials: " + boxText(opvVials) + "\n";
        text += "  Other vaccines, " + numberToText(others) + " vials: " + boxText(others) + "\n";
    }
    return text;
}

// ==================== MODULE 10: TRIPS ====================
// Reads the 6 x 6 distance table (R10.1). Parameter: 2D array. Returns false if the file is missing or short.
bool loadDistances(int dist[][PLACES]) {
    ifstream fin(DISTANCE_FILE);
    for (int i = 0; i < PLACES; i++)
        for (int j = 0; j < PLACES; j++) if (!(fin >> dist[i][j])) return false;
    return true;
}

// Recursive search of every visiting order (R10.3). Stops are tried in priority order and only a shorter route replaces
// the best one, so ties follow R10.4. Parameters: distances, stops, their number, place in the route, km so far, current
// route, visited marks, best route, pointer to the best km. Returns nothing.
void findRoute(int dist[][PLACES], int *stops, int size, int place, int km, int *current, bool *visited, int *best,
        int *bestKm) {
    int from = 0;                           // 0 is the depot, BHUs are 1 to 5
    if (place > 0) from = current[place - 1] + 1;
    if (place == size) {                    // all stops visited: go back to the depot
        km += dist[from][0];
        if (*bestKm == -1 || km < *bestKm) {
            *bestKm = km;
            for (int i = 0; i < size; i++) best[i] = current[i];
        }
        return;
    }
    for (int i = 0; i < size; i++)
        if (!visited[i]) {
            visited[i] = true; current[place] = stops[i];
            findRoute(dist, stops, size, place + 1, km + dist[from][stops[i] + 1], current, visited, best, bestKm);
            visited[i] = false;
        }
}

// Plans all trips (R10.2 to R10.5). Parameters: distances, serving order, given vials; the results go to trips (stops in
// route order), sizes and km. Returns the number of trips.
int planTrips(int dist[][PLACES], int *order, int given[][VACCINE_COUNT], int trips[][BHU_COUNT], int *sizes, int *km) {
    int waiting[BHU_COUNT], waitCount = 0, first = 0, tripCount = 0, current[BHU_COUNT];
    for (int k = 0; k < BHU_COUNT; k++)
        if (bhuVials(given[order[k]]) > 0) waiting[waitCount++] = order[k];
    while (first < waitCount) {
        int size = 1, load = bhuVials(given[waiting[first]]);
        while (first + size < waitCount && load + bhuVials(given[waiting[first + size]]) <= VAN_CAPACITY) {
            load += bhuVials(given[waiting[first + size]]);
            size++;
        }
        bool fits = false;
        while (!fits) {
            bool visited[BHU_COUNT] = {false};
            km[tripCount] = -1;
            findRoute(dist, waiting + first, size, 0, 0, current, visited, trips[tripCount], &km[tripCount]);
            if (size > 1 && tripHours(km[tripCount], size) > MAX_TRIP_HOURS)
                size--;                     // the last BHU waits for the next trip
            else fits = true;
        }
        sizes[tripCount] = size; tripCount++; first += size;
    }
    return tripCount;
}

// Works out the hours of a trip (R10.5). Parameters: km, number of stops. Returns the hours.
double tripHours(int km, int stops) { return km / VAN_SPEED + HOURS_PER_STOP * stops; }
// Describes all trips (R10.6). Parameters: names, given vials, trips, sizes, km, number of trips. Returns the text.
string tripText(string *names, int given[][VACCINE_COUNT], int trips[][BHU_COUNT], int *sizes, int *km, int tripCount) {
    string text = "VAN TRIPS\n";
    for (int t = 0; t < tripCount; t++) {
        int load = 0;
        text += "Trip " + numberToText(t + 1) + ": Depot";
        for (int s = 0; s < sizes[t]; s++) { text += " -> " + names[trips[t][s]]; load += bhuVials(given[trips[t][s]]); }
        double hours = tripHours(km[t], sizes[t]);
        text += " -> Depot\n  " + numberToText(load) + " vials, " + numberToText(km[t]) + " km, " + decimalText(hours)
                + " hours";
        if (sizes[t] == 1 && hours > MAX_TRIP_HOURS) text += "  SPECIAL VAN";
        if (load > VAN_CAPACITY) text += "  OVER VAN CAPACITY";
        text += "\n";
    }
    return text;
}

// Checks that the stock still has the planned vials. Parameters: vials, count, given, used. Returns true or false.
bool planFitsStock(int *vials, int count, int given[][VACCINE_COUNT], int used[][MAX_BATCHES]) {
    for (int b = 0; b < BHU_COUNT; b++) {
        int found = 0;
        for (int i = 0; i < count; i++) found += used[b][i];
        if (found != bhuVials(given[b]))
            return false;                   // a planned batch was deleted
    }
    for (int i = 0; i < count; i++) {
        int total = 0;
        for (int b = 0; b < BHU_COUNT; b++) total += used[b][i];
        if (total > vials[i]) return false;
    }
    return true;
}

// Shows the trips and dispatches them after the user confirms (R10.6, R10.7). Parameters: stock arrays, count, month,
// user, BHU names, order, distances, given and used plan arrays. Returns true if vials were sent.
bool dispatch(string *codes, int *vials, int *days, int count, int month, string user, string *names, int *order,
        int dist[][PLACES], int given[][VACCINE_COUNT], int used[][MAX_BATCHES]) {
    int trips[BHU_COUNT][BHU_COUNT], sizes[BHU_COUNT], km[BHU_COUNT];
    int tripCount = planTrips(dist, order, given, trips, sizes, km);
    string text = tripText(names, given, trips, sizes, km, tripCount);
    string fileName = monthFile("dispatch", month);
    cout << endl << text;
    if (tripCount == 0) { cout << "No BHU receives vials, so there is nothing to dispatch.\n"; return false; }
    if (fileExists(fileName)) { cout << "This month is already dispatched (see " << fileName << ").\n"; return false; }
    if (!planFitsStock(vials, count, given, used)) {
        cout << "Cannot dispatch: planned batches were changed. Undo the stock changes first.\n";
        return false;
    }
    string answer = "";
    while (answer != "Y" && answer != "N") answer = cleanText(readText("Confirm dispatch (Y/N): "));
    if (answer == "N") { cout << "Not dispatched.\n"; return false; }
    for (int i = 0; i < count; i++)
        for (int b = 0; b < BHU_COUNT; b++) vials[i] -= used[b][i];
    saveStock(codes, vials, days, count);
    ofstream fout(fileName);
    fout << packingText(names, order, given) << endl << text;
    logAction(user, "DISPATCH", fileName + ", trips " + numberToText(tripCount));
    cout << "Dispatched. Stock updated and " << fileName << " saved.\n";
    return true;
}

// ==================== MODULE 11: AUDIT LOG AND UNDO ====================
// Finds the next serial from the last line of the log (R11.2). No parameters. Returns the serial.
int nextSerial() {
    ifstream fin(LOG_FILE);
    string line, last = "";
    while (getline(fin, line))
        if (line != "") last = line;
    int serial = 0;
    for (int i = 1; last != "" && isdigit(last[i]); i++)    // skip the T
        serial = serial * DIGITS + (last[i] - '0');
    return serial + 1;
}

// Adds one line to the log (R11.1). Parameters: user, action, details. Returns nothing.
void logAction(string user, string action, string details) {
    string serial = numberToText(nextSerial());
    while (textLength(serial) < SERIAL_DIGITS) serial = "0" + serial;
    ofstream fout(LOG_FILE, ios::app);
    fout << "T" << serial << " | " << user << " | " << action << " | " << details << endl;
}

// Shows the last 15 log lines, oldest at the top (R11.5). No parameters. Returns nothing.
void showLog() {
    string lines[LOG_LINES_SHOWN], line;
    int total = 0;
    ifstream fin(LOG_FILE);
    while (getline(fin, line)) {
        lines[total % LOG_LINES_SHOWN] = line;      // a new line replaces the oldest one
        total++;
    }
    int start = 0;
    if (total > LOG_LINES_SHOWN) start = total - LOG_LINES_SHOWN;
    cout << endl;
    for (int i = start; i < total; i++) cout << lines[i % LOG_LINES_SHOWN] << endl;
}

// Stores a stock change, at most 5 (R11.4). Parameters: undo arrays, their count, and the old values. Returns nothing.
void rememberChange(string *undoActs, string *undoCodes, int undoNums[][UNDO_FIELDS], int *undoCount, string action,
        string code, int vials, int day, int pos) {
    if (*undoCount == UNDO_LIMIT) {
        for (int i = 0; i < UNDO_LIMIT - 1; i++) {
            undoActs[i] = undoActs[i + 1]; undoCodes[i] = undoCodes[i + 1];
            for (int j = 0; j < UNDO_FIELDS; j++) undoNums[i][j] = undoNums[i + 1][j];
        }
        (*undoCount)--;
    }
    undoActs[*undoCount] = action; undoCodes[*undoCount] = code; undoNums[*undoCount][UNDO_VIALS] = vials;
    undoNums[*undoCount][UNDO_DAY] = day; undoNums[*undoCount][UNDO_POS] = pos;
    (*undoCount)++;
}

// Menu option: undoes the newest change (R11.4). Parameters: stock, count, user, undo arrays, their count. Returns nothing.
void undoChange(string **codes, int **vials, int **days, int *count, string user, string *undoActs, string *undoCodes,
        int undoNums[][UNDO_FIELDS], int *undoCount) {
    if (*undoCount == 0) { cout << "There is nothing to undo.\n"; return; }
    (*undoCount)--;
    int u = *undoCount;
    int pos = findText(*codes, *count, undoCodes[u]);
    if (undoActs[u] == "DELETE")
        insertBatch(codes, vials, days, count, undoNums[u][UNDO_POS], undoCodes[u], undoNums[u][UNDO_VIALS],
                undoNums[u][UNDO_DAY]);
    else if (undoActs[u] == "EDIT") (*vials)[pos] = undoNums[u][UNDO_VIALS];
    else removeBatch(*codes, *vials, *days, count, pos);
    saveStock(*codes, *vials, *days, *count);
    logAction(user, "UNDO", undoActs[u] + " " + undoCodes[u]);
    cout << "Undone: " << undoActs[u] << " " << undoCodes[u] << endl;
}

// ==================== MODULE 12: REPORT ====================
// Sorts pointers, biggest value first; the values do not move (R12.7). Parameters: pointers, size. Returns nothing.
void sortPointers(double **list, int size) {
    for (int pass = 0; pass < size - 1; pass++)
        for (int i = 0; i < size - 1 - pass; i++)
            if (*list[i] < *list[i + 1]) { double *temp = list[i]; list[i] = list[i + 1]; list[i + 1] = temp; }
}

// Writes parts 1 and 2 of the report: stock and fridges (R12.2, R12.3). Parameters: output file, codes, vials, count,
// month, fridge arrays, whether a plan exists, reserve. Returns nothing.
void reportStock(ofstream *fout, string *codes, int *vials, int count, int month, double temps[][READINGS],
        bool failed[][READINGS], bool planned, int *reserve) {
    int usable, quarantined;
    *fout << "PART 1: STOCK NOW, vials (doses)\n" << left << setw(21) << "Vaccine" << setw(15) << "Usable" << setw(15)
            << "Reserved" << "Quarantined\n";
    for (int v = 0; v < VACCINE_COUNT; v++) {
        countVials(codes, vials, count, month, temps, failed, v, &usable, &quarantined);
        if (!planned) reserve[v] = usable * RESERVE_PERCENT / PERCENT;
        *fout << setw(21) << VACCINE_NAMES[v] << setw(15) << vialText(usable, v) << setw(15) << vialText(reserve[v], v)
                << vialText(quarantined, v) << endl;
    }
    *fout << "\nPART 2: FRIDGES\n";
    for (int f = 1; f <= FRIDGE_COUNT; f++) *fout << "Fridge " << f << ": " << fridgeStatus(temps, failed, f) << endl;
}

// Report part 3: BHUs by fill rate (R12.4). Parameters: file, names, order, need, given. Returns nothing.
void reportBhus(ofstream *fout, string *names, int *order, int need[][VACCINE_COUNT], int given[][VACCINE_COUNT]) {
    double rates[BHU_COUNT], *ranking[BHU_COUNT];
    for (int b = 0; b < BHU_COUNT; b++) {
        rates[b] = 0;                       // a BHU with no request goes last
        if (bhuVials(need[b]) > 0) rates[b] = bhuVials(given[b]) * double(PERCENT) / bhuVials(need[b]);
    }
    for (int k = 0; k < BHU_COUNT; k++)
        ranking[k] = &rates[order[k]];      // priority order first, so ties keep it
    sortPointers(ranking, BHU_COUNT);
    for (int k = 0; k < BHU_COUNT; k++) {
        int b = ranking[k] - rates;         // the pointer tells which BHU it is
        *fout << k + 1 << ". " << left << setw(12) << names[b] << decimalText(rates[b]) << "%  (" << bhuVials(given[b])
                << " of " << bhuVials(need[b]) << " vials)\n";
    }
}

// Report part 5: batches by doses (R12.6). Parameters: file, codes, vials, count. Returns nothing.
void reportBatches(ofstream *fout, string *codes, int *vials, int count) {
    double doses[MAX_BATCHES], *ranking[MAX_BATCHES];
    for (int i = 0; i < count; i++) { doses[i] = vials[i] * DOSES_PER_VIAL[vaccineOf(codes[i])]; ranking[i] = &doses[i]; }
    sortPointers(ranking, count);
    for (int k = 0; k < count; k++) {
        int i = ranking[k] - doses;
        *fout << k + 1 << ". " << codes[i] << "  " << vials[i] * DOSES_PER_VIAL[vaccineOf(codes[i])] << " doses\n";
    }
}

// Menu option: writes and shows the report (R12.1). Parameters: all data arrays, month, user. Returns nothing.
void makeReport(string *codes, int *vials, int count, int month, double temps[][READINGS], bool failed[][READINGS],
        string *names, int *order, int dist[][PLACES], string user) {
    int reserve[VACCINE_COUNT], need[BHU_COUNT][VACCINE_COUNT], given[BHU_COUNT][VACCINE_COUNT];
    int used[BHU_COUNT][MAX_BATCHES], trips[BHU_COUNT][BHU_COUNT], sizes[BHU_COUNT], km[BHU_COUNT];
    string fileName = monthFile("report", month);
    bool planned = loadPlan(month, codes, count, reserve, need, given, used);
    ofstream fout(fileName);
    fout << "COLD CHAIN MONTHLY REPORT " << month << "\n\n";
    reportStock(&fout, codes, vials, count, month, temps, failed, planned, reserve);
    fout << "\nPART 3: BHUS BY FILL RATE\n";
    if (planned) reportBhus(&fout, names, order, need, given);
    else fout << "Allocation has not been run this month.\n";
    fout << "\nPART 4: TOTAL KM\n";
    if (planned) {
        int total = 0, tripCount = planTrips(dist, order, given, trips, sizes, km);
        for (int t = 0; t < tripCount; t++) total += km[t];
        fout << total << " km" << (fileExists(monthFile("dispatch", month)) ? "" : " planned, not dispatched yet")
                << endl;
    } else
        fout << "0 km\n";
    fout << "\nPART 5: BATCHES BY DOSES HELD\n";
    reportBatches(&fout, codes, vials, count);
    fout.close();
    logAction(user, "REPORT", fileName);
    cout << endl;
    showFile(fileName);
    cout << "\nSaved in " << fileName << endl;
}

// ==================== MAIN MENU ====================
// Checks if a role may use a menu option (R1.7). Parameters: role letter, choice. Returns true or false.
bool roleAllows(char role, int choice) {
    if (role == 'A' || choice == M_LOGOUT) return true;
    if (role == 'S') return choice < M_ADD_USER;
    return choice == M_SEARCH || choice == M_REPORT;        // Viewer
}

// Shows the options of a role and reads a choice (I.1). Parameter: role letter. Returns the choice.
int readChoice(char role) {
    cout << "\n============== MAIN MENU ==============\n";
    for (int i = 1; i <= M_LOG; i++)
        if (roleAllows(role, i)) cout << setw(3) << right << i << ". " << MENU_TEXT[i] << endl;
    cout << "  0. " << MENU_TEXT[M_LOGOUT] << endl;
    while (true) {
        int choice = readNumber("Choice: ", 0, M_LOG);
        if (roleAllows(role, choice)) return choice;
        cout << "Your role cannot use this option.\n";
    }
}

// Loads the five data files. Parameters: all data arrays and the batch count. Returns false if a file is missing.
bool loadAll(string **codes, int **vials, int **days, int *count, double temps[][READINGS], bool failed[][READINGS],
        string *bhuNames, int *scores, int *order, int demand[][VACCINE_COUNT], int dist[][PLACES]) {
    string missing = "";
    if (!loadStock(codes, vials, days, count)) missing += " " + STOCK_FILE;
    if (!loadTemps(temps, failed)) missing += " " + TEMP_FILE;
    if (!loadBhus(bhuNames, scores, order)) missing += " " + BHU_FILE;
    if (!loadDemand(demand)) missing += " " + REQUEST_FILE;
    if (!loadDistances(dist)) missing += " " + DISTANCE_FILE;
    if (missing == "") return true;
    cout << "Cannot read:" << missing << "\nPut the file(s) in the program's folder, then choose " << M_RELOAD << ".\n";
    return false;
}

// Runs allocation, box plan and trips. Parameters: choice, stock arrays, count, month, fridge arrays, BHU names, order,
// demand, distances, user. Returns true if vials were dispatched.
bool planOption(int choice, string *codes, int *vials, int *days, int count, int month, double temps[][READINGS],
        bool failed[][READINGS], string *bhuNames, int *order, int demand[][VACCINE_COUNT], int dist[][PLACES],
        string user) {
    int reserve[VACCINE_COUNT], need[BHU_COUNT][VACCINE_COUNT], given[BHU_COUNT][VACCINE_COUNT];
    int used[BHU_COUNT][MAX_BATCHES];
    string status[BHU_COUNT][VACCINE_COUNT], fileName = monthFile("allocation", month);
    if (choice == M_ALLOCATE) {
        if (fileExists(fileName))
            cout << "Refused: allocation was already run this month. Here is " << fileName << ":\n\n";
        else {
            makePlan(codes, vials, days, count, month, temps, failed, order, demand, reserve, need, given, used, status);
            writePlan(fileName, codes, count, bhuNames, order, demand, reserve, need, given, used, status);
            logAction(user, "ALLOCATE", fileName);
            cout << "Allocation saved in " << fileName << ":\n\n";
        }
        showFile(fileName);
        return false;
    }
    if (!loadPlan(month, codes, count, reserve, need, given, used)) {
        cout << "Run the monthly allocation first.\n";
        return false;
    }
    if (choice == M_PACK) { cout << endl << packingText(bhuNames, order, given); return false; }
    return dispatch(codes, vials, days, count, month, user, bhuNames, order, dist, given, used);
}

// Runs the menu for one user until logout (I.2). Parameters: user arrays, their count, user index. Returns nothing.
void runSession(string *names, string *passes, char *roles, int *tries, int *userCount, int me) {
    string *codes = 0, user = names[me], bhuNames[BHU_COUNT], undoActs[UNDO_LIMIT], undoCodes[UNDO_LIMIT];
    int *vials = 0, *days = 0, count = 0, undoCount = 0, undoNums[UNDO_LIMIT][UNDO_FIELDS];
    int scores[BHU_COUNT], order[BHU_COUNT], demand[BHU_COUNT][VACCINE_COUNT], dist[PLACES][PLACES];
    double temps[FRIDGE_COUNT][READINGS];
    bool failed[FRIDGE_COUNT][READINGS];
    int month = readMonth();
    bool ready = loadAll(&codes, &vials, &days, &count, temps, failed, bhuNames, scores, order, demand, dist);
    int choice = readChoice(roles[me]);
    while (choice != M_LOGOUT) {
        if (choice == M_ADD_USER) addUser(names, passes, roles, tries, userCount, user);
        else if (choice == M_UNLOCK) unlockUser(names, passes, roles, tries, *userCount, user);
        else if (choice == M_LIST_USERS) listUsers(names, roles, tries, *userCount);
        else if (choice == M_LOG) showLog();
        else if (choice == M_BOXES) cout << boxText(readNumber("Number of vials: ", 1, MAX_VIALS)) << endl;
        else if (choice == M_DECODE) checkCodeOption();
        else if (choice == M_RELOAD) {
            ready = loadAll(&codes, &vials, &days, &count, temps, failed, bhuNames, scores, order, demand, dist);
            undoCount = 0;
        } else if (!ready)
            cout << "A data file is missing. Choose " << M_RELOAD << " after you add it.\n";
        else if (choice == M_SHOW) showStock(codes, vials, days, count, 0);
        else if (choice == M_SEARCH) searchStock(codes, vials, days, count, month, temps, failed);
        else if (choice == M_ADD) addBatch(&codes, &vials, &days, &count, user, undoActs, undoCodes, undoNums, &undoCount);
        else if (choice == M_CHANGE || choice == M_DELETE)
            changeBatch(choice, codes, vials, days, &count, user, undoActs, undoCodes, undoNums, &undoCount);
        else if (choice == M_UNDO)
            undoChange(&codes, &vials, &days, &count, user, undoActs, undoCodes, undoNums, &undoCount);
        else if (choice == M_FRIDGES) showFridges(temps, failed);
        else if (choice == M_HEALTH) showHealth(codes, vials, count, month, temps, failed);
        else if (choice == M_BHUS) showBhus(bhuNames, scores, order, demand);
        else if (choice == M_REPORT) makeReport(codes, vials, count, month, temps, failed, bhuNames, order, dist, user);
        else if (planOption(choice, codes, vials, days, count, month, temps, failed, bhuNames, order, demand, dist, user))
            undoCount = 0;                  // sent vials cannot be undone
        choice = readChoice(roles[me]);
    }
    delete[] codes; delete[] vials; delete[] days;
    cout << "Logged out.\n";
}
