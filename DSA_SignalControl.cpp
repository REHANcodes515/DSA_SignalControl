#include <iostream>
#include <string>
using namespace std;

const int LANES = 4;
const int SIZE = 100;

// Array for lane information
string laneName[LANES] = {
    "North", "South", "East", "West"
};

int greenTime[LANES] = {30, 30, 30, 30};

// Queue using Linked List
struct QueueNode
{
    int vehicleID;
    QueueNode *next;
};

struct VehicleQueue
{
    QueueNode *front;
    QueueNode *rear;
    int count;

    VehicleQueue()
    {
        front = NULL;
        rear = NULL;
        count = 0;
    }
};

VehicleQueue lanes[LANES];

// Insert vehicle into lane queue
void enqueue(int lane, int id)
{
    QueueNode *newNode = new QueueNode;

    newNode->vehicleID = id;
    newNode->next = NULL;

    if(lanes[lane].rear == NULL)
    {
        lanes[lane].front = newNode;
        lanes[lane].rear = newNode;
    }
    else
    {
        lanes[lane].rear->next = newNode;
        lanes[lane].rear = newNode;
    }

    lanes[lane].count++;
}

// Remove vehicle from lane queue
int dequeue(int lane)
{
    if(lanes[lane].front == NULL)
        return -1;

    QueueNode *temp = lanes[lane].front;
    int id = temp->vehicleID;

    lanes[lane].front = lanes[lane].front->next;

    if(lanes[lane].front == NULL)
        lanes[lane].rear = NULL;

    delete temp;
    lanes[lane].count--;

    return id;
}

// Display all lane queues
void displayQueues()
{
    cout << "\n----- LANE QUEUES -----\n";

    for(int i = 0; i < LANES; i++)
    {
        cout << laneName[i] << " Lane: ";

        QueueNode *temp = lanes[i].front;

        while(temp != NULL)
        {
            cout << temp->vehicleID << " -> ";
            temp = temp->next;
        }

        cout << "NULL";
        cout << " | Waiting: " << lanes[i].count << endl;
    }
}

// Priority Queue using Linked List
struct PriorityNode
{
    int vehicleID;
    int lane;
    int priority;
    PriorityNode *next;
};

PriorityNode *priorityFront = NULL;

// Insert emergency vehicle according to priority
void addEmergency(int id, int lane, int priority)
{
    PriorityNode *newNode = new PriorityNode;

    newNode->vehicleID = id;
    newNode->lane = lane;
    newNode->priority = priority;
    newNode->next = NULL;

    if(priorityFront == NULL ||
       priority > priorityFront->priority)
    {
        newNode->next = priorityFront;
        priorityFront = newNode;
    }
    else
    {
        PriorityNode *temp = priorityFront;

        while(temp->next != NULL &&
              temp->next->priority >= priority)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }
}

// Remove highest priority emergency vehicle
PriorityNode* removeEmergency()
{
    if(priorityFront == NULL)
        return NULL;

    PriorityNode *temp = priorityFront;
    priorityFront = priorityFront->next;

    return temp;
}

// Display emergency vehicles
void displayEmergency()
{
    cout << "\n----- EMERGENCY QUEUE -----\n";

    PriorityNode *temp = priorityFront;

    if(temp == NULL)
    {
        cout << "No emergency vehicles.\n";
        return;
    }

    while(temp != NULL)
    {
        cout << "Vehicle: " << temp->vehicleID
             << " | Lane: " << laneName[temp->lane]
             << " | Priority: " << temp->priority << endl;

        temp = temp->next;
    }
}

// Stack for signal history
struct SignalRecord
{
    int lane;
    int vehicleID;
    bool emergency;
};

SignalRecord history[SIZE];
int top = -1;

void pushHistory(int lane, int id, bool emergency)
{
    if(top == SIZE - 1)
    {
        cout << "History stack is full.\n";
        return;
    }

    top++;

    history[top].lane = lane;
    history[top].vehicleID = id;
    history[top].emergency = emergency;
}

void displayHistory()
{
    cout << "\n----- SIGNAL HISTORY (LATEST FIRST) -----\n";

    if(top == -1)
    {
        cout << "No signal history available.\n";
        return;
    }

    for(int i = top; i >= 0; i--)
    {
        cout << "Vehicle: " << history[i].vehicleID
             << " | Lane: " << laneName[history[i].lane];

        if(history[i].emergency)
            cout << " | Emergency";
        else
            cout << " | Normal";

        cout << endl;
    }
}

// Linked List for signal activity log
struct LogNode
{
    int vehicleID;
    int lane;
    string type;
    LogNode *next;
};

LogNode *logHead = NULL;
LogNode *logTail = NULL;

void addLog(int id, int lane, string type)
{
    LogNode *newNode = new LogNode;

    newNode->vehicleID = id;
    newNode->lane = lane;
    newNode->type = type;
    newNode->next = NULL;

    if(logHead == NULL)
    {
        logHead = newNode;
        logTail = newNode;
    }
    else
    {
        logTail->next = newNode;
        logTail = newNode;
    }
}

void displayLog()
{
    cout << "\n----- SIGNAL ACTIVITY LOG -----\n";

    LogNode *temp = logHead;

    if(temp == NULL)
    {
        cout << "No activity recorded.\n";
        return;
    }

    while(temp != NULL)
    {
        cout << "Vehicle: " << temp->vehicleID
             << " | Lane: " << laneName[temp->lane]
             << " | Type: " << temp->type << endl;

        temp = temp->next;
    }
}

