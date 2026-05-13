#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <ctime>
#include <string>

using namespace std;

int activePatient = 0;
int activeDoctor = 0;
int activeAdmin = 0;

bool displayed = false;

class Person {
protected:
    string name;
public:
    virtual void showInfo() = 0;
    virtual string getRole() = 0;
};

class Patient : public Person {
    float balance;
    int ID;
    int age;
    char gender;
    string contact;
    string password;


public:
    friend class FileHandler;
    friend class StoragePatients;
    friend void payBill(sf::RenderWindow& win, sf::Event event, FileHandler handler);
    friend void topUp(sf::RenderWindow& win, sf::Event event, FileHandler handler);
    friend void showAllPatients(sf::RenderWindow& window, FileHandler handler);

    Patient() {
        this->balance = 0;
        this->ID = -1;
        this->age = 0;
        this->gender = 'u';
        this->contact = 'e';
    }

    Patient(int ID, string name, float balance, int age, char gender, string contact, string password) {
        this->balance = balance;
        this->ID = ID;
        this->age = age;
        this->gender = gender;
        this->contact = contact;
        this->password = password;
        this->name = name;
    }

    int getId() {
        return ID;
    }

    void showInfo() override {
        cout << "PATIENT";
    }
    string getRole() override {
        return "PATIENT";
    }

    

    Patient& operator+=(int n) {
        this->balance += n;
        return *this;
    }

    Patient& operator-=(int n) {
        this->balance -= n;
        return *this;
    }

    bool operator==(Patient& patient) {
        if (this->ID == patient.ID) {
            return true;
        }
        else return false;
    }

    friend ostream& operator<<(ostream& out, Patient D) {
        cout << D.name << endl;
    }
};

class Doctor : public Person {
    static int nextID;

    string specialization;
    float consultationFee;
    int ID;
    string contact;
    string password;
    float fee;

public:
    friend class FileHandler;
    friend class StorageDoctors;
    friend void showAllDoctors(sf::RenderWindow& window, FileHandler handler);

    void showInfo() {

    }
    string getRole() {
        return specialization;
    }

    Doctor() {};
    Doctor(string name, string specialization, string number, string password, float fee) {
        this->name = name;
        this->specialization = specialization;
        this->contact = number;
        this->password = password;
        this->fee = fee;
        ID = nextID++;
    }



    bool operator==(Doctor& doctor) {
        if (this->ID == doctor.ID) {
            return true;
        }
        else {
            return false;
        }
    }

    int getId() {
        return ID;
    }
    
    friend ostream& operator<<(ostream& out, Doctor D) {
        cout << D.name << endl;
    }
};

class Admin : public Person {
    static int nextID;

    int ID;
    string name;
    string password;
    friend class FileHandler;
    friend class StorageAdmins;
public:
    
    Admin() {

    }

    Admin(string name, string password) {
        this->name = name;
        this->password = password;
        ID = nextID++;
    }

    void showInfo() {

    }
    string getRole() {
        return "ROLE";
    }

    int getID() {
        return ID;
    }

    friend ostream& operator<<(ostream& out, Admin D) {
        cout << D.name << endl;
    }
};

class Appointment {
    static int nextID;
    
    int patientID;
    int doctorID;
    int status;
    int ID;
    string time;
    string date;

public:
    friend class FileHandler;
    friend void showAppointments(sf::RenderWindow& window, sf::Event event);
    friend void viewTodaysAppointments(sf::RenderWindow& window, sf::Event event);
    friend void markAppsAsDone(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void markAppNShow(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    Appointment() {}
    Appointment(string time, string date, int doctorID, int patientID) {
        this->status = 0;
        this->time = time;
        this->date = date;
        this->doctorID = doctorID;
        this->patientID = patientID;
        
        this->ID = nextID++;

    }

    bool operator==(Appointment& appointment) {
        if ((!this->status && !appointment.status) && (this->date == appointment.date) && (this->doctorID == appointment.doctorID) && (this->time
            == appointment.time) && (this->patientID == appointment.patientID)) {
            return true;
        }
        else {
            return false;
        }
    }

    int getID() {
        return ID;
    }

    string info() {
        return ("APPOINTMENT ID: " + to_string(ID) + "\nPATIENT ID: " + to_string(patientID) + "\nDATE: " + date + "\nTIME: " + time + "\nSTATUS: " + ((status == 0) ? "PENDING" : (status == 1) ? "COMPLETED" : "NO SHOW") + "\n\n");
    }
    
    friend ostream& operator<<(ostream& out, Appointment D) {
        cout << D.ID << endl;
    }
};

class Bill {

    static int nextID;

    int ID;
    float amount;
    int patientID;
    bool paid;
    int appointmentID;
    string date;
public:
    friend class FileHandler;
    friend class StorageBills;
    friend void showBills(sf::RenderWindow& window, sf::Event event);
    friend void payBill(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void showUnpaidBills(sf::RenderWindow& window);

    Bill() {
        amount = 0;
    }
    Bill(int patientID, float amount, int appointmentID, string date) {
        this->amount = amount;
        this->date = date;
        this->appointmentID = appointmentID;
        paid = false;
        this->patientID = patientID;
        ID = nextID++;
    }

    void setAmount(int amount) {
        this->amount = amount;
    }

    int getID() {
        return ID;
    }

    void pay() {
        paid = true;
    }

    friend ostream& operator<<(ostream& out, Bill D) {
        cout << D.ID << endl;
    }
};

class Prescription {
    static int nextID;
    
    int doctorID;
    int patientID;
    int appointmentID;

    string* medicines;
    string note;    

    int numberOfMedicines;

    int ID;
    string date;

public:
    friend class FileHandler;
    friend void showPrescriptions(sf::RenderWindow& window, sf::Event event);
    Prescription() {
        numberOfMedicines = 0;
        ID = nextID++;
    }

    Prescription(int dId, int pId, int aId, string date) {
        this->doctorID = dId;
        this->patientID = pId;
        this->appointmentID = aId;

        this->date = date;

        numberOfMedicines = 0;
        ID = nextID++;
    }

    int getID() {
        return ID;
    }

    void pushMed(string medicine) {
        string* temp = new string[numberOfMedicines];
        for (int i = 0; i < numberOfMedicines; i++) {
            temp[i] = this->medicines[i];
        }

        this->medicines = new string[++numberOfMedicines];
        for (int i = 0; i < numberOfMedicines - 1; i++) {
            this->medicines[i] = temp[i];
        }

        this->medicines[numberOfMedicines - 1] = medicine;
        delete[] temp;
    }

    void addNote(string note) {
        this->note = note;
    }

    friend ostream& operator<<(ostream& out, Prescription D) {
        cout << D.ID << endl;
    }

    
};

class StoragePatients {
    friend class FileHandler;
    Patient data[100];
    int count;

public:
    friend class FileHandler;
    friend void payBill(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void topUp(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void showAllPatients(sf::RenderWindow& window, FileHandler handler);
    StoragePatients() {
        count = 0;
    }

    void push(Patient patient) {
        if (count < 100) {
            data[count - 1] = patient;
        }
    }

    void pop() {
        count--;
    }

    float getBalanceById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                return data[i].balance;
            }
        }

        return -1;
    }
    void popID(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getId() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }

    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                return i;
            }
        }

        return -1;
    }

    int  validIdAndPass(int id, string pass) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id && data[i].password == pass) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }
};

class StorageDoctors {
    Doctor data[100];
    int count;

public:
    friend class FileHandler;
    friend void doctorsMenu(sf::RenderWindow& window, sf::Event event);
    friend void showAllDoctors(sf::RenderWindow& window, FileHandler handler);

    StorageDoctors() {
        count = 0;
    }

    void push(Doctor doctor) {
        if (count < 100) {
            data[count - 1] = doctor;
        }
    }

    void pop(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getId() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }

    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                return i;
            }
        }

        return -1;
    }

    string getSpecById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                return data[i].specialization;
            }
        }
    }

    int  validIdAndPass(int id, string pass) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id && data[i].password == pass) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }
};

class StorageAppointments {
    Appointment data[100];
    int count;

public:
    friend class FileHandler;
    friend void showAppointments(sf::RenderWindow& window, sf::Event event);
    friend void viewTodaysAppointments(sf::RenderWindow& window, sf::Event event);
    friend void markAppsAsDone(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void markAppNShow(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    StorageAppointments() {
        count = 0;
    }

    void push(Appointment appointment) {
        count++;
        if (count < 100) {
            data[count - 1] = appointment;
        }

        
    }

    void pop(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getID() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }

        count--;
    }
    void popID(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getID() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }


    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getID() == id) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }
};

class StoragePrescriptions {
    Prescription data[100];
    int count;

public:
    friend class FileHandler;
    friend void showPrescriptions(sf::RenderWindow& window, sf::Event event);
    StoragePrescriptions() {
        count = 0;
    }

    void push(Prescription prescription) {
        count++;
        if (count < 100) {
            data[count - 1] = prescription;
        }
        
    }

    void pop(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getID() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }

    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getID() == id) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }
};

class StorageBills {
    Bill data[100];


public:
    int count;
    friend class FileHandler;
    friend void showBills(sf::RenderWindow& window, sf::Event event);
    friend void payBill(sf::RenderWindow& window, sf::Event event, FileHandler handler);
    friend void showUnpaidBills(sf::RenderWindow& window);

    void unload(StorageBills& storage);
    StorageBills() {
        count = 0;
    }

    void push(Bill bill) {
        if (count < 100) {
            data[count - 1] = bill;
        }
    }

    void pop(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getID() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }

    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getID() == id) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }
};

class StorageAdmins {
    Admin data[100];


public:
    int count;
    friend class FileHandler;
    StorageAdmins() {
        count = 0;
    }

    void push(Admin admin) {
        if (count < 100) {
            data[count - 1] = admin;
        }
    }

    void pop(int id) {
        int n = count;
        for (int i = 0; i < n; i++) {
            if (data[i].getID() == id) {
                for (int j = i; j < n - 1; j++) {
                    data[j] = data[j + 1];
                }

                n--;
            }
        }
    }

