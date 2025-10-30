# 🧮 CPU Scheduling Algorithms Simulator (C++)

### 👨‍💻 Developed by: Saurabh Chikte

---

## 📘 Project Overview
This project is a **C++ application** that simulates different **CPU Scheduling Algorithms** used in Operating Systems.  
It demonstrates how the CPU schedules multiple processes to improve **CPU utilization**, **waiting time**, and **turnaround time**.

The simulator supports:
- **First Come First Serve (FCFS)**
- **Shortest Job First (SJF - Non-preemptive)**
- **Round Robin (RR)**

---

## 🎯 Objective
To understand and visualize how different CPU scheduling techniques work by:
- Taking process details (arrival & burst time)
- Applying scheduling logic
- Calculating and displaying:
  - Waiting Time
  - Turnaround Time
  - Average Waiting & Turnaround Times

---

## ⚙️ Features
✅ Implementation of multiple CPU scheduling algorithms  
✅ Takes user input for process data and quantum time  
✅ Displays process table with all calculations  
✅ Calculates average waiting and turnaround time  
✅ Demonstrates both preemptive and non-preemptive scheduling  

---

## 🧠 Algorithms Implemented

### 🟦 1. First Come First Serve (FCFS)
- Processes are executed in the order they arrive.
- **Non-preemptive** scheduling.
- Simple but can cause **convoy effect** (long process delays short ones).

### 🟩 2. Shortest Job First (SJF)
- The process with the **shortest burst time** runs first.
- **Non-preemptive** version implemented.
- Reduces average waiting time but can cause **starvation**.

### 🟨 3. Round Robin (RR)
- Each process gets a **fixed time slice (quantum)**.
- **Preemptive** scheduling.
- Ensures fairness and responsiveness in time-sharing systems.

---

## 💻 Technologies Used
- **Lan**
