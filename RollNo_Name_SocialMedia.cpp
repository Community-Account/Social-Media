#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct User {
    int id;
    string username;
    int followerCount;
    int followingCount;
};

User peeps[6] = {
    {0, "Aditya",  500, 200},
    {1, "Yash",  1200, 150},
    {2, "Kirtan",   300, 400},
    {3, "Shivangi",   800, 100},
    {4, "Riva",   950, 350},
    {5, "Pushkar", 600, 250}
};

// ================== '''''''''=======================
// MODULE 1  FOLLOW SYSTEM UNLIMITED FOLLOWERS LELOOOOO........
// ========================     ==================== ================

class FollowGraph {
public:
    vector<vector<int>> followAdj;

    FollowGraph() {
        followAdj.resize(6);
        followAdj[0] = {1, 2};
        followAdj[1] = {0, 3};
        followAdj[2] = {1, 5};
        followAdj[3] = {0};
        followAdj[4] = {1, 2, 3};
        followAdj[5] = {0, 4};
    }

    void follow(int giver, int receiver) {
        for (int x : followAdj[giver]) {
            if (x == receiver) {
                cout << peeps[giver].username << " already follows " << peeps[receiver].username << "\n";
                return;
            }
        }
        followAdj[giver].push_back(receiver);
        peeps[giver].followingCount++;
        peeps[receiver].followerCount++;
        cout << peeps[giver].username << " now follows " << peeps[receiver].username << "\n";
    }

    void unfollow(int giver, int receiver) {
        vector<int>& myList = followAdj[giver];
        for (int i = 0; i < (int)myList.size(); i++) {
            if (myList[i] == receiver) {
                myList.erase(myList.begin() + i);
                peeps[giver].followingCount--;
                peeps[receiver].followerCount--;
                cout << peeps[giver].username << " unfollowed " << peeps[receiver].username << "\n";
                return;
            }
        }
        cout << peeps[giver].username << " was not following " << peeps[receiver].username << "\n";
    }

    void getFollowing(int userId) {
        cout << peeps[userId].username << " is following: ";
        if (followAdj[userId].empty()) {
            cout << "nobody (loner vibes)\n";
            return;
        }
        for (int x : followAdj[userId]) cout << peeps[x].username << " ";
        cout << "\n";
    }

    void getFollowers(int userId) {
        cout << "Followers of " << peeps[userId].username << ": ";
        bool found = false;
        for (int i = 0; i < 6; i++) {
            for (int x : followAdj[i]) {
                if (x == userId) {
                    cout << peeps[i].username << " ";
                    found = true;
                }
            }
        }
        if (!found) cout << "nobody (sad hours)";
        cout << "\n";
    }

    void isFollowing(int a, int b) {
        for (int x : followAdj[a]) {
            if (x == b) {
                cout << peeps[a].username << " follows " << peeps[b].username << ": YES\n";
                return;
            }
        }
        cout << peeps[a].username << " follows " << peeps[b].username << ": NO\n";
    }

    void displayNetwork() {
        cout << "\n--- Full Follow Network ---\n";
        for (int i = 0; i < 6; i++) {
            cout << peeps[i].username << " -> ";
            if (followAdj[i].empty()) { cout << "(no one)\n"; continue; }
            for (int x : followAdj[i]) cout << peeps[x].username << " ";
            cout << "\n";
        }
    }
};

//================================================

class FriendGraph {
public:
    vector<vector<int>> friendAdj;

    FriendGraph() {
        friendAdj.resize(6);
        addFriendship(0, 1);
        addFriendship(0, 3);
        addFriendship(1, 2);
        addFriendship(1, 4);
        addFriendship(2, 5);
        addFriendship(3, 4);
    }

    void addFriendship(int a, int b) {
        for (int x : friendAdj[a]) if (x == b) return;
        friendAdj[a].push_back(b);
        friendAdj[b].push_back(a);
        cout << peeps[a].username << " and " << peeps[b].username << " are now besties!\n";
    }