    int findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getID() == id) {
                return i;
            }
        }

        return -1;
    }

    int getSize() {
        return count;
    }

    int  validIdAndPass(int id, string pass) {
        for (int i = 0; i < count; i++) {
            if (data[i].getID() == id && data[i].password == pass) {
                return i;
            }
        }

        return -1;
    }
};

class FileHandler {
    string currentDir;

public:
    FileHandler(string currentDir) {
        this->currentDir = currentDir;
    }

    void setDir(string currentDir) {
        this->currentDir = currentDir;
    }

    void pushLine(string line) {
        ofstream file(currentDir, ios::app);
        if (!file) {
            cout << "ERROR";

        }

        file << line;
        file.close();
    }

    void unload(StoragePatients& storage) {
        ifstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        string line;
        int counter = 0;

        while (getline(file, line)) {
            stringstream stream(line);
            string field;
            Patient patient;


            if (counter < 100) {
                getline(stream, field, ',');
                patient.ID = stoi(field);
                getline(stream, patient.name, ',');
                getline(stream, field, ',');
                patient.age = stoi(field);
                getline(stream, field, ',');
                patient.gender = *field.c_str();
                getline(stream, patient.contact, ',');
                getline(stream, patient.password, ',');
                getline(stream, field);
                patient.balance = stod(field);
                storage.count++;
                storage.push(patient);
                counter++;
            }
            else {
                break;
            }

            
            file.close();

        }
    }

    void unload(StorageDoctors &storage) {
        ifstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        string line;
        int counter = 0;

        while (getline(file, line)) {
            stringstream stream(line);
            string field;
            Doctor doctor;


            if (counter < 100) {
                getline(stream, field, ',');
                doctor.ID = stoi(field);
                getline(stream, doctor.name, ',');
                getline(stream, doctor.specialization, ',');
                getline(stream, doctor.contact, ',');
                getline(stream, doctor.password, ',');
                getline(stream, field);
                doctor.fee = stod(field);
                counter++;
                storage.count++;
                storage.push(doctor);

            }
            else {
                break;
            }

            file.close();
        }
    }

    void unload(StorageAdmins& storage) {
        ifstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        string line;
        int counter = 0;

        while (getline(file, line)) {
            stringstream stream(line);
            string field;
            Admin admin;


            if (counter < 100) {
                getline(stream, field, ',');
                admin.ID = stoi(field);
                getline(stream, admin.name, ',');
                getline(stream, admin.password, ',');
                counter++;
                storage.count++;
                storage.push(admin);

            }
            else {
                break;
            }

            file.close();
        }
    }

    void unload(StorageAppointments& storage) {
        ifstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        string line;
        int counter = 0;

        while (getline(file, line)) {
            stringstream stream(line);
            string field;
            Appointment appointment;


            if (counter < 100) {
                getline(stream, field, ',');
                appointment.ID = stoi(field);
                getline(stream, field, ',');
                appointment.patientID = stoi(field);
                getline(stream, field, ',');
                appointment.doctorID = stoi(field);
                getline(stream, appointment.date, ',');
                getline(stream, appointment.time, ',');
                getline(stream, field);
                appointment.status = stoi(field);

                storage.count++;
                storage.push(appointment);
                
                counter++;
            }
            else {
                break;
            }

           
        }

        file.close();
    }

    void unload(StoragePrescriptions& storage) {
        
            ifstream file(currentDir);
            if (!file) {
                cout << "ERROR";
            }

            string line;
            int counter = 0;

            while (getline(file, line)) {
                stringstream stream(line);
                string field;
                Prescription prescription;


                if (counter < 100) {
                    getline(stream, field, ',');
                    prescription.ID = stoi(field);
                    getline(stream, field, ',');
                    prescription.appointmentID = stoi(field);
                    getline(stream, field, ',');
                    prescription.patientID = stoi(field);
                    getline(stream, field, ',');
                    prescription.doctorID = stoi(field);
                    getline(stream, field, ',');
                    prescription.date = field;
                    getline(stream, field, ',');
                    int count = 1;
                    for (int i = 0; i < field.length(); i++)
                    {
                        if (field[i] == ';')
                            count++;
                    }

                    prescription.medicines = new string[count];
                    stringstream medStream(field);
                    string med;
                    int i = 0;

                    while (getline(medStream, med, ';')) {
                        prescription.medicines[i++] = med;
                        prescription.numberOfMedicines++;
                    }

                    getline(stream, prescription.note);

                    storage.count++;
                    storage.push(prescription);
                    counter++;
                }
                else {
                    break;
                }

                file.close();
            }
    }

    void unload(StorageBills &storage) {
        ifstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        string line;
        int counter = 0;

        while (getline(file, line)) {
            stringstream stream(line);
            string field;
            Bill bill;


            if (counter < 100) {
                getline(stream, field, ',');
                bill.ID = stoi(field);
                getline(stream, field, ',');
                bill.patientID = stoi(field);
                getline(stream, field, ',');
                bill.appointmentID = stoi(field);
                getline(stream, field, ',');
                bill.amount = stof(field);
                getline(stream, field, ',');
                bill.paid = stoi(field);
                getline(stream, field, ',');
                bill.date = field;

                storage.count++;
                storage.push(bill);

                counter++;
            }
            else {
                break;
            }

            file.close();
        }
    }

    void load(StoragePatients storage) {
        ofstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        for (int i = 0; i < storage.getSize(); i++) {
            file << storage.data[i].ID << "," << storage.data[i].name << ',' << storage.data[i].age << ',' << storage.data[i].gender << ',' << storage.data[i].contact << ',' << storage.data[i].password << ',' << storage.data[i].balance << '\n';

        }
        file.close();
    }

    void load(StorageDoctors storage) {
        ofstream file(currentDir, ios::app);
        if (!file) {
            cout << "ERROR";
        }

        for (int i = 0; i < storage.getSize(); i++) {
            file << storage.data[i].ID << "," << storage.data[i].name << ',' << storage.data[i].specialization << ',' << storage.data[i].contact << ',' << storage.data[i].password << ',' << storage.data[i].fee << '\n';

        }
        file.close();
    }

    void load(StorageAppointments& storage) {
        ofstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        for (int i = 0; i < storage.getSize(); i++) {
            file << storage.data[i].ID << "," << storage.data[i].patientID << ',' << storage.data[i].doctorID << ',' << storage.data[i].date << ',' << storage.data[i].time << ',' << storage.data[i].status << '\n';

        }
        file.close();
    }

    void load(StoragePrescriptions& storage) {
        ofstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        for (int i = 0; i < storage.getSize(); i++) {
            file << storage.data[i].ID << ',' << storage.data[i].appointmentID << ',' << storage.data[i].patientID << ',' << storage.data[i].doctorID << ',' << storage.data[i].date << ',';
            for (int j = 0; j < storage.data[i].numberOfMedicines; j++) {
                file << storage.data[i].medicines[j] << ';';
            }
            file << storage.data[i].note << '\n';
        }
        file.close();
    }

    void load(StorageBills& storage) {
        ofstream file(currentDir);
        if (!file) {
            cout << "ERROR";
        }

        for (int i = 0; i < storage.getSize(); i++) {
            file << storage.data[i].ID << ',' << storage.data[i].patientID << ',' << storage.data[i].appointmentID << ',' << storage.data[i].amount << ',' << storage.data[i].paid << ','  << storage.data[i].date;
            file << '\n';
        }
        file.close();
    }

    void deleteDoctor(int id) {
        ifstream file("doctors.txt");
        ofstream tempFile("temp.txt");

        string line;
        while (getline(file, line)){

            int commaPosition = line.find(',');
            string doctorID = line.substr(0, commaPosition);
            if (doctorID != to_string(id)){
                tempFile << line << endl;
            }
        }

        file.close();
        tempFile.close();

        remove("doctors.txt");
        rename("temp.txt", "doctors.txt");
    }

    void dischargePatient(int id) {
        ifstream file("patients.txt");
        ofstream tempFile("temp.txt");

        string line;
        while (getline(file, line)) {

            int commaPosition = line.find(',');
            string doctorID = line.substr(0, commaPosition);
            if (doctorID != to_string(id)) {
                tempFile << line << endl;
            }
        }

        file.close();
        tempFile.close();

        remove("patients.txt");
        rename("temp.txt", "patients.txt");
    }

    void enterSecurityLine(string id, char role, string result) {
        ofstream fout("security.txt", ios::app);
        time_t now = time(0);
        tm localTime;
        localtime_s(&localTime, &now);
        char date[20];

        sprintf_s(date, "%02d-%02d-%04d", localTime.tm_mday, localTime.tm_mon + 1, localTime.tm_year + 1900);
  

        localtime_s(&localTime, &now);

        char timeStr[20];

        sprintf_s(timeStr, "%02d:%02d:%02d", localTime.tm_hour, localTime.tm_min, localTime.tm_sec);


        fout << date << "," << timeStr << "," << role << "," << id << "," << result << "\n";
    }

    string seqLogs() {
        ifstream fin("security.txt");
        string line;
        string final = "";
        while (getline(fin, line)){
            final+=  line + "\n";
        }

        return final;
    }

};

class Validator {
public:
    bool validID(int id) {
        if (id >= 0) {
            return true;
        }

        return false;
    }

    bool validDate(string date) {
        int dCount = 0;
        for (char c : date) {
            if (c == '-') {
                dCount++;
            }
        }

        if (dCount == 2) {
            return true;
        }

        return false;
    }


    bool validTime(const string time){ 
        if (time.length() != 5) {
            return false;
        }

            if (!isdigit(time[0]) || !isdigit(time[1]) || time[2] != ':' || !isdigit(time[3]) || !isdigit(time[4])){
                return false;
            }

            return true;
    }
   

    bool validContact(string contact) {
        if (contact.length() != 11) {
            return false;
        }

        return true;
    }
};

class HospitalException {
protected:
    char message[200];
public:
    HospitalException(const char* msg = "Hospital Exception"){
        strcpy_s(message, msg);
    }
    virtual const char* what() const {
        return message;
    }
};

class FileNotFound : HospitalException {
public:
    FileNotFound(const char* msg = "File not found") {
        strcpy_s(message, msg);
    }
    virtual const char* what() const {
        return message;
    }
};

