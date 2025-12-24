#include <iostream>
#include <fstream>
#include <map>
using namespace std;

/* ENUM CLASS FOR POLITICAL PARTIES */
enum class Party {
    BJP = 1,
    CONGRESS,
    AAP,
    NOTA
};

/* BASE CLASS */
class Voter {
protected:
    string voterId;
    string name;
    int age;

public:
    Voter(string id, string n, int a) {
        voterId = id;
        name = n;
        age = a;
    }

    virtual bool isEligible() = 0;
    virtual void castVote() = 0;

    virtual ~Voter() {}
};

/* DERIVED CLASS: GENERAL VOTER */
class GeneralVoter : public Voter {
public:
    GeneralVoter(string id, string n, int a)
        : Voter(id, n, a) {}

    bool isEligible() {
        return age >= 18;
    }

    void castVote() {
        if (!isEligible()) {
            cout << "Voter not eligible.\n";
            return;
        }

        int choice;
        cout << "\nWelcome " << name << endl;
        cout << "1. BJP\n2. Congress\n3. AAP\n4. NOTA\n";
        cout << "Enter choice: ";
        cin >> choice;

        ofstream file("votes.txt", ios::app);
        file << voterId << " " << choice << endl;
        file.close();

        cout << "Vote cast successfully!\n";
    }
};

/* FUNCTION TO DISPLAY RESULTS */
void showResults() {
    ifstream file("votes.txt");
    map<int, int> voteCount;
    string id;
    int vote;

    while (file >> id >> vote) {
        voteCount[vote]++;
    }
    file.close();

    cout << "\n--- Election Results ---\n";
    cout << "BJP: " << voteCount[1] << endl;
    cout << "Congress: " << voteCount[2] << endl;
    cout << "AAP: " << voteCount[3] << endl;
    cout << "NOTA: " << voteCount[4] << endl;
}

/* MAIN FUNCTION */
int main() {
    int choice;

    do {
        cout << "\n===== Voting System =====\n";
        cout << "1. Cast Vote\n";
        cout << "2. View Results\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string id, name;
            int age;

            cout << "Enter Voter ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Age: ";
            cin >> age;

            Voter* voter = new GeneralVoter(id, name, age);
            voter->castVote();
            delete voter;
        }
        else if (choice == 2) {
            showResults();
        }

    } while (choice != 3);

    return 0;
}
