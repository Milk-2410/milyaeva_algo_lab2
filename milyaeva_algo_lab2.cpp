#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <limits>

using namespace std;

struct Pipe {
    int id;
    char name[100];
    float length;
    int diameter;
    bool repair;
};

struct CS {
    int id;
    char name[100];
    int total;
    int working;

    double getPercent() {
        if (total == 0) return 0;
        return 100.0 * (total - working) / total;
    }
};

map<int, Pipe> pipes;
map<int, CS> stations;
int pipe_next_id = 1;
int cs_next_id = 1;
ofstream logfile("log.txt", ios::app);

int InputInt(string text = "") {
    int n;
    if (!text.empty()) cout << text;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Insert a number, please! ";
    }
    cin.ignore(1000, '\n');
    return n;
}

float InputFloat(string text = "") {
    float n;
    if (!text.empty()) cout << text;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Insert a number, please!";
    }
    cin.ignore(1000, '\n');
    return n;
}

void AddPipe() {
    Pipe p;
    p.id = pipe_next_id++;

    cout << "\nPipe id " << p.id << endl;
    cout << "Name: ";
    cin.getline(p.name, 100);

    while (true) {
        p.length = InputFloat("Lenght (km): ");
        if (p.length >= 0.75) break;
        cout << "Too short!\n";
    }

    while (true) {
        p.diameter = InputInt("Dia (mm): ");
        if (p.diameter >= 30) break;
        cout << "Too narrow!\n";
    }

    p.repair = InputInt("Repair (0/1): ");

    pipes[p.id] = p;
    logfile << "The pipe is added " << p.id << endl;
    cout << "[LOG] The pipe is added " << p.id << endl;
}

void AddCS() {
    CS cs;
    cs.id = cs_next_id++;

    cout << "\nCS id" << cs.id << endl;
    cout << "Name: ";
    cin.getline(cs.name, 100);

    cs.total = InputInt("All shops: ");

    while (true) {
        cs.working = InputInt("Working shops: ");
        if (cs.working >= 0 && cs.working <= cs.total) break;
        cout << "It can`t be real\n";
    }

    stations[cs.id] = cs;
    logfile << "The CS is added" << cs.id << endl;
    cout << "[LOG] The CS is added" << cs.id << endl;
}

void ShowAll() {
    cout << "\n----- Pipes ------";
    if (pipes.empty()) cout << "\nNothing :(";
    for (auto& p : pipes) {
        cout << "\nid: " << p.second.id << " | " << p.second.name
            << " | Lenght: " << p.second.length << " km"
            << " | WTF: " << p.second.diameter << " mm"
            << " | Repair: " << p.second.repair;
    }

    cout << "\n\n---- CS ----";
    if (stations.empty()) cout << "\nNothing :(";
    for (auto& s : stations) {
        cout << "\nid: " << s.second.id << " | " << s.second.name
            << " | Shops: " << s.second.working << "/" << s.second.total
            << " | Vacant: " << s.second.getPercent() << "%";
    }
}