class InsufficientFundsException : HospitalException{
    InsufficientFundsException(const char* msg = "Insufficient Funds") {
        strcpy_s(message, msg);
    }
    virtual const char* what() const {
        return message;
    }
};

class InvalidInputExeption : HospitalException{
    InvalidInputExeption(const char* msg = "Invalid Input") {
        strcpy_s(message, msg);
    }
    virtual const char* what() const {
        return message;
    }
};

class SlotUnavailableException : HospitalException {
    SlotUnavailableException(const char* msg = "Slot Unavailable") {
        strcpy_s(message, msg);
    }
    virtual const char* what() const {
        return message;
    }
};


const float selectionDelaySeconds = 0.1f;
sf::Clock selectionTimer;

StoragePatients patients;
StorageAppointments appointments;
StoragePrescriptions prescriptions;
StorageBills bills;
StorageDoctors doctors;
StorageAdmins admins;

bool enterPressed() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
        return true;
    }
    else {
        return false;
    }
}

bool escapePressed() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
        return true;
    }
    else {
        return false;
    }
}

int Appointment::nextID = 0;
int Bill::nextID = 0;
int Prescription::nextID = 0;
int Doctor::nextID = 0;
int Admin::nextID = 0;

int state = 1;
int loginState = 1;
string enteredPass;
string enteredId;
string realPass;
string enteredText;
string enteredText2;

sf::Clock EnterTimer;
int enterDelaySeconds = 0.5f;

int screenState = 0;
char loginType = 'p';
int pSelect = 0;


void reset() {
    loginState = 1;
    enteredPass = "";
    enteredId = "";
    realPass = "";
    enteredText = "";

    pSelect = 0;
}

void mainMenu(sf::RenderWindow &window) {

    sf::Font font;
    sf::Text heading(font);
    sf::Text welcome(font);
    sf::Text loginAs(font);
    sf::Text patient(font);
    sf::Text doctor(font);
    sf::Text admin(font);
    sf::Text exit(font);
    sf::RectangleShape outlineRect;
    sf::RectangleShape outlineRect2;
    sf::RectangleShape selectionRect;
    sf::Text page(font);

    font.openFromFile("VGA.ttf");
    font.setSmooth(false);

    heading.setString("ABDULLAH KHAN HOSPITAL");
    heading.setCharacterSize(48);
    heading.setFillColor(sf::Color::White);
    heading.setPosition(sf::Vector2f(50, 50));

    welcome.setString("WELCOME!");
    welcome.setFillColor(sf::Color::White);
    welcome.setPosition(sf::Vector2f(50, 100));

    loginAs.setString("LOGIN AS: ");
    loginAs.setFillColor(sf::Color::White);
    loginAs.setPosition(sf::Vector2f(55, 560));
    loginAs.setCharacterSize(25);

    patient.setString("1. PATIENT");
    patient.setFillColor(sf::Color::White);
    patient.setPosition(sf::Vector2f(55, 600));
    patient.setCharacterSize(25);

    doctor.setString("2. DOCTOR");
    doctor.setFillColor(sf::Color::White);
    doctor.setPosition(sf::Vector2f(55, 620));
    doctor.setCharacterSize(25);

    admin.setString("3. ADMIN");
    admin.setFillColor(sf::Color::White);
    admin.setPosition(sf::Vector2f(55, 640));
    admin.setCharacterSize(25);

    exit.setString("4. EXIT");
    exit.setFillColor(sf::Color::White);
    exit.setPosition(sf::Vector2f(55, 660));
    exit.setCharacterSize(25);

    outlineRect.setSize(sf::Vector2f(400, 150));
    outlineRect.setPosition(sf::Vector2f(50, 550));
    outlineRect.setFillColor(sf::Color::Transparent);
    outlineRect.setOutlineColor(sf::Color::White);
    outlineRect.setOutlineThickness(2.f);

    outlineRect2.setSize(sf::Vector2f(750, 700));
    outlineRect2.setPosition(sf::Vector2f(30, 30));
    outlineRect2.setFillColor(sf::Color::Transparent);
    outlineRect2.setOutlineColor(sf::Color::White);
    outlineRect2.setOutlineThickness(2.f);

    selectionRect.setSize(sf::Vector2f(200, 20));
    selectionRect.setPosition(sf::Vector2f(50, 620));
    selectionRect.setFillColor(sf::Color::Yellow);

    page.setString("PAGE: HOMEPAGE");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, 750));
    page.setCharacterSize(20);

    if (selectionTimer.getElapsedTime().asSeconds() >= selectionDelaySeconds) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (state < 4) {
                state++;
            }
            selectionTimer.restart();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (state > 1) {
                state--;
            }
            selectionTimer.restart();
        }
    }
   

    if (state == 1) {
        patient.setFillColor(sf::Color::Black);
        doctor.setFillColor(sf::Color::White);
        admin.setFillColor(sf::Color::White);
        exit.setFillColor(sf::Color::White);
        selectionRect.setPosition(sf::Vector2f(50, 607));

        if (enterPressed()) {
            if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
                loginType = 'p';
                screenState = 1;
            }
            
        }
    }
    else if (state == 2) {
        patient.setFillColor(sf::Color::White);
        doctor.setFillColor(sf::Color::Black);
        admin.setFillColor(sf::Color::White);
        exit.setFillColor(sf::Color::White);
        selectionRect.setPosition(sf::Vector2f(50, 627));
        if (enterPressed()) {
            if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
                loginType = 'd';
                screenState = 1;
            }
        }
    }
    else if (state == 3) {
        patient.setFillColor(sf::Color::White);
        doctor.setFillColor(sf::Color::White);
        admin.setFillColor(sf::Color::Black);
        exit.setFillColor(sf::Color::White);
        selectionRect.setPosition(sf::Vector2f(50, 647));
        if (enterPressed()) {
            if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
                loginType = 'a';
                screenState = 1;
            }
        }
    }
    else if (state == 4) {
        patient.setFillColor(sf::Color::White);
        doctor.setFillColor(sf::Color::White);
        admin.setFillColor(sf::Color::White);
        exit.setFillColor(sf::Color::Black);
        selectionRect.setPosition(sf::Vector2f(50, 667));

        if (enterPressed()) {
            window.close();
        }
    }

    window.draw(heading);
    window.draw(welcome);
    window.draw(loginAs);
    window.draw(selectionRect);
    window.draw(patient);
    window.draw(doctor);
    window.draw(admin);
    window.draw(exit);
    window.draw(outlineRect);
    window.draw(page);

}

void loginScreen(sf::RenderWindow& window, char loginType, sf::Event& event, FileHandler handler) {


    sf::Font font("VGA.ttf");
    sf::Text id(font);
    sf::Text pass(font);
    sf::RectangleShape textbox1;
    sf::RectangleShape textbox2;
    sf::Text page(font);
    sf::Text idLabel(font);
    sf::Text passLabel(font);
    sf::Text page2(font);
    sf::RectangleShape outlineRect;

    outlineRect.setSize(sf::Vector2f(320, 160));
    outlineRect.setPosition(sf::Vector2f(250, 330));
    outlineRect.setFillColor(sf::Color::Transparent);
    outlineRect.setOutlineColor(sf::Color::White);
    outlineRect.setOutlineThickness(2.f);

    id.setString("ENTER ID");
    id.setCharacterSize(20);
    id.setPosition(sf::Vector2f(260, 330));

    pass.setString("ENTER PASSWORD");
    pass.setCharacterSize(20);
    pass.setPosition(sf::Vector2f(260, 410));

    textbox1.setSize(sf::Vector2f(300, 28));
    textbox1.setPosition(sf::Vector2f(260, 370));
    textbox1.setFillColor(sf::Color::Transparent);
    textbox1.setOutlineColor(sf::Color::White);
    textbox1.setOutlineThickness(2.f);

    textbox2.setSize(sf::Vector2f(300, 28));
    textbox2.setPosition(sf::Vector2f(260, 450));
    textbox2.setFillColor(sf::Color::Transparent);
    textbox2.setOutlineColor(sf::Color::White);
    textbox2.setOutlineThickness(2.f);

    page.setString("PAGE: LOGIN");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, 750));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);

    idLabel.setCharacterSize(20);
    idLabel.setString(enteredId);
    idLabel.setFillColor(sf::Color::White);
    idLabel.setPosition(sf::Vector2f(262, 373));

    passLabel.setCharacterSize(20);
    passLabel.setFillColor(sf::Color::White);
    passLabel.setString(enteredPass);
    passLabel.setPosition(sf::Vector2f(262, 453));


    if (selectionTimer.getElapsedTime().asSeconds() >= selectionDelaySeconds) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (loginState == 1) {
                loginState = 2;
            }
            else {
                loginState = 1;
            }

            selectionTimer.restart();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (loginState == 2) {
                loginState = 1;
            }
            else {
                loginState = 2;
            }

            selectionTimer.restart();
        }
    }
    
    if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
            screenState = 0;
            reset();
            EnterTimer.restart();
        }
    }

    if (enterPressed() && enteredId != "" && enteredPass != "" && EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds)  {
        EnterTimer.restart();
        if (loginType == 'p') {
            int id; string pass;
            id = stoi(enteredId); pass = realPass;
            cout << "ID: " << id << " PASS: " << pass << endl;
            if (patients.validIdAndPass(id, pass) != -1) {
                activePatient = id;
                screenState = 2;
                handler.enterSecurityLine(enteredId, loginType, "SUCESS");
            }
            else {
                handler.enterSecurityLine(enteredId, loginType, "FAILED");
            }
        }
        else if (loginType == 'd') {
            int id; string pass;
            id = stoi(enteredId); pass = realPass;
            cout << "ID: " << id << " PASS: " << pass << endl;
            if (doctors.validIdAndPass(id, pass) != -1) {
                activeDoctor = id;
                screenState = 10;
                handler.enterSecurityLine(enteredId, loginType, "SUCESS");
            }
            else {
                handler.enterSecurityLine(enteredId, loginType, "FAILED");
            }
        }
        else if (loginType == 'a') {
            int id; string pass;
            id = stoi(enteredId); pass = realPass;
            cout << "ID: " << id << " PASS: " << pass << endl;
            if (admins.validIdAndPass(id, pass) != -1) {
                activeAdmin = id;
                screenState = 15;
                enteredPass = "";
                handler.enterSecurityLine(enteredId, loginType, "SUCESS");
            }
            else {
                handler.enterSecurityLine(enteredId, loginType, "FAILED");
            }
        }

        

        
    }

    if (loginState == 1) {
        textbox1.setFillColor(sf::Color::Yellow);
        textbox1.setOutlineColor(sf::Color::Yellow);
        idLabel.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            idLabel.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        textbox2.setFillColor(sf::Color::Yellow);
        textbox2.setOutlineColor(sf::Color::Yellow);
        passLabel.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredPass.empty()) {
                    enteredPass.pop_back();
                    realPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredPass += '*';
                realPass += static_cast<char>(c);
            }

            passLabel.setString(enteredPass);
        }
    }

    

    window.draw(id);
    window.draw(pass);
    window.draw(textbox1);
    window.draw(textbox2);
    window.draw(page);
    window.draw(idLabel);
    window.draw(passLabel);
    window.draw(outlineRect);
    window.draw(page2);

}

