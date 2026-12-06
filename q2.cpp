// Question 2: Graph Theory, menu-driven, graph stored as an adjacency matrix
// Part (a) bipartite check + fix, Part (b) Hamiltonian fix, Part (c) Kruskal-ready + MST
#include <iostream>
#include <string>
using namespace std;

const int maximumsize = 30;

int vertices = 0;
string vertexname[maximumsize];
int adjacent[maximumsize][maximumsize];   // 1 = edge, 0 = no edge
int weightof[maximumsize][maximumsize];   // edge weights (Part c)
int colourof[maximumsize];                // 0 or 1, -1 = not coloured yet
int parentof[maximumsize];                // parent in the BFS tree
int levelof[maximumsize];                 // distance from the BFS start

// ---------------- Helpers ----------------
int lookup(const string& text) {
    for (int vertex = 0; vertex < vertices; vertex++)
        if (vertexname[vertex] == text) return vertex;
    return -1;
}

void setedge(int first, int second, int present, int weight) {
    adjacent[first][second] = adjacent[second][first] = present;
    weightof[first][second] = weightof[second][first] = weight;
}

int getnumber(int smallest, int largest) {
    int number;
    while (!(cin >> number) || number < smallest || number > largest) {
        if (cin.eof()) return smallest;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number from " << smallest << " to " << largest << ": ";
    }
    return number;
}

void printtable(int table[maximumsize][maximumsize]) {
    for (int column = 0; column < vertices; column++) cout << "\t" << vertexname[column];
    cout << "\n";
    for (int row = 0; row < vertices; row++) {
        cout << vertexname[row];
        for (int column = 0; column < vertices; column++) cout << "\t" << table[row][column];
        cout << "\n";
    }
}

// prints {A, B, C}
void printgroup(int members[], int count) {
    cout << "{";
    for (int index = 0; index < count; index++) cout << (index == 0 ? "" : ", ") << vertexname[members[index]];
    cout << "}";
}

void inputgraph() {
    cout << "Number of vertices: ";
    vertices = getnumber(1, 20);
    for (int row = 0; row < maximumsize; row++)
        for (int column = 0; column < maximumsize; column++) adjacent[row][column] = weightof[row][column] = 0;
    for (int vertex = 0; vertex < vertices; vertex++) {
        cout << "Name of vertex " << vertex + 1 << ": ";
        string text;
        if (!(cin >> text)) return;
        vertexname[vertex] = "";
        if (lookup(text) != -1) { cout << "Name already used.\n"; vertex--; continue; }
        vertexname[vertex] = text;
    }
    cout << "Number of edges: ";
    int edges = getnumber(0, vertices * (vertices - 1) / 2);
    for (int edge = 0; edge < edges; edge++) {
        string firsttext, secondtext;
        cout << "Edge " << edge + 1 << ": ";
        if (!(cin >> firsttext >> secondtext)) return;
        int first = lookup(firsttext), second = lookup(secondtext);
        if (first == -1 || second == -1 || first == second || adjacent[first][second]) {
            cout << "Invalid edge, enter it again.\n";
            edge--;
            continue;
        }
        setedge(first, second, 1, 0);
    }
}

// can 'target' be reached from 'start'? (BFS)
bool reachable(int start, int target) {
    bool seen[maximumsize];
    int queue[maximumsize], head = 0, tail = 0;
    for (int vertex = 0; vertex < vertices; vertex++) seen[vertex] = false;
    seen[start] = true;
    queue[tail++] = start;
    while (head < tail) {
        int current = queue[head++];
        if (current == target) return true;
        for (int next = 0; next < vertices; next++)
            if (adjacent[current][next] && !seen[next]) { seen[next] = true; queue[tail++] = next; }
    }
    return false;
}

// ---------------- Part (a) ----------------
// BFS 2-colouring of every component; if two neighbours get the same colour, returns that edge
bool colourgraph(int& badfirst, int& badsecond) {
    for (int vertex = 0; vertex < vertices; vertex++) colourof[vertex] = -1;
    for (int start = 0; start < vertices; start++) {
        if (colourof[start] != -1) continue;   // this component is already done
        int queue[maximumsize], head = 0, tail = 0;
        colourof[start] = 0;
        parentof[start] = -1;
        levelof[start] = 0;
        queue[tail++] = start;
        while (head < tail) {
            int current = queue[head++];
            for (int next = 0; next < vertices; next++) {
                if (!adjacent[current][next]) continue;
                if (colourof[next] == -1) {
                    colourof[next] = 1 - colourof[current];
                    parentof[next] = current;
                    levelof[next] = levelof[current] + 1;
                    queue[tail++] = next;
                }
                else if (colourof[next] == colourof[current]) { badfirst = current; badsecond = next; return false; }
            }
        }
    }
    return true;
}

