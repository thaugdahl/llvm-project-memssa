#include "llvm/Transforms/Scalar/DRMemSSA.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/BasicAliasAnalysis.h"
#include "llvm/Analysis/MemorySSA.h"
#include "llvm/Support/Debug.h"

using namespace llvm;


size_t TraceSingleMemoryDef(MemoryDef *mdef) {
    SmallVector<MemoryAccess *, 8> Worklist;
    SmallPtrSet<MemoryAccess *, 16> Visited;

    Worklist.push_back(mdef);
    Visited.insert(mdef);

    size_t count = 0;

    while ( !Worklist.empty() ) {
        MemoryAccess *MA = Worklist.pop_back_val();

          for (Use &U : MA->uses()) {
            auto *UserMA = cast<MemoryAccess>(U.getUser());

            // If we encounter a phi, do NOT go beyond it.
            if (isa<MemoryPhi>(UserMA))
              continue;

            if (auto *MU = dyn_cast<MemoryUse>(UserMA)) {
              if (auto *LI = dyn_cast<LoadInst>(MU->getMemoryInst())) {
                count++;
                // This load has no intervening MemoryPhi from StoreDef to LI.
                // (StoreInst, LI) is a valid pair for your purposes.
              }
              continue;
            }

            // Otherwise it is another MemoryDef: keep walking.
            if (Visited.insert(UserMA).second) {
              Worklist.push_back(UserMA);
            // count++;
            }
          }
    }

    return count;

}



llvm::PreservedAnalyses llvm::DRMemSSAPass::run(llvm::Function &F, llvm::FunctionAnalysisManager &AM)
{
    if ( F.getName() != "MethanolHeatExchangers_dynamic" ) return llvm::PreservedAnalyses::all();


    F.print(llvm::dbgs());

    llvm::dbgs() << "Working on: " << F.getName() << "\n";

    DominatorTree &DomTree = AM.getResult<DominatorTreeAnalysis>(F);
    auto &AliasAnalysisManager = AM.getResult<AAManager>(F);

    auto &MSSAR = AM.getResult<MemorySSAAnalysis>(F);

    MemorySSA &MSSA = MSSAR.getMSSA();

    size_t count = 0;
    for ( auto &BB : F ) {
        for ( auto &I : BB ) {
            if ( auto *SI = llvm::dyn_cast<llvm::StoreInst>(&I) ) {
                if ( auto *MA = dyn_cast_or_null<MemoryDef>(MSSA.getMemoryAccess(&I)) ) {
                    count += TraceSingleMemoryDef(MA);
                }
            }
        }
    }

    outs() << "Found " << count << " candidates";

    return llvm::PreservedAnalyses::all();

}
