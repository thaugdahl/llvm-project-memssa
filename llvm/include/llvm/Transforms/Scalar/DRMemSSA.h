#ifndef LLVM_TRANSFORMS_SCALAR_DRMEMSSA_H
#define LLVM_TRANSFORMS_SCALAR_DRMEMSSA_H

#include "llvm/IR/Analysis.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/PassManager.h"

namespace llvm {

struct DRMemSSAPass : PassInfoMixin<DRMemSSAPass> {
    PreservedAnalyses run(llvm::Function &F, llvm::FunctionAnalysisManager &AM);
};

} // namespace llvm

#endif /* end of include guard:  LLVM_TRANSFORMS_SCALAR_DRMEMSSA_H*/
