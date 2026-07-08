#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <map>
#include <set>
#include <cmath>
#include <algorithm>
#include <climits>
#include <sstream>
#include <list>
#include <ctime>
using namespace std;

// ===============================
// User Profile Structure (Linked List Node)
// ===============================
struct UserProfile
{
    string name, gender, preferences, bio;
    int age;
    UserProfile *next; // Linked List
    UserProfile(string n, int a, string g, string p, string b)
        : name(n), age(a), gender(g), preferences(p), bio(b), next(nullptr) {}
};

// Trie Node for Prefix Search
struct TrieNode
{
    unordered_map<char, TrieNode *> children;
    bool isEndOfWord;
    TrieNode() : isEndOfWord(false) {}
};

// Chat Message Structure (Queue)
struct ChatMessage
{
    string sender, recipient, message;
    ChatMessage(string s, string r, string m) : sender(s), recipient(r), message(m) {}
};

// PriorityMatch Structure (Heap)
struct Match
{
    string name;
    int score; // Compatibility score
    Match(string n, int s) : name(n), score(s) {}
    bool operator<(const Match &other) const
    {
        return score < other.score; // Max-Heap
    }
};

// Graph for User Connections
class Graph
{
    map<string, list<string>> adjList; // Adjacency List for connections

public:
    void addConnection(const string &u, const string &v)
    {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    void bfs(const string &start)
    {
        set<string> visited;
        queue<string> q;
        q.push(start);
        visited.insert(start);
        cout << "Connections for " << start << ": ";
        while (!q.empty())
        {
            string user = q.front();
            q.pop();
            cout << user << " ";
            for (const string &neighbor : adjList[user])
            {
                if (visited.find(neighbor) == visited.end())
                {
                    q.push(neighbor);
                    visited.insert(neighbor);
                }
            }
        }
        cout << endl;
    }
};

// ===============================
// Platform Class to Manage All Data
// ===============================
class DatingPlatform
{
public:
    UserProfile *head;                // Linked List Head
    TrieNode *trieRoot;               // Trie Root for Prefix Search
    stack<UserProfile *> undoStack;   // Stack for Undo
    priority_queue<Match> matchHeap;  // Max-Heap for Match Priority
    queue<ChatMessage> chatQueue;     // Queue for Chat Messages
    Graph userGraph;                  // Graph for Connections

public:
    DatingPlatform() : head(nullptr), trieRoot(new TrieNode()) {}
    
    // ========== Linked List: Add Profile ==========
    void addProfile(string name, int age, string gender, string preferences, string bio)
    {
        UserProfile *newProfile = new UserProfile(name, age, gender, preferences, bio);
        newProfile->next = head;
        head = newProfile;
        insertToTrie(name);

        // Save profile to a text file
        ofstream outFile("profiles.txt", ios::app); // Append mode
        if (outFile)
        {
            outFile << name << "," << age << "," << gender << "," << preferences << "," << bio << "\n";
            outFile.close();
            cout << "Profile added and saved to file successfully!\n";
        }
        else
        {
            cout << "Error: Could not save profile to file.\n";
        }
    }
    // KMP Prefix Function
vector<int> computeLPS(const string &pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);
    int len = 0; // length of the previous longest prefix suffix

    for (int i = 1; i < m; ) {
        if (pattern[i] == pattern[len]) {
            lps[i++] = ++len;
        } else {
            if (len != 0) {
                len = lps[len - 1]; // backtrack
            } else {
                lps[i++] = 0;
            }
        }
    }
    return lps;
}

// KMP Search Function
bool kmpSearch(const string &text, const string &pattern) {
    int n = text.size(), m = pattern.size();
    if (m == 0) return true; // empty pattern always matches

    vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++, j++;
        }
        if (j == m) {
            return true; // match found
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    return false; // no match
}
    int calculateMatchScore(const string &user1, const string &user2)
{
    // Get the bios for both users
    UserProfile *u1 = head, *u2 = head;
    while (u1 && u1->name != user1) u1 = u1->next;
    while (u2 && u2->name != user2) u2 = u2->next;

    if (!u1 || !u2)
        return 0; // If one of them is missing, return 0 match

    // Use LCS of bios as compatibility score
    return lcsLength(u1->bio, u2->bio);
}

