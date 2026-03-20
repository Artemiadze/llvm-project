#include "llvm/Transforms/Utils/BitwiseShift.h"

#include "llvm/IR/Constants.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/Support/Casting.h"

using namespace llvm;

PreservedAnalyses BitwiseShiftPass::run(Function &F, FunctionAnalysisManager &AM) {
  bool Changed = false;

  SmallVector<Instruction *, 16> ToErase;

  for (BasicBlock &BB : F) {
    for (Instruction &I : BB) {
      auto *BO = dyn_cast<BinaryOperator>(&I);
      if (!BO || BO->getOpcode() != Instruction::Mul)
        continue;

      Value *Op0 = BO->getOperand(0);
      Value *Op1 = BO->getOperand(1);

      ConstantInt *C = dyn_cast<ConstantInt>(Op1);
      Value *Other = Op0;

      if (!C) {
        C = dyn_cast<ConstantInt>(Op0);
        Other = Op1;
      }

      if (!C)
        continue;

      // Только целочисленные типы
      if (!BO->getType()->isIntegerTy())
        continue;

      const APInt &Val = C->getValue();

      // Степень двойки: 1, 2, 4, 8, ...
      // 0 нельзя, отрицательные нам тоже не нужны
      if (!Val.isPowerOf2())
        continue;

      unsigned ShiftAmount = Val.exactLogBase2();

      IRBuilder<> Builder(BO);
      Value *Shift = Builder.CreateShl(
          Other,
          ConstantInt::get(BO->getType(), ShiftAmount),
          BO->getName() + ".shl");

      BO->replaceAllUsesWith(Shift);
      ToErase.push_back(BO);
      Changed = true;
    }
  }

  for (Instruction *I : ToErase)
    I->eraseFromParent();

  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}