void patientMenu(sf::RenderWindow& window) {
    sf::Font font("VGA.ttf");
    sf::Text header(font);
    sf::Text balance(font);
    sf::Text label1(font);
    sf::Text label2(font);
    sf::Text label3(font);
    sf::Text label4(font);
    sf::Text label5(font);
    sf::Text label6(font);
    sf::Text label7(font);
    sf::Text label8(font);

    sf::RectangleShape border;
    sf::RectangleShape background;
    sf::RectangleShape selector;
    
    header.setFillColor(sf::Color::White);
    header.setCharacterSize(25);
    header.setString("PATIENT");
    header.setPosition(sf::Vector2f(72, 30));

    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(3);
    border.setFillColor(sf::Color::Transparent);
    border.setPosition(sf::Vector2f(50, 50));
    border.setSize(sf::Vector2f(700, 650));

    background.setFillColor(sf::Color::Blue);
    background.setSize(sf::Vector2f(100, 30));
    background.setPosition(sf::Vector2f(70, 30));
    //background.setOutlineThickness(2);

    
    string bal = "BALANCE: " + to_string(patients.getBalanceById(activePatient)) + "\nPATIENT ID: " + to_string(activePatient);
    balance.setString(bal);
    balance.setPosition(sf::Vector2f(70, 70));

    selector.setFillColor(sf::Color::Yellow);
    selector.setSize(sf::Vector2f(400, 20));
    selector.setPosition(sf::Vector2f(70, 507));

    label1.setString("1. BOOK APPOINTMENT");
    label2.setString("2. CANCEL APPOINTMENT");
    label3.setString("3. VIEW APPOINTMENTS");
    label4.setString("4. VIEW MY MEDICAL RECORDS");
    label5.setString("5. VIEW MY BILLS");
    label6.setString("6. PAY BILL");
    label7.setString("7. TOP UP BALANCE");
    label8.setString("8. LOG OUT");

    label1.setPosition(sf::Vector2f(70, 500));
    label2.setPosition(sf::Vector2f(70, 520));
    label3.setPosition(sf::Vector2f(70, 540));
    label4.setPosition(sf::Vector2f(70, 560));
    label5.setPosition(sf::Vector2f(70, 580));
    label6.setPosition(sf::Vector2f(70, 600));
    label7.setPosition(sf::Vector2f(70, 620));
    label8.setPosition(sf::Vector2f(70, 640));

    label1.setCharacterSize(25);
    label2.setCharacterSize(25);
    label3.setCharacterSize(25);
    label4.setCharacterSize(25);
    label5.setCharacterSize(25);
    label6.setCharacterSize(25);
    label7.setCharacterSize(25);
    label8.setCharacterSize(25);

    if (selectionTimer.getElapsedTime().asSeconds() > selectionDelaySeconds) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (pSelect < 7) {
                pSelect++;
            }
            else {
                pSelect = 0;
            }
        }
        else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (pSelect > 0) {
                pSelect--;
            }
            else {
                pSelect = 7;
            }
        }
    }

    if (pSelect == 0) {
        label1.setFillColor(sf::Color::Black);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);

        selector.setPosition(sf::Vector2f(70, 507));
        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 3;
                enteredId = "";
                realPass = "";

                loginState = 1;
                selectionTimer.restart();
            }
        }
    } else if (pSelect == 1) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::Black);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 527));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 4;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;
                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 2) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::Black);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 547));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 5;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }

    }
    else if (pSelect == 3) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::Black);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 567));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 6;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 4) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::Black);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 587));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 7;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 5) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::Black);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 607));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 8;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 6) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::Black);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 627));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 9;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 7) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::Black);
        selector.setPosition(sf::Vector2f(70, 647));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 1;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 1;
            reset();
            EnterTimer.restart();
        }
    }


    window.draw(border);
    window.draw(background);
    window.draw(header);
    window.draw(balance);
    window.draw(selector);
    window.draw(label1);
    window.draw(label2);
    window.draw(label3);
    window.draw(label4);
    window.draw(label5);
    window.draw(label6);
    window.draw(label7);
    window.draw(label8);
}

void addAppointmentScreen(sf::RenderWindow &window, sf::Event& event, FileHandler handler){
    sf::Font font("VGA.ttf");

    sf::Text doctorID(font);
    sf::Text time(font);
    sf::Text date(font);
    sf::RectangleShape textbox1;
    sf::RectangleShape textbox2;
    sf::RectangleShape textbox3;
    sf::Text page(font);
    sf::Text idLabel2(font);
    sf::Text idLabel3(font);
    sf::Text passLabel(font);
    sf::Text page2(font);
    sf::RectangleShape outlineRect;
    sf::Text add(font);

    outlineRect.setSize(sf::Vector2f(320, 160));
    outlineRect.setPosition(sf::Vector2f(250, 330));
    outlineRect.setFillColor(sf::Color::Transparent);
    outlineRect.setOutlineColor(sf::Color::White);
    outlineRect.setOutlineThickness(2.f);

    doctorID.setString("DOCTOR ID");
    doctorID.setCharacterSize(20);
    doctorID.setPosition(sf::Vector2f(260, (330-50)));

    time.setString("TIME (E.G 21:00)");
    time.setCharacterSize(20);
    time.setPosition(sf::Vector2f(260, (410-50)));

    add.setString("ADD");
    add.setCharacterSize(20);
    add.setPosition(sf::Vector2f(260, (580-50)));

    date.setString("DATE (E.G 12-2-2026)");
    date.setCharacterSize(20);
    date.setPosition(sf::Vector2f(260, (490-50)));

    textbox1.setSize(sf::Vector2f(300, 28));
    textbox1.setPosition(sf::Vector2f(260, (370-50)));
    textbox1.setFillColor(sf::Color::Transparent);
    textbox1.setOutlineColor(sf::Color::White);
    textbox1.setOutlineThickness(2.f);

    textbox2.setSize(sf::Vector2f(300, 28));
    textbox2.setPosition(sf::Vector2f(260, (450-50)));
    textbox2.setFillColor(sf::Color::Transparent);
    textbox2.setOutlineColor(sf::Color::White);
    textbox2.setOutlineThickness(2.f);

    textbox3.setSize(sf::Vector2f(300, 28));
    textbox3.setPosition(sf::Vector2f(260, (530-50)));
    textbox3.setFillColor(sf::Color::Transparent);
    textbox3.setOutlineColor(sf::Color::White);
    textbox3.setOutlineThickness(2.f);

    page.setString("PAGE: ADD APPOINTMENT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);

    idLabel2.setCharacterSize(20);
    idLabel2.setString(enteredId);
    idLabel2.setFillColor(sf::Color::White);
    idLabel2.setPosition(sf::Vector2f(262, (373-50)));

    idLabel3.setCharacterSize(20);
    idLabel3.setString(enteredText);
    idLabel3.setFillColor(sf::Color::White);
    idLabel3.setPosition(sf::Vector2f(262, (453 + 30)));

    passLabel.setCharacterSize(20);
    passLabel.setFillColor(sf::Color::White);
    passLabel.setString(realPass);
    passLabel.setPosition(sf::Vector2f(262, (453-50)));


    if (escapePressed) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 2;
            reset();
            EnterTimer.restart();
        }
    }

    if (loginState == 1) {
        textbox1.setFillColor(sf::Color::Yellow);
        textbox1.setOutlineColor(sf::Color::Yellow);
        idLabel2.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            idLabel2.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        textbox2.setFillColor(sf::Color::Yellow);
        textbox2.setOutlineColor(sf::Color::Yellow);
        passLabel.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!realPass.empty()) {
                    realPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                realPass += static_cast<char>(c);
            }

            passLabel.setString(realPass);
        }
    }
    else if (loginState == 3) {
        textbox3.setFillColor(sf::Color::Yellow);
        textbox3.setOutlineColor(sf::Color::Yellow);
        idLabel3.setFillColor(sf::Color::Black);
        
        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredText.empty()) {
                    enteredText.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredText += static_cast<char>(c);
            }

            idLabel3.setString(enteredText);
        }
    }
    else if (loginState == 4) {
        add.setFillColor(sf::Color::Black);

        if (enterPressed) {
            Appointment newApp(enteredText, realPass, stoi(enteredId), activePatient);
            appointments.push(newApp);
            if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
                handler.setDir("appointments.txt");
                handler.load(appointments);
                reset();
                screenState = 2;
                EnterTimer.restart();
                selectionTimer.restart();
            }
            
        }
    }

    //if (selectionTimer.getElapsedTime().asSeconds() > selectionDelaySeconds) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (loginState < 4) {
                loginState++;
            }

            selectionTimer.reset();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (loginState > 1) {
                loginState--;
            }
            selectionTimer.reset();
        }
    
   


    window.draw(page);
    window.draw(page2);
    window.draw(textbox1);
    window.draw(textbox2);
    window.draw(textbox3);
    window.draw(date);
    window.draw(time);
    window.draw(doctorID);
    window.draw(idLabel2);
    window.draw(idLabel3);
    window.draw(passLabel);
    window.draw(add);
}