    int lcsLength(const string &a, const string &b) {
        int n = a.size(), m = b.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                if (a[i - 1] == b[j - 1])
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                else
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        return dp[n][m];
    }

    void insertToTrie(const string &name)
    {
        TrieNode *node = trieRoot;
        for (char c : name)
        {
            if (!node->children[c])
                node->children[c] = new TrieNode();
            node = node->children[c];
        }
        node->isEndOfWord = true;
    }
    void searchInBiosUsingKMP() {
        string keyword;
        cout << "Enter keyword to search in bios: ";
        cin.ignore();
        getline(cin, keyword);
    
        bool found = false;
        UserProfile *current = head;
    
        while (current) {
            if (kmpSearch(current->bio, keyword)) {
                cout << "Match found in profile: " << current->name << "\n";
                found = true;
            }
            current = current->next;
        }
    
        if (!found) {
            cout << "No bios contain the keyword: " << keyword << "\n";
        }
    }
    
    void createProfile()
    {
        string name, gender, preferences, bio;
        int age;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter gender: ";
        cin >> gender;
        cin.ignore();
        cout << "Enter preferences: ";
        getline(cin, preferences);
        cout << "Enter bio: ";
        getline(cin, bio);
        addProfile(name, age, gender, preferences, bio);
    }
    void searchByPrefix()
    {
        string prefix;
        cout << "Enter prefix to search: ";
        cin >> prefix;
        TrieNode *node = trieRoot;
        for (char c : prefix)
        {
            if (!node->children[c])
            {
                cout << "No profiles found with prefix: " << prefix << endl;
                return;
            }
            node = node->children[c];
        }
        vector<string> results;
        collectWords(node, prefix, results);
        if (results.empty())
        {
            cout << "No profiles found with prefix: " << prefix << endl;
        }
        else
        {
            cout << "Profiles with prefix '" << prefix << "':\n";
            for (const string &name : results)
                cout << "- " << name << endl;
        }
    }
    void collectWords(TrieNode *node, string word, vector<string> &results)
    {
        if (node->isEndOfWord)
            results.push_back(word);
        for (auto &child : node->children)
            collectWords(child.second, word + child.first, results);
    }
    // ========== Additional Methods ==========
    unordered_map<string, UserProfile *> buildProfileMap(UserProfile *head)
    {
        unordered_map<string, UserProfile *> profileMap;
        UserProfile *current = head;
        while (current)
        {
            profileMap[current->name] = current;
            current = current->next;
        }
        return profileMap;
    }
    void sortProfiles()
    {
        vector<UserProfile *> profiles = getAllProfiles(head);
        char choice;
        cout << "Sort by (N)ame or (A)ge? ";
        cin >> choice;
        mergeSortProfiles(profiles, 0, profiles.size() - 1, (choice == 'A' || choice == 'a'));
        cout << (choice == 'A' || choice == 'a' ? "Profiles sorted by age:\n" : "Profiles sorted by name:\n");
        for (UserProfile *profile : profiles)
        {
            cout << profile->name << " (Age: " << profile->age << ")\n";
        }
    }
    vector<UserProfile *> getAllProfiles(UserProfile *head)
    {
        vector<UserProfile *> profiles;
        UserProfile *current = head;
        while (current)
        {
            profiles.push_back(current);
            current = current->next;
        }
        return profiles;
    }
    void mergeSortProfiles(vector<UserProfile *> &profiles, int left, int right, bool byAge)
    {
        if (left >= right)
            return;
        int mid = left + (right - left) / 2;
        mergeSortProfiles(profiles, left, mid, byAge);
        mergeSortProfiles(profiles, mid + 1, right, byAge);
        merge(profiles, left, mid, right, byAge);
    }
    void merge(vector<UserProfile *> &profiles, int left, int mid, int right, bool byAge)
    {
        vector<UserProfile *> temp;
        int i = left, j = mid + 1;
        while (i <= mid && j <= right)
        {
            if (byAge ? (profiles[i]->age <= profiles[j]->age) : (profiles[i]->name <= profiles[j]->name))
            {
                temp.push_back(profiles[i++]);
            }
            else
            {
                temp.push_back(profiles[j++]);
            }
        }
        while (i <= mid)
            temp.push_back(profiles[i++]);
        while (j <= right)
            temp.push_back(profiles[j++]);
        for (int k = left; k <= right; ++k)
        {
            profiles[k] = temp[k - left];
        }
    }
    void binarySearchProfile()
    {
        vector<UserProfile *> profiles = getAllProfiles(head);
        mergeSortProfiles(profiles, 0, profiles.size() - 1, false);
        string name;
        cout << "Enter name to search: ";
        cin >> name;
        int index = binarySearch(profiles, name, 0, profiles.size() - 1);
        if (index != -1)
        {
            cout << "Profile found: " << profiles[index]->name << ", Age: " << profiles[index]->age << endl;
        }
        else
        {
            cout << "Profile not found.\n";
        }
    }
    int binarySearch(const vector<UserProfile *> &profiles, const string &name, int left, int right)
    {
        if (left > right)
            return -1;
        int mid = left + (right - left) / 2;
        if (profiles[mid]->name == name)
            return mid;
        if (profiles[mid]->name > name)
            return binarySearch(profiles, name, left, mid - 1);
        return binarySearch(profiles, name, mid + 1, right);
    }
    void lookupByName(){
        string name;
        cout << "Enter the name to search: ";
        cin.ignore(); // Handle leftover newline
        getline(cin, name);
        // Build hash map dynamically
        unordered_map<string, UserProfile *> profileMap = buildProfileMap(head);
        if (profileMap.find(name) != profileMap.end())
        {
            UserProfile *profile = profileMap.at(name);
            cout << "Profile found:\n";
            cout << "Name: " << profile->name << "\n"
                 << "Age: " << profile->age << "\n"
                 << "Gender: " << profile->gender << "\n"
                 << "Preferences: " << profile->preferences << "\n"
                 << "Bio: " << profile->bio << "\n";
        }
        else
        {
            cout << "Profile not found in hash table.\n";
        }
    }
    void prioritizeMatches()
    {
        string name;
        cout << "Enter your name to find matches: ";
        cin.ignore(); // Handle leftover newline
        getline(cin, name);
        matchHeap = priority_queue<Match>(); // Clear previous matches
        UserProfile *current = head;
        bool userExists = false;
        while (current)
        {
            if (current->name == name)
            {
                userExists = true;
            }
            else
            {
                int score = calculateMatchScore(name, current->name); // Placeholder logic
                matchHeap.push(Match(current->name, score));
            }
            current = current->next;
        }
        if (!userExists)
        {
            cout << "No profile found with the name " << name << ".\n";
            return;
        }
        cout << "Top matches for " << name << ":\n";
        for (int i = 0; i < 3 && !matchHeap.empty(); ++i)
        {
            cout << "- " << matchHeap.top().name << " (Score: " << matchHeap.top().score << ")\n";
            matchHeap.pop();
        }
    }
    void addConnection()
    {
        string user1, user2;
        cout << "Enter the name of the first user: ";
        cin.ignore(); // Handle leftover newline
        getline(cin, user1);
        cout << "Enter the name of the second user: ";
        getline(cin, user2);
        userGraph.addConnection(user1, user2);
        cout << "Connection added between " << user1 << " and " << user2 << ".\n";
    }
    void viewConnections()
    {
        string user;
        cout << "Enter the name of the user to view connections: ";
        cin.ignore(); // Handle leftover newline
        getline(cin, user);
        userGraph.bfs(user);
    }

