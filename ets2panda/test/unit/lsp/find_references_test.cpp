#include <gtest/gtest.h>

#include "lsp/include/find_references.h"
#include "es2panda.h"

#include "ir/astNode.h"
#include "parser/program/program.h"
#include "es2panda.h"
#include "public/public.h"
#include "lsp/include/cancellation_token.h"
#include "lsp/include/internal_api.h"

class FindReferencesTest : public testing::Test {
public:
    FindReferencesTest() = default;
    ~FindReferencesTest() override = default;

    NO_COPY_SEMANTIC(FindReferencesTest);
    NO_MOVE_SEMANTIC(FindReferencesTest);

    std::vector<std::string> CreateTempFile(std::vector<std::string> files, std::vector<std::string> texts)
    {
        std::vector<std::string> result = {};
        auto tempDir = testing::TempDir();
        for (size_t i = 0; i < files.size(); i++) {
            auto outPath = tempDir + files[i];
            std::ofstream outStream(outPath);
            if (outStream.fail()) {
                std::cerr << "Failed to open file: " << outPath << std::endl;
                return result;
            }
            outStream << texts[i];
            outStream.close();
            result.push_back(outPath);
        }
        return result;
    }
};

TEST_F(FindReferencesTest, test1)
{
    // Test whether the findReferences function can successfully find references to a token in a file
    // the selected token is the function name "dummy" in the file "tokenFile.sts"
    // a reference to the token is in the file "searchFile.sts"
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lexer::SourcePosition;
    using ark::es2panda::lsp::GetTouchingToken;
    using ark::es2panda::lsp::findFunctionReferences;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using std::vector;

    vector<std::string> fileNames;
    vector<std::string> fileContents;
    vector<vector<size_t>> tokenPositions;

    // Create the file where the token that will searched is located
    fileNames.push_back("tokenFile.sts");
    fileContents.push_back("\n\nfunction abc(x: number) {\nconsole.println(x);\n}\nfunction dummy(x: number) {}\n");
    const size_t tokenOffset = 17;
    tokenPositions.push_back({tokenOffset});

    // Create a file to search the token in
    fileNames.push_back("referenceFile.sts");
    fileContents.push_back("import { dummy } from \"./tokenFile.sts\";\n\ndummy(123);\n");
    const size_t referenceOffset = 42;
    tokenPositions.push_back({referenceOffset});

    auto filePaths = CreateTempFile(fileNames, fileContents);
    const int expectedFileCount = 2;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    auto srcFile0 = SourceFile{filePaths[0], fileContents[0]};
    auto srcFile1 = SourceFile{filePaths[1], fileContents[1]};

    auto res = findFunctionReferences({srcFile0}, srcFile1, referenceOffset);
}

TEST_F(FindReferencesTest, spike)
{
    // Test whether the findReferences function can successfully find references to a token in a file
    // the selected token is the function name "dummy" in the file "tokenFile.sts"
    // a reference to the token is in the file "searchFile.sts"
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lexer::SourcePosition;
    using ark::es2panda::lsp::GetTouchingToken;
    using ark::es2panda::lsp::findFunctionReferences;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using std::vector;

    vector<std::string> fileNames;
    vector<std::string> fileContents;
    vector<vector<size_t>> tokenPositions;

    // Create the file where the token that will searched is located
    fileNames.push_back("tokenFile.sts");
    fileContents.push_back("\nexport function dummy(x: number) {\nconsole.println(x);\n}\n");
    const size_t tokenOffset = 16;
    tokenPositions.push_back({tokenOffset});

    // Create a file to search the token in
    fileNames.push_back("referenceFile.sts");
    fileContents.push_back("import { dummy } from \"./tokenFile.sts\";\n\ndummy(123);\n");
    const size_t referenceOffset = 42;
    tokenPositions.push_back({referenceOffset});

    auto filePaths = CreateTempFile(fileNames, fileContents);
    const int expectedFileCount = 2;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    using std::vector;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lsp::CancellationToken;
    using ark::es2panda::ir::CallExpression;
    using ark::es2panda::lsp::Initializer;

    Initializer &initializer = Initializer::GetInstance();
    auto referenceFilePath = filePaths[1].c_str();
    auto ctx = initializer.CreateContext(referenceFilePath, ES2PANDA_STATE_CHECKED);
    auto state = reinterpret_cast<Context*> (ctx)->state;
    ASSERT_EQ(state, ES2PANDA_STATE_CHECKED);
    auto token = GetTouchingToken(ctx, referenceOffset, true);
    (void) token;
    {
        auto program = reinterpret_cast<Context*> (ctx)->parserProgram;
        // printf("%s\n", program->Ast()->DumpJSON().c_str());
        auto externalSources = program->DirectExternalSources();
        // auto externalSources = program->ExternalSources();
        for(auto entry: externalSources) {
            auto key = std::string{entry.first};
            printf("Key: %s\n", key.c_str());
            auto programList = entry.second;
            for(const auto &p: programList) {
                auto ast = p->Ast();
                auto json = ast != nullptr ? ast->DumpJSON() : "Empty no json data";
                printf("%s\n", json.c_str());
                ast->FindChild([](AstNode *node) {
                    printf("Node: %s\n", node->DumpJSON().c_str());
                    return false;
                });
            }
        }
    }
    printf("Destroying context...\n");
    initializer.DestroyContext(ctx);
    printf("Done\n");
}