set<int> FindPipes() {
    set<int> result;
    cout << "\n1.By name\n2.By repairment\n";
    int choice = InputInt("Choise: ");

    if (choice == 1) {
        cout << "Name: ";
        char search_name[100];
        cin.getline(search_name, 100);

        for (auto& p : pipes) {
            // Поиск подстроки в C-строке
            bool found = false;
            for (int i = 0; p.second.name[i] != '\0'; i++) {
                bool match = true;
                for (int j = 0; search_name[j] != '\0'; j++) {
                    if (p.second.name[i + j] != search_name[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    found = true;
                    break;
                }
            }
            if (found) result.insert(p.first);
        }
        cout << "[LOG] The pipes found: " << result.size() << endl;
    }
    else if (choice == 2) {
        bool status = InputInt("Status (0-works, 1-in repairing): ");
        for (auto& p : pipes) {
            if (p.second.repair == status) {
                result.insert(p.first);
            }
        }
        cout << "[LOG] The CS found: " << result.size() << endl;
    }
    return result;
}

set<int> FindCS() {
    set<int> result;
    cout << "\n1. By name\n2. By %\n";
    int choice = InputInt("Choise: ");

    if (choice == 1) {
        cout << "Name: ";
        char search_name[100];
        cin.getline(search_name, 100);

        for (auto& s : stations) {
            bool found = false;
            for (int i = 0; s.second.name[i] != '\0'; i++) {
                bool match = true;
                for (int j = 0; search_name[j] != '\0'; j++) {
                    if (s.second.name[i + j] != search_name[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    found = true;
                    break;
                }
            }
            if (found) result.insert(s.first);
        }
        cout << "[LOG] The CS found: " << result.size() << endl;
    }
    else if (choice == 2) {
        double percent = InputFloat("Min %: ");
        for (auto& s : stations) {
            if (s.second.getPercent() >= percent) {
                result.insert(s.first);
            }
        }
        cout << "[LOG] The CS found: " << result.size() << endl;
    }
    return result;
}

void BatchEdit() {
    set<int> found = FindPipes();
    if (found.empty()) {
        cout << "Nothing was found :(\n";
        return;
    }

    cout << "\nFound: " << found.size() << " pipes\n";
    set<int> selected;

    cout << "1. All\n2. Choose\n";
    if (InputInt("Choice: ") == 1) {
        selected = found;
    }
    else {
        cout << "id through the gap (0 to end):\n";
        while (true) {
            int id = InputInt();
            if (id == 0) break;
            if (found.count(id)) selected.insert(id);
        }
    }

    if (selected.empty()) return;

    cout << "1. Repairing\n2. Lenght\n3. Name\n";
    int choice = InputInt("Choice: ");

    if (choice == 1) {
        bool status = InputInt("New status (0/1): ");
        for (int id : selected) pipes[id].repair = status;
        cout << "[LOG]The pipes edited: " << selected.size() << endl;
    }
    else if (choice == 2) {
        float len;
        while (true) {
            len = InputFloat("New lenght: ");
            if (len >= 0.75) break;
            cout << "Too short!\n";
        }
        for (int id : selected) pipes[id].length = len;
        cout << "[LOG] The pipes edited: " << selected.size() << endl;
    }
    else if (choice == 3) {
        cout << "New name: ";
        char new_name[100];
        cin.getline(new_name, 100);
        for (int id : selected) {
            int i = 0;
            while (new_name[i] != '\0' && i < 99) {
                pipes[id].name[i] = new_name[i];
                i++;
            }
            pipes[id].name[i] = '\0';
        }
        cout << "[LOG] The pipes edited: " << selected.size() << endl;
    }
}

void Save() {
    char filename[100];
    cout << "File`s name: ";
    cin.getline(filename, 100);

    ofstream f(filename);
    f << pipes.size() << endl;
    for (auto& p : pipes) {
        f << p.second.id << endl << p.second.name << endl
            << p.second.length << endl << p.second.diameter << endl
            << p.second.repair << endl;
    }

    f << stations.size() << endl;
    for (auto& s : stations) {
        f << s.second.id << endl << s.second.name << endl
            << s.second.total << endl << s.second.working << endl;
    }

    f.close();
    cout << "[LOG] Saved in " << filename << endl;
}

void Load() {
    char filename[100];
    cout << "File`s name: ";
    cin.getline(filename, 100);

    ifstream f(filename);
    if (!f) {
        cout << "No such files :(\n";
        return;
    }

    pipes.clear();
    stations.clear();
    pipe_next_id = 1;
    cs_next_id = 1;

    int count;
    f >> count;
    for (int i = 0; i < count; i++) {
        Pipe p;
        f >> p.id;
        f.ignore();
        f.getline(p.name, 100);
        f >> p.length >> p.diameter >> p.repair;
        pipes[p.id] = p;
        if (p.id >= pipe_next_id) pipe_next_id = p.id + 1;
    }

    f >> count;
    for (int i = 0; i < count; i++) {
        CS cs;
        f >> cs.id;
        f.ignore();
        f.getline(cs.name, 100);
        f >> cs.total >> cs.working;
        stations[cs.id] = cs;
        if (cs.id >= cs_next_id) cs_next_id = cs.id + 1;
    }

    f.close();
    cout << "[LOG] Loaded from" << filename << endl;
}

int main() {
    logfile << "Start" << endl;
    cout << "[LOG] Start" << endl;

    while (true) {

        cout << "\n=== MENU ===\n"
            << "1. Add a pipe\n"
            << "2. Add a CS\n"
            << "3. Show all\n"
            << "4. Find a pipe\n"
            << "5. Find a CS\n"
            << "6. Package editing\n"
            << "7. Edit a pipe\n"
            << "8. Edit a CS\n"
            << "9. Remove a pipe\n"
            << "10. Remove a CS\n"
            << "11. Save\n"
            << "12. Load\n"
            << "0. Exit\n"
            << "Choice: ";

        int choice = InputInt();

        switch (choice) {
        case 1: AddPipe(); break;
        case 2: AddCS(); break;
        case 3: ShowAll(); break;
        case 4: {
            set<int> r = FindPipes();
            cout << "Found: " << r.size() << endl;
            break;
        }
        case 5: {
            set<int> r = FindCS();
            cout << "Found: " << r.size() << endl;
            break;
        }
        case 6: BatchEdit(); break;
        case 7: {
            int id = InputInt("Pipe`s id: ");
            if (pipes.count(id)) {
                pipes[id].repair = InputInt("New status: ");
                cout << "[LOG] The pipe was edited" << id << endl;
            }
            else cout << "Нет\n";
            break;
        }
        case 8: {
            int id = InputInt("ID КС: ");
            if (stations.count(id)) {
                stations[id].working = InputInt("New: ");
                cout << "[LOG] The CS was edited" << id << endl;
            }
            else cout << "No\n";
            break;
        }
        case 9: {
            int id = InputInt("Pipe`s id: ");
            if (pipes.erase(id)) cout << "[LOG] The pipe was removed" << id << endl;
            else cout << "No\n";
            break;
        }
        case 10: {
            int id = InputInt("id CS: ");
            if (stations.erase(id)) cout << "[LOG] The CS was removed" << id << endl;
            else cout << "No\n";
            break;
        }
        case 11: Save(); break;
        case 12: Load(); break;
        case 0:
            cout << "[LOG] Exit" << endl;
            logfile.close();
            return 0;
        default: cout << "Error!\n";
        }
    }
}