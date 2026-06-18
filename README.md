# Smart-Campus-Access-Analytics-System-C-Capstone-Project-Discrete-Structures-
# 🏛️ Smart Campus Access & Analytics System

> A C++ simulation of a university access control system integrating Discrete Structures concepts — logic, graph theory, set relations, and mathematical proofs — into a working security and analytics platform.

**Course:** Discrete Structures (CS2005) — Capstone Project, Fall 2025  
**Instructor:** Ms. Sumaira Mustafa  
**Team:** Nehal Aftab (24F-0518) · Minahil Younis (24F-0522)

---

## 📌 Overview

Universities need secure, auditable access to classrooms, labs, exam halls, and data centers. This system simulates that environment entirely in C++, using **text file-based persistence** and **predicate logic** to authenticate users, enforce role-based policies, detect suspicious movement, and generate graph-based analytics across a modeled campus map.

Every access attempt is validated, logged, and evaluated for anomalies in real time.

---

## ✨ Features

| Feature | Description |
|---|---|
| **Role-Based Access Control** | Students, teachers, and staff have distinct door-type permissions enforced via predicate logic |
| **Policy Engine** | Time-aware rule evaluation; decisions logged as `GRANTED`, `DENIED`, or `ANOMALY` |
| **Campus Graph** | Weighted graph of door locations and corridors; supports shortest path, MST, Euler & Hamiltonian paths |
| **Anomaly Detection** | Flags impossible movement, too-fast travel, repeated unauthorized attempts |
| **Analytical Reports** | Access statistics, graph metrics, rule conflict detection |
| **File-Based Persistence** | All data stored and read through C++ `fstream` — no external database required |

---

## 🗂️ Project Structure

```
smart-campus-access/
│
├── src/
│   ├── main.cpp                  # Entry point
│   ├── UserManager.cpp/.h        # User loading and lookup
│   ├── DoorManager.cpp/.h        # Door registry
│   ├── RuleEngine.cpp/.h         # Policy evaluation (predicate logic)
│   ├── AccessLogger.cpp/.h       # Log writer and reader
│   ├── CampusGraph.cpp/.h        # Graph construction and algorithms
│   ├── AnomalyDetector.cpp/.h    # Movement anomaly checks
│   └── ReportGenerator.cpp/.h    # Analytics and summaries
│
├── data/
│   ├── users.txt                 # User records (ID, name, role)
│   ├── doors.txt                 # Door records (ID, type)
│   ├── rules.txt                 # Role → door-type permission mappings
│   ├── map.txt                   # Campus graph edges (DoorA, DoorB, Weight)
│   └── log.txt                   # Access history (auto-generated)
│
└── README.md
```

---

## 📁 Data File Formats

**`users.txt`**
```
USER_ID  NAME           ROLE
S001     Ali Hassan      student
T001     Dr. Sara Khan   teacher
ST001    Zara Malik      staff
```

**`doors.txt`**
```
DOOR_ID  TYPE
D101     classroom
D202     lab
D303     exam-hall
D404     datacenter
```

**`rules.txt`**
```
ROLE      ALLOWED_DOOR_TYPES
student   classroom
teacher   classroom lab exam-hall
staff     classroom lab exam-hall datacenter
```

**`map.txt`**
```
DOOR_A  DOOR_B  WEIGHT
D101    D202    5
D202    D303    3
D303    D404    8
D101    D303    10
```

**`log.txt`** *(auto-generated)*
```
TIME   USER_ID  DOOR_ID  STATUS   REASON
08:00  S001     D101     GRANTED  Role match
08:05  S001     D404     DENIED   Unauthorized door type
08:30  T001     D202     ANOMALY  Travel time impossible
```

---

## ⚙️ System Architecture

```
┌────────────────────────────────────────────────────────┐
│                     Access Request                     │
└───────────────────────┬────────────────────────────────┘
                        │
            ┌───────────▼────────────┐
            │   Policy Rule Engine   │  ← roles, door types, time
            └───────────┬────────────┘
                        │
          ┌─────────────┴──────────────┐
          │                            │
    GRANTED / DENIED             ANOMALY CHECK
          │                            │
          └─────────────┬──────────────┘
                        │
               ┌────────▼─────────┐
               │   Access Logger  │  → log.txt
               └────────┬─────────┘
                        │
               ┌────────▼─────────┐
               │  Campus Graph    │  → shortest path, MST, Euler, Hamiltonian
               └──────────────────┘
```

