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
- 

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

