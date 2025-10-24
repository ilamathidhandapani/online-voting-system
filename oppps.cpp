#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

struct Voter
 {
    string id;
    string name;
    string password;
    bool hasVoted;
};

struct Candidate
 {
    string id;
    string name;
    string party;
    int votes;
};

vector<Voter> voters;
vector<Candidate> candidates;

const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";

void loadData() 
{
    // Load voters
    ifstream voterFile("Voterdetails.txt");
    if (voterFile) {
        Voter v;
        string voted;
        while (voterFile >> v.id >> v.name >> v.password >> voted) {
            v.hasVoted = (voted == "1");
            voters.push_back(v);
        }
        voterFile.close();
    }

    // Load candidates
    ifstream candidateFile("Candidates.txt");
    if (candidateFile) {
        Candidate c;
        while (candidateFile >> c.id >> c.name >> c.party >> c.votes) {
            candidates.push_back(c);
        }
        candidateFile.close();
    }
}

void saveData() 
{
    // Save voters
    ofstream voterFile("Voterdetails.txt");
    for (const auto& v : voters) {
        voterFile << v.id << " " << v.name << " " << v.password 
                 << " " << (v.hasVoted ? "1" : "0") << "\n";
    }
    voterFile.close();

    // Save candidates
    ofstream candidateFile("Candidates.txt");
    for (const auto& c : candidates) {
        candidateFile << c.id << " " << c.name << " " << c.party 
                     << " " << c.votes << "\n";
    }
    candidateFile.close();
}

bool voterLogin() {
    string id, password;
    cout << "Enter Voter ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> password;

    for (auto& v : voters) {
        if (v.id == id && v.password == password) {
            if (v.hasVoted) {
                cout << "You have already voted!\n";
                return false;
            }
            return true;
        }
    }
    cout << "Invalid credentials!\n";
    return false;
}

void displayCandidates() {
    cout << "\nAvailable Candidates:\n";
    cout << "ID\tName\t\tParty\n";
    for (const auto& c : candidates) {
        cout << c.id << "\t" << c.name << "\t" << c.party << "\n";
    }
}

void castVote(const string& voterId) {
    displayCandidates();
    string candidateId;
    cout << "Enter candidate ID to vote: ";
    cin >> candidateId;

    auto it = find_if(candidates.begin(), candidates.end(), 
        [&](const Candidate& c) { 
            return c.id == candidateId; });

    if (it != candidates.end()) {
        it->votes++;
        for (auto& v : voters) {
            if (v.id == voterId) {
                v.hasVoted = true;
                break;
            }
        }
        saveData();
        cout << "Vote cast successfully!\n";
    } else {
        cout << "Invalid candidate ID!\n";
    }
}

void adminView() {
    cout << "\nVoter List:\n";
    for (const auto& v : voters) {
        cout << v.id << "\t" << v.name << "\t" 
             << (v.hasVoted ? "Voted" : "Not Voted") << "\n";
    }

    cout << "\nCandidate Results:\n";
    for (const auto& c : candidates) {
        cout << c.name << " (" << c.party << "): " << c.votes << " votes\n";
    }
}

int main() {
    loadData();

    while (true) {
        cout << "\n1. Voter Login\n2. Admin Login\n3. Exit\nChoice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            if (voterLogin()) {
                string voterId;
                cout << "Enter your voter ID again: ";
                cin >> voterId;
                castVote(voterId);
            }
        }
        else if (choice == 2) {
            string user, pass;
            cout << "Admin Username: ";
            cin >> user;
            cout << "Admin Password: ";
            cin >> pass;

            if (user == ADMIN_USER && pass == ADMIN_PASS) {
                adminView();
            } else {
                cout << "Invalid admin credentials!\n";
            }
        }
        else if (choice == 3) {
            saveData();
            cout << "Exiting system...\n";
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
} 

