#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>

using namespace std;

// ─────────────────────────────────────────────
//  CommandHistory — uses a queue with max size
// ─────────────────────────────────────────────
class CommandHistory {
private:
    queue<string> history;
    int maxSize;

public:
    CommandHistory(int size = 10) : maxSize(size) {}

    void add(const string& cmd) {
        if ((int)history.size() >= maxSize) {
            history.pop();          // remove oldest command
        }
        history.push(cmd);
    }

    void display() {
        if (history.empty()) {
            cout << "No commands in history.\n";
            return;
        }

        // Copy queue to display without destroying it
        queue<string> temp = history;
        int index = 1;
        cout << "\n--- Command History ---\n";
        while (!temp.empty()) {
            cout << "  " << index++ << ". " << temp.front() << "\n";
            temp.pop();
        }
        cout << "-----------------------\n";
    }
};

// ─────────────────────────────────────────────
//  Shell — main class that runs the shell loop
// ─────────────────────────────────────────────
class Shell {
private:
    CommandHistory history;

    // Split a string by spaces → returns vector of tokens
    vector<string> parseInput(const string& input) {
        vector<string> tokens;
        stringstream ss(input);
        string token;
        while (ss >> token) {
            tokens.push_back(token);
        }
        return tokens;
    }

    // Convert vector<string> to char* array (needed for execvp)
    void executeCommand(const vector<string>& args) {
        // Build a char* array from string vector
        vector<char*> cargs;
        for (const string& s : args) {
            cargs.push_back(const_cast<char*>(s.c_str()));
        }
        cargs.push_back(nullptr);   // execvp requires NULL at end

        pid_t pid = fork();         // create a child process

        if (pid < 0) {
            cerr << "Error: Fork failed.\n";

        } else if (pid == 0) {
            // ── Child process ──
            execvp(cargs[0], cargs.data());
            // If execvp returns, command was not found
            cerr << "Error: Command not found: " << args[0] << "\n";
            exit(1);

        } else {
            // ── Parent process — wait for child to finish ──
            int status;
            waitpid(pid, &status, 0);
        }
    }

public:
    Shell() : history(10) {}   // keep last 10 commands

    void run() {
        string input;

        cout << "============================\n";
        cout << "   MyShell v1.0  \n";
        cout << "   Type 'help' for commands \n";
        cout << "============================\n\n";

        while (true) {
            // Print prompt
            cout << "myshell> ";
            getline(cin, input);

            // Skip empty input
            if (input.empty()) continue;

            // Parse input into tokens
            vector<string> args = parseInput(input);
            string command = args[0];

            // ── Built-in: exit ──
            if (command == "exit" || command == "quit") {
                cout << "Goodbye!\n";
                break;
            }

            // ── Built-in: help ──
            else if (command == "help") {
                cout << "\nBuilt-in Commands:\n";
                cout << "  cd <dir>   - Change directory\n";
                cout << "  history    - Show past commands\n";
                cout << "  clear      - Clear the screen\n";
                cout << "  exit/quit  - Exit the shell\n";
                cout << "  help       - Show this help menu\n";
                cout << "\nAll other Linux commands work normally.\n\n";
                history.add(input);
            }

            // ── Built-in: cd ──
            // cd is special — it must run in the parent process, not a child
            else if (command == "cd") {
                if (args.size() < 2) {
                    // cd with no args → go to home directory
                    chdir(getenv("HOME"));
                } else {
                    if (chdir(args[1].c_str()) != 0) {
                        cerr << "Error: No such directory: " << args[1] << "\n";
                    }
                }
                history.add(input);
            }

            // ── Built-in: history ──
            else if (command == "history") {
                history.display();
                // Don't add "history" itself to history (optional design choice)
            }

            // ── Built-in: clear ──
            else if (command == "clear") {
                cout << "\033[2J\033[1;1H";   // ANSI escape to clear screen
                history.add(input);
            }

            // ── External command (ls, pwd, echo, etc.) ──
            else {
                history.add(input);
                executeCommand(args);
            }
        }
    }
};

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    Shell shell;
    shell.run();
    return 0;
}