    void sendMessage()
    {
        string sender, recipient, message;
        cout << "Enter the sender's name: ";
        cin.ignore(); // Handle leftover newline
        getline(cin, sender);
        cout << "Enter the recipient's name: ";
        getline(cin, recipient);
        cout << "Enter the message: ";
        getline(cin, message);
        chatQueue.push(ChatMessage(sender, recipient, message));
        cout << "Message sent from " << sender << " to " << recipient << ".\n";
    }
    void deleteProfile()
{
    string name;
    cout << "Enter the name of the profile to delete: ";
    cin.ignore();  // Handle leftover newline
    getline(cin, name);

    UserProfile *current = head;
    UserProfile *previous = nullptr;

    // Search for the profile
    while (current && current->name != name)
    {
        previous = current;
        current = current->next;
    }

    if (!current)  // Profile not found
    {
        cout << "Profile with the name " << name << " not found.\n";
        return;
    }

    // If the profile is the head of the list
    if (previous == nullptr)
    {
        head = current->next;  // Move head to the next node
    }
    else
    {
        previous->next = current->next;  // Skip the current node
    }

    // Deallocate memory for the deleted profile
    delete current;
    cout << "Profile with the name " << name << " has been deleted.\n";
}
    void viewAllProfiles()
    {
        if (!head)
        {
            cout << "No profiles available.\n";
            return;
        }
        cout << "\n==== List of All Profiles ====\n";
        UserProfile *current = head;
        while (current)
        {
            cout << "Name: " << current->name
                 << ", Age: " << current->age
                 << ", Gender: " << current->gender
                 << ", Preferences: " << current->preferences
                 << ", Bio: " << current->bio
                 << "\n";
            current = current->next;
        }
        cout << "================================\n";
    }
    void viewMessages()
    {
        if (chatQueue.empty())
        {
            cout << "No messages to display.\n";
            return;
        }
        cout << "Chat Messages:\n";
        while (!chatQueue.empty())
        {
            ChatMessage msg = chatQueue.front();
            chatQueue.pop();
            cout << msg.sender << " -> " << msg.recipient << ": " << msg.message << endl;
        }
    }