    void removeFriendship(int a, int b) {
        auto& la = friendAdj[a];
        auto& lb = friendAdj[b];
        bool removed = false;
        for (int i = 0; i < (int)la.size(); i++) {
            if (la[i] == b) { la.erase(la.begin() + i); removed = true; break; }
        }
        for (int i = 0; i < (int)lb.size(); i++) {
            if (lb[i] == a) { lb.erase(lb.begin() + i); break; }
        }
        if (removed)
            cout << peeps[a].username << " and " << peeps[b].username << " ended their era.\n";
        else
            cout << "They weren't even friends bro.\n";
    }

    void getFriends(int userId) {
        cout << peeps[userId].username << "'s friends: ";
        if (friendAdj[userId].empty()) { cout << "none (solo era)\n"; return; }
        for (int x : friendAdj[userId]) cout << peeps[x].username << " ";
        cout << "\n";
    }

    void areFriends(int a, int b) {
        for (int x : friendAdj[a]) {
            if (x == b) {
                cout << peeps[a].username << " and " << peeps[b].username << " are friends: YES\n";
                return;
            }
        }
        cout << peeps[a].username << " and " << peeps[b].username << " are friends: NO\n";
    }

    void dfsHelper(int node, vector<bool>& visited) {
        visited[node] = true;
        cout << peeps[node].username << " ";
        for (int neighbor : friendAdj[node]) {
            if (!visited[neighbor]) dfsHelper(neighbor, visited);
        }
    }

    void dfsTraversal(int startUser) {
        vector<bool> visited(6, false);
        cout << "DFS from " << peeps[startUser].username << ": ";
        dfsHelper(startUser, visited);
        cout << "\n";
    }

    void mutualFriends(int a, int b) {
        cout << "Mutual friends of " << peeps[a].username << " & " << peeps[b].username << ": ";
        bool found = false;
        for (int x : friendAdj[a]) {
            for (int y : friendAdj[b]) {
                if (x == y) { cout << peeps[x].username << " "; found = true; }
            }
        }
        if (!found) cout << "none (awkward)";
        cout << "\n";
    }

    void friendSuggestions(int userId) {
        vector<bool> visited(6, false);
        visited[userId] = true;
        for (int directFriend : friendAdj[userId]) visited[directFriend] = true;

        cout << "Friend suggestions for " << peeps[userId].username << " (people you may know): ";
        bool found = false;
        for (int directFriend : friendAdj[userId]) {
            for (int suggestedGuy : friendAdj[directFriend]) {
                if (!visited[suggestedGuy]) {
                    cout << peeps[suggestedGuy].username << " ";
                    visited[suggestedGuy] = true;
                    found = true;
                }
            }
        }
        if (!found) cout << "no suggestions rn";
        cout << "\n";
    }
};
// ============================================================

struct TreeNode {
    string content;
    string author;
    int likes;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string c, string a, int l) {
        content = c;
        author = a;
        likes = l;
        left = nullptr;
        right = nullptr;
    }
};

class CommentTree {
public:
    TreeNode* root;

    CommentTree() {
        root = new TreeNode("Check out this view! #travel", "rahul", 50);
        root->left = new TreeNode("Amazing photo!", "priya", 10);
        root->right = new TreeNode("Where is this place?", "amit", 8);
        root->left->left = new TreeNode("Thanks Priya!", "rahul", 5);
        root->right->left = new TreeNode("This is Manali!", "rahul", 7);
        root->right->right = new TreeNode("I want to go there too!", "sita", 3);
    }

    void preOrder(TreeNode* node) {
        if (node == nullptr) return;
        cout << "[" << node->author << "]: " << node->content << " (" << node->likes << " likes)\n";
        preOrder(node->left);
        preOrder(node->right);
    }

    void inOrder(TreeNode* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << "[" << node->author << "]: " << node->content << " (" << node->likes << " likes)\n";
        inOrder(node->right);
    }