void cancelAppointment(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);
    
    l1.setCharacterSize(20);
    l1.setString("APPOINTMENT ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("CANCEL");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: CANCEL APPOINTMENT   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);

    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Black);

        if (enterPressed) {
            appointments.popID(stoi(enteredId));
            handler.setDir("appointments.txt");
            handler.load(appointments);
        }
        
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 2;
            reset();
            EnterTimer.restart();
        }
    }



    window.draw(acc);
    window.draw(tb1);
    window.draw(l1);
    window.draw(i1);
    window.draw(page);
    window.draw(page2);
    

}

void showAppointments(sf::RenderWindow& window, sf::Event event) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setCharacterSize(25);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("APPOINTMENTS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < appointments.getSize(); i++) {
            enteredText += "ID: " + to_string(appointments.data[i].ID) + " \nDOCTOR ID: " + to_string(appointments.data[i].doctorID) + " \nSTATUS: " + to_string(appointments.data[i].status) + "\nDATE: " + (appointments.data[i].date) + " \nTIME: " + appointments.data[i].time + "\n\n";
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO APPOINTMENTS";
    }

    


    if (escapePressed()) {
        screenState = 2;
        reset();
    }
    window.draw(l);
    window.draw(h);
}
    
void showPrescriptions(sf::RenderWindow& window, sf::Event event) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setPosition(sf::Vector2f(50, 70));
    l.setCharacterSize(25);

    h.setFillColor(sf::Color::White);
    h.setString("PRESCIRPTIONS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < prescriptions.getSize(); i++) {
            enteredText = prescriptions.data[i].ID + " \nDOCTOR ID: " + to_string(prescriptions.data[i].doctorID) + "\nDATE: " + prescriptions.data[i].date + "\nMEDICINES: ";
            for (int j = 0; j < prescriptions.data[i].numberOfMedicines; j++) {
                enteredText += "\n" + prescriptions.data[i].medicines[j];
            }
            enteredText += "\nNOTES: " + prescriptions.data[i].note + "\n";
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO APPOINTMENTS";
    }



    if (EnterTimer.getElapsedTime().asSeconds() > 5.0) {
        if (escapePressed()) {
            screenState = 2;
            reset();
            EnterTimer.restart();
        }

    }
    

    window.draw(l);
    window.draw(h);
}

void showBills(sf::RenderWindow& window, sf::Event event) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("BILLS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < prescriptions.getSize(); i++) {
            enteredText += "ID: " + to_string(bills.data[i].ID) + "\nP-ID: " + to_string(bills.data[i].patientID) + "\nAPP-ID: " + to_string(bills.data[i].appointmentID) + "\nAMOUNT: " + to_string(bills.data[i].amount) + "\nSTATUS: " + (bills.data[i].paid == 0 ? "PENDING" : "COMPLETED") + "\n\n";
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO BILLS";
    }




    if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 2;
            reset();
            EnterTimer.restart();
        }
    }

    window.draw(l);
    window.draw(h);
}

void payBill(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);

    l1.setCharacterSize(20);
    l1.setString("BILL ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("PAY");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: PAY BILL   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);



    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Yellow);

        if (enterPressed) {
            for (int i = 0; i < bills.getSize(); i++) {
                if (bills.data[i].getID() == stoi(enteredId)) {
                    patients.data[activePatient].balance -= bills.data[i].amount;
                    bills.data[i].pay();
                    handler.load(bills);
                    
                }
            }
        }

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1.0f) {
            screenState = 2;
            reset();
            EnterTimer.restart();
        }
    }


    window.draw(page2);
    window.draw(tb1);
    window.draw(page);
    window.draw(i1);
    window.draw(acc);
    window.draw(l1);
   

    
}

void topUp(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
   
        sf::Font font("VGA.ttf");
        sf::Text l1(font);
        sf::Text acc(font);
        sf::RectangleShape tb1;
        sf::Text i1(font);
        sf::Text page(font);
        sf::Text page2(font);

        l1.setCharacterSize(20);
        l1.setString("AMOUNT");
        l1.setFillColor(sf::Color::White);
        l1.setPosition(sf::Vector2f(260, 280));

        acc.setCharacterSize(20);
        acc.setFillColor(sf::Color::White);
        acc.setPosition(sf::Vector2f(260, 380));
        acc.setString("ADD");

        i1.setCharacterSize(20);
        i1.setFillColor(sf::Color::White);
        i1.setPosition(sf::Vector2f(260, 370 - 55));
        i1.setString(enteredId);

        tb1.setSize(sf::Vector2f(300, 28));
        tb1.setPosition(sf::Vector2f(260, (370 - 50)));
        tb1.setFillColor(sf::Color::Transparent);
        tb1.setOutlineColor(sf::Color::White);
        tb1.setOutlineThickness(2.f);

        page.setString("PAGE: PAY BILL   ESC TO EXIT");
        page.setFillColor(sf::Color::White);
        page.setPosition(sf::Vector2f(50, (750)));
        page.setCharacterSize(20);

        page2.setString("ARROW KEYS TO NAVIGATE");
        page2.setFillColor(sf::Color::White);
        page2.setPosition(sf::Vector2f(500, 750));
        page2.setCharacterSize(20);



        if (loginState == 1) {
            tb1.setFillColor(sf::Color::Yellow);
            tb1.setOutlineColor(sf::Color::Yellow);
            i1.setFillColor(sf::Color::Black);

            if (event.is<sf::Event::TextEntered>()) {
                auto c = event.getIf<sf::Event::TextEntered>()->unicode;

                if (c == 8) {
                    if (!enteredId.empty()) {
                        enteredId.pop_back();
                    }
                }
                else if (c >= 32 && c < 127) {
                    enteredId += static_cast<char>(c);
                }

                i1.setString(enteredId);
            }
        }
        else if (loginState == 2) {
            acc.setFillColor(sf::Color::Yellow);

            if (enterPressed) {
                patients.data[activePatient].balance += stoi(enteredId);
                handler.load(patients);
            }

        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (loginState < 2) {
                loginState++;
            }

            selectionTimer.reset();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (loginState > 1) {
                loginState--;
            }
            selectionTimer.reset();
        }
        else if (escapePressed()) {
            if (EnterTimer.getElapsedTime().asSeconds() > 1.0f) {
                screenState = 2;
                reset();
            }
        }


        window.draw(page2);
        window.draw(tb1);
        window.draw(page);
        window.draw(i1);
        window.draw(acc);
        window.draw(l1);



}

void doctorsMenu(sf::RenderWindow& window, sf::Event event) {
        sf::Font font("VGA.ttf");
        sf::Text header(font);
        sf::Text balance(font);
        sf::Text label1(font);
        sf::Text label2(font);
        sf::Text label3(font);
        sf::Text label4(font);
        sf::Text label5(font);
        sf::Text label6(font);
        sf::Text label7(font);
        sf::Text label8(font);

        sf::RectangleShape border;
        sf::RectangleShape background;
        sf::RectangleShape selector;

        header.setFillColor(sf::Color::White);
        header.setCharacterSize(25);
        header.setString("DOCTOR");
        header.setPosition(sf::Vector2f(72, 30));

        border.setOutlineColor(sf::Color::White);
        border.setOutlineThickness(3);
        border.setFillColor(sf::Color::Transparent);
        border.setPosition(sf::Vector2f(50, 50));
        border.setSize(sf::Vector2f(700, 650));

        background.setFillColor(sf::Color::Blue);
        background.setSize(sf::Vector2f(85, 30));
        background.setPosition(sf::Vector2f(70, 30));
        //background.setOutlineThickness(2);


        string bal = "SPECIALIZATION: " + doctors.getSpecById(activeDoctor) + "\nDOCTOR ID: " + to_string(activeDoctor);
        balance.setString(bal);
        balance.setPosition(sf::Vector2f(70, 70));

        selector.setFillColor(sf::Color::Yellow);
        selector.setSize(sf::Vector2f(450, 20));
        selector.setPosition(sf::Vector2f(70, 507));

        label1.setString("1. VIEW TODAY'S APPOINTMENTS");
        label2.setString("2. MARK APPOINTMENTS COMPLETE");
        label3.setString("3. MARK APPOINTMENTS NO SHOW");
        label4.setString("4. WRITE PRESCRIPTION");
        label5.setString("5. VIEW PATITENT MEDICAL HISTORY");
        label6.setString("6. LOG OUT");

        label1.setPosition(sf::Vector2f(70, 500));
        label2.setPosition(sf::Vector2f(70, 520));
        label3.setPosition(sf::Vector2f(70, 540));
        label4.setPosition(sf::Vector2f(70, 560));
        label5.setPosition(sf::Vector2f(70, 580));
        label6.setPosition(sf::Vector2f(70, 600));
        label7.setPosition(sf::Vector2f(70, 620));
        label8.setPosition(sf::Vector2f(70, 640));

        label1.setCharacterSize(25);
        label2.setCharacterSize(25);
        label3.setCharacterSize(25);
        label4.setCharacterSize(25);
        label5.setCharacterSize(25);
        label6.setCharacterSize(25);
        label7.setCharacterSize(25);
        label8.setCharacterSize(25);

        if (selectionTimer.getElapsedTime().asSeconds() > selectionDelaySeconds) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                if (pSelect < 5) {
                    pSelect++;
                }
                else {
                    pSelect = 0;
                }
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                if (pSelect > 0) {
                    pSelect--;
                }
                else {
                    pSelect = 5;
                }
            }
        }

        cout << pSelect << endl;

        if (pSelect == 0) {
            label1.setFillColor(sf::Color::Black);
            label2.setFillColor(sf::Color::White);
            label3.setFillColor(sf::Color::White);
            label4.setFillColor(sf::Color::White);
            label5.setFillColor(sf::Color::White);
            label6.setFillColor(sf::Color::White);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);

            selector.setPosition(sf::Vector2f(70, 507));
            if (selectionTimer.getElapsedTime().asSeconds() > 1) {
                if (enterPressed()) {
                    screenState = 11;
                    enteredId = "";
                    realPass = "";

                    loginState = 1;
                    selectionTimer.restart();
                }
            }
        }
        else if (pSelect == 1) {
            label1.setFillColor(sf::Color::White);
            label2.setFillColor(sf::Color::Black);
            label3.setFillColor(sf::Color::White);
            label4.setFillColor(sf::Color::White);
            label5.setFillColor(sf::Color::White);
            label6.setFillColor(sf::Color::White);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);
            selector.setPosition(sf::Vector2f(70, 527));

            if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
                if (enterPressed()) {
                    screenState = 12;
                    state = 0;
                    enteredId = "";
                    realPass = "";
                    displayed = false;
                    loginState = 1;
                    selectionTimer.restart();
                }
            }
        }
        else if (pSelect == 2) {
            label1.setFillColor(sf::Color::White);
            label2.setFillColor(sf::Color::White);
            label3.setFillColor(sf::Color::Black);
            label4.setFillColor(sf::Color::White);
            label5.setFillColor(sf::Color::White);
            label6.setFillColor(sf::Color::White);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);
            selector.setPosition(sf::Vector2f(70, 547));

            if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
                if (enterPressed()) {
                    screenState = 13;
                    state = 0;
                    enteredId = "";
                    realPass = "";
                    displayed = false;

                    loginState = 1;
                    selectionTimer.restart();
                }
            }

        }
        else if (pSelect == 3) {
            label1.setFillColor(sf::Color::White);
            label2.setFillColor(sf::Color::White);
            label3.setFillColor(sf::Color::White);
            label4.setFillColor(sf::Color::Black);
            label5.setFillColor(sf::Color::White);
            label6.setFillColor(sf::Color::White);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);
            selector.setPosition(sf::Vector2f(70, 567));

            if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
                if (enterPressed()) {
                    screenState = 14;
                    state = 0;
                    enteredId = "";
                    realPass = "";
                    displayed = false;

                    loginState = 1;
                    selectionTimer.restart();
                }
            }
        }
        else if (pSelect == 4) {
            label1.setFillColor(sf::Color::White);
            label2.setFillColor(sf::Color::White);
            label3.setFillColor(sf::Color::White);
            label4.setFillColor(sf::Color::White);
            label5.setFillColor(sf::Color::Black);
            label6.setFillColor(sf::Color::White);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);
            selector.setPosition(sf::Vector2f(70, 587));

            if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
                if (enterPressed()) {
                    screenState = 15;
                    state = 0;
                    enteredId = "";
                    realPass = "";
                    displayed = false;

                    loginState = 1;
                    selectionTimer.restart();
                }
            }
        }
        else if (pSelect == 5) {
            label1.setFillColor(sf::Color::White);
            label2.setFillColor(sf::Color::White);
            label3.setFillColor(sf::Color::White);
            label4.setFillColor(sf::Color::White);
            label5.setFillColor(sf::Color::White);
            label6.setFillColor(sf::Color::Black);
            label7.setFillColor(sf::Color::White);
            label8.setFillColor(sf::Color::White);
            selector.setPosition(sf::Vector2f(70, 607));

            if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
                if (enterPressed()) {
                    screenState = 16;
                    state = 0;
                    enteredId = "";
                    realPass = "";
                    displayed = false;

                    loginState = 1;
                    selectionTimer.restart();
                }
            }
        }
        


        window.draw(border);
        window.draw(background);
        window.draw(header);
        window.draw(balance);
        window.draw(selector);
        window.draw(label1);
        window.draw(label2);
        window.draw(label3);
        window.draw(label4);
        window.draw(label5);
        window.draw(label6);
        window.draw(label7);
        window.draw(label8);
    
}

