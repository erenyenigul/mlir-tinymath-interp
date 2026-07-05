#include "mlir/IR/BuiltinOps.h"
#include "mlir/IR/MLIRContext.h"
#include "mlir/Parser/Parser.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/raw_ostream.h"
#include "interpreter.h"
#include "banner.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        llvm::errs() << "Usage: " << argv[0] << " <mlir-file>\n";
        return 1;
    }

    std::string filename = argv[1];

    mlir::MLIRContext context;

    // This part is important as my dialect is not a registered one.
    context.allowUnregisteredDialects();

    mlir::DialectRegistry registry;
    registry.insert<mlir::func::FuncDialect>();
    context.appendDialectRegistry(registry);

    llvm::SourceMgr sourceMgr;
    mlir::OwningOpRef<mlir::ModuleOp> module = mlir::parseSourceFile<mlir::ModuleOp>(filename, sourceMgr, &context);

    if (!module) {
        llvm::errs() << "Error parsing MLIR file: " << filename << "\n";
        return 1;
    }

    Interpreter interpreter;
    auto result = interpreter.interpret(*module);

   if (mlir::failed(result)) {
        llvm::errs() << "Error interpreting MLIR file: " << filename << "\n";
        return 1;
    }

    return 0;
}