#pragma once
#include "mlir/IR/Value.h"
#include "mlir/IR/BuiltinOps.h" 
#include "mlir/IR/Block.h"      
#include "mlir/Support/LogicalResult.h"
#include "llvm/ADT/DenseMap.h"

class Interpreter final {
    private:
        llvm::DenseMap<mlir::Value, double> env;

        inline mlir::LogicalResult evaluateOperation(mlir::Operation *op) {
            auto name = op->getName().getStringRef();

            if (name == "tinymath.constant") {
                auto attr = op->getAttrOfType<mlir::FloatAttr>("value");
                env[op->getResult(0)] = attr.getValueAsDouble();
                return mlir::success();
            }
            if (name == "tinymath.add") {
                env[op->getResult(0)] = env[op->getOperand(0)] + env[op->getOperand(1)];
                return mlir::success();
            }
            if (name == "tinymath.mul") {
                env[op->getResult(0)] = env[op->getOperand(0)] * env[op->getOperand(1)];
                return mlir::success();
            }
            if (name == "tinymath.print") {
                llvm::outs() << env[op->getOperand(0)] << "\n";
                return mlir::success();
            }
            if (name == "func.return") {
                return mlir::success();
            }

            op->emitOpError("Unknown operation: ") << name;

            return mlir::failure();
        }

        inline mlir::LogicalResult interpretBlock(mlir::Block &block) {
            for (mlir::Operation &op : block) {
                if (mlir::failed(evaluateOperation(&op))) {
                    return mlir::failure();
                }
            }
            return mlir::success();
        }

    public:
        mlir::LogicalResult interpret(const mlir::ModuleOp module);
};