---

## 🔐 Access Control Policy

Role permissions are enforced using **predicate logic**:

| Role | Classroom | Lab | Exam Hall | Data Center |
|------|:---------:|:---:|:---------:|:-----------:|
| Student | ✅ | ❌ | ❌ | ❌ |
| Teacher | ✅ | ✅ | ✅ | ❌ |
| Staff | ✅ | ✅ | ✅ | ✅ |

Additional time-based predicates apply:
- Students cannot access labs between `00:00–06:00`
- Data center access is restricted to staff at all times

---

## 📐 Graph Algorithms

The campus is modeled as a **weighted undirected graph** where nodes are door locations and edges are corridors with travel-time weights.

### Algorithms Implemented

**1. Shortest Path (Dijkstra-style)**
- Used to find the fastest route between any two doors
- Powers anomaly detection — if a user arrives faster than the shortest path allows, access is flagged

**2. Minimum Spanning Tree (Prim's Algorithm)**
- Identifies the minimum-cost set of corridors to connect all doors
- Used for network cable layout planning

**3. Euler Path Detection**
- Checks if the graph has 0 or 2 vertices of odd degree
- Used for guard patrol routes — visit every corridor exactly once

**4. Hamiltonian Path (Backtracking)**
- Finds a path that visits every door exactly once
- Used for lab attendants or system-wide inspection rounds

---

## 🚨 Anomaly Detection

| Anomaly Type | Trigger |
|---|---|
| **Disconnected Movement** | User accesses door with no reachable path from previous location |
| **Impossible Speed** | Arrival time is earlier than shortest-path travel time allows |
| **Unauthorized Access Attempt** | Role does not match door type |
| **Repeated Failures** | Multiple denied attempts within a short window |

All anomalies are logged with status `ANOMALY` and a descriptive reason.

---

## 📊 Analytical Reports

The system generates three categories of reports:

**Access Analysis**
- Total granted / denied / anomaly counts
- Per-user access frequency and patterns

**Graph Analytics**
- Shortest paths between any two doors
- MST output and total weight
- Node degree table
- Euler / Hamiltonian path existence

**Rule Analysis**
- Duplicate policy detection
- Conflicting rule identification
- Policy enforcement correctness verification

---

## 🧮 Discrete Structures Concepts Applied

| DS Topic | Application |
|---|---|
| **Logic & Proofs** | Access rules as logical predicates; proofs of policy correctness and termination |
| **Sets & Relations** | Role → door-type mappings; user–door–movement relationships |
| **Functions** | Role-to-permission function; door-ID-to-type lookup |
| **Mathematical Induction** | Proof of correctness for recursive graph search (Hamiltonian backtracking) |
| **Counting** | Anomaly tallying, degree counting, combinatorial graph properties |
| **Graphs & Trees** | Campus as a weighted graph; MST, shortest path, Euler/Hamiltonian algorithms |

---

## 🔬 Mathematical Proofs

### A. Policy Correctness
**Statement:** If a door is secured and allowed roles are defined, only those roles can access it.

**Proof:** The rule engine grants access if and only if the user's role belongs to the permitted role set for that door type. Since all access decisions are made exclusively through this check, no unauthorized role can pass. ∎

### B. Conflict Detection Halting
**Statement:** The conflict detection algorithm always terminates.

**Proof:** The rules list and door-type set are finite and bounded by constants. The detection loops iterate over these bounded sets. Therefore, the algorithm completes in finite time and always halts. ∎

---

## 🛠️ Build & Run

### Prerequisites
- C++ compiler with C++17 support (`g++` recommended)
- Standard library only — no external dependencies

### Compile

```bash
g++ -std=c++17 -o campus_access src/*.cpp
```

### Run

```bash
./campus_access
```

Ensure all `.txt` files are present in the `data/` directory before running.

---

## 📝 Notes

- All data files must be present at startup; the system reads them on initialization
- `log.txt` is created/appended automatically — do not delete between sessions if you want persistent history
- Edge weights in `map.txt` represent travel time in minutes

---

## 📄 License

Academic project submitted for CS2005 — Discrete Structures, FAST-NUCES, Fall 2025.  
Not licensed for redistribution or commercial use.
