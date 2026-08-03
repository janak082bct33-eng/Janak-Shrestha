#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;

struct Candidate {
    int id;
    string name;
    string party;
    int votes;
};

struct Voter {
    string voterID;
    string name;
    bool hasVoted;
};

vector<Candidate> candidates;
vector<Voter> voters;
const string ADMIN_PASSWORD = "admin123";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void loadCandidates() {
    candidates.clear();
    ifstream file("candidates.txt");
    if (!file) return;

    Candidate c;
    while (file >> c.id) {
        file.ignore();
        getline(file, c.name);
        getline(file, c.party);
        file >> c.votes;
        file.ignore();
        candidates.push_back(c);
    }
    file.close();
}

void saveCandidates() {
    ofstream file("candidates.txt");
    for (size_t i = 0; i < candidates.size(); i++) {
        file << candidates[i].id << endl;
        file << candidates[i].name << endl;
        file << candidates[i].party << endl;
        file << candidates[i].votes << endl;
    }
    file.close();
}

void loadVoters() {
    voters.clear();
    ifstream file("voters.txt");
    if (!file) return;

    Voter v;
    while (getline(file, v.voterID)) {
        getline(file, v.name);
        file >> v.hasVoted;
        file.ignore();
        voters.push_back(v);
    }
    file.close();
}

void saveVoters() {
    ofstream file("voters.txt");
    for (size_t i = 0; i < voters.size(); i++) {
        file << voters[i].voterID << endl;
        file << voters[i].name << endl;
        file << voters[i].hasVoted << endl;
    }
    file.close();
}

void saveVote(int candidateId) {
    ofstream file("votes.txt", ios::app);
    file << candidateId << endl;
    file.close();
}

void displayCandidates() {
    if (candidates.empty()) {
        cout << "\nNo candidates available.\n";
        return;
    }
    cout << "\n========== CANDIDATES ==========\n";
    cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(15) << "Party" << "Votes\n";
    cout << "--------------------------------------------\n";
    for (size_t i = 0; i < candidates.size(); i++) {
        cout << left << setw(8) << candidates[i].id 
             << setw(20) << candidates[i].name 
             << setw(15) << candidates[i].party 
             << candidates[i].votes << endl;
    }
}

int findCandidateIndex(int id) {
    for (size_t i = 0; i < candidates.size(); i++) {
        if (candidates[i].id == id) return i;
    }
    return -1;
}

int findVoterIndex(string id) {
    for (size_t i = 0; i < voters.size(); i++) {
        if (voters[i].voterID == id) return i;
    }
    return -1;
}

void addCandidate() {
    Candidate c;
    cout << "\nEnter Candidate ID: ";
    cin >> c.id;
    clearInput();

    if (findCandidateIndex(c.id) != -1) {
        cout << "Candidate ID already exists!\n";
        return;
    }

    cout << "Enter Candidate Name: ";
    getline(cin, c.name);
    cout << "Enter Party Name: ";
    getline(cin, c.party);
    c.votes = 0;

    candidates.push_back(c);
    saveCandidates();
    cout << "Candidate added successfully!\n";
}

void registerVoter() {
    Voter v;
    cout << "\nEnter Voter ID: ";
    getline(cin, v.voterID);

    if (findVoterIndex(v.voterID) != -1) {
        cout << "Voter already registered!\n";
        return;
    }

    cout << "Enter Voter Name: ";
    getline(cin, v.name);
    v.hasVoted = false;

    voters.push_back(v);
    saveVoters();
    cout << "Voter registered successfully!\n";
}

void viewResults() {
    displayCandidates();
    if (candidates.empty()) return;

    int maxVotes = -1;
    string winner = "None";
    for (size_t i = 0; i < candidates.size(); i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winner = candidates[i].name;
        }
    }
    cout << "\n>>> Current Leading Candidate: " << winner << " (" << maxVotes << " votes)\n";
}

void castVote() {
    string voterID;
    cout << "\nEnter your Voter ID: ";
    getline(cin, voterID);

    int vIndex = findVoterIndex(voterID);
    if (vIndex == -1) {
        cout << "Voter not registered!\n";
        return;
    }
    if (voters[vIndex].hasVoted) {
        cout << "You have already voted!\n";
        return;
    }

    displayCandidates();
    if (candidates.empty()) return;

    int cid;
    cout << "\nEnter Candidate ID to vote: ";
    cin >> cid;
    clearInput();

    int cIndex = findCandidateIndex(cid);
    if (cIndex == -1) {
        cout << "Invalid Candidate ID!\n";
        return;
    }

    candidates[cIndex].votes++;
    voters[vIndex].hasVoted = true;

    saveCandidates();
    saveVoters();
    saveVote(cid);

    cout << "Vote cast successfully! Thank you.\n";
}

void adminMenu() {
    int choice;
    do {
        cout << "\n========== ADMIN PANEL ==========\n";
        cout << "1. Add Candidate\n";
        cout << "2. Register Voter\n";
        cout << "3. View Results\n";
        cout << "4. Display Candidates\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        clearInput();

        switch (choice) {
            case 1: addCandidate(); break;
            case 2: registerVoter(); break;
            case 3: viewResults(); break;
            case 4: displayCandidates(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);
}

void mainMenu() {
    int choice;
    do {
        cout << "\n=================================\n";
        cout << "     VOTING MANAGEMENT SYSTEM\n";
        cout << "=================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Cast Vote\n";
        cout << "3. View Results\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        clearInput();

        switch (choice) {
            case 1: {
                string pass;
                cout << "Enter Admin Password: ";
                getline(cin, pass);
                if (pass == ADMIN_PASSWORD) {
                    cout << "Login successful!\n";
                    adminMenu();
                } else {
                    cout << "Wrong password!\n";
                }
                break;
            }
            case 2: castVote(); break;
            case 3: viewResults(); break;
            case 4: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

int main() {
    loadCandidates();
    loadVoters();
    mainMenu();
    return 0;
}