// both ends of the bad edge are on the same BFS level, so walk up from both together until they meet
int oddcyclefrom(int badfirst, int badsecond, int cycle[]) {
    int firstside[maximumsize], secondside[maximumsize], steps = 0;
    int one = badfirst, two = badsecond;
    while (one != two) {
        firstside[steps] = one;
        secondside[steps] = two;
        steps++;
        one = parentof[one];
        two = parentof[two];
    }
    int length = 0;
    cycle[length++] = one;   // the meeting vertex
    for (int index = steps - 1; index >= 0; index--) cycle[length++] = firstside[index];
    for (int index = 0; index < steps; index++) cycle[length++] = secondside[index];
    return length;
}

void printsides() {
    int sidezero[maximumsize], sideone[maximumsize], zerocount = 0, onecount = 0;
    for (int vertex = 0; vertex < vertices; vertex++) {
        if (colourof[vertex] == 0) sidezero[zerocount++] = vertex;
        else sideone[onecount++] = vertex;
    }
    cout << "Set 1: ";
    printgroup(sidezero, zerocount);
    cout << "\nSet 2: ";
    printgroup(sideone, onecount);
    cout << "\n";
}

void parta() {
    int badfirst, badsecond, cycle[maximumsize];
    cout << "\nAdjacency matrix:\n";
    printtable(adjacent);
    while (!colourgraph(badfirst, badsecond)) {
        int length = oddcyclefrom(badfirst, badsecond, cycle);
        cout << "\nResult: NOT bipartite\nOdd cycle: ";
        for (int index = 0; index < length; index++) cout << vertexname[cycle[index]] << " - ";
        cout << vertexname[cycle[0]] << "  (" << length << " edges, odd)\n";
        if (vertices == maximumsize) { cout << "Too many vertices to add one more.\n"; return; }

        // subdivide the edge that closes the cycle; the cycle gets one more edge and becomes even
        int start = cycle[0], end = cycle[length - 1];
        string middle = string(1, char('A' + vertices));
        while (lookup(middle) != -1) middle += "x";
        int added = vertices++;
        vertexname[added] = middle;
        setedge(start, end, 0, 0);
        setedge(start, added, 1, 0);
        setedge(added, end, 1, 0);
        cout << "Modification: subdivide edge " << vertexname[start] << "-" << vertexname[end] << " with new vertex " << middle
            << " (remove " << vertexname[start] << "-" << vertexname[end] << ", add " << vertexname[start] << "-" << middle
            << " and " << middle << "-" << vertexname[end] << ")\n\nModified adjacency matrix:\n";
        printtable(adjacent);
        cout << "Running the check again...\n";
    }
    cout << "\nResult: bipartite\n";
    printsides();
}

// ---------------- Part (b) ----------------
int walk[maximumsize + 1];

bool visited[maximumsize];   // true = this vertex is already on the walk

// backtracking: try to extend the walk one vertex at a time
bool searchwalk(int length, bool mustclose) {
    int last = walk[length - 1];
    if (length == vertices) return !mustclose || adjacent[last][walk[0]];
    for (int next = 0; next < vertices; next++) {
        if (visited[next]) continue;           // already used
        if (!adjacent[last][next]) continue;   // no edge
        walk[length] = next;
        visited[next] = true;                  // choose it
        if (searchwalk(length + 1, mustclose)) return true;
        visited[next] = false;                 // it failed, so un-choose it (go back one step)
    }
    return false;
}

bool hamiltonian(bool mustclose) {
    for (int start = 0; start < vertices; start++) {
        for (int vertex = 0; vertex < vertices; vertex++) visited[vertex] = false;   // clear everything
        walk[0] = start;
        visited[start] = true;
        if (searchwalk(1, mustclose)) return true;
        if (mustclose) return false;   // a circuit contains vertex 0, one start is enough
    }
    return false;
}

void printhamiltonian() {
    cout << "Hamiltonian circuit: ";
    if (hamiltonian(true)) { walk[vertices] = walk[0]; printgroup(walk, vertices + 1); }
    else cout << "none";
    cout << "\nHamiltonian path: ";
    if (hamiltonian(false)) printgroup(walk, vertices);
    else cout << "none";
    cout << "\n";
}

