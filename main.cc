#ifdef __INTELLISENSE__
#include <string>
#include "vm.cc"
#else
import <string>;
import vm;
#endif

int main(int argc, char* argv[]) {
    /* the default filename is "untitled.txt" */
    std::string filename = (argc > 1) ? argv[1] : "untitled.txt";
    VM vm{std::move(filename)};
    vm.run();
    return 0;
}

// this line of code was written by Shane Chen in the VM text editor!!