void viewTodaysAppointments(sf::RenderWindow& window, sf::Event event) {

    

    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setCharacterSize(20);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("TODAY'S APPOINTMENTS");
    h.setPosition(sf::Vector2f(50, 10));

    if (!displayed) {
        for (int i = 0; i < appointments.getSize(); i++) {

            int day = 0, month = 0, year = 0;

            sscanf_s(appointments.data[i].date.c_str(), "%d-%d-%d", &day, &month, &year);
            time_t now = time(0);

            tm current;
            localtime_s(&current, &now);

            int todayDay = current.tm_mday;
            int todayMonth = current.tm_mon + 1;
            int todayYear = current.tm_year + 1900;

            if (todayDay == month && todayMonth == day && todayYear == year) {
                enteredText += appointments.data[i].info();
            }
            
            
            
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO APPOINTMENTS TODAY";
    }


    if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 10;
            reset();
            EnterTimer.restart();
        }
    }

    window.draw(l);
    window.draw(h);
}

void markAppsAsDone(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);

    l1.setCharacterSize(20);
    l1.setString("APPOINTMENT ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("MARK AS DONE");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: MARK APP   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);



    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Yellow);

        if (enterPressed) {

            for (int i = 0; i < appointments.getSize(); i++) {
                if (appointments.data[i].getID() == stoi(enteredId)) {
                    appointments.data[i].status = 1;
                    handler.setDir("appointments.txt");
                    handler.load(appointments);
                }
            }
        }

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1.0f) {
            screenState = 10;
            reset();
            EnterTimer.restart();
        }
    }


    window.draw(page2);
    window.draw(tb1);
    window.draw(page);
    window.draw(i1);
    window.draw(acc);
    window.draw(l1);
}

void markAppNShow(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);

    l1.setCharacterSize(20);
    l1.setString("APPOINTMENT ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("MARK AS NO SHOW");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: MARK APP   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);



    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Yellow);

        if (enterPressed) {

            for (int i = 0; i < appointments.getSize(); i++) {
                if (appointments.data[i].getID() == stoi(enteredId)) {
                    appointments.data[i].status = 2;
                    handler.setDir("appointments.txt");
                    handler.load(appointments);
                }
            }
        }

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1.0f) {
            screenState = 10;
            reset();
            EnterTimer.restart();
        }
    }


    window.draw(page2);
    window.draw(tb1);
    window.draw(page);
    window.draw(i1);
    window.draw(acc);
    window.draw(l1);
}

void addPrescription(sf::RenderWindow& window, sf::Event& event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text l2(font);
    sf::Text l3(font);
    sf::Text l4(font);
    sf::Text l5(font);

    sf::Text i1(font);
    sf::Text i2(font);
    sf::Text i3(font);
    sf::Text i4(font);
    sf::Text i5(font);

    sf::Text add(font);

    sf::RectangleShape tb1;
    sf::RectangleShape tb2;
    sf::RectangleShape tb3;
    sf::RectangleShape tb4;
    sf::RectangleShape tb5;

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (320)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    l1.setString("APPOINTMENT ID:");
    l1.setCharacterSize(20);
    l1.setPosition(sf::Vector2f(260, (280)));

    i1.setString(enteredId);
    i1.setCharacterSize(20);
    i1.setPosition(sf::Vector2f(265, (325)));

    tb2.setSize(sf::Vector2f(300, 28));
    tb2.setPosition(sf::Vector2f(260, (400)));
    tb2.setFillColor(sf::Color::Transparent);
    tb2.setOutlineColor(sf::Color::White);
    tb2.setOutlineThickness(2.f);

    l2.setString("PATIENT ID:");
    l2.setCharacterSize(20);
    l2.setPosition(sf::Vector2f(260, (360)));

    i2.setString(realPass);
    i2.setCharacterSize(20);
    i2.setPosition(sf::Vector2f(265, (405)));

    tb3.setSize(sf::Vector2f(300, 28));
    tb3.setPosition(sf::Vector2f(260, (480)));
    tb3.setFillColor(sf::Color::Transparent);
    tb3.setOutlineColor(sf::Color::White);
    tb3.setOutlineThickness(2.f);

    l3.setString("DATE:");
    l3.setCharacterSize(20);
    l3.setPosition(sf::Vector2f(260, (440)));

    i3.setString(enteredPass);
    i3.setCharacterSize(20);
    i3.setPosition(sf::Vector2f(265, (485)));

    tb4.setSize(sf::Vector2f(300, 28));
    tb4.setPosition(sf::Vector2f(260, (560)));
    tb4.setFillColor(sf::Color::Transparent);
    tb4.setOutlineColor(sf::Color::White);
    tb4.setOutlineThickness(2.f);

    l4.setString("MEDICINES:");
    l4.setCharacterSize(20);
    l4.setPosition(sf::Vector2f(260, (520)));


    i4.setString(enteredText);
    i4.setCharacterSize(20);
    i4.setPosition(sf::Vector2f(265, (565)));

    tb5.setSize(sf::Vector2f(300, 28));
    tb5.setPosition(sf::Vector2f(260, (640)));
    tb5.setFillColor(sf::Color::Transparent);
    tb5.setOutlineColor(sf::Color::White);
    tb5.setOutlineThickness(2.f);

    l5.setString("NOTES:");
    l5.setCharacterSize(20);
    l5.setPosition(sf::Vector2f(260, (600)));

    i5.setString(enteredText2);
    i5.setCharacterSize(20);
    i5.setPosition(sf::Vector2f(265, (645)));

    add.setString("ADD");
    add.setCharacterSize(20);
    add.setPosition(sf::Vector2f(260, (670)));

    

    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }
        }
    }else if (loginState == 2) {
        tb2.setFillColor(sf::Color::Yellow);
        i2.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!realPass.empty()) {
                    realPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                realPass += static_cast<char>(c);
            }
        }
    }else if (loginState == 3) {
        tb3.setFillColor(sf::Color::Yellow);
        i3.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredPass.empty()) {
                    enteredPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredPass += static_cast<char>(c);
            }
        }
    }else if(loginState == 4) {
        tb4.setFillColor(sf::Color::Yellow);
        i4.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredText.empty()) {
                    enteredText.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredText += static_cast<char>(c);
            }
        }
    }
    else if (loginState == 5) {
        tb5.setFillColor(sf::Color::Yellow);
        i5.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredText2.empty()) {
                    enteredText2.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredText2 += static_cast<char>(c);
            }
        }
    }
    
    else if (loginState == 6) {
        add.setFillColor(sf::Color::Yellow);

        if (enterPressed() && !enteredPass.empty() && !enteredId.empty() && !realPass.empty() && !enteredText.empty()) {
            if (EnterTimer.getElapsedTime().asSeconds() > 1) {
                Prescription p(activeDoctor, stoi(enteredId), stoi(realPass), enteredPass);
                
                string current="";
                for (char c : enteredText){
                    if (c == ';'){
                        p.pushMed(current);
                        current = "";
                    }
                    else{
                        current += c;
                    }
                }
                if (current != "")
                {
                    p.pushMed(current);
                }
                p.addNote(enteredText2);

                prescriptions.push(p);

                handler.setDir("prescriptions.txt");
                handler.load(prescriptions);
                EnterTimer.restart();

                screenState = 10;
                reset();
            }
        }
    }

    if (selectionTimer.getElapsedTime().asSeconds() > 0.3) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (loginState < 6) {
                loginState++;
            }

            selectionTimer.restart();
        }else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (loginState > 1) {
                loginState--;
            }

            selectionTimer.restart();
        }
    }

    window.draw(tb1);
    window.draw(tb2);
    window.draw(tb3);
    window.draw(tb4);
    window.draw(tb5);

    window.draw(l1);
    window.draw(l2);
    window.draw(l3);
    window.draw(l4);
    window.draw(l5);

    window.draw(i1);
    window.draw(i2);
    window.draw(i3);
    window.draw(i4);
    window.draw(i5);

    window.draw(add);
    
}

