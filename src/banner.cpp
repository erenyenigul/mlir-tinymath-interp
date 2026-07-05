#include "banner.h"
#include "llvm/Support/raw_ostream.h"

void printBanner() {
    llvm::errs() <<
        "  _   _                     _   _     \n"
        " | |_(_)_ _ _  _ _ __  __ _| |_| |_   \n"
        " |  _| | ' \\ || | '  \\/ _` |  _| ' \\  \n"
        "  \\__|_|_||_\\_, |_|_|_\\__,_|\\__|_||_| \n"
        "            |__/\n";
}
