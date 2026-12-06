//// Question 1: Propositional Logic
//// Part (a): simplification using logic laws   Part (b): testing rules of inference
//// Symbols:  ~ (NOT)   & (AND)   | (OR)   -> (IMPLIES)   <-> (IFF)   constants T and F
//// Method: one recursive parser for all operator levels, laws change the tree in place.
//// Phase 1 removes -> and <->, phase 2 simplifies node by node starting from the top.
//#include <iostream>
//#include <string>
//using namespace std;
//
//// ---------------- Tree storage ----------------
//const int nodelimit = 50000;
//char symbolof[nodelimit];   // variable, T, F, ~, &, |, > (->) or = (<->)
//int leftof[nodelimit];      // -1 if no child
//int rightof[nodelimit];
//int nodesused = 0;
//
//int createnode(char symbol, int left, int right) {
//    symbolof[nodesused] = symbol;
//    leftof[nodesused] = left;
//    rightof[nodesused] = right;
//    return nodesused++;
//}
//
//// full copy of a tree (needed because laws change nodes in place)
//int copytree(int node) {
//    if (node == -1) return -1;
//    int leftcopy = copytree(leftof[node]);
//    int rightcopy = copytree(rightof[node]);
//    return createnode(symbolof[node], leftcopy, rightcopy);
//}
//
//// node takes over the content of source (used when a law keeps only one part)
//void replacewith(int node, int source) {
//    symbolof[node] = symbolof[source];
//    leftof[node] = leftof[source];
//    rightof[node] = rightof[source];
//}
//
//bool isvariableletter(char character) { return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z'); }
//bool isdigitcharacter(char character) { return character >= '0' && character <= '9'; }
//bool isconstantnode(int node) { return symbolof[node] == 'T' || symbolof[node] == 'F'; }
//bool joinsparts(char symbol) { return symbol == '&' || symbol == '|'; }
//char oppositeof(char symbol) { return symbol == '&' ? '|' : '&'; }
//
//string printable(char symbol) {
//    if (symbol == '>') return "->";
//    if (symbol == '=') return "<->";
//    return string(1, symbol);
//}
//
//string countastext(int number) {
//    string text = "";
//    do { text = char('0' + number % 10) + text; number /= 10; } while (number > 0);
//    return text;
//}
//
//bool equaltrees(int first, int second) {
//    if (first == -1 || second == -1) return first == second;
//    return symbolof[first] == symbolof[second] && equaltrees(leftof[first], leftof[second])
//        && equaltrees(rightof[first], rightof[second]);
//}
//
//// true if first is ~second
//bool negates(int first, int second) { return symbolof[first] == '~' && equaltrees(leftof[first], second); }
//bool opposites(int first, int second) { return negates(first, second) || negates(second, first); }
//
//string texttree(int node) {
//    if (leftof[node] == -1) return string(1, symbolof[node]);
//    string lefttext = texttree(leftof[node]);
//    if (rightof[leftof[node]] != -1) lefttext = "(" + lefttext + ")";
//    if (symbolof[node] == '~') return "~" + lefttext;
//    string righttext = texttree(rightof[node]);
//    if (rightof[rightof[node]] != -1) righttext = "(" + righttext + ")";
//    return lefttext + " " + printable(symbolof[node]) + " " + righttext;
//}
//
//// value of each letter for the current truth-table row
//bool lettervalue[128];
//
//bool truthof(int node) {
//    char symbol = symbolof[node];
//    if (symbol == 'T') return true;
//    if (symbol == 'F') return false;
//    if (symbol == '~') return !truthof(leftof[node]);
//    if (symbol == '&') return truthof(leftof[node]) && truthof(rightof[node]);
//    if (symbol == '|') return truthof(leftof[node]) || truthof(rightof[node]);
//    if (symbol == '>') return !truthof(leftof[node]) || truthof(rightof[node]);
//    if (symbol == '=') return truthof(leftof[node]) == truthof(rightof[node]);
//    return lettervalue[(int)symbol];
//}
//
//// number of truth-table rows = 2 multiplied by itself once per variable
//int rowcount(int variablecount) {
//    int rows = 1;
//    for (int index = 0; index < variablecount; index++) rows = rows * 2;
//    return rows;
//}
//
//// set the letters for one row of the table (row 0 = all T, last variable changes fastest)
//void setrow(const string& variables, int row) {
//    int total = variables.size();
//    for (int index = 0; index < total; index++) {
//        int divisor = rowcount(total - 1 - index);   // 2 to the power (total - 1 - index)
//        lettervalue[(int)variables[index]] = ((row / divisor) % 2 == 0);
//    }
//}
//
//// ---------------- Input ----------------
//const int inputlimit = 200;
//char cleaned[inputlimit];   // one character per token, '>' = ->, '=' = <->
//int cleanedlength = 0;
//int readposition = 0;
//
//// pass 1: check every word and symbol, store the tokens in 'cleaned'
//string cleaninput(const string& text) {
//    cleanedlength = 0;
//    int position = 0, length = text.size();
//    while (position < length) {
//        char current = text[position];
//        if (current == ' ' || current == '\t') { position++; continue; }
//        if (cleanedlength == inputlimit) return "equation is too long.";
//        if (isvariableletter(current) || isdigitcharacter(current)) {
//            string word = "";
//            while (position < length && (isvariableletter(text[position]) || isdigitcharacter(text[position]))) word += text[position++];
//            if (word.size() > 1) return "variable \"" + word + "\" is longer than 1 character.";
//            if (isdigitcharacter(current)) return "unknown symbol '" + word + "'.";
//            cleaned[cleanedlength++] = current;
//        }
//        else if (text.compare(position, 3, "<->") == 0) { cleaned[cleanedlength++] = '='; position += 3; }
//        else if (text.compare(position, 2, "->") == 0) { cleaned[cleanedlength++] = '>'; position += 2; }
//        else if (current == '~' || current == '&' || current == '|' || current == '(' || current == ')') {
//            cleaned[cleanedlength++] = current;
//            position++;
//        }
//        else return string("unknown symbol '") + current + "'.";
//    }
//    return "";
//}
//
//// group of a token: 'v' value, 'n' not, 'o' binary operator, '(' or ')'
//char groupof(char token) {
//    if (token == '~') return 'n';
//    if (token == '&' || token == '|' || token == '>' || token == '=') return 'o';
//    if (token == '(' || token == ')') return token;
//    return 'v';
//}
//
//// pass 2: check that the tokens come in a legal order
//string checkorder() {
//    if (cleanedlength == 0) return "empty equation.";
//    char previous = '(';   // the start behaves like an opening bracket
//    int depth = 0;
//    for (int index = 0; index < cleanedlength; index++) {
//        char group = groupof(cleaned[index]);
//        bool needvalue = (previous == '(' || previous == 'n' || previous == 'o');
//        if (needvalue && group == 'o') {
//            if (previous == 'o' || previous == 'n')
//                return "two operators in a row (\"" + printable(cleaned[index - 1]) + " " + printable(cleaned[index]) + "\").";
//            return "missing operand before \"" + printable(cleaned[index]) + "\".";
//        }
//        if (needvalue && group == ')') return "missing operand before \")\".";
//        if (!needvalue && group != 'o' && group != ')') return "missing operator before \"" + printable(cleaned[index]) + "\".";
//        if (group == '(') depth++;
//        if (group == ')' && --depth < 0) return "unbalanced parentheses (extra \")\").";
//        previous = group;
//    }
//    if (previous != 'v' && previous != ')') return "missing operand at the end.";
//    if (depth != 0) return "unbalanced parentheses (missing \")\").";
//    return "";
//}
//
//// one parser for every level: 0 = <->, 1 = ->, 2 = |, 3 = &, 4 = ~ / brackets / values
//char levelsymbol[4] = { '=', '>', '|', '&' };
//
//int parselevel(int level) {
//    if (level == 4) {
//        char current = cleaned[readposition++];
//        if (current == '~') return createnode('~', parselevel(4), -1);
//        if (current == '(') {
//            int inside = parselevel(0);
//            readposition++;   // skip ')'
//            return inside;
//        }
//        return createnode(current, -1, -1);
//    }
//    int result = parselevel(level + 1);
//    while (readposition < cleanedlength && cleaned[readposition] == levelsymbol[level]) {
//        readposition++;
//        if (levelsymbol[level] == '>') return createnode('>', result, parselevel(level));   // -> groups to the right
//        result = createnode(levelsymbol[level], result, parselevel(level + 1));
//    }
//    return result;
//}
//
//// check and build; strict = Part (a) limits (at most 4 variables, 10 to 20 tokens)
//string parseinput(const string& text, int& root, string& variables, bool strict) {
//    string problem = cleaninput(text);
//    if (problem == "") problem = checkorder();
//    if (problem != "") return problem;
//    int tokencount = 0;   // brackets are not counted
//    for (int index = 0; index < cleanedlength; index++) {
//        char token = cleaned[index];
//        if (token != '(' && token != ')') tokencount++;
//        if (groupof(token) == 'v' && token != 'T' && token != 'F' && variables.find(token) == string::npos) variables += token;
//    }
//    if (strict) {
//        if (variables.size() > 4) return "more than 4 distinct variables.";
//        if (tokencount < 10) return "equation has " + countastext(tokencount) + " tokens (minimum is 10).";
//        if (tokencount > 20) return "equation has " + countastext(tokencount) + " tokens (maximum is 20).";
//    }
//    else if (variables.size() > 6) return "more than 6 distinct variables.";
//    readposition = 0;
//    root = parselevel(0);
//    return "";
//}
//
//// ---------------- Part (a): laws (change the node in place) ----------------
//const int lawcount = 13;
//string lawname[lawcount] = { "Biconditional Law", "Contrapositive Law", "Conditional Law", "Double Negation Law",
//                            "De Morgan's Law", "Identity Law", "Domination Law", "Negation Law", "Idempotent Law",
//                            "Absorption Law", "Distributive Law", "Commutative Law", "Associative Law" };
//
//// returns true if the law was applied to this node
//bool applylaw(int node, int law) {
//    char symbol = symbolof[node];
//    int left = leftof[node], right = rightof[node];
//    bool joins = joinsparts(symbol);
//    if (law == 0 && symbol == '=') {   // Biconditional: p <-> q == (p -> q) & (q -> p)
//        symbolof[node] = '&';
//        leftof[node] = createnode('>', left, right);
//        rightof[node] = createnode('>', copytree(right), copytree(left));
//        return true;
//    }
//    if (law == 1 && symbol == '>' && symbolof[left] == '~' && symbolof[right] == '~') {   // Contrapositive: ~a -> ~b == b -> a
//        leftof[node] = leftof[right];
//        rightof[node] = leftof[left];
//        return true;
//    }
//    if (law == 2 && symbol == '>') {   // Conditional: p -> q == ~p | q
//        symbolof[node] = '|';
//        leftof[node] = createnode('~', left, -1);
//        return true;
//    }
//    if (law == 3 && symbol == '~' && symbolof[left] == '~') {   // Double Negation: ~(~p) == p
//        replacewith(node, leftof[left]);
//        return true;
//    }
//    if (law == 4 && symbol == '~' && joinsparts(symbolof[left])) {   // De Morgan: ~(p & q) == ~p | ~q
//        symbolof[node] = oppositeof(symbolof[left]);
//        leftof[node] = createnode('~', leftof[left], -1);
//        rightof[node] = createnode('~', rightof[left], -1);
//        return true;
//    }
//    if (law == 5 && ((symbol == '&' && symbolof[right] == 'T') || (symbol == '|' && symbolof[right] == 'F'))) {   // Identity
//        replacewith(node, left);
//        return true;
//    }
//    if (law == 6 && ((symbol == '|' && symbolof[right] == 'T') || (symbol == '&' && symbolof[right] == 'F'))) {   // Domination
//        replacewith(node, right);
//        return true;
//    }
//    if (law == 7) {   // Negation: p | ~p == T,  p & ~p == F  (also ~T == F, ~F == T)
//        char result = ' ';
//        if (joins && negates(right, left)) result = (symbol == '|') ? 'T' : 'F';
//        if (symbol == '~' && isconstantnode(left)) result = (symbolof[left] == 'T') ? 'F' : 'T';
//        if (result == ' ') return false;
//        symbolof[node] = result;
//        leftof[node] = rightof[node] = -1;
//        return true;
//    }
//    if (law == 8 && joins && equaltrees(left, right)) {   // Idempotent: p | p == p
//        replacewith(node, left);
//        return true;
//    }
//    if (law == 9 && joins && symbolof[right] == oppositeof(symbol)
//        && (equaltrees(leftof[right], left) || equaltrees(rightof[right], left))) {   // Absorption: p | (p & q) == p
//        replacewith(node, left);
//        return true;
//    }
//    if (law == 10 && joins && symbolof[right] == oppositeof(symbol)
//        && (opposites(left, leftof[right]) || opposites(left, rightof[right]))) {   // Distributive, used when it creates p | ~p
//        int first = leftof[right], second = rightof[right];
//        symbolof[node] = symbolof[right];
//        leftof[node] = createnode(symbol, left, first);
//        rightof[node] = createnode(symbol, copytree(left), second);
//        return true;
//    }
//    if (law == 11 && joins) {   // Commutative: p | q == q | p, only when it lets another law apply
//        bool constantfirst = isconstantnode(left) && !isconstantnode(right);
//        bool negationfirst = negates(left, right);
//        bool groupfirst = symbolof[left] == oppositeof(symbol) && symbolof[right] != oppositeof(symbol)
//            && (equaltrees(leftof[left], right) || equaltrees(rightof[left], right)
//                || opposites(leftof[left], right) || opposites(rightof[left], right));
//        if (!constantfirst && !negationfirst && !groupfirst) return false;
//        leftof[node] = right;
//        rightof[node] = left;
//        return true;
//    }
//    if (law == 12 && joins && symbolof[left] == symbol) {   // Associative: (p | q) | r == p | (q | r)
//        int first = leftof[left], second = rightof[left];
//        leftof[node] = first;
//        rightof[node] = createnode(symbol, second, right);
//        return true;
//    }
//    return false;
//}
//
//// phase 1: apply this law at the first node from the top where it fits
//bool applyfromtop(int node, int law) {
//    if (node == -1) return false;
//    if (applylaw(node, law)) return true;
//    return applyfromtop(leftof[node], law) || applyfromtop(rightof[node], law);
//}
//
//// phase 2: at the first node from the top, try laws 3 to 12 in order; returns the law used or -1
//int simplifyfromtop(int node) {
//    if (node == -1) return -1;
//    for (int law = 3; law < lawcount; law++)
//        if (applylaw(node, law)) return law;
//    int used = simplifyfromtop(leftof[node]);
//    if (used == -1) used = simplifyfromtop(rightof[node]);
//    return used;
//}
//
//void simplifyequation() {
//    string equation, variables = "";
//    int original;
//    nodesused = 0;
//    cout << "Enter equation: ";
//    getline(cin, equation);
//    string problem = parseinput(equation, original, variables, true);
//    if (problem != "") { cout << "Rejected: " << problem << "\n"; return; }
//
//    cout << "Original: " << equation << "\n";
//    int working = copytree(original);   // the original stays unchanged for the truth table
//    for (int step = 1; step <= 100 && nodesused < nodelimit - 2000; step++) {   // limit makes sure it always stops
//        int used = -1;
//        for (int law = 0; law < 3 && used == -1; law++)   // phase 1: remove -> and <-> first
//            if (applyfromtop(working, law)) used = law;
//        if (used == -1) used = simplifyfromtop(working);   // phase 2
//        if (used == -1) break;                              // no law applies any more
//        cout << "Step " << step << ": " << texttree(working) << "\t[" << lawname[used] << "]\n";
//    }
//    cout << "Final: " << texttree(working) << "\n";
//
//    bool equivalent = true;
//    int rows = rowcount(variables.size());
//    cout << "\nTruth table:\n";
//    for (int index = 0; index < (int)variables.size(); index++) cout << variables[index] << "\t";
//    cout << "Original\tFinal\n";
//    for (int row = 0; row < rows; row++) {
//        setrow(variables, row);
//        bool before = truthof(original), after = truthof(working);
//        if (before != after) equivalent = false;
//        for (int index = 0; index < (int)variables.size(); index++) cout << (lettervalue[(int)variables[index]] ? "T" : "F") << "\t";
//        cout << (before ? "T" : "F") << "\t\t" << (after ? "T" : "F") << "\n";
//    }
//    cout << "Truth-table check: " << (equivalent ? "EQUIVALENT" : "NOT EQUIVALENT") << "\n";
//}
//
//// ---------------- Part (b): rules of inference ----------------
//// an argument is written on one line: premises separated by commas, then / and the conclusion
//string rulename[9] = { "Modus Ponens", "Modus Tollens", "Hypothetical Syllogism", "Disjunctive Syllogism", "Addition",
//                      "Simplification", "Conjunction", "Resolution", "Constructive Dilemma" };
//string ruleargument[9] = { "p -> q, p / q", "p -> q, ~q / ~p", "p -> q, q -> r / p -> r", "p | q, ~p / q", "p / p | q",
//                          "p & q / p", "p, q / p & q", "p | q, ~p | r / q | r", "(p -> q) & (r -> s), p | r / q | s" };
//
//void testargument(const string& argument) {
//    int slash = argument.find('/');
//    if (slash == (int)string::npos || argument.find('/', slash + 1) != string::npos) {
//        cout << "Rejected: write exactly one / before the conclusion.\n";
//        return;
//    }
//    string premisetext = argument.substr(0, slash) + ",", conclusiontext = argument.substr(slash + 1), variables = "", piece = "";
//    int premiseroot[10], premisecount = 0, conclusionroot;
//    nodesused = 0;
//    for (int index = 0; index < (int)premisetext.size(); index++) {   // split the premises at commas
//        if (premisetext[index] != ',') { piece += premisetext[index]; continue; }
//        if (premisecount == 10) { cout << "Rejected: at most 10 premises.\n"; return; }
//        string problem = parseinput(piece, premiseroot[premisecount], variables, false);
//        if (problem != "") { cout << "Rejected premise \"" << piece << "\": " << problem << "\n"; return; }
//        premisecount++;
//        piece = "";
//    }
//    string problem = parseinput(conclusiontext, conclusionroot, variables, false);
//    if (problem != "") { cout << "Rejected conclusion: " << problem << "\n"; return; }
//
//    for (int index = 0; index < premisecount; index++) cout << "Premise " << index + 1 << ": " << texttree(premiseroot[index]) << "\n";
//    cout << "Conclusion: " << texttree(conclusionroot) << "\n";
//
//    string heading = "";
//    for (int index = 0; index < (int)variables.size(); index++) heading += string(1, variables[index]) + "\t";
//    for (int index = 0; index < premisecount; index++) heading += "P" + countastext(index + 1) + "\t";
//    heading += "C";
//
//    // look for a row where all premises are true but the conclusion is false
//    int rows = rowcount(variables.size());
//    for (int row = 0; row < rows; row++) {
//        setrow(variables, row);
//        bool allpremises = true;
//        for (int index = 0; index < premisecount; index++) allpremises = allpremises && truthof(premiseroot[index]);
//        if (allpremises && !truthof(conclusionroot)) {
//            cout << "False\nCounterexample row:\n" << heading << "\n";
//            for (int index = 0; index < (int)variables.size(); index++) cout << (lettervalue[(int)variables[index]] ? "T" : "F") << "\t";
//            for (int index = 0; index < premisecount; index++) cout << "T\t";
//            cout << "F\n";
//            return;
//        }
//    }
//
//    // no counterexample: the argument is valid, show the whole table
//    cout << "Valid\n" << heading << "\n";
//    for (int row = 0; row < rows; row++) {
//        setrow(variables, row);
//        bool allpremises = true;
//        for (int index = 0; index < (int)variables.size(); index++) cout << (lettervalue[(int)variables[index]] ? "T" : "F") << "\t";
//        for (int index = 0; index < premisecount; index++) {
//            bool value = truthof(premiseroot[index]);
//            allpremises = allpremises && value;
//            cout << (value ? "T" : "F") << "\t";
//        }
//        cout << (truthof(conclusionroot) ? "T" : "F") << (allpremises ? "\t<-- critical row" : "") << "\n";
//    }
//}
//
//void testinference() {
//    for (int rule = 0; rule < 9; rule++) cout << rule + 1 << ". " << rulename[rule] << ":  " << ruleargument[rule] << "\n";
//    cout << "0. Type your own argument\nChoice: ";
//    string choice;
//    getline(cin, choice);
//    if (choice.size() == 1 && choice[0] >= '1' && choice[0] <= '9') {
//        int rule = choice[0] - '1';
//        cout << "\n" << rulename[rule] << "\n";
//        testargument(ruleargument[rule]);
//    }
//    else if (choice == "0") {
//        string argument;
//        cout << "Argument (premises separated by commas, then / and the conclusion), e.g.  p -> q, p / q\n> ";
//        getline(cin, argument);
//        testargument(argument);
//    }
//    else cout << "Invalid choice.\n";
//}
//
//int main() {
//    string choice;
//    while (true) {
//        cout << "\n1. Simplify an equation (Part a)\n2. Test rules of inference (Part b)\n3. Exit\nChoice: ";
//        if (!getline(cin, choice) || choice == "3") break;
//        if (choice == "1") simplifyequation();
//        else if (choice == "2") testinference();
//        else cout << "Invalid choice.\n";
//    }
//    return 0;
//}