void addDoctor(sf::RenderWindow& window, sf::Event& event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text l2(font);
    sf::Text l3(font);
    sf::Text l4(font);
    sf::Text l5(font);

    sf::Text i1(font);
    sf::Text i2(font);
    sf::Text i3(font);
    sf::Text i4(font);
    sf::Text i5(font);

    sf::Text add(font);

    sf::RectangleShape tb1;
    sf::RectangleShape tb2;
    sf::RectangleShape tb3;
    sf::RectangleShape tb4;
    sf::RectangleShape tb5;

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (320)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    l1.setString("NAME:");
    l1.setCharacterSize(20);
    l1.setPosition(sf::Vector2f(260, (280)));

    i1.setString(enteredId);
    i1.setCharacterSize(20);
    i1.setPosition(sf::Vector2f(265, (325)));

    tb2.setSize(sf::Vector2f(300, 28));
    tb2.setPosition(sf::Vector2f(260, (400)));
    tb2.setFillColor(sf::Color::Transparent);
    tb2.setOutlineColor(sf::Color::White);
    tb2.setOutlineThickness(2.f);

    l2.setString("SPECIALIZATION:");
    l2.setCharacterSize(20);
    l2.setPosition(sf::Vector2f(260, (360)));

    i2.setString(realPass);
    i2.setCharacterSize(20);
    i2.setPosition(sf::Vector2f(265, (405)));

    tb3.setSize(sf::Vector2f(300, 28));
    tb3.setPosition(sf::Vector2f(260, (480)));
    tb3.setFillColor(sf::Color::Transparent);
    tb3.setOutlineColor(sf::Color::White);
    tb3.setOutlineThickness(2.f);

    l3.setString("CONTACT:");
    l3.setCharacterSize(20);
    l3.setPosition(sf::Vector2f(260, (440)));

    i3.setString(enteredPass);
    i3.setCharacterSize(20);
    i3.setPosition(sf::Vector2f(265, (485)));

    tb4.setSize(sf::Vector2f(300, 28));
    tb4.setPosition(sf::Vector2f(260, (560)));
    tb4.setFillColor(sf::Color::Transparent);
    tb4.setOutlineColor(sf::Color::White);
    tb4.setOutlineThickness(2.f);

    l4.setString("PASSWORD:");
    l4.setCharacterSize(20);
    l4.setPosition(sf::Vector2f(260, (520)));


    i4.setString(enteredText);
    i4.setCharacterSize(20);
    i4.setPosition(sf::Vector2f(265, (565)));

    tb5.setSize(sf::Vector2f(300, 28));
    tb5.setPosition(sf::Vector2f(260, (640)));
    tb5.setFillColor(sf::Color::Transparent);
    tb5.setOutlineColor(sf::Color::White);
    tb5.setOutlineThickness(2.f);

    l5.setString("FEE:");
    l5.setCharacterSize(20);
    l5.setPosition(sf::Vector2f(260, (600)));

    i5.setString(enteredText2);
    i5.setCharacterSize(20);
    i5.setPosition(sf::Vector2f(265, (645)));

    add.setString("ADD");
    add.setCharacterSize(20);
    add.setPosition(sf::Vector2f(260, (670)));

    if (EnterTimer.getElapsedTime().asSeconds() > enterDelaySeconds) {
        if (escapePressed()) {
            screenState = 15;
        }

        EnterTimer.restart();
    }

    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }
        }
    }
    else if (loginState == 2) {
        tb2.setFillColor(sf::Color::Yellow);
        i2.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!realPass.empty()) {
                    realPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                realPass += static_cast<char>(c);
            }
        }
    }
    else if (loginState == 3) {
        tb3.setFillColor(sf::Color::Yellow);
        i3.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredPass.empty()) {
                    enteredPass.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredPass += static_cast<char>(c);
            }
        }
    }
    else if (loginState == 4) {
        tb4.setFillColor(sf::Color::Yellow);
        i4.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredText.empty()) {
                    enteredText.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredText += static_cast<char>(c);
            }
        }
    }
    else if (loginState == 5) {
        tb5.setFillColor(sf::Color::Yellow);
        i5.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredText2.empty()) {
                    enteredText2.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredText2 += static_cast<char>(c);
            }
        }
    }

    else if (loginState == 6) {
        add.setFillColor(sf::Color::Yellow);

        if (enterPressed() && !enteredPass.empty() && !enteredId.empty() && !realPass.empty() && !enteredText.empty()) {
            if (EnterTimer.getElapsedTime().asSeconds() > 1) {
                Doctor d(enteredId, realPass, enteredPass, enteredText, stof(enteredText2));

                doctors.push(d);
                handler.setDir("doctors.txt");
                handler.load(doctors);
            }
        }
    }

    if (selectionTimer.getElapsedTime().asSeconds() > 0.3) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (loginState < 6) {
                loginState++;
            }

            selectionTimer.restart();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (loginState > 1) {
                loginState--;
            }

            selectionTimer.restart();
        }
    }

    window.draw(tb1);
    window.draw(tb2);
    window.draw(tb3);
    window.draw(tb4);
    window.draw(tb5);

    window.draw(l1);
    window.draw(l2);
    window.draw(l3);
    window.draw(l4);
    window.draw(l5);

    window.draw(i1);
    window.draw(i2);
    window.draw(i3);
    window.draw(i4);
    window.draw(i5);

    window.draw(add);

}

void adminMenu(sf::RenderWindow& window) {
    sf::Font font("VGA.ttf");
    sf::Text header(font);
    sf::Text balance(font);
    sf::Text label1(font);
    sf::Text label2(font);
    sf::Text label3(font);
    sf::Text label4(font);
    sf::Text label5(font);
    sf::Text label6(font);
    sf::Text label7(font);
    sf::Text label8(font);
    sf::Text label9(font);
    sf::Text label10(font);

    sf::RectangleShape border;
    sf::RectangleShape background;
    sf::RectangleShape selector;

    header.setFillColor(sf::Color::White);
    header.setCharacterSize(25);
    header.setString("ADMIN");
    header.setPosition(sf::Vector2f(80, 30));

    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(3);
    border.setFillColor(sf::Color::Transparent);
    border.setPosition(sf::Vector2f(50, 50));
    border.setSize(sf::Vector2f(700, 700));

    background.setFillColor(sf::Color::Blue);
    background.setSize(sf::Vector2f(90, 30));
    background.setPosition(sf::Vector2f(70, 30));
    //background.setOutlineThickness(2);


    

    selector.setFillColor(sf::Color::Yellow);
    selector.setSize(sf::Vector2f(400, 20));
    selector.setPosition(sf::Vector2f(70, 507));

    label1.setString("1. ADD DOCTOR");
    label2.setString("2. REMOVE DOCTOR");
    label3.setString("3. VIEW ALL DOCTORS");
    label4.setString("4. VIEW ALL APPOINTMENTS");
    label5.setString("5. VIEW UNPAID BILLS");
    label6.setString("6. DISCHARGE PATIENT");
    label7.setString("7. VIEW ALL PATIENTS");
    label8.setString("8. VIEW SECURITY LOG");
    label9.setString("9. GENERATE DAILY REPORT");
    label10.setString("10. LOG OUT");

    label1.setPosition(sf::Vector2f(70, 500));
    label2.setPosition(sf::Vector2f(70, 520));
    label3.setPosition(sf::Vector2f(70, 540));
    label4.setPosition(sf::Vector2f(70, 560));
    label5.setPosition(sf::Vector2f(70, 580));
    label6.setPosition(sf::Vector2f(70, 600));
    label7.setPosition(sf::Vector2f(70, 620));
    label8.setPosition(sf::Vector2f(70, 640));
    label9.setPosition(sf::Vector2f(70, 660));
    label10.setPosition(sf::Vector2f(70, 680));

    label1.setCharacterSize(25);
    label2.setCharacterSize(25);
    label3.setCharacterSize(25);
    label4.setCharacterSize(25);
    label5.setCharacterSize(25);
    label6.setCharacterSize(25);
    label7.setCharacterSize(25);
    label8.setCharacterSize(25);
    label9.setCharacterSize(25);
    label10.setCharacterSize(25);

    if (selectionTimer.getElapsedTime().asSeconds() > selectionDelaySeconds) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if (pSelect < 9) {
                pSelect++;
            }
            else {
                pSelect = 0;
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            if (pSelect > 0) {
                pSelect--;
            }
            else {
                pSelect = 9;
            }
        }
    }

    if (pSelect == 0) {
        label1.setFillColor(sf::Color::Black);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);

        selector.setPosition(sf::Vector2f(70, 507));
        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 16;
                enteredId = "";
                realPass = "";

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 1) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::Black);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 527));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 17;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;
                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 2) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::Black);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 547));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 18;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }

    }
    else if (pSelect == 3) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::Black);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 567));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 19;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 4) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::Black);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 587));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 20;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 5) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::Black);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 607));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 21;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 6) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::Black);
        label8.setFillColor(sf::Color::White);
        selector.setPosition(sf::Vector2f(70, 627));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 22;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 7) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::Black);
        selector.setPosition(sf::Vector2f(70, 647));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 23;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 8) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label8.setFillColor(sf::Color::White);
        label9.setFillColor(sf::Color::Black);
        selector.setPosition(sf::Vector2f(70, 667));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 24;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
    }
    else if (pSelect == 9) {
        label1.setFillColor(sf::Color::White);
        label2.setFillColor(sf::Color::White);
        label3.setFillColor(sf::Color::White);
        label4.setFillColor(sf::Color::White);
        label5.setFillColor(sf::Color::White);
        label6.setFillColor(sf::Color::White);
        label7.setFillColor(sf::Color::White);
        label10.setFillColor(sf::Color::Black);
        selector.setPosition(sf::Vector2f(70, 687));

        if (selectionTimer.getElapsedTime().asSeconds() > 2.0f) {
            if (enterPressed()) {
                screenState = 0;
                state = 0;
                enteredId = "";
                realPass = "";
                displayed = false;

                loginState = 1;
                selectionTimer.restart();
            }
        }
        }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 1;
            reset();
            EnterTimer.restart();
        }
    }


    window.draw(border);
    window.draw(background);
    window.draw(header);
    window.draw(balance);
    window.draw(selector);
    window.draw(label1);
    window.draw(label2);
    window.draw(label3);
    window.draw(label4);
    window.draw(label5);
    window.draw(label6);
    window.draw(label7);
    window.draw(label8);
    window.draw(label9);
    window.draw(label10);
}

