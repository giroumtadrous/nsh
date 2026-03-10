#include "executer.hpp"
#include "builtins.hpp"
#include "unistd.h"
#include "sys/wait.h"
#include <iostream>
#include <vector>

void Executer::execute(const std::vector<std::string> &tokens)
{
if (tokens.empty())
        return;


    if (Builtins::handle(tokens))
        return;
    std::vector<std::string> cmdTokens = tokens;

    bool background = false;

    if (!cmdTokens.empty() && cmdTokens.back() == "&")
    {
        background = true;
        cmdTokens.pop_back();
    }
    std::string outFile;

    for (size_t i = 0; i < cmdTokens.size(); i++)
    {
        if (cmdTokens[i] == ">")
        {            if (i + 1 < cmdTokens.size())
            {
                outFile = cmdTokens[i + 1];
                cmdTokens.erase(cmdTokens.begin() + i,
                                cmdTokens.begin() + i + 2);            }
            else
            {
                std::cerr << "syntax error: expected filename after >" << std::endl;
                return;
            }

            break;
        }
    }
///////////////////////////////
    std::vector<const char *> argv;

    for (const std::string &token : tokens)
        argv.push_back(token.c_str());
    argv.push_back(nullptr);

    pid_t pid = fork();

    if (pid < 0) // fork failed
        std::cerr << tokens[0] << ": failed to execute command" << std::endl;
    else if (pid == 0) // child process
    {
        int status = execvp(argv[0], const_cast<char *const *>(argv.data()));

        if (status != 0)
        {
            std::string msg = "failed to execute command";

            if (errno == ENOENT)
                msg = "command not found";

            std::cerr << tokens[0] << ": " << msg << std::endl;
        }
    }
    else // parent process (pid > 0)
        waitpid(pid, nullptr, 0);
}
