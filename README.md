# GateCheck 
## Interval Search Tree and Min-Heap Priority Queue Flight Assignment Simulator
GateCheck is an application with a C++ backend, built around an interval tree, priority queue, and a React + TypeScript frontend. It automatically assigns each arriving flight to an open gate at a simulated airport. Each gate at the simulated airport is an interval tree which stores flights as they pop off of the priority queue. Once they pop off the queue. The flights are assigned gates based on availability. 

# Introduction

## Why I built this
Whenever I land at O'hare airport here in my hometown of chicago, even if we land early, we end up sitting on the tarmac for at minimum, 30 minutes. There has to be a better way. I decided to make a project that would automatically assign flights to gates as they come in and out of the airport. This is GateCheck. 


Essentially, flights have an interval of time in which they arrive and depart, and we check each gate to ensure that there is no conflict before assigning it to that particular gate. The MVP of this project will just take in new flights and will not include delays or cancelations. I look forward to building that out more once I get the MVP done. 

## Interval Search Tree
The data structure that I chose for this project was an interval search tree. The interval search tree is a variation on a binary search tree. Each node in an interval search tree stores an interval (lo, high) and a max endpoint that stores the max (high) interval in its subtree inclusive of itself. The interval search tree has many advantages including the abilty to Insert, Find, Delete, Find intersections in Log(N) time. This was the main reason why I picked this data structure for comparing flight arrival and departure times quickly. This also theoretically would help me find a certain flight at a certain gate quickly should I have added that functionality. 
 
# Features
## Interval Search Tree Operations
### Public: 
- Constructor
- Insert Interval 
  - This member function takes 5 arguments (low, high, aiport, flight, gate_id)
  - First the function checks if the root is equal to nullptr. If it is we can set the root to a new node containing the arguments we passed into the function. Then we can return early. 
  - If root doesn't equal nullptr, we can now iterate through the tree with the while loop. First we set the max to the greater of the current max or the intervals high value. This ensures that the max value is the latest end time of any interval in its subtree. This allows us to skip pieces of the tree when we ultimately search for conflicts. Now we check if the low value is less than the current nodes low value. If it is, we know that were traversing left exactly like in a binary search tree. We check if the left pointer points to nullptr. If it does we can set that pointer to the new node. If not we move the node that the left pointer points to. The same thing is done on the right side including if the low values are equal. Thus, just like with a Binary Search Tree, we insert the interval into the correct place in the tree. 
- Report
  - Just like with the binary search tree I chose to write up a report function that just allows the user to see the tree that we built. It uses in-order recursive traversal to cover each of the nodes in the tree and returns the left trees (low, high and max), the roots (low, high and max), then the right side of the trees(low, high and max). 

- Interval Overlap
- Find Conflicts
- All Intervals
- Get Root 
### Private: 
- New Node
- Destructor
- Update Maximum
- Find Helper
- All Helper




# What it does
- Loads a day's flight schedule for a gate from a json file (This will eventually load in an external API)
- Stores each flights gate, flight number, arrival and departure in an interval tree
- finds every flight that conflicts with a given time window
- serves the data over a small HTTP API to a React typescript frontend which displays the simulation.

# How it works

## The interval tree
- Each flight is an interval [arrive, depart), stored within a binary search tree.
- key:The intervals start time (low), so the tree is ordered on arrival.
- Augmented value: Each node also stores a max, the latest end time anywhere in its subtree.

- Max is what makes searching fast. Wjen looking for conflics within a window, the search skips:
  1. Any subtree whose max is at or before the query start. Every flight in it has already left
  2. Everything to the right of a node that starts at or after the query end. Those flights all arrive too late.

## Half open Intervals
- Intervals are have open [low, high). This means that a flight departing at 9:15 does not conflict with on arriving at 9:15.
- Two intervals overlap when:
- a.low < b.high && b.low < a.high

## Times 
- Times are stored as minutes since midnight (8:30 --> 510), which keeps the tree working with plain integers.

## Tech Stack
Backend 
- C++, Cmake, cpp-httplib, nlohmann/json

Frontend:
- React, Typescript, VITE



# References

https://www.cs.princeton.edu/courses/archive/spr15/cos226/lectures/99GeometricSearch.pdf