void deleteDoctor(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);

    l1.setCharacterSize(20);
    l1.setString("DOCTOR ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("DELETE");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: DELETE DOCTOR   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);

    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Black);

        if (enterPressed) {
            handler.deleteDoctor(stoi(enteredId));
        }

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 15;
            reset();
            EnterTimer.restart();
        }
    }



    window.draw(acc);
    window.draw(tb1);
    window.draw(l1);
    window.draw(i1);
    window.draw(page);
    window.draw(page2);


}

void dischargePatient(sf::RenderWindow& window, sf::Event event, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l1(font);
    sf::Text acc(font);
    sf::RectangleShape tb1;
    sf::Text i1(font);
    sf::Text page(font);
    sf::Text page2(font);

    l1.setCharacterSize(20);
    l1.setString("PATIENT ID");
    l1.setFillColor(sf::Color::White);
    l1.setPosition(sf::Vector2f(260, 280));

    acc.setCharacterSize(20);
    acc.setFillColor(sf::Color::White);
    acc.setPosition(sf::Vector2f(260, 380));
    acc.setString("DISCHARGE");

    i1.setCharacterSize(20);
    i1.setFillColor(sf::Color::White);
    i1.setPosition(sf::Vector2f(260, 370 - 55));
    i1.setString(enteredId);

    tb1.setSize(sf::Vector2f(300, 28));
    tb1.setPosition(sf::Vector2f(260, (370 - 50)));
    tb1.setFillColor(sf::Color::Transparent);
    tb1.setOutlineColor(sf::Color::White);
    tb1.setOutlineThickness(2.f);

    page.setString("PAGE: DISCHARGE PATIENT   ESC TO EXIT");
    page.setFillColor(sf::Color::White);
    page.setPosition(sf::Vector2f(50, (750)));
    page.setCharacterSize(20);

    page2.setString("ARROW KEYS TO NAVIGATE");
    page2.setFillColor(sf::Color::White);
    page2.setPosition(sf::Vector2f(500, 750));
    page2.setCharacterSize(20);

    if (loginState == 1) {
        tb1.setFillColor(sf::Color::Yellow);
        tb1.setOutlineColor(sf::Color::Yellow);
        i1.setFillColor(sf::Color::Black);

        if (event.is<sf::Event::TextEntered>()) {
            auto c = event.getIf<sf::Event::TextEntered>()->unicode;

            if (c == 8) {
                if (!enteredId.empty()) {
                    enteredId.pop_back();
                }
            }
            else if (c >= 32 && c < 127) {
                enteredId += static_cast<char>(c);
            }

            i1.setString(enteredId);
        }
    }
    else if (loginState == 2) {
        acc.setFillColor(sf::Color::Black);

        if (enterPressed) {
            handler.dischargePatient(stoi(enteredId));
        }

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        if (loginState < 2) {
            loginState++;
        }

        selectionTimer.reset();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        if (loginState > 1) {
            loginState--;
        }
        selectionTimer.reset();
    }
    else if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 15;
            reset();
            EnterTimer.restart();
        }
    }



    window.draw(acc);
    window.draw(tb1);
    window.draw(l1);
    window.draw(i1);
    window.draw(page);
    window.draw(page2);


}

void showAllPatients(sf::RenderWindow& window, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setCharacterSize(25);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("PATIENTS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < patients.getSize(); i++) {
            enteredText += "ID: " + to_string(patients.data[i].ID) + "\nNAME: " + patients.data[i].name + "\nAGE: " + to_string(patients.data[i].age) + "\nGENDER: " + patients.data[i].gender + "\nCONTACT: " + patients.data[i].contact + "\nPASS: " + patients.data[i].password + "\nBALANCE: " + to_string(patients.data[i].balance) + "\n\n";
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO PATIENTS";
    }




    if (escapePressed()) {
        screenState = 15;
        reset();
    }
    window.draw(l);
    window.draw(h);
}

void showAllDoctors(sf::RenderWindow& window, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setCharacterSize(25);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("DOCTORS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < patients.getSize(); i++) {
            enteredText += "ID: " + to_string(doctors.data[i].ID) + "\nNAME: " + doctors.data[i].name + "\nSPECIALIZATION: " +(doctors.data[i].specialization) + "\nCONTACT: " + doctors.data[i].contact + "\nPASS: " + doctors.data[i].password + "\nFEE: " + to_string(doctors.data[i].fee) + "\n\n";
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO DOCTORS";
    }




    if (escapePressed()) {
        screenState = 15;
        reset();
    }
    window.draw(l);
    window.draw(h);
}

void showSeqLogs(sf::RenderWindow& window, FileHandler handler) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setCharacterSize(25);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("LOGS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        enteredText = handler.seqLogs();
       

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO LOGS";
    }




    if (escapePressed()) {
        screenState = 15;
        reset();
    }
    window.draw(l);
    window.draw(h);
}

void showUnpaidBills(sf::RenderWindow& window) {
    sf::Font font("VGA.ttf");
    sf::Text l(font);
    sf::Text h(font);

    l.setFillColor(sf::Color::White);
    l.setString(enteredText);
    l.setPosition(sf::Vector2f(50, 70));

    h.setFillColor(sf::Color::White);
    h.setString("BILLS");
    h.setPosition(sf::Vector2f(10, 10));

    if (!displayed) {
        enteredText = "";
        for (int i = 0; i < prescriptions.getSize(); i++) {
            if (bills.data[i].paid == 0) {
                enteredText += "ID: " + to_string(bills.data[i].ID) + "\nP-ID: " + to_string(bills.data[i].patientID) + "\nAPP-ID: " + to_string(bills.data[i].appointmentID) + "\nAMOUNT: " + to_string(bills.data[i].amount) + "\nSTATUS: " + (bills.data[i].paid == 0 ? "PENDING" : "COMPLETED") + "\n\n";
            
            }
        }

        displayed = true;
    }

    if (appointments.getSize() == 0) {
        enteredText = "NO BILLS";
    }




    if (escapePressed()) {
        if (EnterTimer.getElapsedTime().asSeconds() > 1) {
            screenState = 15;
            reset();
            EnterTimer.restart();
        }
    }

    window.draw(l);
    window.draw(h);
}

int main()
{
    FileHandler handler("patients.txt");
    handler.unload(patients);
    handler.setDir("appointments.txt");
    handler.unload(appointments);
    handler.setDir("prescriptions.txt");
    handler.unload(prescriptions);
    handler.setDir("bills.txt");
    handler.unload(bills);
    handler.setDir("doctors.txt");
    handler.unload(doctors);
    handler.setDir("admins.txt");
    handler.unload(admins);

    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "ABDULLAH KHAN HOSPITAL SOFTWARE");
    window.setFramerateLimit(60);
    screenState = 0;
    loginState = 0;
    
    while (window.isOpen())
    {
        
        while (std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            
  
            window.clear(sf::Color::Blue);
            if (screenState == 0) {
                mainMenu(window);
            }
            else if (screenState == 1) {
                loginScreen(window, loginType, *event, handler);
            }
            else if (screenState == 2) {
                patientMenu(window);
            }
            else if (screenState == 3) {
                addAppointmentScreen(window, *event, handler);
            }
            else if (screenState == 4) {
                cancelAppointment(window, *event, handler);
            }
            else if (screenState == 5) {
                showAppointments(window, *event);
            }
            else if (screenState == 6) {
                showPrescriptions(window, *event);
            }
            else if (screenState == 7) {
                showBills(window, *event);
            }
            else if (screenState == 8) {
                payBill(window, *event, handler);
            }
            else if (screenState == 9) {
                topUp(window, *event, handler);
            }
            else if (screenState == 10) {
                doctorsMenu(window, *event);
            }
            else if (screenState == 11) {
                viewTodaysAppointments(window, *event);
            }
            else if (screenState == 12) {
                markAppsAsDone(window, *event, handler);
            }
            else if (screenState == 13) {
                markAppNShow(window, *event, handler);
            }
            else if (screenState == 14) {
                addPrescription(window, *event, handler);
            }
            else if (screenState == 15) {
                adminMenu(window);
            }
            else if (screenState == 16) {
                addDoctor(window, *event, handler);
            }
            else if (screenState == 17) {
                deleteDoctor(window, *event, handler);
            }
            else if (screenState == 22) {
                showAllPatients(window, handler);
            }
            else if (screenState == 18) {
                showAllDoctors(window, handler);
            }
            else if (screenState == 19) {
                showAppointments(window, *event);
            }
            else if (screenState == 20) {
                showUnpaidBills(window);
            }
            else if (screenState == 21) {
                dischargePatient(window, *event, handler);
            }
            else if (screenState == 23) {
                showSeqLogs(window, handler);
            }

            
            
            
         
           
            window.display();
        }



    }
}