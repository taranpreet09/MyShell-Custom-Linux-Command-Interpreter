# 🐚 MyShell — Custom Linux Command Interpreter

A lightweight, custom Linux shell built in C++ that supports real command execution, built-in commands, and a queue-based command history system. Built from scratch using core OS concepts like process forking, exec system calls, and modular OOP design.

---

## 📸 Preview

```
============================
   MyShell v1.0
   Type 'help' for commands
============================

myshell> ls
Desktop  Documents  Downloads  mini_shell.cpp
myshell> cd Documents
myshell> pwd
/home/user/Documents
myshell> history

--- Command History ---
  1. ls
  2. cd Documents
  3. pwd
-----------------------
myshell> exit
Goodbye!
```

---

## ✨ Features

- ✅ Execute any standard Linux command (`ls`, `pwd`, `echo`, `mkdir`, etc.)
- ✅ Built-in `cd` command with home directory fallback
- ✅ Queue-based command history (stores last 10 commands)
- ✅ Built-in `help` menu
- ✅ Built-in `clear` to clear the terminal screen
- ✅ Graceful error handling for invalid commands and directories
- ✅ Clean exit with `exit` or `quit`

---

## 🛠️ Tech Stack

| Layer | Technology |
|---|---|
| Language | C++ (C++17) |
| OS Concepts | `fork()`, `execvp()`, `waitpid()`, `chdir()` |
| Data Structure | `queue<string>` for history |
| Design | Object-Oriented (2 classes) |
| Platform | Linux / Unix |

---

## 📁 Project Structure

```
MyShell/
│
├── mini_shell.cpp       # Main source file
└── README.md            # Project documentation
```

---

## ⚙️ How It Works

### 1. Command Parsing
User input is read using `getline()` and split into tokens using `stringstream`. The first token is treated as the command, the rest as arguments.

### 2. Built-in Commands
Some commands like `cd` and `history` must run inside the parent process itself — they can't be handed off to a child process. These are handled directly before any forking happens.

### 3. External Commands
For any non-built-in command, the shell:
1. Calls `fork()` to create a child process
2. The child calls `execvp()` to replace itself with the requested program
3. The parent calls `waitpid()` to wait for the child to finish

### 4. Command History
Uses a `queue<string>` with a max size of 10. When full, the oldest command is removed (`pop()`) before adding a new one — classic FIFO behavior.

```
[cmd1] → [cmd2] → [cmd3] → ... → [cmd10]
   ↑ oldest (removed first)     ↑ newest
```

---

## 🚀 Getting Started

### Prerequisites
- Linux or macOS system
- g++ compiler (C++17 or later)

### Compile

```bash
g++ mini_shell.cpp -o myshell
```

### Run

```bash
./myshell
```

---

## 💻 Supported Commands

| Command | Type | Description |
|---|---|---|
| `ls`, `pwd`, `echo`, etc. | External | Any standard Linux command |
| `cd <dir>` | Built-in | Change working directory |
| `cd` | Built-in | Go to home directory |
| `history` | Built-in | Show last 10 commands |
| `clear` | Built-in | Clear the terminal screen |
| `help` | Built-in | Show available commands |
| `exit` / `quit` | Built-in | Exit the shell |

---

## 🧠 Concepts Demonstrated

- **Process Management** — `fork()`, `execvp()`, `waitpid()`
- **OS Fundamentals** — How shells work under the hood
- **Data Structures** — Queue for FIFO history management
- **OOP in C++** — Modular design with `Shell` and `CommandHistory` classes
- **SDLC** — Designed with clear requirements, implementation, and testing phases

---

## 🔮 Possible Extensions

- [ ] Pipe support (`ls | grep .txt`)
- [ ] I/O redirection (`echo hello > file.txt`)
- [ ] Background processes (`sleep 5 &`)
- [ ] Persistent history saved to a file
- [ ] Tab autocompletion

---

## 👤 Author

**Your Name**  
B.E. Computer Science — Chitkara University  
[GitHub](#) · [LinkedIn](#)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
