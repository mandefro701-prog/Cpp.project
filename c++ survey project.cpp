
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

/* CONSTANTS  */
const int MAX_HOUSEHOLDS = 100;
const int MAX_PERSONS = 50;

/* STRUCTURES */
struct Household {
    int id;
    string region;
    string location;
    int size;
};

struct Person {
    int id;
    string name;
    int age;
    string gender;
    string occupation;
    string education;
    int householdID;
};

/*  GLOBAL DATA  */
Household households[MAX_HOUSEHOLDS];
Person persons[MAX_PERSONS];

int householdCount = 0;
int personCount = 0;

int householdIDCounter = 1000;
int personIDCounter = 100;

/* FUNCTION PROTOTYPES */
/* Menus */
void householdMenu();
void personMenu();
void reportMenu();

/* Household CRUD */
void addHousehold();
void viewHouseholds();
void updateHousehold();
void deleteHousehold();

/* Person CRUD */
void addPerson();
void viewPersons();
void updatePerson();
void deletePerson();

/* Search & Sort */
void sortPersonsByAge();

/* Validation */
int findHouseholdIndex(int id);
bool householdExists(int id);

/* Reports */
void totalPopulation();
void genderDistribution();

/* File Handling */
void saveData();
void loadData();

/*  MAIN FUNCTION */
int main() {
    int choice;
    loadData();

    do {
        cout << "\n===== CENSUS SURVEYING SYSTEM =====\n";
        cout << "1. Household Management\n";
        cout << "2. Person Management\n";
        cout << "3. Search & Sort\n";
        cout << "4. Reports\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: householdMenu(); break;
            case 2: personMenu(); break;
            case 3: sortPersonsByAge(); break;
            case 4: reportMenu(); break;
            case 0: saveData(); cout << "Program exited successfully.\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}

/* ================= HOUSEHOLD MENU ================= */
void householdMenu() {
    int c;
    cout << "\n--- Household Management ---\n";
    cout << "1. Add Household\n";
    cout << "2. View Households\n";
    cout << "3. Update Household\n";
    cout << "4. Delete Household\n";
    cout << "0. Back\n";
    cin >> c;

    switch (c) {
        case 1: addHousehold(); break;
        case 2: viewHouseholds(); break;
        case 3: updateHousehold(); break;
        case 4: deleteHousehold(); break;
    }
}

/* ================= HOUSEHOLD CRUD ================= */
void addHousehold() {
    if (householdCount >= MAX_HOUSEHOLDS) {
        cout << "Household limit reached.\n";
        return;
    }

    Household h;
    h.id = householdIDCounter++;

    cout << "Region: ";
    cin >> h.region;
    cout << "Location: ";
    cin >> h.location;
    cout << "Household size: ";
    cin >> h.size;

    households[householdCount++] = h;
    cout << "Household added with ID " << h.id << endl;
}

void viewHouseholds() {
    if (householdCount == 0) {
        cout << "No households available.\n";
        return;
    }

    for (int i = 0; i < householdCount; i++) {
        cout << "\nID: " << households[i].id
             << " | Region: " << households[i].region
             << " | Location: " << households[i].location
             << " | Size: " << households[i].size;
    }
    cout << endl;
}

void updateHousehold() {
    int id;
    cout << "Enter household ID to update: ";
    cin >> id;

    int idx = findHouseholdIndex(id);
    if (idx == -1) {
        cout << "Household not found.\n";
        return;
    }

    cout << "New region: ";
    cin >> households[idx].region;
    cout << "New location: ";
    cin >> households[idx].location;
    cout << "New household size: ";
    cin >> households[idx].size;

    cout << "Household updated successfully.\n";
}

void deleteHousehold() {
    int id;
    cout << "Enter household ID to delete: ";
    cin >> id;

    int idx = findHouseholdIndex(id);
    if (idx == -1) {
        cout << "Household not found.\n";
        return;
    }

    for (int i = idx; i < householdCount - 1; i++)
        households[i] = households[i + 1];

    householdCount--;
    cout << "Household deleted.\n";
}

/* ================= PERSON MENU ================= */
void personMenu() {
    int c;
    cout << "\n--- Person Management ---\n";
    cout << "1. Add Person\n";
    cout << "2. View Persons\n";
    cout << "3. Update Person\n";
    cout << "4. Delete Person\n";
    cout << "0. Back\n";
    cin >> c;

    switch (c) {
        case 1: addPerson(); break;
        case 2: viewPersons(); break;
        case 3: updatePerson(); break;
        case 4: deletePerson(); break;
    }
}

/* ================= PERSON CRUD ================= */
void addPerson() {
    int hid;
    cout << "Enter household ID: ";
    cin >> hid;

    if (!householdExists(hid)) {
        cout << "Invalid household ID.\n";
        return;
    }
        
    Person p;
    p.id = personIDCounter++;
    p.householdID = hid;

    cout << "Name: ";
    cin >> p.name;
    cout << "Age: ";
    cin >> p.age;

    cout << "Gender (M/F or Male/Female): ";
    cin >> p.gender;

    /* Normalize gender input */
    if (p.gender == "m" || p.gender == "M" || p.gender == "male" || p.gender == "Male")
        p.gender = "Male";
    else if (p.gender == "f" || p.gender == "F" || p.gender == "female" || p.gender == "Female")
        p.gender = "Female";
    else {
        cout << "Invalid gender input.\n";
        return;
    }

    cout << "Occupation: ";
    cin >> p.occupation;
    cout << "Education: ";
    cin >> p.education;

    persons[personCount++] = p;
    cout << "Person added successfully.\n";
}

void viewPersons() {
    if (personCount == 0) {
        cout << "No persons available.\n";
        return;
    }

    for (int i = 0; i < personCount; i++) {
        cout << "\nID: " << persons[i].id
             << " | Name: " << persons[i].name
             << " | Age: " << persons[i].age
             << " | Gender: " << persons[i].gender
             << " | Household ID: " << persons[i].householdID;
    }
    cout << endl;
}

void updatePerson() {
    int id;
    cout << "Enter person ID to update: ";
    cin >> id;

    for (int i = 0; i < personCount; i++) {
        if (persons[i].id == id) {
            cout << "New age: ";
            cin >> persons[i].age;
            cout << "New occupation: ";
            cin >> persons[i].occupation;
            cout << "Person updated successfully.\n";
            return;
        }
    }
    cout << "Person not found.\n";
}

void deletePerson() {
    int id;
    cout << "Enter person ID to delete: ";
    cin >> id;

    for (int i = 0; i < personCount; i++) {
        if (persons[i].id == id) {
            for (int j = i; j < personCount - 1; j++)
                persons[j] = persons[j + 1];
            personCount--;
            cout << "Person deleted.\n";
            return;
        }
    }
    cout << "Person not found.\n";
}

/* ================= SEARCH & SORT ================= */
void sortPersonsByAge() {
    for (int i = 0; i < personCount - 1; i++) {
        for (int j = 0; j < personCount - i - 1; j++) {
            if (persons[j].age > persons[j + 1].age) {
                Person temp = persons[j];
                persons[j] = persons[j + 1];
                persons[j + 1] = temp;
            }
        }
    }
    cout << "Persons sorted by age.\n";
}

/* ================= VALIDATION ================= */
int findHouseholdIndex(int id) {
    for (int i = 0; i < householdCount; i++)
        if (households[i].id == id)
            return i;
    return -1;
}

bool householdExists(int id) {
    return findHouseholdIndex(id) != -1;
}

/* ================= REPORTS ================= */
void reportMenu() {
    totalPopulation();
    genderDistribution();
}

void totalPopulation() {
    cout << "Total Population: " << personCount << endl;
}

void genderDistribution() {
    int male = 0, female = 0;

    for (int i = 0; i < personCount; i++) {
        if (persons[i].gender == "Male")
            male++;
        else if (persons[i].gender == "Female")
            female++;
    }

    cout << "Male: " << male << " | Female: " << female << endl;
}

/* ================= FILE HANDLING ================= */
void saveData() {
    ofstream f("census_data.txt");

    f << householdCount << endl;
    for (int i = 0; i < householdCount; i++)
        f << households[i].id << " "
          << households[i].region << " "
          << households[i].location << " "
          << households[i].size << endl;

    f << personCount << endl;
    for (int i = 0; i < personCount; i++)
        f << persons[i].id << " "
          << persons[i].name << " "
          << persons[i].age << " "
          << persons[i].gender << " "
          << persons[i].occupation << " "
          << persons[i].education << " "
          << persons[i].householdID << endl;

    f.close();
}

void loadData() {
    ifstream f("census_data.txt");
    if (!f) return;

    f >> householdCount;
    for (int i = 0; i < householdCount; i++)
        f >> households[i].id
          >> households[i].region
          >> households[i].location
          >> households[i].size;

    f >> personCount;
    for (int i = 0; i < personCount; i++)
        f >> persons[i].id
          >> persons[i].name
          >> persons[i].age
          >> persons[i].gender
          >> persons[i].occupation
          >> persons[i].education
          >> persons[i].householdID;

    f.close();
}