#include "interpreter.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"

mlir::LogicalResult Interpreter::interpret(mlir::ModuleOp rootModule) {
    rootModule.walk([&](mlir::func::FuncOp funcOp) {
        if (funcOp.isDeclaration()) return;

        for (mlir::Block &block : funcOp.getBody()) {
            interpretBlock(block);
        }
    });
}