    void postOrder(TreeNode* node) {
        if (node == nullptr) return;
        postOrder(node->left);
        postOrder(node->right);
        cout << "[" << node->author << "]: " << node->content << " (" << node->likes << " likes)\n";
    }

    int countComments(TreeNode* node) {
        if (node == nullptr) return 0;
        return 1 + countComments(node->left) + countComments(node->right);
    }

    TreeNode* mostLikedNode;

    void findMostLiked(TreeNode* node) {
        if (node == nullptr) return;
        if (node != root && (mostLikedNode == nullptr || node->likes > mostLikedNode->likes)) {
            mostLikedNode = node;
        }
        findMostLiked(node->left);
        findMostLiked(node->right);
    }

    void displayMostLiked() {
        mostLikedNode = nullptr;
        findMostLiked(root);
        if (mostLikedNode)
            cout << "Most liked comment: [" << mostLikedNode->author << "]: " << mostLikedNode->content << " (" << mostLikedNode->likes << " likes)\n";
        else
            cout << "No comments yet!\n";
    }
};
// ============================================================

struct HistoryNode {
    string username;
    string visitTime;
    string action;
    HistoryNode* next;

    HistoryNode(string u, string t, string a) {
        username = u;
        visitTime = t;
        action = a;
        next = nullptr;
    }
};

class ProfileStack {
    HistoryNode* topOfStack;
    int stackSize;

public:
    ProfileStack() {
        topOfStack = nullptr;
        stackSize = 0;
        push("priya",  "3:00 PM", "Viewed Profile");
        push("amit",   "3:30 PM", "Viewed Profile");
        push("vikram", "3:45 PM", "Viewed Profile");
    }

    bool isEmpty() { return topOfStack == nullptr; }

    void push(string uname, string time, string act) {
        HistoryNode* freshNode = new HistoryNode(uname, time, act);
        freshNode->next = topOfStack;
        topOfStack = freshNode;
        stackSize++;
    }

    void visitProfile(string uname) {
        push(uname, "just now", "Viewed Profile");
        cout << "Visited " << uname << "'s profile. Added to history!\n";
    }

    void goBack() {
        if (isEmpty()) { cout << "History empty bro, you're at the start.\n"; return; }
        cout << "Going back from " << topOfStack->username << "'s profile...\n";
        HistoryNode* deadNode = topOfStack;
        topOfStack = topOfStack->next;
        delete deadNode;
        stackSize--;
        if (!isEmpty())
            cout << "Now viewing: " << topOfStack->username << "\n";
        else
            cout << "Back to homepage!\n";
    }

    void currentProfile() {
        if (isEmpty()) { cout << "Not viewing any profile rn.\n"; return; }
        cout << "Currently viewing: " << topOfStack->username << " (visited at " << topOfStack->visitTime << ")\n";
    }

    void viewHistory() {
        if (isEmpty()) { cout << "History is empty. Clean slate!\n"; return; }
        cout << "\n--- Profile Visit History (latest first) ---\n";
        HistoryNode* cur = topOfStack;
        int count = 1;
        while (cur != nullptr) {
            cout << count++ << ". " << cur->username << " | " << cur->visitTime << " | " << cur->action << "\n";
            cur = cur->next;
        }
    }

    void clearHistory() {
        while (!isEmpty()) {
            HistoryNode* deadNode = topOfStack;
            topOfStack = topOfStack->next;
            delete deadNode;
        }
        stackSize = 0;
        cout << "History cleared. Fresh start!\n";
    }

    int historyCount() { return stackSize; }
};

//part next vala 

struct NotifNode {
    int id;
    string message;
    string type;
    string fromUser;
    bool isRead;
    NotifNode* next;

    NotifNode(int i, string msg, string t, string fr) {
        id = i;
        message = msg;
        type = t;
        fromUser = fr;
        isRead = false;
        next = nullptr;
    }
};

