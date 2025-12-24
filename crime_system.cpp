// crime_system.cpp
// Simple demo of multiple data structures for a Crime Record Tracking System
// Demonstrates: Linked List, Queue, Stack (undo), Tree (case hierarchy), Graph (locations), Hash Map (criminal IDs)
// Compile: g++ -std=c++17 crime_system.cpp -o crime_system

#include <bits/stdc++.h>
using namespace std;

// -------------------- CaseRecord --------------------
struct CaseRecord {
    int caseId;
    string title;
    string description;
    string criminalId;
    string location;
    string status;

    CaseRecord() = default;
    CaseRecord(int id, string t, string d, string c, string loc, string s="Open")
        : caseId(id), title(move(t)), description(move(d)), criminalId(move(c)), location(move(loc)), status(move(s)) {}

    string toString() const {
        ostringstream os;
        os << "Case#" << caseId << " | " << title << " | CriminalID: " << criminalId
           << " | Loc: " << location << " | Status: " << status;
        return os.str();
    }
};

// -------------------- Singly Linked List for Cases --------------------
class CaseLinkedList {
    struct Node {
        CaseRecord data;
        Node* next;
        Node(const CaseRecord& r) : data(r), next(nullptr) {}
    };
    Node* head;
public:
    CaseLinkedList(): head(nullptr) {}
    ~CaseLinkedList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }

    void addCase(const CaseRecord& rec) {
        Node* n = new Node(rec);
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }

    bool removeCase(int caseId) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->data.caseId == caseId) {
                if (prev) prev->next = cur->next; else head = cur->next;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }

    // find returns pointer to CaseRecord if found, nullptr otherwise
    CaseRecord* findCase(int caseId) {
        Node* cur = head;
        while (cur) {
            if (cur->data.caseId == caseId) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    void printAll() const {
        Node* cur = head;
        if (!cur) { cout << "<no cases>\n"; return; }
        while (cur) {
            cout << cur->data.toString() << "\n";
            cur = cur->next;
        }
    }
};

// -------------------- Processing Queue --------------------
// We queue case IDs for processing (FIFO)
class CaseQueue {
    queue<int> q;
public:
    void enqueue(int caseId) { q.push(caseId); }
    bool empty() const { return q.empty(); }
    int dequeue() {
        if (q.empty()) return -1;
        int id = q.front(); q.pop(); return id;
    }
    void printQueue() const {
        queue<int> temp = q;
        cout << "Processing Queue: ";
        if (temp.empty()) { cout << "<empty>\n"; return; }
        while (!temp.empty()) {
            cout << temp.front() << (temp.size()>1 ? " -> " : "\n");
            temp.pop();
        }
    }
};

// -------------------- Undo Stack --------------------
// Stores previous versions of a CaseRecord (copy) to allow undo
class UndoStack {
    stack<CaseRecord> st; // store previous snapshots
public:
    void pushSnapshot(const CaseRecord& snapshot) { st.push(snapshot); }
    bool canUndo() const { return !st.empty(); }
    CaseRecord popSnapshot() {
        if (st.empty()) throw runtime_error("Nothing to undo");
        CaseRecord top = st.top(); st.pop(); return top;
    }
};

// -------------------- Case Hierarchy (Tree) --------------------
// General tree stored as adjacency list of caseId -> children caseIds
class CaseHierarchy {
    unordered_map<int, vector<int>> children;
public:
    void addRelation(int parentCaseId, int childCaseId) {
        children[parentCaseId].push_back(childCaseId);
        if (!children.count(childCaseId)) children[childCaseId]; // ensure child exists in map
    }
    void printHierarchy(int root, int indent=0) {
        for (int i=0;i<indent;i++) cout << "  ";
        cout << "Case#" << root << "\n";
        for (int c : children[root]) printHierarchy(c, indent+1);
    }
    // print full forest: nodes without parent are roots
    void printAll() {
        // find parents
        unordered_set<int> allNodes;
        unordered_set<int> childNodes;
        for (auto &p : children) {
            allNodes.insert(p.first);
            for (int c : p.second) childNodes.insert(c);
        }
        vector<int> roots;
        for (int n : allNodes) if (!childNodes.count(n)) roots.push_back(n);
        if (roots.empty()) {
            cout << "<No hierarchy relations>\n";
            return;
        }
        for (int r : roots) printHierarchy(r);
    }
};

// -------------------- Location Graph --------------------
// Undirected graph with adjacency list (locations as strings)
class LocationGraph {
    unordered_map<string, vector<string>> adj;
public:
    void addLocation(const string& loc) {
        if (!adj.count(loc)) adj[loc] = {};
    }
    void addEdge(const string& a, const string& b) {
        addLocation(a); addLocation(b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<string> neighbors(const string& loc) {
        if (!adj.count(loc)) return {};
        return adj[loc];
    }
    // simple BFS to find shortest path of locations (by edges)
    vector<string> shortestPath(const string& start, const string& goal) {
        if (!adj.count(start) || !adj.count(goal)) return {};
        queue<string> q;
        unordered_map<string, string> parent;
        q.push(start);
        parent[start] = "";
        while (!q.empty()) {
            string cur = q.front(); q.pop();
            if (cur == goal) break;
            for (auto &nb : adj[cur]) {
                if (!parent.count(nb)) {
                    parent[nb] = cur;
                    q.push(nb);
                }
            }
        }
        if (!parent.count(goal)) return {};
        // reconstruct
        vector<string> path;
        for (string at = goal; at != ""; at = parent[at]) path.push_back(at);
        reverse(path.begin(), path.end());
        return path;
    }
    void printGraph() {
        if (adj.empty()) { cout << "<No locations>\n"; return; }
        for (auto &p : adj) {
            cout << p.first << " -> ";
            for (size_t i=0;i<p.second.size();++i) {
                cout << p.second[i] << (i+1<p.second.size() ? ", " : "");
            }
            cout << "\n";
        }
    }
};

// -------------------- Criminal ID Hash Map --------------------
// Map criminalId -> vector of caseIds (quick lookup)
class CriminalIndex {
    unordered_map<string, vector<int>> map;
public:
    void addReference(const string& criminalId, int caseId) {
        map[criminalId].push_back(caseId);
    }
    vector<int> lookup(const string& criminalId) {
        if (!map.count(criminalId)) return {};
        return map[criminalId];
    }
    void printAll() {
        if (map.empty()) { cout << "<No criminal index>\n"; return; }
        for (auto &p : map) {
            cout << p.first << " => ";
            for (size_t i=0;i<p.second.size();++i) cout << p.second[i] << (i+1<p.second.size() ? ", " : "");
            cout << "\n";
        }
    }
};

// -------------------- System tying everything --------------------
class CrimeSystem {
    CaseLinkedList cases;
    CaseQueue procQueue;
    UndoStack undoStack;
    CaseHierarchy hierarchy;
    LocationGraph locGraph;
    CriminalIndex crimIndex;

    int nextCaseId = 1;
public:
    int createCase(const string& title, const string& description, const string& criminalId, const string& location) {
        int id = nextCaseId++;
        CaseRecord rec(id, title, description, criminalId, location, "Open");
        cases.addCase(rec);
        crimIndex.addReference(criminalId, id);
        locGraph.addLocation(location);
        cout << "Created: " << rec.toString() << "\n";
        return id;
    }

    void editCase(int caseId, const string& newTitle, const string& newDesc, const string& newStatus) {
        CaseRecord* rec = cases.findCase(caseId);
        if (!rec) { cout << "Case not found\n"; return; }
        // push snapshot for undo
        undoStack.pushSnapshot(*rec);
        if (!newTitle.empty()) rec->title = newTitle;
        if (!newDesc.empty()) rec->description = newDesc;
        if (!newStatus.empty()) rec->status = newStatus;
        cout << "Edited: " << rec->toString() << "\n";
    }

    void undoLastEdit() {
        if (!undoStack.canUndo()) { cout << "Nothing to undo\n"; return; }
        CaseRecord snapshot = undoStack.popSnapshot();
        CaseRecord* rec = cases.findCase(snapshot.caseId);
        if (!rec) { cout << "Original case removed — can't undo\n"; return; }
        *rec = snapshot;
        cout << "Undo applied: " << rec->toString() << "\n";
    }

    void enqueueCase(int caseId) {
        if (!cases.findCase(caseId)) { cout << "Case not found\n"; return; }
        procQueue.enqueue(caseId);
        cout << "Enqueued case " << caseId << "\n";
    }

    void processNext() {
        if (procQueue.empty()) { cout << "No cases to process\n"; return; }
        int id = procQueue.dequeue();
        CaseRecord* rec = cases.findCase(id);
        if (!rec) { cout << "Case not found (maybe removed)\n"; return; }
        rec->status = "Processing";
        cout << "Processing: " << rec->toString() << "\n";
        // Example: mark processed
        rec->status = "Closed";
        cout << "Processed -> Closed: " << rec->toString() << "\n";
    }

    void addHierarchy(int parentId, int childId) {
        hierarchy.addRelation(parentId, childId);
        cout << "Added hierarchy: parent " << parentId << " -> child " << childId << "\n";
    }

    void addLocationEdge(const string& a, const string& b) {
        locGraph.addEdge(a,b);
        cout << "Linked locations: " << a << " <-> " << b << "\n";
    }

    void findPathLocations(const string& a, const string& b) {
        auto path = locGraph.shortestPath(a,b);
        if (path.empty()) { cout << "No path between " << a << " and " << b << "\n"; return; }
        cout << "Path: ";
        for (size_t i=0;i<path.size();++i) cout << path[i] << (i+1<path.size() ? " -> " : "\n");
    }

    void printDashboard() {
        cout << "==== Cases ====\n"; cases.printAll();
        cout << "\n==== Processing Queue ====\n"; procQueue.printQueue();
        cout << "\n==== Hierarchy ====\n"; hierarchy.printAll();
        cout << "\n==== Locations (Graph) ====\n"; locGraph.printGraph();
        cout << "\n==== Criminal Index (Hash Map) ====\n"; crimIndex.printAll();
        cout << "===============\n";
    }
};

// -------------------- Demo interactive CLI --------------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    CrimeSystem sys;

    // small seeded demo
    int c1 = sys.createCase("Burglary at 5th St", "Break-in reported at 02:30", "CRIM001", "5th St");
    int c2 = sys.createCase("Shoplifting", "Suspect detained", "CRIM002", "Market Square");
    int c3 = sys.createCase("Car theft", "Vehicle stolen overnight", "CRIM001", "Parking Lot");

    sys.addLocationEdge("5th St", "Market Square");
    sys.addLocationEdge("Market Square", "Parking Lot");
    sys.addHierarchy(c1, c3); // case3 related as sub-case to case1

    sys.enqueueCase(c2);
    sys.enqueueCase(c1);

    cout << "\n--- Performing edits and demonstrating undo ---\n";
    sys.editCase(c1, "Burglary at 5th Street (updated)", "", "Under Investigation");
    sys.undoLastEdit();

    cout << "\n--- Processing queue ---\n";
    sys.processNext();
    sys.processNext();
    sys.processNext(); // nothing left

    cout << "\n--- Location path demo ---\n";
    sys.findPathLocations("5th St", "Parking Lot");

    cout << "\n--- Final dashboard ---\n";
    sys.printDashboard();

    // Simple CLI loop for further interaction
    while (true) {
        cout << "\nCommands: new / edit / undo / enqueue / process / hierarchy / linkloc / path / show / exit\n> ";
        string cmd; if (!(cin >> cmd)) break;
        if (cmd=="exit") break;
        if (cmd=="new") {
            string title, desc, crim, loc;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Title: "; getline(cin, title);
            cout << "Desc: "; getline(cin, desc);
            cout << "CriminalID: "; getline(cin, crim);
            cout << "Location: "; getline(cin, loc);
            sys.createCase(title, desc, crim, loc);
        } else if (cmd=="edit") {
            int id; cout << "CaseId: "; cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string t, d, s;
            cout << "New Title (empty to skip): "; getline(cin, t);
            cout << "New Desc (empty to skip): "; getline(cin, d);
            cout << "New Status (empty to skip): "; getline(cin, s);
            sys.editCase(id, t, d, s);
        } else if (cmd=="undo") {
            sys.undoLastEdit();
        } else if (cmd=="enqueue") {
            int id; cout << "CaseId: "; cin >> id;
            sys.enqueueCase(id);
        } else if (cmd=="process") {
            sys.processNext();
        } else if (cmd=="hierarchy") {
            int p,c; cout << "ParentId ChildId: "; cin >> p >> c;
            sys.addHierarchy(p,c);
        } else if (cmd=="linkloc") {
            string a,b; cout << "LocationA LocationB (single-word names): "; cin >> a >> b;
            sys.addLocationEdge(a,b);
        } else if (cmd=="path") {
            string a,b; cout << "Start End: "; cin >> a >> b;
            sys.findPathLocations(a,b);
        } else if (cmd=="show") {
            sys.printDashboard();
        } else {
            cout << "Unknown command\n";
        }
    }

    cout << "Exiting system.\n";
    return 0;
}




