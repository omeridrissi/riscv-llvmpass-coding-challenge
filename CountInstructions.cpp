#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {
	class CountInstructionsPass : public PassInfoMixin<CountInstructionsPass> {
		public:
			int total_loads = 0;
			int total_stores = 0;

			PreservedAnalyses run(Module &M, ModuleAnalysisManager &) {
				for (auto &F : M) {
					int num_loads = 0;
					int num_stores = 0;

					for (auto &BB : F) {
						for (auto &I : BB) {
							switch (I.getOpcode()) {
								case Instruction::Load:
									num_loads++;
									break;
								case Instruction::Store:
									num_stores++;
									break;
								default:
									break;
							}
						}
					}
					errs() << "Analyzing function: " << F.getName() << "\n";
					errs() << "    number of load instructions: " << num_loads << "\n";
					errs() << "    number of store instructions: " << num_stores << "\n";
				
					total_loads += num_loads;
					total_stores += num_stores;
				}

				errs() << "\nTotal number of loads: " << total_loads << "\n";
				errs() << "Total number of stores: " << total_stores << "\n";

				return PreservedAnalyses::all();
			}
	};
} 

extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo llvmGetPassPluginInfo() {
	return {
        LLVM_PLUGIN_API_VERSION, "CountInstructions", LLVM_VERSION_STRING,
        [](PassBuilder &PB) {
            // Replaces EP_EarlyAsPossible
            PB.registerPipelineParsingCallback(
		[](StringRef Name, ModulePassManager &MPM, ArrayRef<PassBuilder::PipelineElement>) {
			if (Name == "count-instructions") {
				MPM.addPass(CountInstructionsPass());
				return true;
			}
			return false;
                });
        }
    };
}