class NotifQueue {
    NotifNode* frontPtr;
    NotifNode* rearPtr;
    int notifIdCounter;
    int totalUnread;

public:
    NotifQueue() {
        frontPtr = nullptr;
        rearPtr = nullptr;
        notifIdCounter = 1;
        totalUnread = 0;
        enqueue("priya liked your post",       "Like",    "priya");
        enqueue("amit commented: Nice!",        "Comment", "amit");
        enqueue("sita started following you",   "Follow",  "sita");
    }

    bool isEmpty() { return frontPtr == nullptr; }

    void enqueue(string msg, string type, string fromUser) {
        NotifNode* freshNotif = new NotifNode(notifIdCounter++, msg, type, fromUser);
        if (isEmpty()) {
            frontPtr = rearPtr = freshNotif;
        } else {
            rearPtr->next = freshNotif;
            rearPtr = freshNotif;
        }
        totalUnread++;
        cout << "Notification sent: " << msg << "\n";
    }

    void readNotif() {
        if (isEmpty()) { cout << "No notifications! You're all caught up.\n"; return; }
        NotifNode* readThis = frontPtr;
        cout << "Reading: [" << readThis->type << "] " << readThis->message << " (from " << readThis->fromUser << ")\n";
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) rearPtr = nullptr;
        delete readThis;
        totalUnread--;
    }

    void peekNotif() {
        if (isEmpty()) { cout << "No pending notifications!\n"; return; }
        cout << "Next notif: [" << frontPtr->type << "] " << frontPtr->message << " (from " << frontPtr->fromUser << ")\n";
    }

    void viewAllNotif() {
        if (isEmpty()) { cout << "Notif box is empty!\n"; return; }
        cout << "\n--- All Pending Notifications ---\n";
        NotifNode* cur = frontPtr;
        int pos = 1;
        while (cur != nullptr) {
            string readStatus = cur->isRead ? "read" : "UNREAD";
            cout << pos++ << ". [N00" << cur->id << "] [" << cur->type << "] " << cur->message << " | from: " << cur->fromUser << " | " << readStatus << "\n";
            cur = cur->next;
        }
    }

    void unreadCount() {
        cout << "Unread notifications: " << totalUnread << "\n";
    }

    void clearNotif() {
        while (!isEmpty()) {
            NotifNode* deadNotif = frontPtr;
            frontPtr = frontPtr->next;
            delete deadNotif;
        }
        rearPtr = nullptr;
        totalUnread = 0;
        cout << "All notifications cleared. Inbox zero achieved!\n";
    }
};

//helper

int getUserIndex() {
    cout << "Users: 0=rahul, 1=priya, 2=amit, 3=sita, 4=neha, 5=vikram\n";
    cout << "Enter user number (0-5): ";
    int n;
    cin >> n;
    if (n < 0 || n > 5) { cout << "Invalid user!\n"; return -1; }
    return n;
}

//menu sys

