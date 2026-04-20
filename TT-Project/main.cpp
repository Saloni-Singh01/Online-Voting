#include <iostream>
#include <fstream>
using namespace std;

class Candidate {
public:
    int id;
    string name;
    int votes;

    void input() {
        cout << "Enter Candidate ID and Name: ";
        cin >> id >> name;
        votes = 0;
    }

    void display() {
        cout << id << " - " << name << " | Votes: " << votes << endl;
    }
};

class Voter {
public:
    int id;
    string name;
    bool hasVoted;

    void input() {
        cout << "Enter Voter ID and Name: ";
        cin >> id >> name;
        hasVoted = false;
    }

    void display() {
        cout << id << " - " << name << " | Voted: " << (hasVoted ? "Yes" : "No") << endl;
    }
};

Candidate candidates[100];
Voter voters[100];
int numCandidates = 0, numVoters = 0;

// ---------------- FILE HANDLING ----------------
void saveCandidates() {
    ofstream file("candidates.txt");
    for (int i = 0; i < numCandidates; i++) {
        file << candidates[i].id << " " << candidates[i].name << " " << candidates[i].votes << endl;
    }
}

void loadCandidates() {
    ifstream file("candidates.txt");
    while (file >> candidates[numCandidates].id >> candidates[numCandidates].name >> candidates[numCandidates].votes) {
        numCandidates++;
    }
}

void saveVoters() {
    ofstream file("voters.txt");
    for (int i = 0; i < numVoters; i++) {
        file << voters[i].id << " " << voters[i].name << " " << voters[i].hasVoted << endl;
    }
}

void loadVoters() {
    ifstream file("voters.txt");
    while (file >> voters[numVoters].id >> voters[numVoters].name >> voters[numVoters].hasVoted) {
        numVoters++;
    }
}

// ---------------- SHOW ----------------
void showCandidates() {
    cout << "\n--- Candidates ---\n";
    for (int i = 0; i < numCandidates; i++) {
        candidates[i].display();
    }
}

void showVoters() {
    cout << "\n--- Voters ---\n";
    for (int i = 0; i < numVoters; i++) {
        voters[i].display();
    }
}

// ---------------- DELETE ----------------
void deleteCandidate(int id) {
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].id == id) {
            for (int j = i; j < numCandidates - 1; j++) {
                candidates[j] = candidates[j + 1];
            }
            numCandidates--;
            saveCandidates();
            cout << "Candidate deleted!\n";
            return;
        }
    }
    cout << "Candidate not found!\n";
}

void deleteVoter(int id) {
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].id == id) {
            for (int j = i; j < numVoters - 1; j++) {
                voters[j] = voters[j + 1];
            }
            numVoters--;
            saveVoters();
            cout << "Voter deleted!\n";
            return;
        }
    }
    cout << "Voter not found!\n";
}

// ---------------- UPDATE ----------------
void updateCandidate(int id) {
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].id == id) {
            cout << "Enter new name: ";
            cin >> candidates[i].name;
            saveCandidates();
            cout << "Updated!\n";
            return;
        }
    }
    cout << "Candidate not found!\n";
}

void updateVoter(int id) {
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].id == id) {
            cout << "Enter new name: ";
            cin >> voters[i].name;
            saveVoters();
            cout << "Updated!\n";
            return;
        }
    }
    cout << "Voter not found!\n";
}

// ---------------- MAIN ----------------
int main() {

    loadCandidates();
    loadVoters();

    int choice;

    do {
        cout << "\n===== ONLINE VOTING SYSTEM =====\n";
        cout << "1. Add Candidate\n";
        cout << "2. Add Voter\n";
        cout << "3. Vote\n";
        cout << "4. Show Results\n";
        cout << "5. Show Candidates\n";
        cout << "6. Show Voters\n";
        cout << "7. Delete Candidate\n";
        cout << "8. Delete Voter\n";
        cout << "9. Update Candidate\n";
        cout << "10. Update Voter\n";
        cout << "11. Show Winner\n";
        cout << "12. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            candidates[numCandidates].input();
            numCandidates++;
            saveCandidates();
        }

        else if (choice == 2) {
            voters[numVoters].input();
            numVoters++;
            saveVoters();
        }

        else if (choice == 3) {
            int vid;
            cout << "Enter Voter ID: ";
            cin >> vid;

            for (int i = 0; i < numVoters; i++) {
                if (voters[i].id == vid) {

                    if (voters[i].hasVoted) {
                        cout << "Already voted!\n";
                        break;
                    }

                    showCandidates();

                    int cid;
                    cout << "Enter Candidate ID: ";
                    cin >> cid;

                    for (int j = 0; j < numCandidates; j++) {
                        if (candidates[j].id == cid) {
                            candidates[j].votes++;
                            voters[i].hasVoted = true;

                            saveCandidates();
                            saveVoters();

                            cout << "Vote successful!\n";
                            break;
                        }
                    }
                    break;
                }
            }
        }

        else if (choice == 4) showCandidates();
        else if (choice == 5) showCandidates();
        else if (choice == 6) showVoters();

        else if (choice == 7) {
            int id;
            cout << "Enter Candidate ID: ";
            cin >> id;
            deleteCandidate(id);
        }

        else if (choice == 8) {
            int id;
            cout << "Enter Voter ID: ";
            cin >> id;
            deleteVoter(id);
        }

        else if (choice == 9) {
            int id;
            cout << "Enter Candidate ID: ";
            cin >> id;
            updateCandidate(id);
        }

        else if (choice == 10) {
            int id;
            cout << "Enter Voter ID: ";
            cin >> id;
            updateVoter(id);
        }

        else if (choice == 11) {
            int maxVotes = -1;
            string winner;

            for (int i = 0; i < numCandidates; i++) {
                if (candidates[i].votes > maxVotes) {
                    maxVotes = candidates[i].votes;
                    winner = candidates[i].name;
                }
            }

            cout << "Winner: " << winner << " (" << maxVotes << " votes)\n";
        }

    } while (choice != 12);

    cout << "Exiting...\n";
    return 0;
}