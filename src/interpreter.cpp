#include "interpreter.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"

mlir::LogicalResult Interpreter::interpret(mlir::ModuleOp rootModule) {
    auto result = rootModule.walk([&](mlir::func::FuncOp funcOp) {
        if (funcOp.isDeclaration()) return mlir::WalkResult::advance();

        for (mlir::Block &block : funcOp.getBody()) {
            if (mlir::failed(interpretBlock(block))) {
                return mlir::WalkResult::interrupt();
            }
        }
        return mlir::WalkResult::advance();
    });

    return mlir::success(!result.wasInterrupted());
}