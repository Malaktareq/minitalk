# 📡 minitalk

A simple **client-server communication program** using **UNIX signals**, written in **C**.  
This project is part of the **42 Amman** curriculum and focuses on understanding **inter-process communication** using only `SIGUSR1` and `SIGUSR2`.

---

## 🔍 Table of Contents

- [About](#about)
- [Features](#features)
- [Requirements](#requirements)
- [Installation & Compilation](#installation--compilation)
- [Usage](#usage)
- [Signal Communication Diagram](#signal-communication-diagram)
- [Project Structure](#project-structure)
- [What I Learned](#what-i-learned)
- [How It Works](#how-it-works)

---

## 🧠 About

`minitalk` is a small communication program built around **UNIX signals**.  
It includes:
- A **server**, which waits for messages sent via signals.
- A **client**, which sends messages bit by bit using `SIGUSR1` and `SIGUSR2`.

Each character of the message is translated into its **binary representation**, and each bit is sent as a signal.  
The server reconstructs the bits to form the original message.

---

## ✨ Features

- Communication between two separate processes using **signals only**  
- Encodes and decodes messages bit-by-bit  
- Handles invalid input and process IDs  
- Clean, modular C codebase  
- Focus on low-level system programming  

---

## ⚙️ Requirements

- GCC or Clang compiler  
- POSIX-compliant system (Linux / macOS)  
- `make` utility  

---

## 🛠 Installation & Compilation

```bash
# Clone the repo
git clone https://github.com/Malaktareq/minitalk.git
cd minitalk

# Compile
make
This will generate two executables:

nginx
Copy code
server
client
🚀 Usage
Start the server:

bash
./server
The server will print its PID (Process ID).

In another terminal, run the client with the server’s PID:

bash
Copy code
./client <server_pid> "Your message here"
Example:
bash
Copy code
./server
# Suppose server prints: PID = 12345

./client 12345 "Hello from Malak!"
The server will output:

csharp
Copy code
Hello from Malak!
 🛰 Signal Communication Diagram
Here’s a simple overview of how communication happens between the client and the server:

arduino
Copy code
Client Process                 Server Process
----------------               ----------------
Message → "A" (ASCII 65)
Binary → 01000001

Send bit 0 → SIGUSR1 ─────────▶ Interpreted as 0
Send bit 1 → SIGUSR2 ─────────▶ Interpreted as 1
... repeats for all 8 bits ...
                                Reconstructs 'A'
                                Prints "A"
Visual summary:

arduino
Copy code
┌──────────────┐         SIGUSR1 / SIGUSR2         ┌──────────────┐
│    Client    │  ───────────────────────────────▶ │    Server    │
│  encodes msg │                                   │ decodes bits │
│  sends bits  │                                   │ prints chars │
└──────────────┘                                   └──────────────┘
```
## 📁 Project Structure
```bash
text
Copy code
minitalk/
├── Makefile
├── src/
│   ├── server.c
│   ├── client.c
│   ├── utils.c
│   └── ...
├── include/
│   └── minitalk.h
└── README.md
```
## 🧩 What I Learned

- How UNIX signals (SIGUSR1, SIGUSR2) work

- Setting up signal handlers with sigaction()

- Synchronization between processes using delays (usleep())

- Binary and bitwise manipulation

- Building a simple protocol using only two signals

- Handling asynchronous data transmission safely

## ⚙️ How It Works
Server
Sets up signal handlers for SIGUSR1 and SIGUSR2 using sigaction().

Waits indefinitely (while (1) pause();).

Each received signal represents a bit (0 or 1).

After collecting 8 bits, reconstructs a character and prints it.

Client
Reads the server’s PID and message.

For each character:

Loops over its 8 bits.

Sends SIGUSR1 for 0, SIGUSR2 for 1.

Waits briefly (usleep) to ensure proper timing.