int main() {
    FollowGraph myFollowGraph;
    FriendGraph myFriendGraph;
    CommentTree myCommentTree;
    ProfileStack myProfileStack;
    NotifQueue myNotifQueue;

    int choice;
//ab hoga asli khel suruuuuuuuuuuuuuuuu=====================================

    do {
        cout << "\n=================================\n";
        cout << "   SOCIAL MEDIA FRIEND SYSTEM    \n";
        cout << "===========hehe LOL !======================\n";
        cout << "--- FOLLOW SYSTEM (Directed) ---\n";
        cout << "1.  Follow a User\n";
        cout << "2.  Unfollow a User\n";
        cout << "3.  View Followers / Following\n";
        cout << "--- FRIENDSHIP (Undirected+DFS) ---\n";
        cout << "4.  Add Friend\n";
        cout << "5.  Remove Friend\n";
        cout << "6.  View Friends\n";
        cout << "7.  DFS Traversal from User\n";
        cout << "8.  Mutual Friends\n";
        cout << "9.  Friend Suggestions (DFS)\n";
        cout << "--- COMMENT THREAD (Tree) ---\n";
        cout << "10. Display Thread (Pre-Order)\n";
        cout << "11. Display Thread (In-Order)\n";
        cout << "12. Count Comments\n";
        cout << "--- PROFILE HISTORY (Stack) ---\n";
        cout << "13. Visit Profile\n";
        cout << "14. Go Back\n";
        cout << "15. View History\n";
        cout << "--- NOTIFICATIONS (Queue) ---\n";
        cout << "16. Read Notification\n";
        cout << "17. View All Notifications\n";
        cout << "18. Unread Count\n";
        cout << "=================================\n";
        cout << "0.  Bahar ka rasta\n";
        cout << "=================================\n";
        cout << "Your choice: ";
        cin >> choice;

        int userA, userB;

        if (choice == 1) {
            cout << "Who is GIVING the follow?\n"; userA = getUserIndex();
            cout << "Who are they following?\n";  userB = getUserIndex();
            if (userA != -1 && userB != -1 && userA != userB)
                myFollowGraph.follow(userA, userB);

        } else if (choice == 2) {
            cout << "Who is unfollowing?\n";     userA = getUserIndex();
            cout << "Who are they unfollowing?\n"; userB = getUserIndex();
            if (userA != -1 && userB != -1 && userA != userB)
                myFollowGraph.unfollow(userA, userB);

        } else if (choice == 3) {
            userA = getUserIndex();
            if (userA != -1) {
                myFollowGraph.getFollowers(userA);
                myFollowGraph.getFollowing(userA);
                myFollowGraph.displayNetwork();
            }

        } else if (choice == 4) {
            cout << "First user:\n";  userA = getUserIndex();
            cout << "Second user:\n"; userB = getUserIndex();
            if (userA != -1 && userB != -1 && userA != userB)
                myFriendGraph.addFriendship(userA, userB);

        } else if (choice == 5) {
            cout << "First user:\n";  userA = getUserIndex();
            cout << "Second user:\n"; userB = getUserIndex();
            if (userA != -1 && userB != -1 && userA != userB)
                myFriendGraph.removeFriendship(userA, userB);

        } else if (choice == 6) {
            userA = getUserIndex();
            if (userA != -1) myFriendGraph.getFriends(userA);

        } else if (choice == 7) {
            userA = getUserIndex();
            if (userA != -1) myFriendGraph.dfsTraversal(userA);

        } else if (choice == 8) {
            cout << "First user:\n";  userA = getUserIndex();
            cout << "Second user:\n"; userB = getUserIndex();
            if (userA != -1 && userB != -1)
                myFriendGraph.mutualFriends(userA, userB);

        } else if (choice == 9) {
            userA = getUserIndex();
            if (userA != -1) myFriendGraph.friendSuggestions(userA);

        } else if (choice == 10) {
            cout << "\n--- Pre-Order Thread (Post first, then comments) ---\n";
            myCommentTree.preOrder(myCommentTree.root);

        } else if (choice == 11) {
            cout << "\n--- In-Order Thread ---\n";
            myCommentTree.inOrder(myCommentTree.root);

        } else if (choice == 12) {
            int total = myCommentTree.countComments(myCommentTree.root) - 1;
            cout << "Total comments + replies: " << total << "\n";
            myCommentTree.displayMostLiked();

        } else if (choice == 13) {
            cout << "Enter username to visit: ";
            string uname; cin >> uname;
            myProfileStack.visitProfile(uname);

        } else if (choice == 14) {
            myProfileStack.goBack();

        } else if (choice == 15) {
            myProfileStack.viewHistory();
            cout << "Total profiles visited: " << myProfileStack.historyCount() << "\n";

        } else if (choice == 16) {
            myNotifQueue.readNotif();

        } else if (choice == 17) {
            myNotifQueue.viewAllNotif();

        } else if (choice == 18) {
            myNotifQueue.unreadCount();

        } else if (choice == 0) {
            cout << "Logging out. Catch you on the flip side!\n";

        } else {
            cout << "Invalid option. Try again!\n";
        }

    } while (choice != 0);

    return 0;
}