    void displayMenu()
    {

        cout << "======================================================================================================================\n";
        cout << "||                            W E L C O M E     T O     TRIE TOGETHER    D A T I N G     P L A T F O R M            ||\n";
        cout << "======================================================================================================================\n\n";
        cout << "|| ************************************************  |MAIN MENU|  **********************************************    ||\n\n";
        cout << "======================================================================================================================\n";
        cout << "||                                               Please select an option                                            ||\n";
        cout << "======================================================================================================================\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 1) Create a Profile                   ||                 8) Add Connection                       ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 2) Search Profile by Prefix           ||                 9) View Connections                     ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 3) Delete a Profile                   ||                 10) Send a Message                      ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 4) Sort Profiles                      ||                 11) View Messages                       ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 5) Binary Search for a Profile        ||                 12) View All Profiles                   ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 6) Lookup by Name                     ||                 13) Exit                                ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "||                 7) Prioritize Matches                 ||                                                         ||\n";
        cout << "||                                                       ||                                                         ||\n";
        cout << "======================================================================================================================\n";
        // Clear the screen on Windows
    }

    void run()
    {
        int choice;
        do
        {
            displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                createProfile();
                break;
            case 2:
                searchByPrefix();
                break;
            case 3:
            deleteProfile(); 
                break;
            case 4:
                sortProfiles();
                break;
            case 5:
                binarySearchProfile();
                break;
            case 6:
                lookupByName();
                break;
            case 7:
                prioritizeMatches();
                break;
            case 8:
                addConnection();
                break;
            case 9:
                viewConnections();
                break;
            case 10:
                sendMessage();
                break;
            case 11:
                viewMessages();
                break;
            case 12:
                viewAllProfiles();
                break;
            case 13:
            cout << "Exiting platform. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 13);
    }
};

// ===============================
// Main Function
// ===============================
int main()
{
    srand(time(0)); // Seed for randomness
    DatingPlatform platform;
    platform.run();
    return 0;
}

