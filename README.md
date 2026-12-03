# GateCheck - Interval Search Tree and Min-Heap Priority Queue Flight Assignment Simulator

## Table of Contents
- [Introduction](#introduction)
  - [Why I Built This](#why-i-built-this)
  - [Interval Search Tree](#interval-search-tree)
- [Features](#features)
  - [Application Features](#application-features)
  - [Server Features](#server-features)
  - [Interval Search Tree Operations](#interval-search-tree-operations)
  - [Min-Heap Priority Queue Operations](#min-heap-priority-queue-operations)
- [Implementation](#implementation)
  - [Interval Search Tree Implementation](#interval-search-tree-implementation)
  - [Min-Heap Priority Queue Implementation](#min-heap-priority-queue-implementation)
- [File Structure](#file-structure)
- [Installation / Setup](#installation--setup)
  - [Prerequisites](#prerequisites)
  - [1. Clone the Repo](#1-clone-the-repo)
  - [2. Build the Backend](#2-build-the-backend)
  - [3. Run the Backend](#3-run-the-backend)
  - [4. Run the Frontend](#4-run-the-frontend)
- [Usage](#usage)
- [Application Demo](#application-demo)
- [Complexity](#complexity)
- [Testing](#testing)
- [Future Improvements](#future-improvements)
- [Tech Stack](#tech-stack)
- [References](#references)

## Introduction
GateCheck is a flight-to-gate assignment simulator with a C++ backend, built around an interval tree and a min-heap priority queue, and a React + TypeScript frontend. When the server starts (`./run_server`), it creates an empty interval tree for every gate and loads the day's flights into the priority queue, ordered by arrival time. Flights then pop off the queue one at a time when the frontend requests `POST /api/next`. For each flight, the backend checks the gates' interval trees for a conflict and assigns it to the first open gate, so no two flights ever overlap at the same gate. The frontend displays each gate's schedule as flights are assigned.

### Why I Built This
Whenever I land at O'hare airport here in my hometown of chicago, even if we land early, we end up sitting on the tarmac for at minimum, 30 minutes. There has to be a better way. I decided to make a project that would automatically assign flights to gates as they come in and out of the airport. This is GateCheck. 

### Interval Search Tree
The data structure that I chose for this project was an interval search tree. The interval search tree is a variant of a binary search tree. Each node in an interval search tree stores a half open interval [low, high) ordered by its low endpoint, plus one extra field: max. Max is the largest "high" endpoint anywhere in that node's subtree. This one field is what makes the interval tree interesting. When searching for overlaps, if a subtree's max is at or before the query's start, nothing in it can overlap so the whole subtree is skipped. This lets a balanced tree insert and delete in O(Log N). It also allows finding all k intervals overlapping in O(Log N + k). The tree that I built during this project is not self balancing, so the worst case is O(n). This is something I look to improve on as the project becomes more robust. I chose this because assigning a flight to a gate seems like the perfect fit for this data structure. We can compare flight arrival and departure times quickly. This also theoretically would help me find a certain flight at a certain gate quickly should I have added that functionality. 

Essentially, flights have an interval of time in which they arrive and depart, and we check each gate to ensure that there is no conflict before assigning it to that particular gate. The MVP of this project will just take in new flights and will not include delays or cancelations. I look forward to building that out more once I get the MVP done. 
 
## Features

### Application Features
- Loads O'Hare's gate layout from ord.json on the backend
- Streams in arriving flights with no preassigned gate
- Orders arrivals with a custom priority queue
- Assigns each flight to the first open gate (one interval tree for each gate)
- Renders the airport and gates in React frontend and updates as the flights arrive
- REST API server connecting the C++ backend to the React frontend


### Server Features
- Runs on `http://localhost:8080`
- On startup, loads `flights.json` into the priority queue (ordered by arrival time) and creates an empty interval tree for each gate in `ord.json`

| Method | Endpoint | Description |
|--------|----------|-------------|
| POST | `/api/next` | Pops the next arriving flight and assigns it to the first open gate. Returns the flight and its `gate_id` (`""` if no gate was free), or `{"done": true}` when the queue is empty |
| GET | `/api/state` | Returns every gate with its assigned flights, sorted by arrival |
| GET | `/api/all_intervals` | Returns every scheduled flight across all gates as one list |
| POST | `/api/conflicts` | Takes a flight (`low`, `high`, `airport`, `flight`, `gate_id`) and returns the flights it would overlap at that gate |
| POST | `/api/intervals` | Manually inserts a flight into a specific gate |

### Interval Search Tree Operations
- **Insert:** adds a flight's time interval to the gate's tree
- **Find Conflicts** returns every scheduled interval that overlaps a given flights
- **Interval Overlap** checks whether two flights overlap at the same gate
- **All Intervals** returns every interval in the tree, sorted by start time
- **Report** prints the tree in order with each nodes (low, high and max)
- **Get_Root** returns the tree's root node

### Min-Heap Priority Queue Operations
- **Init:** creates an empty priority queue
- **Insert:** adds a flight to the priority queue based on flight arrival time
- **Peek** shows you the top flight in the queue
- **Remove** removes and returns the earliest arriving flight time

## Implementation

### Interval Search Tree Implementation

#### Public:
- Constructor

```cpp
Interval_Tree::Interval_Tree() {};
```

- Insert Interval 
  - This member function takes 5 arguments (low, high, aiport, flight, gate_id)
  - First the function checks if the root is equal to nullptr. If it is we can set the root to a new node containing the arguments we passed into the function. Then we can return early. 
  - If root doesn't equal nullptr, we can now iterate through the tree with the while loop. First we set the max to the greater of the current max or the intervals high value. This ensures that the max value is the latest end time of any interval in its subtree. This allows us to skip pieces of the tree when we ultimately search for conflicts. Now we check if the low value is less than the current nodes low value. If it is, we know that were traversing left exactly like in a binary search tree. We check if the left pointer points to nullptr. If it does we can set that pointer to the new node. If not we move the node that the left pointer points to. The same thing is done on the right side including if the low values are equal. Thus, just like with a Binary Search Tree, we insert the interval into the correct place in the tree. 

```cpp
void Interval_Tree::Insert_Interval(int a, int b, std::string airport, std::string flight, std::string gate_id)
{

  if (root == nullptr)
  {
    root = New_Node(a, b, airport, flight, gate_id);
    return;
  }
  Node *curr = root;

  while (curr != nullptr)
  {
    curr->max = std::max(curr->max, b);

    if (a < curr->i.low)
    {
      if (curr->left == nullptr)
      {
        curr->left = New_Node(a, b, airport, flight, gate_id);
        return;
      }
      else
      {
        curr = curr->left;
      }
    }
    else
    {
      if (curr->right == nullptr)
      {
        curr->right = New_Node(a, b, airport, flight, gate_id);
        return;
      }
      else
      {
        curr = curr->right;
      }
    }
  }
};
```

- Report
  - Just like with the binary search tree I chose to write up a report function that just allows the user to see the tree that we built. It uses in-order recursive traversal to cover each of the nodes in the tree and returns the left trees (low, high and max), the roots (low, high and max), then the right side of the trees(low, high and max). 

```cpp
std::string Interval_Tree::report(Node *root)
{
  if (root == nullptr)
  {
    return "";
  }

  std::string left = report(root->left);
  std::string here = "(" + std::to_string(root->i.low) + ", " + std::to_string(root->i.high) + ") max = " + std::to_string(root->max) + "\n";
  std::string right = report(root->right);

  return left + here + right;
}
```
- Interval Overlap
  - Calling interval overlap on the tree is our check if two flights overlap each other. Two intervals are given as arguments to this function. The first check is that theyre at the same airport and the same gate. If they fail either of those checks we can simply return. If they pass we have two nested if statements to check if either: 

  - (a.high <= b.high && a.high > b.low or b.high <= a.high and b.high > a.low)

  - (a.low >= b.low && a.low < b.high or b.low >= a.low && b.low < a.high)

  - Either of these being would return true and wed know that there was an overlap between these two flights.   

```cpp
bool Interval_Tree::Interval_Overlap(const Interval &a, const Interval &b)
{
  if (a.gate_id != b.gate_id || a.airport != b.airport)
  {
    return false;
  }

  if (a.gate_id == b.gate_id && a.airport == b.airport)
  {
    if (a.high <= b.high && a.high > b.low || b.high <= a.high && b.high > a.low)
    {
      return true;
    }
  }

  if (a.gate_id == b.gate_id && a.airport == b.airport)
  {
    if (a.low >= b.low && a.low < b.high || b.low >= a.low && b.low < a.high)
    {
      return true;
    }
  }
  return false;
}
```

- Find Conflicts
  - We also can find conflicts of a certain interval. This function takes in an interval(low, high, airport, flight, gate_id). It then creates a vector of intervals which will store all of the intervals that it conflicts with. Intervals are half open so a flight leaving at 10am does not conflict with a flight arriving at 10am. The search calls a helper function which walksthe tree recursively and skips subtrees that cannot contain an overlap. If a nodes max value is less than or equal to the queries start, nothing in that subtree reaches the query so it can be skipped. You can also skip if a nodes start time is greater than or equal to the queries end. Nothing in its right subtree could overlap. Results come back sorted by start time since the recursion is done in order. 
```cpp
std::vector<Interval> Interval_Tree::Find_Conflicts(int low, int high, std::string airport, std::string flight, std::string gate_id)
{
  std::vector<Interval> out;
  Find_Helper(root, Interval{low, high, airport, flight, gate_id}, out);
  return out;
}

void Interval_Tree::Find_Helper(Node *node, const Interval &q, std::vector<Interval> &out)
{
  if (node == nullptr)
  {
    return;
  }

  if (node->max <= q.low)
  {
    return;
  }

  Find_Helper(node->left, q, out);

  if (Interval_Overlap(node->i, q))
  {
    out.push_back(node->i);
  }

  if (node->i.low >= q.high)
  {
    return;
  }
  Find_Helper(node->right, q, out);
};
```

- All Intervals
  - This takes the root of a tree and an empty vector of intervals. It once again traverses recursively using the in order traversal and pushes those intervals onto the vector. The return here is every interval on the tree. 
```cpp
std::vector<Interval> Interval_Tree::All_Intervals()
{
  std::vector<Interval> out;
  All_Helper(root, out);
  return out;
}

void Interval_Tree::All_Helper(Node *node, std::vector<Interval> &out)
{
  if (node == nullptr)
  {
    return;
  }

  All_Helper(node->left, out);

  out.push_back(node->i);

  All_Helper(node->right, out);
}
```

- Get Root 
  - Like with the binary search tree implementation we need a way to find the root so we can traverse each of the interval trees. This simply returns that. 
```cpp
Node *Interval_Tree::Get_Root()
{
  return root;
}
```

#### Private: 
- **New Node** allocates a node for an interval and sets its max to its high
- **Destructor** Frees up every node in the tree
- **Update Maximum** Updates the maximum value to the largest high value in the subtree
- **Find Helper** recursive search used by Find Conflicts (shown above)
- **All Helper** recursive in-order traversal used by All Intervals (shown above)

### Min-Heap Priority Queue Implementation
- Initiate Prioirty Queue
```cpp

pq *init_priority_queue()
{
  pq *new_data = new pq();
  int capacity = INITIAL_PQ_MAX_CAP;
  new_data->capacity = capacity;
  new_data->arr = new pq_data[capacity];
  new_data->next_up = 0;
  new_data->size = 0;
  return new_data;
}
```

- Insert_pq
```cpp
void insert_pq(pq *&queue, Interval flight, float priority)
{
  queue->arr[queue->size].flight = flight;
  queue->arr[queue->size].priority = priority;
  queue->arr[queue->size].order = queue->next_up;
  queue->next_up++;

  percolate_up(queue->arr, queue->size);
  queue->size++;
}

void percolate_up(pq_data *arr, int i)
{
  while (i > 0)
  {
    int parent_index = (i - 1) / 2;

    if (arr[i].priority >= arr[parent_index].priority)
    {
      return;
    }
    else
    {
      pq_data temp = arr[i];
      arr[i] = arr[parent_index];
      arr[parent_index] = temp;
      i = parent_index;
    }
  }
}
```
- Peek 
```cpp
Interval peek_pq(pq *&queue)
{
  return queue->arr->flight;
}
```

- Remove
```cpp
Interval remove_pq(pq *&queue)
{
  if (queue->size < 1)
  {
    return Interval{};
  }
  Interval top_flight = peek_pq(queue);

  queue->arr[0] = queue->arr[queue->size - 1];

  queue->size--;

  percolate_down(queue->arr, queue->size, 0);

  return top_flight;
}

void percolate_down(pq_data *arr, int n, int i)
{
  while (i * 2 + 1 < n)
  {
    int left = i * 2 + 1;
    int right = i * 2 + 2;

    int child = left;

    if (right < n &&
        (arr[right].priority < arr[left].priority ||
         (arr[right].priority == arr[left].priority &&
          arr[right].order < arr[left].order)))
    {
      child = right;
    }

    if (arr[i].priority < arr[child].priority ||
        (arr[i].priority == arr[child].priority &&
         arr[i].order < arr[child].order))
    {
      break;
    }
    pq_data temp = arr[i];
    arr[i] = arr[child];
    arr[child] = temp;
    i = child;
  }
}
```

## File Structure

```
GateCheck/
├── backend/
│   ├── app/                 # Server and terminal simulator
│   │   ├── main.cpp
│   │   └── server.cpp
│   ├── build/               # Build output and executables
│   │   ├── Make
│   │   ├── run_app
│   │   ├── run_server
│   │   └── run_tests
│   ├── code/                # Data structures: interval tree & priority queue
│   │   ├── interval_tree.cpp
│   │   ├── interval_tree.h
│   │   ├── priority_queue.cpp
│   │   └── priority_queue.h
│   ├── data/                # JSON data for flights and ohare gates 
│   │   ├── flights.json
│   │   └── ord.json
│   ├── tests/               # Tests
│   │   └── test_app.cpp
│   └── third_party/         # Server & json libraries 
│       ├── httplib.h
│       └── json.hpp
└── gatecheck-frontend/      # React typescript frontend
    └── src/
        ├── assets/
        ├── screens/         # Pages
        │   ├── AirportSim/
        │   ├── Footer/
        │   ├── Header/
        │   ├── HomePage/
        │   └── Structures/
        ├── types/           # Types 
        │   └── types.ts
        ├── app.tsx
        ├── app.css
        ├── index.css
        └── main.tsx
```


## Installation / Setup

### Prerequisites
- A C++ compiler with C++17 support
- Node.js 18+ and pnpm
- make, cmake

### 1. Clone the Repo 
```bash
git clone https://github.com/zackvalavanis/GateCheck.git
cd GateCheck
```

### 2. Build The Backend
```bash
cd backend 
cd build
cmake ..
make
```

If the build file does not show up on git clone: 
```
cd backend
mkdir -p build && cd build 
cmake .. 
make
```

### 3. Run the Backend
From `backend/build`:
- `./run_server`: starts the API server the frontend talks to
- `./run_app`: runs the simulator in the terminal
- `./run_tests`: runs the test suite


### 4. Run the Frontend
In a second terminal, from the repo root: 
```bash
cd gatecheck-frontend
pnpm install
pnpm dev
```
Then open http://localhost:5173

> Start the backend first, then the frontend since the frontend auto loads backend data on start. 

## Usage

### Backend Usage
This will run everything in the main.cpp file
```bash
cd backend/build
./run_app 
```

In the main.cpp file here is a list of things that you can do: 

**1. Create One Interval Tree Per Gate**
- Creates a map that stores one interval tree per gate, looked up by gate ID. It starts empty.

```cpp
std::map<std::string, Interval_Tree> gates;
```
**2. Insert Flights.** 
- Insert Intervals onto that tree. Notice UA3 (3–5), UA5 (3–4) and UA6 (3–6) are all  as well as UA1 (1–2) and UA7 (1–3) are overlapping. We will come back to this when we find conflicts. 

```cpp
gates["B12"].Insert_Interval(1, 2, "ORD", "UA1", "B12");
gates["B12"].Insert_Interval(2, 3, "ORD", "UA2", "B12");
gates["B12"].Insert_Interval(3, 5, "ORD", "UA3", "B12");
gates["B12"].Insert_Interval(12, 14, "ORD", "UA4", "B12");
gates["B12"].Insert_Interval(3, 4, "ORD", "UA5", "B12");
gates["B12"].Insert_Interval(3, 6, "ORD", "UA6", "B12");
gates["B12"].Insert_Interval(1, 3, "ORD", "UA7", "B12");
gates["C4"].Insert_Interval(4, 5, "ORD", "UA99", "C4");
```
**3. Report the tree** 
- Report all of our flights (low, high) and max
```cpp
  std::cout << gates["B12"].report(gates["B12"].Get_Root()) << std::endl;
```
Output: 
```text
Reporting....
(1, 2) max = 14
(1, 3) max = 3
(2, 3) max = 14
(3, 5) max = 14
(3, 4) max = 6
(3, 6) max = 6
(12, 14) max = 14
```

**4. Check whether two intervals overlap** 
- Check if two intervals overlap each other. 
```cpp
  std::cout << (gates["B12"].Interval_Overlap({1, 2}, {2, 3}) ? "True" : "False") << std::endl;
  std::cout << (gates["B12"].Interval_Overlap({1, 5}, {2, 3}) ? "True" : "False") << std::endl;
```
Output: 
```text
false
true
```

**5. Find Conflicts** 
- Find conflicts shows you all conflicts with a certain interval. 

```cpp
  std::cout << "Conflicts with (4, 5):\n";
  for (const Interval &iv : gates["B12"].Find_Conflicts(4, 5, "ORD", "", "B12"))
    std::cout << "(" << iv.low << ", " << iv.high << ", " << iv.airport << ", " << iv.flight << ", " << iv.gate_id << ")\n";
```
```text
Conflicts with (4, 5):
(3, 5, ORD, UA3, B12)
(3, 6, ORD, UA6, B12)
```

**6. List every flight** 
- This will show us every Interval in our tree.
```cpp
std::cout << "All intervals:\n";
  for (const Interval &iv : gates["B12"].All_Intervals())
    std::cout << "(" << iv.low << ", " << iv.high << ", " << iv.airport << ", " << iv.flight << ", " << iv.gate_id << ")\n";
```
```text
All intervals:
(1, 2, ORD, UA1, B12)
(1, 3, ORD, UA7, B12)
(2, 3, ORD, UA2, B12)
(3, 5, ORD, UA3, B12)
(3, 4, ORD, UA5, B12)
(3, 6, ORD, UA6, B12)
(12, 14, ORD, UA4, B12)
```

**7. All Intervals**
- Similarly this shows us a different gates flights
```cpp
  std::cout << "C4 intervals:\n";
  for (const Interval &iv : gates["C4"].All_Intervals())
    std::cout << "(" << iv.low << ", " << iv.high << ", " << iv.airport << ", " << iv.flight << ", " << iv.gate_id << ")\n";
```
```text
C4 intervals:
(4, 5, ORD, UA99, C4)
```


### Frontend Usage

This runs the backend 
```bash
cd backend/build
./run_server
```
In a separate terminal run this to start the frontend. 
```bash
cd gatecheck-frontend
pnpm dev
```


Once this is up you will be able to navigate the frontend which will be covered more in depth in the application demo. 

## Application Demo 
### Home Page
On load of the frontend without the server in the backend, here is what the user will see on the main page. 

<img width="1779" height="1004" alt="Screenshot 2026-12-02 at 6 50 20 PM" src="https://github.com/user-attachments/assets/3b3ce510-8dce-4771-b691-bc145b9f585b" />

Immediately after the server starts running, each flight is popped off of the priority queue and assigned a gate based on availability. This calls the backend one by one until the queue is empty. 

<img width="1794" height="1011" alt="Screenshot 2026-12-02 at 6 53 59 PM" src="https://github.com/user-attachments/assets/7d5dffaa-234e-47ff-b030-b621b586eb97" />

The bottom of this page will allow you to toggle pages on the frontend to see more flights. each page holds 50 separate flights. 

<img width="1789" height="606" alt="Screenshot 2026-12-02 at 6 59 07 PM" src="https://github.com/user-attachments/assets/9ae01c6e-3e37-4899-bf62-7f7101d061fc" />

The top of the page will also allow you to filter per gate.

Here is me picking Gate C10: 

<img width="1775" height="888" alt="Screenshot 2026-12-02 at 7 00 09 PM" src="https://github.com/user-attachments/assets/8a3275b4-99dd-4754-a106-772b8a2668a1" />

Here is me picking Gate H16:

<img width="1775" height="803" alt="Screenshot 2026-12-02 at 7 02 48 PM" src="https://github.com/user-attachments/assets/e8b9f01a-1fd2-4fbb-9da6-5760dddce940" />


### Airport Simulation Page

In addition, I created an "airport simulation page". I created this page to eventually house a live map of flights. For now, I chose to represent the gates as boxes. These gates will populate as they are used.

This is what the user will see before the backend server runs.

<img width="1786" height="998" alt="Screenshot 2026-12-02 at 6 52 16 PM" src="https://github.com/user-attachments/assets/dbdbe156-51db-4897-ab71-e2c3a71301ce" />

Immediately following the backend server being run, the airport simulation page will also populate. As each new gate is used it will show up on the page. 

<img width="1781" height="1008" alt="Screenshot 2026-12-02 at 6 56 02 PM" src="https://github.com/user-attachments/assets/38b32ad5-b79a-43e0-b4eb-c8f70fb8596f" />

The user can also click on any of the gates to see a modal with all of that gates flights. 

Here is me clicking on Gate C29: 

<img width="1325" height="530" alt="Screenshot 2026-12-02 at 7 05 16 PM" src="https://github.com/user-attachments/assets/8772870a-2721-4f18-accf-5e1a97a82167" />

Here is me clicking on Gate E7: 

<img width="1147" height="526" alt="Screenshot 2026-12-02 at 7 05 49 PM" src="https://github.com/user-attachments/assets/298f0e08-439d-467b-9ce7-ebe18320be7b" />


### Strengths of the Interval Tree

Every time a flight is popped from the min-heap priority queue, the backend has to ask each gate if there will be any overlap in the flights time window. Checking every single flight at every gate would mean scanning every gates entire tree. The interval tree helps to reduce that work by storing a max value for each subtree. This allows us to skip much of the tree that end before a new flight arrives. I built this project to be half open which means a flight leaving at 8am does not conflict with a flight arriving at 8am. Every single gate is filled this way and by looking at the data, you can see that no overlap is found on any of the gates. 


## Complexity
| # | Operation | Average Case | Worst Case |
|---|---|---|---|
| 1 | Insert | O(Log n) | O(n) |
| 2 | Find Conflicts | O(k Log n) | O(n) |
| 3 | Interval Overlap | O(1) | O(1) |
| 4 | All Intervals | O(n) | O(n) |
| 5 | Report | O(n) | O(n) |
| 6 | Get Root | O(1) | O(1) |

O(N) space complexity with one node per flight. 


> Gatecheck hits the worst case in practice, but this will be improved on further build out of application.


## Testing
All the tests are written in the test_app.cpp file. The Interval Tree is what is tested in that file. There are 10 tests that covers the scope of many of the edge cases. 

```bash
cd backend/build 
./run_tests
```

| # | Test | What it Checks |
|---|---|---|
| 1 | NewNodeSetsFields | tests if a node stores its intervals correctly | 
| 2 | InsertIntoEmptyTree | tests that a node can be inserted onto an empty tree |
| 3 | SmallerGoesLeft | tests that when a smaller interval is added that it moves to the left subtree |
| 4 | EqualOrLargerGoesRight | tests that when the low value is >= the nodes low, it is added to the right subtree | 
| 5 | MaxUpdatesWithLargerHigh | tests whether the max updates to the largest value in its subtree | 
| 6 | FindConflictsOnEmptyTree | tests whether the conflict vector is empty if no conflicts are found | 
| 7 | BackToBackFlightsDontConflict |  tests whether a flights departing at the same time as a plane arriving doesn't cause conflict |
| 8 | OverlappingFlightsSameGateConflict | tests whether two flights that overlap at the same gate cause a conflict |
| 9 | OverlappingTimesDifferentGatesNoConflict | tests whether two flights that overlap in time but different gates does not cause a conflict | 
| 10 | AllIntervalsComeBackSorted | tests that the all intervals function returns a list of flights in order of arrival |


## Future Improvements
I plan to build this project out much further. Some of the items id like to complete are listed below:

1. Add a full self balancing portion of the tree so we can achieve log(n) on our interval tree inserts, O(kLogN) to find conflicts. 

2. I'd like to add a visually appealing flight simulator and show a flight map. Once the flights on that map land, they will get assigned a gate at a simulated real airport.

3. Add the ability to choose actual airports, get the gates for that airport and live flight data with an API. This will allow the frontend user to pick an airport and see live flights come in with a simulated gate assignment done by the backend. 

4. I want to add a fix for delayed, cancelled or re-routed flights and I think it could go even further by showing multiple airports, with a reroute causing that flight to land and get assigned a gate at another airport. 


## Tech Stack
Backend 
- C++, Cmake, cpp-httplib, nlohmann/json

Frontend:
- React, Typescript, VITE

## References

### Interval Tree
- https://www.cs.princeton.edu/courses/archive/spr15/cos226/lectures/99GeometricSearch.pdf
- https://itsmattgeorge.com/blog/the-interval-tree

### Server & JSON
- https://github.com/yhirose/cpp-httplib
- https://yhirose.github.io/cpp-httplib/en/

### Testing
- https://imperialcollegelondon.github.io/unit_testing_Cpp/aio/index.html
- https://learn.microsoft.com/en-us/visualstudio/test/walkthrough-writing-unit-tests-for-cpp-dlls?view=visualstudio

### Priority Queue
- Adapted from our in class priority queue assignment












