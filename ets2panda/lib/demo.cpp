#include "definition.h"

#include <iostream>
#include <vector>
#include "public/es2panda_lib.h"
#include "public/public.h"
#include "os/library_loader.h"

namespace ark::es2panda::demo {
static const char *LIBNAME = "es2panda-public";
static const int NULLPTR_IMPL_ERROR_CODE = 2;

static es2panda_Impl *impl = nullptr;
static std::vector<std::string> importDeclarationIdentifiers {};
es2panda_Impl *GetImpl()
{
    if (impl != nullptr) {
        return impl;
    }

    std::string soName = ark::os::library_loader::DYNAMIC_LIBRARY_PREFIX + std::string(LIBNAME) +
                         ark::os::library_loader::DYNAMIC_LIBRARY_SUFFIX;
    auto libraryRes = ark::os::library_loader::Load(soName);
    if (!libraryRes.HasValue()) {
        std::cout << "Error in load lib" << std::endl;
        return nullptr;
    }

    auto library = std::move(libraryRes.Value());
    auto getImpl = ark::os::library_loader::ResolveSymbol(library, "es2panda_GetImpl");
    if (!getImpl.HasValue()) {
        std::cout << "Error in load func get impl" << std::endl;
        return nullptr;
    }

    auto getImplFunc = reinterpret_cast<const es2panda_Impl *(*)(int)>(getImpl.Value());
    if (getImplFunc != nullptr) {
        return const_cast<es2panda_Impl *>(getImplFunc(ES2PANDA_LIB_VERSION));
    }
    return nullptr;
}

void CheckForErrors(std::string StateName, es2panda_Context *context)
{
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        std::cout << "PROCEED TO " << StateName << " ERROR" << std::endl;
        std::cout << impl->ContextErrorMessage << std::endl;
    } else {
        std::cout << "PROCEED TO " << StateName << " SUCCESS" << std::endl;
    }
}

int Run(int argc, const char **argv)
{
    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;

    const char **args = const_cast<const char **>(&(argv[1]));
    auto src = std::string("function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);\nA(3, 4);");
    auto config = impl->CreateConfig(argc - 1, args);

    auto context = impl->CreateContextFromString(config, src.c_str(), argv[argc - 1]);

    if (context != nullptr) {
        std::cout << "CREATE CONTEXT SUCCESS" << std::endl;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_SCOPE_INITED);
    CheckForErrors("SCOPE INITED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    auto *ctx = reinterpret_cast<public_lib::Context *>(context);

    getDefinitionAtPosition("1.sts", 60, ctx->parserProgram);
    // auto ast = reinterpret_cast<ir::BlockStatement *>(impl->ProgramAst(impl->ContextProgram(context)));
    // std::cout << ast->DumpJSON() << std::endl;
    // auto node = ast->Scope()->Node();
    // std::cout << node->DumpJSON() << std::endl;

    // auto ast = impl->ProgramAst(impl->ContextProgram(context));

    // impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    // CheckForErrors("LOWERED", context);

    // impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    // CheckForErrors("ASM", context);

    // impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    // CheckForErrors("BIN", context);
    // impl->DestroyConfig(config);

    return 0;
}
}  // namespace ark::es2panda::demo

int main(int argc, const char **argv)
{
    return ark::es2panda::demo::Run(argc, argv);
}