// Binary Search Tree for vehicle IDs
struct TreeNode
{
    int vehicleID;
    TreeNode *left;
    TreeNode *right;
};

TreeNode *root = NULL;

TreeNode* insertBST(TreeNode *node, int id)
{
    if(node == NULL)
    {
        TreeNode *newNode = new TreeNode;

        newNode->vehicleID = id;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if(id < node->vehicleID)
        node->left = insertBST(node->left, id);

    else if(id > node->vehicleID)
        node->right = insertBST(node->right, id);

    return node;
}

bool searchBST(TreeNode *node, int id)
{
    if(node == NULL)
        return false;

    if(node->vehicleID == id)
        return true;

    if(id < node->vehicleID)
        return searchBST(node->left, id);

    return searchBST(node->right, id);
}

// Display registered vehicle IDs
void displayBST(TreeNode *node)
{
    if(node != NULL)
    {
        displayBST(node->left);
        cout << node->vehicleID << " ";
        displayBST(node->right);
    }
}

// Add normal vehicle
void addNormalVehicle()
{
    int id, lane;

    cout << "\nEnter Vehicle ID: ";
    cin >> id;

    cout << "Select Lane:\n";

    for(int i = 0; i < LANES; i++)
        cout << i + 1 << ". " << laneName[i] << endl;

    cout << "Enter lane number: ";
    cin >> lane;

    if(lane < 1 || lane > LANES)
    {
        cout << "Invalid lane!\n";
        return;
    }

    lane--;

    enqueue(lane, id);
    root = insertBST(root, id);

    addLog(id, lane, "Vehicle Added");

    cout << "Vehicle added successfully!\n";
}

// Add emergency vehicle
void addEmergencyVehicle()
{
    int id, lane, priority;

    cout << "\nEnter Emergency Vehicle ID: ";
    cin >> id;

    cout << "Select Lane (1-4): ";
    cin >> lane;

    if(lane < 1 || lane > LANES)
    {
        cout << "Invalid lane!\n";
        return;
    }

    cout << "Enter Priority (Higher number = Higher priority): ";
    cin >> priority;

    lane--;

    addEmergency(id, lane, priority);
    root = insertBST(root, id);

    addLog(id, lane, "Emergency Added");

    cout << "Emergency vehicle added successfully!\n";
}

// Run traffic signal
void runSignal()
{
    int selectedLane = -1;
    int vehicleID = -1;
    bool emergency = false;

    // Emergency vehicle gets first priority
    if(priorityFront != NULL)
    {
        PriorityNode *temp = removeEmergency();

        vehicleID = temp->vehicleID;
        selectedLane = temp->lane;
        emergency = true;

        delete temp;
    }
    else
    {
        // Find lane with longest queue
        int maxVehicles = 0;

        for(int i = 0; i < LANES; i++)
        {
            if(lanes[i].count > maxVehicles)
            {
                maxVehicles = lanes[i].count;
                selectedLane = i;
            }
        }

        if(selectedLane == -1)
        {
            cout << "\nNo vehicles waiting. All signals are RED.\n";
            return;
        }

        vehicleID = dequeue(selectedLane);
    }

    cout << "\n----- SIGNAL CONTROL -----\n";

    for(int i = 0; i < LANES; i++)
    {
        if(i == selectedLane)
            cout << laneName[i] << " Lane: GREEN\n";
        else
            cout << laneName[i] << " Lane: RED\n";
    }

    if(emergency)
        greenTime[selectedLane] = 60;
    else
        greenTime[selectedLane] = 30;

    cout << "\nVehicle ID: " << vehicleID << endl;
    cout << "Selected Lane: " << laneName[selectedLane] << endl;
    cout << "Green Time: " << greenTime[selectedLane]
         << " seconds" << endl;

    if(emergency)
        cout << "Emergency vehicle given priority!\n";
    else
        cout << "Longest waiting queue selected.\n";

    pushHistory(selectedLane, vehicleID, emergency);

    if(emergency)
        addLog(vehicleID, selectedLane, "Emergency Passed");
    else
        addLog(vehicleID, selectedLane, "Normal Signal Passed");
}

// Search vehicle registration
void searchVehicle()
{
    int id;

    cout << "\nEnter Vehicle ID to search: ";
    cin >> id;

    if(searchBST(root, id))
        cout << "Vehicle ID found in records.\n";
    else
        cout << "Vehicle ID not found.\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n================================\n";
        cout << "       TRAFFIC CONTROL SYSTEM\n";
        cout << "          SIGNAL CONTROL\n";
        cout << "================================\n";

        cout << "1. Add Normal Vehicle\n";
        cout << "2. Add Emergency Vehicle\n";
        cout << "3. Run Signal Cycle\n";
        cout << "4. Display Lane Queues\n";
        cout << "5. Display Emergency Queue\n";
        cout << "6. Display Signal History\n";
        cout << "7. Display Activity Log\n";
        cout << "8. Search Vehicle ID\n";
        cout << "9. Display All Vehicle IDs\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addNormalVehicle();
                break;

            case 2:
                addEmergencyVehicle();
                break;

            case 3:
                runSignal();
                break;

            case 4:
                displayQueues();
                break;

            case 5:
                displayEmergency();
                break;

            case 6:
                displayHistory();
                break;

            case 7:
                displayLog();
                break;

            case 8:
                searchVehicle();
                break;

            case 9:
                cout << "\nRegistered Vehicle IDs: ";
                displayBST(root);
                cout << endl;
                break;

            case 0:
                cout << "Traffic Signal System Closed.\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 0);

    return 0;
}