void partb() {
    int badfirst, badsecond;
    if (!colourgraph(badfirst, badsecond)) { cout << "Make the graph bipartite first (option 1).\n"; return; }
    cout << "\nAdjacency matrix:\n";
    printtable(adjacent);
    printhamiltonian();
    if (hamiltonian(true)) { cout << "A Hamiltonian circuit already exists.\n"; return; }

    // diagnosis
    cout << "\nWhy there is no circuit:\n";
    for (int first = 0; first < vertices; first++)
        for (int second = first + 1; second < vertices; second++) {
            if (!adjacent[first][second]) continue;
            setedge(first, second, 0, 0);
            if (!reachable(first, second))
                cout << "- " << vertexname[first] << "-" << vertexname[second] << " is a bridge. A circuit crosses it to the other side"
                << " but has no second edge to come back.\n";
            setedge(first, second, 1, 0);
        }
    cout << "- Degree-2 vertices (both of their edges must be in any circuit): ";
    for (int vertex = 0; vertex < vertices; vertex++) {
        int degree = 0;
        for (int other = 0; other < vertices; other++) degree += adjacent[vertex][other];
        if (degree == 2) cout << vertexname[vertex] << " ";
    }
    cout << "\n";

    // all edges that keep the graph bipartite and create a circuit
    int optionfirst[maximumsize * maximumsize], optionsecond[maximumsize * maximumsize], options = 0;
    for (int first = 0; first < vertices; first++)
        for (int second = first + 1; second < vertices; second++) {
            if (adjacent[first][second] || colourof[first] == colourof[second]) continue;
            setedge(first, second, 1, 0);
            if (hamiltonian(true)) { optionfirst[options] = first; optionsecond[options] = second; options++; }
            setedge(first, second, 0, 0);
        }
    if (options == 0) { cout << "No single edge can give a Hamiltonian circuit.\n"; return; }
    cout << "\nEdges that create a circuit and keep the graph bipartite:\n";
    for (int index = 0; index < options; index++)
        cout << index + 1 << ". " << vertexname[optionfirst[index]] << "-" << vertexname[optionsecond[index]] << "\n";
    cout << "Choose an edge number: ";
    int chosen = getnumber(1, options) - 1;
    int first = optionfirst[chosen], second = optionsecond[chosen];
    setedge(first, second, 1, 0);
    cout << "Modification: added edge " << vertexname[first] << "-" << vertexname[second] << " ("
        << vertexname[first] << " and " << vertexname[second] << " are in different sets)\n\nModified adjacency matrix:\n";
    printtable(adjacent);
    printhamiltonian();
    if (colourgraph(badfirst, badsecond)) { cout << "The graph is still bipartite.\n"; printsides(); }
    else cout << "The graph is no longer bipartite.\n";
}

// ---------------- Part (c) ----------------
int rootof[maximumsize];   // Union-Find parent
int rankof[maximumsize];   // Union-Find tree height

int findset(int vertex) {
    while (rootof[vertex] != vertex) {
        rootof[vertex] = rootof[rootof[vertex]];   // path halving: point to the grandparent
        vertex = rootof[vertex];
    }
    return vertex;
}

// returns false if both were already in the same set
bool unionsets(int first, int second) {
    int firstroot = findset(first), secondroot = findset(second);
    if (firstroot == secondroot) return false;
    if (rankof[firstroot] < rankof[secondroot]) rootof[firstroot] = secondroot;
    else if (rankof[firstroot] > rankof[secondroot]) rootof[secondroot] = firstroot;
    else { rootof[secondroot] = firstroot; rankof[firstroot]++; }
    return true;
}

void resetsets() {
    for (int vertex = 0; vertex < vertices; vertex++) { rootof[vertex] = vertex; rankof[vertex] = 0; }
}

// number of components, found with Union-Find over all edges
int componentcount() {
    resetsets();
    for (int first = 0; first < vertices; first++)
        for (int second = first + 1; second < vertices; second++)
            if (adjacent[first][second]) unionsets(first, second);
    int count = 0;
    for (int vertex = 0; vertex < vertices; vertex++)
        if (findset(vertex) == vertex) count++;
    return count;
}

