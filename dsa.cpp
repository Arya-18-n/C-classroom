#include <iostream>
#include <stack>
#include <string>
#include <chrono>
#include <ctime>
#include <fstream>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
  #include <direct.h>



static void makeDir(const std::string& path) {

    _mkdir(path.c_str());

}

static std::string nowString() {
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::string s = std::string(std::ctime(&tt));
    if (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}


static std::string slug(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if (std::isalnum(c)) out.push_back(std::tolower(c));
        else if (c==' ' || c=='-' || c=='_') out.push_back('-');
      
    }
    if (out.empty()) out = "commit";

    std::string compact; compact.reserve(out.size());
    bool dash=false;
    for (char c: out) {
        if (c=='-') { if (!dash) { compact.push_back('-'); dash=true; } }
        else { compact.push_back(c); dash=false; }
    }
    if (!compact.empty() && compact.back()=='-') compact.pop_back();
    return compact;
}

static std::string pad4(int id) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%04d", id);
    return std::string(buf);
}


struct Version {
    int id;
    std::string content;
    std::string author;
    std::string datetime;
    std::string message;   
    Version* next;

    Version(int versionId, std::string data, std::string user, std::string msg)
        : id(versionId),
          content(std::move(data)),
          author(std::move(user)),
          datetime(nowString()),
          message(std::move(msg)),
          next(nullptr) {}
};

class VersionControl {
private:
    Version* head;    
    Version* current;  
    int versionCount;

    std::stack<Version*> undoStack;
    std::stack<Version*> redoStack;

public:
    VersionControl() : head(nullptr), current(nullptr), versionCount(0) {
        makeDir(".vcs");
        makeDir(".vcs/commits");
    }

    
    void commit(const std::string& newContent,
                const std::string& author,
                const std::string& message) {
        Version* newVersion = new Version(++versionCount, newContent, author, message);
        if (!head) {
            head = newVersion;
            current = head;
        } else {
            current->next = newVersion;
            current = newVersion;
        }

        undoStack.push(current);
        while (!redoStack.empty()) redoStack.pop();

        writeCommitFile(*current);
        writeHEAD(current->id);
        appendLog(*current);

        std::cout << " Committed version " << current->id
                  << " by " << author
                  << " at " << current->datetime << "\n";
    }

    void undo() {
        if (undoStack.size() <= 1) {
            std::cout << " Nothing to undo.\n";
            return;
        }
        redoStack.push(undoStack.top());
        undoStack.pop();
        current = undoStack.top();
        writeHEAD(current->id);
        std::cout << " Reverted to version " << current->id << "\n";
    }

  
    void redo() {
        if (redoStack.empty()) {
            std::cout << " Nothing to redo.\n";
            return;
        }
        current = redoStack.top();
        redoStack.pop();
        undoStack.push(current);
        writeHEAD(current->id);
        std::cout << " Moved forward to version " << current->id << "\n";
    }

    void show() const {
        if (!current) {
            std::cout << "No versions yet.\n";
            return;
        }
        std::cout << "\n Current Version\n";
        std::cout << "Version: " << current->id << "\n";
        std::cout << "Author : " << current->author << "\n";
        std::cout << "Date   : " << current->datetime << "\n";
        std::cout << "Message: " << current->message << "\n";
        std::cout << "----- CONTENT -----\n" << current->content << "\n";
    }


    void listVersions() const {
        std::cout << "\n Version History:\n";
        Version* temp = head;
        while (temp) {
            std::cout << "Version " << temp->id
                      << " | " << temp->author
                      << " | " << temp->datetime
                      << " | '" << temp->message << "'\n";
            temp = temp->next;
        }
    }

private:
    void writeCommitFile(const Version& v) {
        std::string fname = ".vcs/commits/" + pad4(v.id) + "-" + slug(v.message) + ".txt";
        std::ofstream ofs(fname.c_str());
        if (!ofs) {
            std::cerr << "Failed to write " << fname << "\n";
            return;
        }

        int parentId = (v.id > 1) ? (v.id - 1) : 0;

        ofs << "id: " << v.id << "\n";
        ofs << "parent: " << parentId << "\n";
        ofs << "author: " << v.author << "\n";
        ofs << "date: " << v.datetime << "\n";
        ofs << "message: " << v.message << "\n";
        ofs << "---\n";
        ofs << v.content;
        ofs.close();
    }

    void writeHEAD(int id) {
        std::ofstream head(".vcs/HEAD", std::ios::trunc);
        if (head) head << id << "\n";
    }

    void appendLog(const Version& v) {
        std::ofstream log(".vcs/log.txt", std::ios::app);
        if (log)
            log << v.id << " | " << v.datetime << " | " << v.author << " | " << v.message << "\n";
    }
};

int main() {
    VersionControl vc;
    int choice;
    std::string content, author, message;

    while (true) {
        std::cout << "\n1. Commit"
                     "\n2. Undo"
                     "\n3. Redo"
                     "\n4. Show Current Version"
                     "\n5. List Versions"
                     "\n0. Exit\n> ";
        if (!(std::cin >> choice)) return 0;
        std::cin.ignore();

        switch (choice) {
            case 1:
                std::cout << "Author: ";
                std::getline(std::cin, author);
                if (author.empty()) author = "anonymous";
                std::cout << "Message: ";
                std::getline(std::cin, message);
                if (message.empty()) message = "update";
                std::cout << "Enter content (end with a single line: <<END>>):\n";
                content.clear();
                while (true) {
                    std::string line;
                    std::getline(std::cin, line);
                    if (line == "<<END>>") break;
                    content += line + "\n";
                }
                vc.commit(content, author, message);
                break;

            case 2:
                vc.undo();
                break;

            case 3:
                vc.redo();
                break;

            case 4:
                vc.show();
                break;

            case 5:
                vc.listVersions();
                break;

            case 0:
                return 0;

            default:
                std::cout << "Invalid choice.\n";
        }
    }
}