void partc() {
    // 1. weights
    cout << "\nGive every edge a positive weight:\n";
    for (int first = 0; first < vertices; first++)
        for (int second = first + 1; second < vertices; second++)
            if (adjacent[first][second]) {
                cout << "Weight of " << vertexname[first] << "-" << vertexname[second] << ": ";
                int weight = getnumber(1, 1000000);
                setedge(first, second, 1, weight);
            }
    cout << "\nWeighted adjacency matrix:\n";
    printtable(weightof);

    // 2. connectivity
    int components;
    while ((components = componentcount()) > 1) {
        cout << "\nThe graph has " << components << " components, so it has no spanning tree.\n";
        int number = 1;
        for (int root = 0; root < vertices; root++) {
            if (findset(root) != root) continue;
            int members[maximumsize], count = 0;
            for (int vertex = 0; vertex < vertices; vertex++)
                if (findset(vertex) == root) members[count++] = vertex;
            cout << "Component " << number++ << ": ";
            printgroup(members, count);
            cout << "\n";
        }
        int badfirst, badsecond;
        colourgraph(badfirst, badsecond);   // colours tell us if the new edge keeps the graph bipartite
        string firsttext, secondtext;
        cout << "Edge to connect two components: ";
        if (!(cin >> firsttext >> secondtext)) return;
        int first = lookup(firsttext), second = lookup(secondtext);
        if (first == -1 || second == -1 || findset(first) == findset(second)) { cout << "Pick two vertices from different components.\n"; continue; }
        cout << "Its weight: ";
        int weight = getnumber(1, 1000000);
        setedge(first, second, 1, weight);
        cout << "Modification: added edge " << firsttext << "-" << secondtext << " (" << weight << "), graph "
            << (colourof[first] != colourof[second] ? "stays bipartite\n" : "is no longer bipartite\n");
    }
    cout << "\nThe graph is connected.\n";

    // 3. list of edges sorted by weight (selection sort)
    int fromlist[maximumsize * maximumsize], tolist[maximumsize * maximumsize], costlist[maximumsize * maximumsize], total = 0;
    for (int first = 0; first < vertices; first++)
        for (int second = first + 1; second < vertices; second++)
            if (adjacent[first][second]) { fromlist[total] = first; tolist[total] = second; costlist[total] = weightof[first][second]; total++; }
    for (int place = 0; place < total; place++) {
        int smallest = place;
        for (int index = place + 1; index < total; index++)
            if (costlist[index] < costlist[smallest]) smallest = index;
        // move the smallest edge to 'place', shifting the others right so equal weights keep their order
        int keepfrom = fromlist[smallest], keepto = tolist[smallest], keepcost = costlist[smallest];
        for (int index = smallest; index > place; index--) {
            fromlist[index] = fromlist[index - 1];
            tolist[index] = tolist[index - 1];
            costlist[index] = costlist[index - 1];
        }
        fromlist[place] = keepfrom;
        tolist[place] = keepto;
        costlist[place] = keepcost;
    }

    // 4. Kruskal
    resetsets();
    int sum = 0, chosen[maximumsize * maximumsize], chosencount = 0;
    cout << "\nKruskal's algorithm, edges in order of weight:\n";
    for (int index = 0; index < total; index++) {
        cout << "Consider " << vertexname[fromlist[index]] << "-" << vertexname[tolist[index]] << " (" << costlist[index] << ") -> ";
        if (unionsets(fromlist[index], tolist[index])) {
            cout << "accepted\n";
            sum += costlist[index];
            chosen[chosencount++] = index;
        }
        else cout << "rejected (both ends already connected, it would make a cycle)\n";
    }
    cout << "\nMST edges (" << chosencount << "): ";
    for (int index = 0; index < chosencount; index++)
        cout << (index == 0 ? "" : ", ") << vertexname[fromlist[chosen[index]]] << "-" << vertexname[tolist[chosen[index]]]
        << " (" << costlist[chosen[index]] << ")";
    cout << "\nTotal weight = " << sum << "\n";
}

int main() {
    inputgraph();
    while (true) {
        cout << "\n1. Check if the graph is bipartite and, if not, make it bipartite (Part a)"
            << "\n2. Make the bipartite graph Hamiltonian (Part b)"
            << "\n3. Make the graph Kruskal-ready and find its MST (Part c)"
            << "\n4. Exit\nChoice: ";
        int choice = getnumber(1, 4);
        if (choice == 4 || cin.eof()) break;
        if (choice == 1) parta();
        if (choice == 2) partb();
        if (choice == 3) partc();
    }
    return 0;
}